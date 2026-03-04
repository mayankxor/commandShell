#include <algorithm>
#include <unistd.h>
#include <filesystem>
#include <cstdlib>
#include <iostream>
#include <string>
#include<vector>
#include<sstream>

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  // Setup PATH Directories
  const std::string path = std::getenv("PATH");
  std::istringstream pathstream(path);
  std::string pathstring_var;
  std::vector<std::string> pathVector;
  while(std::getline(pathstream, pathstring_var, ':')){
    pathVector.push_back(pathstring_var);
  }

  // builtin commands
  std::vector<std::string> shell_builtins = {"echo", "type", "exit"};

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

    // CAUTION: $ type 
    // >> breaks down
    if(commandVector[0]=="type"){
      // if builtin
      if(std::find(shell_builtins.begin(), shell_builtins.end(), commandVector[1]) != shell_builtins.end()){ // found
        std::cout << commandVector[1] << " is a shell builtin\n";
        continue;
      }
      else{
        bool foundinpath=false;
        // if in PATH
        std::filesystem::path pathname;
        for(std::string currpath: pathVector){
          // full path of the executable
          pathname = std::filesystem::path(currpath)/commandVector[1];
          if(std::filesystem::exists(pathname) && access(pathname.c_str(), X_OK)==0){ // If file found and is executable
            std::cout<<commandVector[1]<<" is "<<pathname.c_str()<<std::endl;
            foundinpath=true;
            break;
          }
        }
        if(foundinpath){
          continue;
        }
      }
      std::cout << commandVector[1] << ": not found\n";
      continue;
    }
    std::cout<<command<<": command not found\n";
  }
}
