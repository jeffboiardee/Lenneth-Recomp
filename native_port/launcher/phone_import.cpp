#include "phone_import.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <random>
#include <set>

#include "child_process.h"
#include "updater.h"
#include "qrcodegen.h"

namespace fs = std::filesystem;

const char *const kPhonePackages[3] = {"com.square_enix.android_googleplay.ValkyrieProfilew",
                                       "com.square_enix.android_googleplay.ValkyrieProfilej",
                                       "com.crunchyroll.gv.valkyrieprofilelenneth.game"};

namespace {

fs::path u8p(const std::string &s) { return fs::u8path(s); }

std::string env(const char *n) {
    const char *v = std::getenv(n);
    return v != nullptr ? std::string(v) : std::string();
}

bool is_file(const std::string &p) {
    std::error_code ec;
    return !p.empty() && fs::is_regular_file(u8p(p), ec);
}

std::vector<std::string> words(const std::string &s) {
    std::vector<std::string> out;
    std::string cur;
    for (char c : s) {
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
            if (!cur.empty()) out.push_back(cur);
            cur.clear();
        } else {
            cur += c;
        }
    }
    if (!cur.empty()) out.push_back(cur);
    return out;
}

std::string mb(std::uint64_t bytes) { return std::to_string((bytes + (1u << 19)) >> 20) + " MB"; }

std::string ip_of(const std::string &address) {
    const auto c = address.rfind(':');
    return c == std::string::npos ? address : address.substr(0, c);
}

// The last line adb wrote that says something (its error, mostly).
std::string last_line(const std::vector<std::string> &out) {
    for (auto it = out.rbegin(); it != out.rend(); ++it)
        if (!it->empty() && (*it)[0] != '*') return *it;
    return std::string();
}

// adb's mDNS client: the built-in one (Open Screen); older Platform-Tools use it only when asked.
const std::vector<std::string> kAdbEnv = {"ADB_MDNS_OPENSCREEN=1"};

}  // namespace

// ---- finding adb ---------------------------------------------------------------------------------------------------

std::string find_adb(const std::vector<std::string> &extra_dirs) {
#if defined(_WIN32)
    const char *name = "adb.exe";
    const char sep = ';';
#else
    const char *name = "adb";
    const char sep = ':';
#endif
    std::vector<std::string> dirs;
    std::string path = env("PATH"), cur;
    for (char c : path + sep) {
        if (c == sep) {
            if (!cur.empty()) dirs.push_back(cur);
            cur.clear();
        } else if (c != '"') {
            cur += c;
        }
    }
    for (const char *var : {"ANDROID_HOME", "ANDROID_SDK_ROOT"})
        if (const std::string v = env(var); !v.empty()) dirs.push_back(v + "/platform-tools");
#if defined(_WIN32)
    if (const std::string v = env("LOCALAPPDATA"); !v.empty()) dirs.push_back(v + "/Android/Sdk/platform-tools");
#elif defined(__APPLE__)
    if (const std::string v = env("HOME"); !v.empty()) dirs.push_back(v + "/Library/Android/sdk/platform-tools");
    // Apps started from the Finder do not get the shell's PATH: Homebrew's folders.
    dirs.push_back("/opt/homebrew/bin");
    dirs.push_back("/usr/local/bin");
#else
    if (const std::string v = env("HOME"); !v.empty()) dirs.push_back(v + "/Android/Sdk/platform-tools");
#endif
    for (const std::string &d : extra_dirs)
        if (!d.empty()) dirs.push_back(d + "/platform-tools");
    for (const std::string &d : dirs) {
        const std::string exe = d + "/" + name;
        if (is_file(exe)) return exe;
    }
    return std::string();
}

std::string platform_tools_url() {
    const std::string base = "https://dl.google.com/android/repository/platform-tools-latest-";
#if defined(_WIN32)
    return base + "windows.zip";
#elif defined(__APPLE__)
    return base + "darwin.zip";
#elif defined(__x86_64__)
    return base + "linux.zip";
#else
    return std::string();  // Google builds Platform-Tools for x86-64 Linux only
#endif
}

