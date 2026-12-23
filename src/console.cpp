#include "../inlcude/upload/console.hpp"

#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <nlohmann/json.hpp>
#include <unistd.h>

using nlohmann::json;

namespace {

const char *const BOLD = "1";
const char *const DIM = "2";
const char *const RED = "31";
const char *const GREEN = "32";

bool waiting = false;

bool interactive() { return isatty(STDERR_FILENO) != 0; }

std::string paint(const char *code, const std::string &text) {
  const char *no_color = std::getenv("NO_COLOR");
  if (!interactive() || (no_color && *no_color))
    return text;
  return std::string("\033[") + code + "m" + text + "\033[0m";
}

std::string human_size(std::uintmax_t bytes) {
  if (bytes < 1024)
    return std::to_string(bytes) + " B";
  double value = bytes / 1024.0;
  const char *unit = "KB";
  if (value >= 1024) {
    value /= 1024;
    unit = "MB";
  }
  char text[32];
  std::snprintf(text, sizeof text, "%.1f %s", value, unit);
  return text;
}

// Returns "" when the key is missing or isn't a string.
std::string text_of(const json &object, const char *key) {
  const auto it = object.find(key);
  return it != object.end() && it->is_string() ? it->get<std::string>() : "";
}

void clear_waiting() {
  if (waiting)
    std::cerr << "\r\033[K";
  waiting = false;
}

} // namespace

namespace console {

void file(const std::filesystem::path &path) {
  static bool first = true;
  if (!first)
    std::cerr << '\n';
  first = false;
  std::cerr << paint(BOLD, path.filename().string()) << '\n';
}

void note(const std::string &text) {
  std::cerr << "  " << paint(DIM, "- " + text) << '\n';
}

void optimised(std::uintmax_t before, std::uintmax_t after) {
  const auto saved = static_cast<int>(100.0 * (before - after) / before + 0.5);
  std::cerr << "  " << paint(GREEN, "✓") << " optimised  " << human_size(before)
            << " -> " << human_size(after)
            << paint(DIM, "  (" + std::to_string(saved) + "% smaller)") << '\n';
}

void uploading() {
  if (!interactive())
    return;
  std::cerr << "  " << paint(DIM, "… uploading") << std::flush;
  waiting = true;
}

void error(const std::string &text) {
  clear_waiting();
  std::cerr << "  " << paint(RED, "X") << ' ' << text << '\n';
}

void result(const UploadResult &result) {
  clear_waiting();

  const json body = json::parse(result.body, nullptr, false);
  const bool is_object = !body.is_discarded() && body.is_object();

  if (!result.ok) {
    std::string reason = is_object ? text_of(body, "message") : "";
    if (reason.empty())
      reason = result.body;
    const std::string status =
        result.status ? " (HTTP " + std::to_string(result.status) + ")" : "";
    error("upload failed" + status + ": " + reason);
    return;
  }

  const std::string url = is_object ? text_of(body, "url") : "";
  if (url.empty()) { // unexpected reply: show it as it is
    std::cout << result.body << std::endl;
    return;
  }

  std::cerr << "  " << paint(GREEN, "✓") << " uploaded   "
            << text_of(body, "filePath");
  const auto width = body.find("width");
  const auto height = body.find("height");
  if (width != body.end() && height != body.end() &&
      width->is_number_integer() && height->is_number_integer()) {
    std::cerr << paint(DIM, "  " + std::to_string(width->get<int>()) + "×" +
                                std::to_string(height->get<int>()));
  }
  std::cerr << '\n';

  // Indented on screen, bare when piped or captured.
  std::cout << (isatty(STDOUT_FILENO) ? "    " : "") << url << std::endl;
}

void summary(std::size_t uploaded, std::size_t failed) {
  if (uploaded + failed < 2)
    return; // one file needs no total
  std::cerr << '\n' << paint(GREEN, std::to_string(uploaded) + " uploaded");
  if (failed > 0)
    std::cerr << ", " << paint(RED, std::to_string(failed) + " failed");
  std::cerr << '\n';
}

} // namespace console
