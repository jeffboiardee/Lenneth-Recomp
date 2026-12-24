#include "child_process.h"

#include <cstdlib>
#include <cstring>
#include <filesystem>

#if defined(_WIN32)
#include <windows.h>
#include <shellapi.h>
#else
#include <fcntl.h>
#include <signal.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
#endif

namespace {

#if defined(_WIN32)
std::wstring wide(const std::string &s) { return std::filesystem::u8path(s).wstring(); }

// One argument quoted for CommandLineToArgvW.
std::wstring quote(const std::wstring &a) {
    if (!a.empty() && a.find_first_of(L" \t\"") == std::wstring::npos) return a;
    std::wstring out = L"\"";
    std::size_t slashes = 0;
    for (wchar_t c : a) {
        if (c == L'\\') {
            ++slashes;
            continue;
        }
        // Backslashes count literally unless a quote follows: then each is doubled and the quote escaped.
        out.append(c == L'"' ? slashes * 2 + 1 : slashes, L'\\');
        out += c;
        slashes = 0;
    }
    out.append(slashes * 2, L'\\');  // before the closing quote
    out += L'"';
    return out;
}

std::wstring command_line(const std::string &exe, const std::vector<std::string> &args) {
    std::wstring cmd = quote(wide(exe));
    for (const std::string &a : args) cmd += L" " + quote(wide(a));
    return cmd;
}

// The environment block with `extra` (NAME=value) added.
std::vector<wchar_t> env_block(const std::vector<std::string> &extra) {
    std::vector<wchar_t> block;
    wchar_t *cur = GetEnvironmentStringsW();
    for (const wchar_t *p = cur; *p; p += wcslen(p) + 1) {
        const std::wstring e(p);
        bool replaced = false;
        for (const std::string &x : extra) {
            const std::wstring wx = wide(x);
            const auto eq = wx.find(L'=');
            if (eq != std::wstring::npos && _wcsnicmp(e.c_str(), wx.c_str(), eq + 1) == 0) replaced = true;
        }
        if (!replaced) block.insert(block.end(), e.c_str(), e.c_str() + e.size() + 1);
    }
    FreeEnvironmentStringsW(cur);
    for (const std::string &x : extra) {
        const std::wstring wx = wide(x);
        block.insert(block.end(), wx.c_str(), wx.c_str() + wx.size() + 1);
    }
    block.push_back(0);
    return block;
}
#endif

}  // namespace

ChildProcess::~ChildProcess() {
    kill();
    if (thread_.joinable()) thread_.join();
}

std::vector<std::string> ChildProcess::take_lines() {
    std::lock_guard<std::mutex> lock(mu_);
    std::vector<std::string> out;
    out.swap(lines_);
    return out;
}

void ChildProcess::reader() {
    std::string line;
    char buf[4096];
    while (true) {
#if defined(_WIN32)
        DWORD n = 0;
        if (!ReadFile(read_pipe_, buf, sizeof buf, &n, nullptr) || n == 0) break;
#else
        const ssize_t n = ::read(read_fd_, buf, sizeof buf);
        if (n <= 0) break;
#endif
        for (std::size_t i = 0; i < static_cast<std::size_t>(n); ++i) {
            if (buf[i] == '\n') {
                if (!line.empty() && line.back() == '\r') line.pop_back();
                std::lock_guard<std::mutex> lock(mu_);
                lines_.push_back(line);
                line.clear();
            } else {
                line += buf[i];
            }
        }
    }
    if (!line.empty()) {
        std::lock_guard<std::mutex> lock(mu_);
        lines_.push_back(line);
    }
#if defined(_WIN32)
    WaitForSingleObject(process_, INFINITE);
    DWORD code = 1;
    GetExitCodeProcess(process_, &code);
    exit_code_ = static_cast<int>(code);
    CloseHandle(read_pipe_);
    CloseHandle(process_);
    read_pipe_ = process_ = nullptr;
#else
    int status = 0;
    ::waitpid(pid_, &status, 0);
    exit_code_ = WIFEXITED(status) ? WEXITSTATUS(status) : 1;
    ::close(read_fd_);
    read_fd_ = -1;
    pid_ = -1;
#endif
    running_ = false;
}

bool ChildProcess::start(const std::string &exe, const std::vector<std::string> &args,
                         const std::vector<std::string> &env, std::string *error) {
    if (running_) {
        *error = "already running";
        return false;
    }
    if (thread_.joinable()) thread_.join();
    lines_.clear();
#if defined(_WIN32)
    SECURITY_ATTRIBUTES sa{sizeof sa, nullptr, TRUE};
    HANDLE rd = nullptr, wr = nullptr;
    if (!CreatePipe(&rd, &wr, &sa, 0)) {
        *error = "cannot create a pipe";
        return false;
    }
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    STARTUPINFOW si{};
    si.cb = sizeof si;
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdOutput = wr;
    si.hStdError = wr;
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    PROCESS_INFORMATION pi{};
    std::wstring cmd = command_line(exe, args);
    std::vector<wchar_t> block = env_block(env);
    const BOOL ok = CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, TRUE,
                                   CREATE_NO_WINDOW | CREATE_UNICODE_ENVIRONMENT, block.data(), nullptr, &si, &pi);
    CloseHandle(wr);
    if (!ok) {
        CloseHandle(rd);
        *error = "cannot start " + exe;
        return false;
    }
    CloseHandle(pi.hThread);
    process_ = pi.hProcess;
    read_pipe_ = rd;