// ---- parsers -------------------------------------------------------------------------------------------------------

std::vector<AdbDevice> parse_adb_devices(const std::vector<std::string> &lines) {
    // "<serial>\t<state> usb:1-1 product:x model:Pixel_7 device:panther transport_id:1"; the state can be words
    // ("no permissions (...)"), so the words up to the first key:value are the state.
    std::vector<AdbDevice> out;
    for (const std::string &l : lines) {
        if (l.empty() || l[0] == '*' || l.rfind("List of devices", 0) == 0 || l.rfind("adb ", 0) == 0) continue;
        const std::vector<std::string> w = words(l);
        if (w.size() < 2) continue;
        AdbDevice d;
        d.serial = w[0];
        std::size_t i = 1;
        for (; i < w.size(); ++i) {
            const auto colon = w[i].find(':');
            if (colon != std::string::npos && colon > 0 && w[i].find('(') == std::string::npos &&
                (w[i].rfind("usb:", 0) == 0 || w[i].rfind("product:", 0) == 0 || w[i].rfind("model:", 0) == 0 ||
                 w[i].rfind("device:", 0) == 0 || w[i].rfind("transport_id:", 0) == 0))
                break;
            d.state += (d.state.empty() ? "" : " ") + w[i];
        }
        for (; i < w.size(); ++i) {
            if (w[i].rfind("model:", 0) == 0) {
                d.model = w[i].substr(6);
                std::replace(d.model.begin(), d.model.end(), '_', ' ');
            }
        }
        out.push_back(d);
    }
    return out;
}

std::vector<MdnsService> parse_mdns_services(const std::vector<std::string> &lines) {
    // "List of discovered mdns services", then "<instance>\t<_adb-tls-pairing._tcp>\t<ip:port>".
    std::vector<MdnsService> out;
    for (const std::string &l : lines) {
        const std::vector<std::string> w = words(l);
        if (w.size() < 3 || w[1].find("._tcp") == std::string::npos) continue;
        MdnsService s{w[0], w[1], w[2]};
        if (!s.type.empty() && s.type.back() == '.') s.type.pop_back();
        out.push_back(s);
    }
    return out;
}

std::vector<std::string> parse_obb_list(const std::vector<std::string> &lines, const std::string &dir) {
    std::vector<std::string> out;
    for (std::string l : lines) {
        while (!l.empty() && (l.back() == '\r' || l.back() == ' ' || l.back() == '\t')) l.pop_back();
        std::string low = l;
        for (char &c : low) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (low.size() > 4 && low.compare(low.size() - 4, 4, ".obb") == 0 && l.find('/') == std::string::npos &&
            l.find('\'') == std::string::npos && l != "." && l != "..")
            out.push_back(dir + l);
    }
    return out;
}

std::vector<std::string> parse_pm_path(const std::vector<std::string> &lines) {
    std::vector<std::string> out;
    for (std::string l : lines) {
        while (!l.empty() && (l.back() == '\r' || l.back() == ' ')) l.pop_back();
        if (l.rfind("package:", 0) == 0 && l.size() > 8) out.push_back(l.substr(8));
    }
    return out;
}

// ---- QR code -------------------------------------------------------------------------------------------------------

