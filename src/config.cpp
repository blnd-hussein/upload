#include "../inlcude/upload/config.hpp"

#include <cctype>
#include <charconv>
#include <cstdlib>
#include <fstream>
#include <stdexcept>

namespace fs = std::filesystem;

namespace {

bool is_space(char c) {
  return std::isspace(static_cast<unsigned char>(c)) != 0;
}

std::string trim(std::string s) {
  while (!s.empty() && is_space(s.front()))
    s.erase(s.begin());
  while (!s.empty() && is_space(s.back()))
    s.pop_back();
  if (s.size() >= 2 && ((s.front() == '"' && s.back() == '"') ||
                        (s.front() == '\'' && s.back() == '\''))) {
    s = s.substr(1, s.size() - 2);
  }
  return s;
}

std::string strip_comment(const std::string &line) {
  char quote = 0;
  char prev = 0;
  for (std::size_t i = 0; i < line.size(); ++i) {
    const char c = line[i];
    if (quote) {
      if (c == quote)
        quote = 0;
    } else if ((c == '"' || c == '\'') && prev == '=') {
      quote = c;
    } else if (c == '#' && (i == 0 || is_space(line[i - 1]))) {
      return line.substr(0, i);
    }
    if (!is_space(c))
      prev = c;
  }
  return line;
}

fs::path config_file_path() {
  if (const char *xdg = std::getenv("XDG_CONFIG_HOME"); xdg && *xdg) {
    return fs::path(xdg) / "upload" / "upload.conf";
  }
  if (const char *home = std::getenv("HOME"); home && *home) {
    return fs::path(home) / ".config" / "upload" / "upload.conf";
  }
  return {};
}

int parse_quality(const std::string &text) {
  int value = 0;
  const char *end = text.data() + text.size();
  const auto [ptr, ec] = std::from_chars(text.data(), end, value);
  if (ec != std::errc{} || ptr != end || value < 0 || value > 100) {
    throw std::runtime_error(
        "quality must be a whole number from 0 to 100, got \"" + text + "\"");
  }
  return value;
}

} // namespace

Config load_config() {
  Config cfg;
  cfg.source = config_file_path();
  if (cfg.source.empty()) {
    cfg.source = "~/.config/upload/upload.conf";
    return cfg;
  }
  if (!fs::exists(cfg.source)) {
    return cfg;
  }

  std::ifstream in(cfg.source);
  std::string line;
  while (std::getline(in, line)) {
    line = strip_comment(line);
    const auto eq = line.find('=');
    if (eq == std::string::npos)
      continue;

    const std::string key = trim(line.substr(0, eq));
    const std::string val = trim(line.substr(eq + 1));

    if (key == "API_KEY") {
      cfg.api_key = val;
    } else if (key == "upload_path") {
      cfg.upload_path = val;
    } else if (key == "quality") {
      cfg.quality = parse_quality(val);
    }
  }
  return cfg;
}