#pragma once

#include <string>
#include <vector>

// vp-settings.ini as text lines, for the launcher: reading a value, and setting one by changing only that line (or
// adding it at the end of its section), so the comments and the player's own lines stay as they are.
class IniFile {
public:
    // Loads `path`; when it does not exist, starts from `template_path` (vp-settings-example.ini) if given.
    bool load(const std::string &path, const std::string &template_path = std::string());
    bool save(const std::string &path, std::string *error) const;

    // The value of section.key ("" section = before any section), without quotes or a trailing comment.
    bool get(const std::string &section, const std::string &key, std::string *value) const;
    void set(const std::string &section, const std::string &key, const std::string &value);

private:
    std::vector<std::string> lines_;
};