QrPairing make_qr_pairing() {
    static const char kChars[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> pick(0, static_cast<int>(sizeof kChars) - 2);
    QrPairing p;
    p.name = "studio-";
    for (int i = 0; i < 10; ++i) p.name += kChars[pick(gen)];
    for (int i = 0; i < 12; ++i) p.password += kChars[pick(gen)];
    return p;
}

std::string qr_text(const QrPairing &p) { return "WIFI:T:ADB;S:" + p.name + ";P:" + p.password + ";;"; }

bool qr_modules(const std::string &text, int *size, std::vector<unsigned char> *modules) {
    std::vector<std::uint8_t> qr(qrcodegen_BUFFER_LEN_MAX), tmp(qrcodegen_BUFFER_LEN_MAX);
    if (!qrcodegen_encodeText(text.c_str(), tmp.data(), qr.data(), qrcodegen_Ecc_MEDIUM, qrcodegen_VERSION_MIN,
                              qrcodegen_VERSION_MAX, qrcodegen_Mask_AUTO, true))
        return false;
    const int n = qrcodegen_getSize(qr.data());
    modules->assign(static_cast<std::size_t>(n) * n, 0);
    for (int y = 0; y < n; ++y)
        for (int x = 0; x < n; ++x) (*modules)[static_cast<std::size_t>(y) * n + x] = qrcodegen_getModule(qr.data(), x, y) ? 1 : 0;
    *size = n;
    return true;
}

// ---- PhoneLink -----------------------------------------------------------------------------------------------------

PhoneLink::~PhoneLink() { stop(); }

void PhoneLink::stop() {
    cancel_ = true;
    if (thread_.joinable()) thread_.join();
    cancel_ = false;
}

void PhoneLink::cancel() { cancel_ = true; }

PhoneLink::Status PhoneLink::status() {
    std::lock_guard<std::mutex> lock(mu_);
    return st_;
}

bool PhoneLink::take_pulled(std::vector<std::string> *files) {
    std::lock_guard<std::mutex> lock(mu_);
    if (!st_.pulled) return false;
    st_.pulled = false;
    *files = pulled_;
    pulled_.clear();
    return true;
}

void PhoneLink::start(bool quiet, std::function<void()> job) {
    stop();
    {
        std::lock_guard<std::mutex> lock(mu_);
        st_.busy = true;
        st_.quiet = quiet;
        st_.waiting = false;
        st_.line = "Starting adb...";
        st_.progress = -1;
        if (!quiet) {
            st_.error.clear();
            st_.note.clear();
        }
    }
    thread_ = std::thread([this, job] {
        job();
        std::lock_guard<std::mutex> lock(mu_);
        st_.busy = false;
        st_.quiet = false;
        st_.waiting = false;
    });
}

void PhoneLink::set_line(const std::string &line, double progress) {
    std::lock_guard<std::mutex> lock(mu_);
    st_.line = line;
    st_.progress = progress;
}

void PhoneLink::fail(const std::string &why) {
    std::lock_guard<std::mutex> lock(mu_);
    st_.error = cancel_ ? "Cancelled." : why;
    st_.note.clear();
}

void PhoneLink::succeed(const std::string &note) {
    std::lock_guard<std::mutex> lock(mu_);
    st_.note = note;
    st_.error.clear();
}

int PhoneLink::run(const std::vector<std::string> &args, std::vector<std::string> *out, int timeout_ms,
                   const std::function<void()> &tick, const std::string &exe) {
    if (cancel_) return -2;
    ChildProcess p;
    std::string err;
    if (!p.start(exe.empty() ? adb_ : exe, args, exe.empty() ? kAdbEnv : std::vector<std::string>{}, &err)) return -1;
    const auto t0 = std::chrono::steady_clock::now();
    bool stopped = false;
    while (p.running()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        for (std::string &l : p.take_lines()) out->push_back(std::move(l));
        if (tick) tick();
        const auto ms =
            std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count();
        if (!stopped && (cancel_ || (timeout_ms > 0 && ms > timeout_ms))) {
            p.kill();
            stopped = true;
        }
    }
    for (std::string &l : p.take_lines()) out->push_back(std::move(l));
    return stopped ? -2 : p.exit_code();
}

void PhoneLink::refresh_devices() {
    std::vector<std::string> out;
    const int r = run({"devices", "-l"}, &out, 20000);
    std::lock_guard<std::mutex> lock(mu_);
    if (r == -1) {
        st_.error = "Cannot start adb (" + adb_ + ").";
        return;
    }
    if (r != 0) return;  // cancelled or failed: keep the last list
    st_.devices = parse_adb_devices(out);
    st_.listed = true;
}

void PhoneLink::list_devices(bool quiet) {
    start(quiet, [this, quiet] {
        if (!quiet) set_line("Looking for phones...");
        refresh_devices();
    });
}

bool PhoneLink::connect_to(const std::string &address) {
    set_line("Connecting to " + address + "...");
    std::vector<std::string> out;
    const int r = run({"connect", address}, &out, 30000);
    std::string all;
    for (const std::string &l : out) all += l + " ";
    // adb connect exits with 0 also when it fails: its answer says.
    return r == 0 && all.find("connected to") != std::string::npos && all.find("failed") == std::string::npos &&
           all.find("cannot") == std::string::npos;
}

// The phone's _adb-tls-connect service at `ip`, found with mDNS within `wait_ms`, connected to.
bool PhoneLink::connect_service(const std::string &ip, int wait_ms) {
    const auto t0 = std::chrono::steady_clock::now();
    while (!cancel_) {
        std::vector<std::string> out;
        run({"mdns", "services"}, &out, 10000);
        for (const MdnsService &s : parse_mdns_services(out))
            if (s.type.find("_adb-tls-connect._tcp") != std::string::npos && ip_of(s.address) == ip)
                return connect_to(s.address);
        if (std::chrono::steady_clock::now() - t0 > std::chrono::milliseconds(wait_ms)) return false;
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
    return false;
}

void PhoneLink::pair_qr(const QrPairing &p) {
    start(false, [this, p] {
        set_line("Waiting for the phone to scan the code...");
        {
            std::lock_guard<std::mutex> lock(mu_);
            st_.waiting = true;
        }
        const auto t0 = std::chrono::steady_clock::now();
        std::string address;
        while (!cancel_ && address.empty()) {
            std::vector<std::string> out;
            const int r = run({"mdns", "services"}, &out, 10000);
            if (r == -1) return fail("Cannot start adb (" + adb_ + ").");
            for (const MdnsService &s : parse_mdns_services(out))
                if (s.name == p.name && s.type.find("_adb-tls-pairing._tcp") != std::string::npos) address = s.address;
            if (!address.empty()) break;
            if (std::chrono::steady_clock::now() - t0 > std::chrono::minutes(3))
                return fail("The phone did not answer. Check that it is on the same Wi-Fi network, then press New code.");
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
        {
            std::lock_guard<std::mutex> lock(mu_);
            st_.waiting = false;
        }
        if (cancel_) return fail("Cancelled.");
        set_line("Pairing with " + address + "...");
        std::vector<std::string> out;
        const int r = run({"pair", address, p.password}, &out, 30000);
        std::string all;
        for (const std::string &l : out) all += l + " ";
        if (r != 0 || all.find("Successfully paired") == std::string::npos)
            return fail("Pairing failed: " + last_line(out));
        set_line("Paired. Looking for the phone...");
        // adb often connects to a paired phone by itself; the list says.
        const bool connected = connect_service(ip_of(address), 15000);
        refresh_devices();
        succeed(connected ? "Paired and connected." : "Paired with the phone.");
    });
}

void PhoneLink::pair_code(const std::string &address, const std::string &code) {
    start(false, [this, address, code] {
        set_line("Pairing with " + address + "...");
        std::vector<std::string> out;
        const int r = run({"pair", address, code}, &out, 30000);
        if (r == -1) return fail("Cannot start adb (" + adb_ + ").");
        std::string all;
        for (const std::string &l : out) all += l + " ";
        if (r != 0 || all.find("Successfully paired") == std::string::npos)
            return fail("Pairing failed: " + last_line(out));
        set_line("Paired. Looking for the phone...");
        const bool connected = connect_service(ip_of(address), 8000);
        refresh_devices();
        succeed(connected ? "Paired and connected." :
                            "Paired. If the phone is not listed, enter the IP address and port shown under Wireless "
                            "debugging and press Connect.");
    });
}

void PhoneLink::connect(const std::string &address) {
    start(false, [this, address] {
        const bool ok = connect_to(address);
        refresh_devices();
        if (ok) succeed("Connected to " + address + ".");
        else fail("Cannot connect to " + address + ". Pair the phone first, and use the port shown under Wireless debugging.");
    });
}

void PhoneLink::ask_again(const std::string &serial) {
    start(false, [this, serial] {
        set_line("Asking the phone again...");
        std::vector<std::string> out;
        const int r = run({"-s", serial, "reconnect"}, &out, 15000);
        if (r == -1) return fail("Cannot start adb (" + adb_ + ").");
        if (r == -2) return fail("Cancelled.");
        // The phone needs a moment to come back.
        for (int i = 0; i < 30 && !cancelled(); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(100));
        refresh_devices();
        succeed("Asked again: unlock the phone and tap Allow on its USB debugging prompt.");
    });
}

void PhoneLink::restart_server() {
    start(false, [this] {
        set_line("Restarting adb...");
        std::vector<std::string> out;
        int r = run({"kill-server"}, &out, 15000);
        if (r == -1) return fail("Cannot start adb (" + adb_ + ").");
        if (r == -2) return fail("Cancelled.");
        out.clear();
        r = run({"start-server"}, &out, 30000);
        if (r == -2) return fail("Cancelled.");
        if (r != 0) return fail("adb did not start again: " + last_line(out));
        refresh_devices();
        succeed("adb restarted.");
    });
}

void PhoneLink::pull(const std::string &serial, const std::string &dir) {
    start(false, [this, serial, dir] {
        set_line("Looking for the game on the phone...");
        std::vector<std::string> remote;
        std::string package;
        for (const char *pkg : kPhonePackages) {
            std::vector<std::string> out;
            const int r = run({"-s", serial, "shell", "pm", "path", pkg}, &out, 30000);
            if (r == -1) return fail("Cannot start adb (" + adb_ + ").");
            if (r == -2) return fail("Cancelled.");
            remote = parse_pm_path(out);
            // adb's own errors (the phone unplugged, locked to this computer, ...); pm says nothing for a package
            // that is not installed.
            const std::string l = last_line(out);
            if (r != 0 && remote.empty() && (l.rfind("adb: ", 0) == 0 || l.rfind("adb.exe: ", 0) == 0 || l.rfind("error:", 0) == 0))
                return fail("Cannot reach the phone: " + l);
            if (!remote.empty()) {
                package = pkg;
                break;
            }
        }
        if (remote.empty()) return fail("The game is not installed on this phone (or the phone is locked or disconnected).");
        // An expansion file, for a release that keeps its assets there.
        {
            const std::string obb_dir = "/sdcard/Android/obb/" + package + "/";
            std::vector<std::string> out;
            if (run({"-s", serial, "shell", "ls", obb_dir}, &out, 30000) == 0)
                for (const std::string &o : parse_obb_list(out, obb_dir)) remote.push_back(o);
        }
        // The sizes, for the progress (single-quoted: adb shell hands the line to the phone's shell).
        std::vector<std::uint64_t> sizes;
        {
            std::vector<std::string> args{"-s", serial, "shell", "stat", "-c", "%s"};
            for (const std::string &r : remote) args.push_back("'" + r + "'");
            std::vector<std::string> out;
            if (run(args, &out, 30000) == 0) {
                for (const std::string &l : out) {
                    const std::vector<std::string> w = words(l);
                    if (w.size() == 1 && std::all_of(w[0].begin(), w[0].end(), [](char c) { return c >= '0' && c <= '9'; }))
                        sizes.push_back(std::strtoull(w[0].c_str(), nullptr, 10));
                }
            }
            if (sizes.size() != remote.size()) sizes.clear();
        }
        std::uint64_t total = 0;
        for (std::uint64_t s : sizes) total += s;
        std::error_code ec;
        fs::remove_all(u8p(dir), ec);
        fs::create_directories(u8p(dir), ec);
        if (ec) return fail("Cannot make " + dir + ": " + ec.message());
        if (total > 0) {
            const fs::space_info sp = fs::space(u8p(dir), ec);
            if (!ec && sp.available < total + (std::uint64_t{100} << 20))
                return fail("Not enough free disk space: the game needs " + mb(total) + " here, then " +
                            "about as much for the import.");
        }
        std::vector<std::string> files;
        std::set<std::string> names;
        std::uint64_t done = 0;
        for (std::size_t i = 0; i < remote.size(); ++i) {
            std::string name = remote[i].substr(remote[i].find_last_of('/') + 1);
            // The name comes from the phone: keep it to a plain file name inside the folder.
            if (name == "." || name == ".." || name.find_first_of("\\:") != std::string::npos) name = "split.apk";
            if (name.empty() || !names.insert(name).second) name = std::to_string(i) + "-" + name;
            names.insert(name);
            const std::string local = (u8p(dir) / u8p(name)).u8string();
            const std::string head = "Copying " + name + " (" + std::to_string(i + 1) + " of " +
                                     std::to_string(remote.size()) + ")";
            auto tick = [&] {
                std::error_code e2;
                const std::uint64_t now = fs::exists(u8p(local), e2) ? fs::file_size(u8p(local), e2) : 0;
                if (total > 0) {
                    const std::uint64_t got = std::min(done + (e2 ? 0 : now), total);
                    set_line(head + ": " + mb(got) + " of " + mb(total), static_cast<double>(got) / static_cast<double>(total));
                } else {
                    set_line(head + "...");
                }
            };
            tick();
            std::vector<std::string> out;
            const int r = run({"-s", serial, "pull", remote[i], local}, &out, 0, tick);
            if (r != 0) {
                fs::remove_all(u8p(dir), ec);
                return fail(r == -2 ? "Cancelled." : "Copying " + name + " failed: " + last_line(out));
            }
            done += sizes.empty() ? 0 : sizes[i];
            files.push_back(local);
        }
        {
            std::lock_guard<std::mutex> lock(mu_);
            pulled_ = files;
            st_.pulled = true;
            st_.note = "Copied " + std::to_string(files.size()) + " files from the phone (" + package + ").";
            st_.error.clear();
        }
    });
}

void PhoneLink::download_platform_tools(const std::string &url, const std::string &dest) {
    start(false, [this, url, dest] {
        const fs::path d = u8p(dest);
        const std::string zip = (d.parent_path() / "platform-tools-download.zip").u8string();
        std::error_code ec;
        fs::create_directories(d.parent_path(), ec);
        fs::remove(u8p(zip), ec);
        auto tick = [&] {
            std::error_code e2;
            const auto n = fs::exists(u8p(zip), e2) ? fs::file_size(u8p(zip), e2) : 0;
            set_line("Downloading Platform-Tools: " + mb(e2 ? 0 : n));
        };
        std::vector<std::string> out;
        const int r = run({"-fsSL", "--retry", "2", "-A", "LennethRecomp-Launcher", "-o", zip, url}, &out, 0, tick, "curl");
        if (r != 0) {
            fs::remove(u8p(zip), ec);
            if (r == -1) return fail("curl is needed to download (it comes with Windows 10 and later, macOS and most Linux).");
            return fail(r == -2 ? "Cancelled." : "The download failed: " + last_line(out));
        }
        set_line("Unpacking Platform-Tools...");
        fs::remove_all(d, ec);
        std::string err;
        const bool ok = apply_update(zip, dest, [](double) {}, &err);
        fs::remove(u8p(zip), ec);
        if (!ok) return fail("Cannot unpack Platform-Tools: " + err);
        succeed("Platform-Tools downloaded.");
    });
}
