#include "Wifi.h"
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;
static int runCommand(vector<string> args)
{
    vector<char*> argv;
    for (auto &a : args) argv.push_back(const_cast<char*>(a.c_str()));
    argv.push_back(nullptr);
    pid_t pid = fork();
    if (pid < 0) return -1;
    if (pid == 0) {
        execvp(argv[0], argv.data());
        _exit(127);
    }
    int status;
    waitpid(pid, &status, 0);
    if (WIFEXITED(status)) return WEXITSTATUS(status);
    return -1;
}
static void printNoNmcliMessage()
{
    cout << "\ncouldnt find nmcli on this system.\n";
    cout << "veryos wifi stuff works by calling into linux's own\n";
    cout << "networkmanager (nmcli) - it needs that installed and\n";
    cout << "running to do anything. usually already there by default\n";
    cout << "on ubuntu and most desktop linux distros\n";
}
void handleWifiCommand()
{
    cout << "scanning for wifi networks...\n\n";
    int result = runCommand({"nmcli","device","wifi","list"});
    if (result == 127)
    {
        printNoNmcliMessage();
    }
    else if (result != 0)
    {
        cout << "\nnmcli didnt like something there, exit code "<<result<< "\n";
    }
}
void handleWifiConnectCommand(string args)
{
    stringstream ss(args);
    string ssid, password;
    ss >> ssid >> password;
    if (ssid.empty())
    {
        cout << "usage: wifi connect <network name> [password]\n";
        return;
    }
    cout<<"connecting to \"" <<ssid<< "\"...\n\n";
    int result;
    if (password.empty())
    {
        result = runCommand({"nmcli","device","wifi","connect", ssid});
    }
    else
    {
        result = runCommand({"nmcli","device","wifi","connect",ssid,"password", password});
    }
    if (result == 127)
    {
        printNoNmcliMessage();
    }
    else if (result != 0)
    {
        cout<<"\ncouldnt connect (nmcli exit code " << result << ")\n";
        cout<<"probably a wrong password or the network isnt in range\n";
    }
}
