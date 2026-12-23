#pragma once
#include <cstddef>
#include <filesystem>
#include <optional>

class Optimiser {
public:
  Optimiser();
  ~Optimiser();

  Optimiser(const Optimiser &) = delete;
  Optimiser &operator=(const Optimiser &) = delete;

  static bool can_convert(const std::filesystem::path &path);

  std::optional<std::filesystem::path>
  to_avif(const std::filesystem::path &input);

private:
  std::filesystem::path dir_;
  std::size_t count_ = 0;
};