#else
    int fds[2];
    if (::pipe(fds) != 0) {
        *error = "cannot create a pipe";
        return false;
    }
    posix_spawn_file_actions_t fa;
    posix_spawn_file_actions_init(&fa);
    posix_spawn_file_actions_adddup2(&fa, fds[1], 1);
    posix_spawn_file_actions_adddup2(&fa, fds[1], 2);
    posix_spawn_file_actions_addclose(&fa, fds[0]);
    std::vector<std::string> envs;
    for (char **e = environ; *e; ++e) {
        bool replaced = false;
        for (const std::string &x : env) {
            const auto eq = x.find('=');
            if (eq != std::string::npos && std::strncmp(*e, x.c_str(), eq + 1) == 0) replaced = true;
        }
        if (!replaced) envs.emplace_back(*e);
    }
    for (const std::string &x : env) envs.push_back(x);
    std::vector<char *> envp, argv;
    for (std::string &e : envs) envp.push_back(e.data());
    envp.push_back(nullptr);
    std::string exe_copy = exe;
    std::vector<std::string> args_copy = args;
    argv.push_back(exe_copy.data());
    for (std::string &a : args_copy) argv.push_back(a.data());
    argv.push_back(nullptr);
    pid_t pid = -1;
    // A bare name (curl) is looked up on PATH.
    const int r = exe.find('/') == std::string::npos ? posix_spawnp(&pid, exe.c_str(), &fa, nullptr, argv.data(), envp.data())
                                                     : posix_spawn(&pid, exe.c_str(), &fa, nullptr, argv.data(), envp.data());
    posix_spawn_file_actions_destroy(&fa);
    ::close(fds[1]);
    if (r != 0) {
        ::close(fds[0]);
        *error = "cannot start " + exe;
        return false;
    }
    pid_ = pid;
    read_fd_ = fds[0];
#endif
    running_ = true;
    exit_code_ = 0;
    thread_ = std::thread(&ChildProcess::reader, this);
    return true;
}

void ChildProcess::kill() {
    if (!running_) return;
#if defined(_WIN32)
    if (process_ != nullptr) TerminateProcess(process_, 1);
#else
    if (pid_ > 0) ::kill(pid_, SIGTERM);
#endif
}

bool ChildProcess::launch_detached(const std::string &exe, const std::vector<std::string> &args, std::string *error,
                                   const std::string &log) {
#if defined(_WIN32)
    STARTUPINFOW si{};
    si.cb = sizeof si;
    HANDLE out = INVALID_HANDLE_VALUE;
    if (!log.empty()) {
        SECURITY_ATTRIBUTES sa{sizeof sa, nullptr, TRUE};
        out = CreateFileW(wide(log).c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, CREATE_ALWAYS,
                          FILE_ATTRIBUTE_NORMAL, nullptr);
        if (out != INVALID_HANDLE_VALUE) {
            si.dwFlags = STARTF_USESTDHANDLES;
            si.hStdOutput = si.hStdError = out;
            si.hStdInput = nullptr;
        }
    }
    PROCESS_INFORMATION pi{};
    std::wstring cmd = command_line(exe, args);
    const std::wstring dir = std::filesystem::u8path(exe).parent_path().wstring();
    const BOOL ok = CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, out != INVALID_HANDLE_VALUE, DETACHED_PROCESS,
                                   nullptr, dir.c_str(), &si, &pi);
    if (out != INVALID_HANDLE_VALUE) CloseHandle(out);
    if (!ok) {
        *error = "cannot start " + exe;
        return false;
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return true;
#else
    std::string exe_copy = exe;
    std::vector<std::string> args_copy = args;
    std::vector<char *> argv{exe_copy.data()};
    for (std::string &a : args_copy) argv.push_back(a.data());
    argv.push_back(nullptr);
    posix_spawnattr_t attr;
    posix_spawnattr_init(&attr);
#if defined(POSIX_SPAWN_SETSID)
    posix_spawnattr_setflags(&attr, POSIX_SPAWN_SETSID);
#endif
    posix_spawn_file_actions_t fa;
    posix_spawn_file_actions_init(&fa);
    if (!log.empty()) {
        posix_spawn_file_actions_addopen(&fa, 1, log.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
        posix_spawn_file_actions_adddup2(&fa, 1, 2);
    }
    pid_t pid = -1;
    const int r = posix_spawn(&pid, exe.c_str(), &fa, &attr, argv.data(), environ);
    posix_spawn_file_actions_destroy(&fa);
    posix_spawnattr_destroy(&attr);
    if (r != 0) {
        *error = "cannot start " + exe;
        return false;
    }
    return true;
#endif
}

void open_url(const std::string &url) {
#if defined(_WIN32)
    ShellExecuteW(nullptr, L"open", wide(url).c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#else
#if defined(__APPLE__)
    const char *opener = "/usr/bin/open";
#else
    const char *opener = "xdg-open";
#endif
    std::string u = url;
    std::vector<char *> argv{const_cast<char *>(opener), u.data(), nullptr};
    pid_t pid = -1;
    posix_spawnp(&pid, opener, nullptr, nullptr, argv.data(), environ);
#endif
}

void open_folder(const std::string &path) {
    std::error_code ec;
    std::filesystem::create_directories(std::filesystem::u8path(path), ec);
#if defined(_WIN32)
    ShellExecuteW(nullptr, L"open", wide(path).c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#else
#if defined(__APPLE__)
    const char *opener = "/usr/bin/open";
#else
    const char *opener = "xdg-open";
#endif
    std::string p = path;
    std::vector<char *> argv{const_cast<char *>(opener), p.data(), nullptr};
    pid_t pid = -1;
    posix_spawnp(&pid, opener, nullptr, nullptr, argv.data(), environ);
#endif
}
