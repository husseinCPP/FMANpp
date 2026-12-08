#include "fman++.hpp"

#include <sstream>
#include <string>

namespace FMAN_STD {
using std::array;
using std::cerr;
using std::cin;
using std::cout;
using std::endl;
using std::ifstream;
using std::istringstream;
using std::ofstream;
using std::print;
using std::println;
using std::string;
using std::vector;

}; // namespace FMAN_STD
using namespace FMAN_STD;

char help() {
  print("{}Usage:{} <command> [pathFrom] [pathTo]\n\n", BLUE, resetcolor);

  println("{}\t===COMMANDS==={}", YELLOW, resetcolor);
  println("{}mk{} :\tto MaKe a file.", GREEN, resetcolor);
  println("{}mkd{} :\tto MaKe a Directory(a folder)", GREEN, resetcolor);
  println("{}cp{} :\tto CoPy file or directory.", GREEN, resetcolor);
  println("{}mv{} :\tto MoVe(cut) file or directory.", GREEN, resetcolor);
  println("{}rm{} :\tto ReMove(delete) file or folder.", GREEN, resetcolor);
  return 0;
}

int main() {
  banner(GREEN);

  Operations ops; // * An Object from "class Operations" in fman++.hpp
  string input_line;

  while (print(" > "), getline(cin, input_line)) {
    istringstream iss(input_line);

    vector<string> args;
    for (string a; iss >> a;) {
      args.push_back(a);
      if (args.empty())
        continue; // if the user didn`t type any thing
                  // the program will continue.
    }
    const auto &cmd = args[0]; // the frist argument is the comand itself.

    if (cmd == "q" || cmd == "quit") {
      println("{} Bye! ", YELLOW);
      break;
    } else if (cmd == "mk" && args.size() >= 2)
      ops.create_file(args[1]);
    else if (cmd == "mkd" && args.size() >= 2)
      ops.create_dirc(args[1]);
    else if (cmd == "help" || cmd == "?")
      help();
    else if (cmd == "cp") 
      ops.copy_func(args[1], args[2]);
    else if (cmd == "mv") 
      ops.move_func(args[1], args[2]);
    else {
      println(stderr, "{}[!] Error:{} {} {} is unknown command.", RED, YELLOW,
              cmd, resetcolor);
      println("\tType: {}\"help or ?\"{} to see commands list.", BLUE,
              resetcolor);
    }
    // ? كيف يتـ إستقبال الـسار الـطلوب ـن قبل الستحدـ كي تــرر إلى الدوال
    /*
    else if (cmd == "rm") ops.delete_file();
    */
  }

  return 0;
}
