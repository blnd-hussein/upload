#pragma once
#include <optional>
#include <string>
#include <vector>

struct CliArgs {
  std::vector<std::string> files;
  std::optional<std::string> folder;
  std::string name;
  bool optimise = false;
};

CliArgs parse_cli(int argc, char **argv);