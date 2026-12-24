#pragma once

#include <atomic>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

// Runs the game's executable for the launcher: an import (`--import-only`, `--import-ps1`) with its output read line
// by line, or the game itself, detached.
class ChildProcess {
public:
    ChildProcess() = default;
    ChildProcess(const ChildProcess &) = delete;
    ChildProcess &operator=(const ChildProcess &) = delete;
    ~ChildProcess();

    // Starts `exe` with `args`; stdout and stderr both come back through take_lines(). `env` entries are NAME=value
    // added to the environment.
    bool start(const std::string &exe, const std::vector<std::string> &args, const std::vector<std::string> &env,
               std::string *error);
    bool running() const { return running_; }
    int exit_code() const { return exit_code_; }
    // The lines read since the last call.
    std::vector<std::string> take_lines();
    // Stops the process (the launcher closing during an import).
    void kill();

    // Starts `exe` on its own (the game); the launcher may exit afterwards. With `log`, its output (stdout and stderr)
    // goes to that file.
    static bool launch_detached(const std::string &exe, const std::vector<std::string> &args, std::string *error,
                                const std::string &log = std::string());

private:
    void reader();

    std::atomic<bool> running_{false};
    std::atomic<int> exit_code_{0};
    std::mutex mu_;
    std::vector<std::string> lines_;
    std::thread thread_;
#if defined(_WIN32)
    void *process_ = nullptr, *read_pipe_ = nullptr;
#else
    int pid_ = -1, read_fd_ = -1;
#endif
};

// Opens a folder in the system's file manager (making it first).
void open_folder(const std::string &path);
// Opens a web page in the browser.
void open_url(const std::string &url);
