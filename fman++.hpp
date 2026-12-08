#pragma once

#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <print>
#include <string_view>
#include <system_error>
#include <vector>

namespace fs = std::filesystem;

inline constexpr std::string_view resetcolor = "\033[0m";
inline constexpr std::string_view RED = "\033[31m";
inline constexpr std::string_view GREEN = "\033[32m";
inline constexpr std::string_view GREEN_B = "\033[1;32m";
inline constexpr std::string_view YELLOW = "\033[1;33m";
inline constexpr std::string_view BLUE = "\033[34m";

inline void banner(const std::string_view color) {
  const std::vector<std::array<std::string, 1>> Banner = {
      {"\t\tFile_Manager_C++"},
      {"| ████████╗+ ██╗    ██╗\\  ███████╗* ██╗   ██║!"},
      {"| ██╔═════╝+ ████ ████║\\ ██╔═══██║* ████╗ ██║!"},
      {"| ██████╗  + ██║███ ██║\\ ██║   ██║* ██║██║██║!"},
      {"| ██╔═══╝  + ██║    ██║\\ ████████║* ██║ ████║!"},
      {"| ██║      + ██║    ██║\\ ██║   ██║* ██║   ██║!"},
      {"| ╚═╝      + ╚═╝    ╚═╝\\ ╚═╝   ╚═╝* ╚═╝   ╚═╝!"},
  };
  std::print("{}", color);
  for (const auto &line : Banner) {
    std::println("{}", line[0]);
  }
  std::println(resetcolor);
}

class Operations {
private:
public:
  bool create_file(const fs::path &p) {
    std::ofstream f(p);
    if (!f.is_open()) {
      std::println(stderr, "{}[!] Error: {}Can`t create the file.", RED,
                   resetcolor);
      return false;
    }
    std::println("{}[+] CreateFile...Finish.{}", GREEN, resetcolor);
    return true;
  }
  bool create_dirc(const fs::path &p) {
    std::error_code ec;
    if (!fs::create_directories(p, ec) && ec) {
      std::println(stderr, "{}[!] Error:{} Can`t create the directory \"{}\".",
                   RED, resetcolor, ec.message());
      return false;
    }
    std::println("{}[+] CreateDirectory...Finish.{}", GREEN, resetcolor);
    return true;
  }
  bool copy_func(const fs::path &p_from, const fs::path &p_to) {
    std::error_code ec;
    const auto copyOptions = fs::copy_options::update_existing;
    fs::copy(p_from, p_to, copyOptions, ec);
    if (ec) {
      std::println(stderr, "{}[!] Error:{} Can`t copy this object \"{}\".",
                   RED, resetcolor, ec.message());
      return false;
    }
    std::println("{}[+] Copying...Finish.{}", GREEN, resetcolor);
    return true;
  }
// !: we have bug in this function "mave_func"
  bool move_func(const fs::path &p_from, const fs::path &p_to){
    std::error_code ec;
    fs::rename(p_from, p_to, ec);
    if (ec) {
      std::println(stderr, "{}[!] Error:{} Can`t move this object \"{}\".",
                   RED, resetcolor, ec.message());
      return false;
    }
    std::println("{}[+] Moving...Finish.{}", GREEN, resetcolor);
    return true;
  }
};

struct FileError : public std::runtime_error {
  FileError(const std::string &message) : std::runtime_error(message) {}
};

struct DirectoryError : public std::runtime_error {
  DirectoryError(const std::string &message) : std::runtime_error(message) {}
};
