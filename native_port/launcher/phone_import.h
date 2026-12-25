#pragma once

// Game Files > Import from your phone: the game's APKs copied from an Android phone with adb (Android's debugging
// tool, from Google's SDK Platform-Tools; not shipped with the launcher), over USB or over Wi-Fi (Android 11+
// wireless debugging, paired with a QR code or a pairing code). Every adb call runs on a worker thread; the launcher
// reads PhoneLink::status() each frame and imports the files copied with its usual `--import-only` run.
#include <atomic>
#include <cstdint>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

// The game's packages, in the order they are looked for on the phone (Square Enix worldwide and Japanese releases,
// then the Crunchyroll one).
extern const char *const kPhonePackages[3];

// Where adb is looked for: PATH, $ANDROID_HOME / $ANDROID_SDK_ROOT, the Android Studio SDK folder, then a
// platform-tools folder in each of `extra_dirs` (the launcher's data folder, beside the launcher). Empty when none.
std::string find_adb(const std::vector<std::string> &extra_dirs);

// Platform-Tools for this computer from Google (dl.google.com), empty where Google has none (Linux on ARM).
std::string platform_tools_url();

struct AdbDevice {
    std::string serial;
    std::string state;  // device, unauthorized, offline, no permissions (...), ...
    std::string model;  // from `adb devices -l`, may be empty
};
struct MdnsService {
    std::string name, type, address;  // address: ip:port
};

// Parsers of adb's output (lines without their line ends).
std::vector<AdbDevice> parse_adb_devices(const std::vector<std::string> &lines);
std::vector<MdnsService> parse_mdns_services(const std::vector<std::string> &lines);
std::vector<std::string> parse_pm_path(const std::vector<std::string> &lines);  // the paths after "package:"
// The .obb files in an `ls` of /sdcard/Android/obb/<package>/, as full paths under `dir`.
std::vector<std::string> parse_obb_list(const std::vector<std::string> &lines, const std::string &dir);

// Wi-Fi pairing with a QR code: a service name ("studio-" + random) and password the phone reads from the code.
struct QrPairing {
    std::string name, password;
};
QrPairing make_qr_pairing();
std::string qr_text(const QrPairing &p);  // WIFI:T:ADB;S:<name>;P:<password>;;
// The QR code of `text`: `size` x `size` modules, row by row, 1 = dark. False when it does not fit.
bool qr_modules(const std::string &text, int *size, std::vector<unsigned char> *modules);

class PhoneLink {
public:
    struct Status {
        bool busy = false;   // a job runs (Cancel stops it)
        bool quiet = false;  // the job is the background device check: no Cancel button, no status line
        bool waiting = false;  // the job only waits for the phone to scan the QR code: other jobs may replace it
        std::string line;    // what the job is doing
        std::string error;   // why the last job failed
        std::string note;    // what the last job did
        double progress = -1;  // 0..1 while copying, -1 unknown
        bool listed = false;   // devices holds an answer from adb
        std::vector<AdbDevice> devices;
        bool pulled = false;   // a copy finished: take_pulled() gives the files
    };

    PhoneLink() = default;
    PhoneLink(const PhoneLink &) = delete;
    PhoneLink &operator=(const PhoneLink &) = delete;
    ~PhoneLink();

    void set_adb(const std::string &adb) { adb_ = adb; }
    const std::string &adb() const { return adb_; }

    // Each starts a job (stopping the one running).
    void list_devices(bool quiet);
    // Waits for the phone to scan the QR code (polls `adb mdns services`), pairs, then connects.
    void pair_qr(const QrPairing &p);
    // `adb pair <address> <code>`, then the phone's connect service when mDNS finds it.
    void pair_code(const std::string &address, const std::string &code);
    void connect(const std::string &address);
    // `adb -s <serial> reconnect`: the phone asks again to allow USB debugging (a phone listed as unauthorized).
    void ask_again(const std::string &serial);
    // `adb kill-server`, then `adb start-server`: a fresh server (it looks at the network again, e.g. after a VPN was
    // turned off), then the phones listed again.
    void restart_server();
    // Copies the game's APKs from the phone into `dir` (made empty first).
    void pull(const std::string &serial, const std::string &dir);
    // Downloads `url` (a Platform-Tools zip) with curl and unpacks it into `dest` (<data>/platform-tools).
    void download_platform_tools(const std::string &url, const std::string &dest);

    void cancel();
    Status status();
    // The files the last copy made (once).
    bool take_pulled(std::vector<std::string> *files);

private:
    void start(bool quiet, std::function<void()> job);
    void stop();
    // Runs `exe` (adb when empty) and collects its output. Returns its exit code, -1 when it did not start, -2 when
    // cancelled or out of time (timeout_ms > 0). `tick` runs about every 50 ms meanwhile.
    int run(const std::vector<std::string> &args, std::vector<std::string> *out, int timeout_ms,
            const std::function<void()> &tick = {}, const std::string &exe = std::string());
    bool cancelled() const { return cancel_; }
    void set_line(const std::string &line, double progress = -1);
    void fail(const std::string &why);
    void succeed(const std::string &note);
    void refresh_devices();
    bool connect_to(const std::string &address);
    bool connect_service(const std::string &ip, int wait_ms);

    std::string adb_;
    std::thread thread_;
    std::atomic<bool> cancel_{false};
    std::mutex mu_;
    Status st_;
    std::vector<std::string> pulled_;
};
