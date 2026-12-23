#include "../inlcude/upload/optimiser.hpp"

#include <cerrno>
#include <fcntl.h>
#include <regex>
#include <spawn.h>
#include <stdexcept>
#include <string>
#include <sys/wait.h>
#include <system_error>
#include <unistd.h>
#include <vector>

extern char **environ;

namespace fs = std::filesystem;

namespace {

bool run(std::vector<std::string> args) {
  std::vector<char *> argv;
  for (auto &arg : args)
    argv.push_back(arg.data());
  argv.push_back(nullptr);

  posix_spawn_file_actions_t actions;
  posix_spawn_file_actions_init(&actions);
  posix_spawn_file_actions_addopen(&actions, STDOUT_FILENO, "/dev/null",
                                   O_WRONLY, 0);

  pid_t pid = 0;
  const int rc =
      posix_spawnp(&pid, argv[0], &actions, nullptr, argv.data(), environ);
  posix_spawn_file_actions_destroy(&actions);
  if (rc != 0)
    return false;

  int status = 0;
  while (waitpid(pid, &status, 0) == -1) {
    if (errno != EINTR)
      return false;
  }
  return WIFEXITED(status) && WEXITSTATUS(status) == 0;
}

} // namespace

Optimiser::Optimiser(int quality) : quality_(std::to_string(quality)) {
  if (!run({"avifenc", "--version"})) {
    throw std::runtime_error("--optimise needs avifenc on your PATH");
  }
  std::string pattern = (fs::temp_directory_path() / "upload-XXXXXX").string();
  if (!mkdtemp(pattern.data())) {
    throw std::runtime_error("could not create a temporary directory");
  }
  dir_ = pattern;
}

Optimiser::~Optimiser() {
  std::error_code ec;
  fs::remove_all(dir_, ec);
}

bool Optimiser::can_convert(const fs::path &path) {
  static const std::regex pattern("^\\.(jpg|jpeg|png)$", std::regex::icase);
  return std::regex_match(path.extension().string(), pattern);
}

std::optional<fs::path> Optimiser::to_avif(const fs::path &input) {
  const fs::path output = dir_ / (std::to_string(count_++) + ".avif");

  if (!run({"avifenc", "-q", quality_, fs::absolute(input).string(),
            output.string()})) {
    return std::nullopt;
  }
  return output;
}