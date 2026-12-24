// The launcher's phone import (launcher/phone_import.cpp): the parsers of adb's output, the Wi-Fi pairing QR code,
// and, with an adb given, a device listing. phone_import_test [<out.pgm> [<adb>]]: writes the QR code as an image
// (to check it with a phone or a QR reader) and runs `<adb> devices -l`.
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include <thread>
#include <vector>

#include "phone_import.h"

namespace {

int failures = 0;

void check(bool ok, const char *what) {
    if (!ok) {
        std::printf("FAIL: %s\n", what);
        ++failures;
    }
}

}  // namespace

int main(int argc, char **argv) {
    // adb devices -l
    {
        const std::vector<AdbDevice> d = parse_adb_devices({
            "* daemon not running; starting now at tcp:5037",
            "* daemon started successfully",
            "List of devices attached",
            "R5CN30ABCDE            device usb:1-1 product:o1sxeea model:SM_G991B device:o1s transport_id:1",
            "0123456789ABCDEF       unauthorized usb:1-2 transport_id:2",
            "192.168.1.20:37099     offline transport_id:3",
            "adb-R5CN30ABCDE-xYz._adb-tls-connect._tcp device product:panther model:Pixel_7 device:panther transport_id:4",
            "ZY22ABC                no permissions (missing udev rules? user is in the plugdev group); see [http://developer.android.com/tools/device.html] usb:3-1 transport_id:5",
            "",
        });
        check(d.size() == 5, "devices: count");
        if (d.size() == 5) {
            check(d[0].serial == "R5CN30ABCDE" && d[0].state == "device" && d[0].model == "SM G991B", "devices: usb");
            check(d[1].state == "unauthorized" && d[1].model.empty(), "devices: unauthorized");
            check(d[2].serial == "192.168.1.20:37099" && d[2].state == "offline", "devices: offline");
            check(d[3].state == "device" && d[3].model == "Pixel 7", "devices: wifi");
            check(d[4].state.rfind("no permissions", 0) == 0, "devices: no permissions");
        }
        check(parse_adb_devices({"List of devices attached", ""}).empty(), "devices: none");
    }
    // adb mdns services
    {
        const std::vector<MdnsService> s = parse_mdns_services({
            "List of discovered mdns services",
            "adb-R5CN30ABCDE-xYz\t_adb-tls-connect._tcp\t192.168.1.20:37099",
            "studio-AbCdEfGhIj\t_adb-tls-pairing._tcp.\t192.168.1.20:41231",
        });
        check(s.size() == 2, "mdns: count");
        if (s.size() == 2) {
            check(s[0].type == "_adb-tls-connect._tcp" && s[0].address == "192.168.1.20:37099", "mdns: connect");
            check(s[1].name == "studio-AbCdEfGhIj" && s[1].type == "_adb-tls-pairing._tcp", "mdns: pairing");
        }
    }
    // pm path
    {
        const std::vector<std::string> p = parse_pm_path({
            "package:/data/app/~~Ab3_xY-Z==/com.square_enix.android_googleplay.ValkyrieProfilew-Qw==/base.apk\r",
            "package:/data/app/~~Ab3_xY-Z==/com.square_enix.android_googleplay.ValkyrieProfilew-Qw==/split_assetPack.apk",
            "package:/data/app/~~Ab3_xY-Z==/com.square_enix.android_googleplay.ValkyrieProfilew-Qw==/split_config.arm64_v8a.apk",
        });
        check(p.size() == 3 && p[0].size() > 9 && p[0].compare(p[0].size() - 9, 9, "/base.apk") == 0, "pm path");
        check(parse_pm_path({}).empty(), "pm path: not installed");
    }
    // obb listing
    {
        const std::string d = "/sdcard/Android/obb/com.example/";
        const std::vector<std::string> o =
            parse_obb_list({"main.12.com.example.obb\r", "patch.12.com.example.OBB", "notes.txt", "..",
                            "ls: /sdcard/Android/obb/x: No such file or directory"}, d);
        check(o.size() == 2 && o[0] == d + "main.12.com.example.obb" && o[1] == d + "patch.12.com.example.OBB", "obb list");
    }
    // QR code
    QrPairing pair = make_qr_pairing();
    check(pair.name.rfind("studio-", 0) == 0 && pair.name.size() == 17 && pair.password.size() == 12, "pairing");
    check(make_qr_pairing().password != pair.password, "pairing: random");
    const std::string text = qr_text(pair);
    check(text == "WIFI:T:ADB;S:" + pair.name + ";P:" + pair.password + ";;", "qr text");
    int n = 0;
    std::vector<unsigned char> m;
    check(qr_modules(text, &n, &m), "qr: encodes");
    check(n >= 21 && (n - 17) % 4 == 0 && m.size() == static_cast<std::size_t>(n) * n, "qr: size");
    // The three finder patterns: a dark 7x7 ring with a 3x3 centre.
    auto finder = [&](int x0, int y0) {
        for (int y = 0; y < 7; ++y)
            for (int x = 0; x < 7; ++x) {
                const bool ring = x == 0 || y == 0 || x == 6 || y == 6, centre = x >= 2 && x <= 4 && y >= 2 && y <= 4;
                if ((m[static_cast<std::size_t>(y0 + y) * n + x0 + x] != 0) != (ring || centre)) return false;
            }
        return true;
    };
    if (n >= 21) check(finder(0, 0) && finder(n - 7, 0) && finder(0, n - 7), "qr: finder patterns");
    if (argc > 1) {  // the code at 8 px a module with its quiet zone, as a PGM image; the text beside it
        const int scale = 8, side = (n + 8) * scale;
        std::ofstream f(argv[1], std::ios::binary);
        f << "P5\n" << side << " " << side << "\n255\n";
        for (int y = 0; y < side; ++y)
            for (int x = 0; x < side; ++x) {
                const int mx = x / scale - 4, my = y / scale - 4;
                const bool dark = mx >= 0 && my >= 0 && mx < n && my < n && m[static_cast<std::size_t>(my) * n + mx];
                f.put(static_cast<char>(dark ? 0 : 255));
            }
        std::ofstream(std::string(argv[1]) + ".txt") << text;
        std::printf("qr %dx%d: %s\n", n, n, text.c_str());
    }
    // A real adb: list the devices (none attached is fine).
    if (argc > 2) {
        PhoneLink link;
        link.set_adb(argv[2]);
        link.list_devices(false);
        const auto t0 = std::chrono::steady_clock::now();
        while (link.status().busy && std::chrono::steady_clock::now() - t0 < std::chrono::seconds(60))
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        const PhoneLink::Status s = link.status();
        check(!s.busy, "adb: finished");
        check(s.listed, "adb: listed");
        std::printf("adb: %zu device(s)%s%s\n", s.devices.size(), s.error.empty() ? "" : ", error: ", s.error.c_str());
        for (const AdbDevice &d : s.devices) std::printf("  %s %s %s\n", d.serial.c_str(), d.state.c_str(), d.model.c_str());
        // The copy with no phone: fails with a message, quickly.
        link.pull("no-such-phone", argv[1] + std::string(".pull"));
        while (link.status().busy) std::this_thread::sleep_for(std::chrono::milliseconds(50));
        std::printf("pull with no phone: %s\n", link.status().error.c_str());
        check(!link.status().error.empty() && !link.status().pulled, "adb: pull fails without a phone");
    }
    // PHONE_IMPORT_TEST_DOWNLOAD=<folder>: downloads Platform-Tools from Google into <folder>/platform-tools.
    if (const char *dl = std::getenv("PHONE_IMPORT_TEST_DOWNLOAD"); dl != nullptr && *dl) {
        PhoneLink link;
        link.download_platform_tools(platform_tools_url(), std::string(dl) + "/platform-tools");
        while (link.status().busy) std::this_thread::sleep_for(std::chrono::milliseconds(50));
        const PhoneLink::Status s = link.status();
        std::printf("download: %s%s\n", s.note.c_str(), s.error.c_str());
        const std::string adb = find_adb({dl});
        std::printf("adb found: %s\n", adb.c_str());
        check(s.error.empty() && !adb.empty(), "download: adb unpacked");
    }
    std::printf(failures ? "%d failure(s)\n" : "phone_import_test: ok\n", failures);
    return failures ? 1 : 0;
}
