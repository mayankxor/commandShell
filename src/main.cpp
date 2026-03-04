#include <algorithm>
#include <iostream>
#include <string>
#include<vector>
#include<sstream>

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

    // break down command with whitespace as delimiter
    std::istringstream stream(command);
    std::string token;
    std::vector<std::string> commandVector;
    while(stream >> token){
      commandVector.push_back(token);
    }

    // echo command
    // TODO: Make this command obey whitespace numbers in quotes
    // ex: $ echo "some      spaces"
    // >> some      spaces
    if(commandVector[0]=="echo"){
      for(int i = 1; i < commandVector.size(); ++i){
        std::cout<<commandVector[i] << " ";
      }
      std::cout << std::endl;
      continue;
    }

    // type command
    // TODO: make type handle multiple arguments
    // ex : type some this exit
    // >> some: not found
    // this: not found
    // exit is a shell builtin
    std::vector<std::string> shell_builtins = {"echo", "type", "exit"}; // builtin commands
    if(commandVector[0]=="type"){
      if(std::find(shell_builtins.begin(), shell_builtins.end(), commandVector[1]) != shell_builtins.end()){ // found
        std::cout << commandVector[1] << " is a shell builtin\n";
        continue;
      }
      std::cout << commandVector[1] << ": not found\n";
      continue;
    }
    std::cout<<command<<": command not found\n";
  }
}
