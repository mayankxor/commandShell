#include <iostream>
#include <string>

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  std::string command;
  // REPL loop
  while(1){
    std::cout << "$ ";
    std::getline(std::cin, command);
    // exit command
    if (command == "exit"){
      break;
    }

    // echo command
    if(command.substr(0, 5) == "echo "){
      std::cout<<command.substr(5, command.size())<<std::endl;
      continue;
    }
    std::cout<<command<<": command not found\n";
  }
}
