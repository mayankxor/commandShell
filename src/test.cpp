#include<iostream>
using namespace std;

int main(){
  string command;
  cout<<"$ ";
  getline(cin, command);
  if (command.substr(0, 5) == "echo "){
    cout<<"YES";
  }
}
