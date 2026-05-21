#include <algorithm>
#include <sys/wait.h>
#include <optional>
#include <sys/types.h>
#include <unistd.h>
#include <filesystem>
#include <cstdlib>
#include <iostream>
#include <string>
#include<vector>
#include<sstream>

std::optional<std::filesystem::path> isExecutableInPath(std::string executable, std::vector<std::string> vectorPath){
  std::filesystem::path filename;
  for(std::string currpath: vectorPath){
    filename = std::filesystem::path(currpath)/executable;
    if(std::filesystem::exists(filename) && access(filename.c_str(), X_OK)==0){
      return filename;
    }
  }
  return std::nullopt;
}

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
  const std::string home = std::getenv("HOME");

  // builtin commands
  std::vector<std::string> shell_builtins = {"echo", "type", "exit", "pwd", "cd"};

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
    // TODO: use tighter scopes while refactoring like this:
    std::vector<std::string> commandVector;
    if(!(std::count(command.begin(), command.end(), '\'')%2)){ // If even number of 's
      {
        std::istringstream stream(command);
        std::string token;
        while(stream >> token){

        }
      }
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

    if (commandVector[0]=="cd"){
      if (commandVector[1][0]=='~'){
        commandVector[1].replace(0, 1, home);
      }
      try {
        std::filesystem::current_path(commandVector[1]);
      } catch (const std::filesystem::filesystem_error& e) {
        std::cout << "cd: "<<commandVector[1] << ": No such file or directory"<<std::endl;
      }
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
      
      // if in PATH
      std::optional<std::filesystem::path> result = isExecutableInPath(commandVector[1], pathVector);
      if(result){
        std::cout << commandVector[1] << " is " << (*result).c_str() << std::endl; // * is overloaded for std::optional<T>
        continue;
      }
      std::cout << commandVector[1] << ": not found\n";
      continue;
    }

    if(commandVector[0]=="pwd"){
      std::cout<<std::filesystem::current_path().string() << std::endl;
      continue;
    }

    // Run an executable from PATH
    std::optional<std::filesystem::path> executableGiven = isExecutableInPath(commandVector[0], pathVector);
    if(executableGiven){
      pid_t childPID = fork();
      if(!childPID){ // child process
        // c_str returns const char * and data returns char *(data returns something else for C++<17)
        std::vector<char*> argslist;
        for(std::string& arg: commandVector){
          argslist.push_back(const_cast<char*>(arg.c_str())); // using c_str because data may give different result for different compiler.
        }
        argslist.push_back(nullptr);
        // args are of type char * const argv[] which means
        // its an array of pointers to characters.
        // the pointers themselves are const.
        execv((*executableGiven).c_str(), argslist.data()); // Here argslist.data is char** which is implicitly converted to char * const 
      }
      else{
        waitpid(childPID, nullptr, 0);
      }
      continue;
    }
    std::cout<<command<<": command not found\n";
  }
}
