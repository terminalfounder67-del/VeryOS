#include "Extract.h"
#include <iostream>
#include <sstream>
#include <vector>
#include <cstdlib>
#include <algorithm>
#include <filesystem>
using namespace std;
namespace fs = filesystem;
static string toLower(string str)
{
    for (char &c : str) c = tolower(c);
    return str;
}
void handleExtractCommand(const string& command)
{
    stringstream ss(command);
    string word;
    vector<string> args;
    while (ss >> word) args.push_back(word);
    if (args.size() < 2) {
        cout << "Usage: extract <archive> [to] [destination]\n";
        return;
    }
    string file = args[1];
    string dest = ".";
    if (args.size() == 3)
    {
        dest = args[2];
    } 
    else if (args.size() >= 4 && toLower(args[2]) == "to")
    {
        dest = args[3];
    }
    if (!fs::exists(file)) {
        cout << "Error: File '" << file << "' not found.\n";
        return;
    }
    string pureName = file;
    size_t slashPos = pureName.find_last_of("/\\");
    if (slashPos != string::npos) pureName = pureName.substr(slashPos + 1);
    size_t dotPos = pureName.find('.');
    if (dotPos != string::npos) pureName = pureName.substr(0, dotPos);
    string finalDest = (dest == ".") ? pureName : (dest + "/" + pureName);
    fs::create_directories(finalDest);
    string fileLower = toLower(file);
    string cmd = "";
    if (fileLower.find(".zip") != string::npos)
    {
        cmd = "unzip -q \"" + file + "\" -d \"" + finalDest + "\"";
    }
    else if (fileLower.find(".tar.gz") != string::npos || fileLower.find(".tgz") != string::npos)
    {
        cmd = "tar -xzf \"" + file + "\" -C \"" + finalDest + "\"";
    }
    else if (fileLower.find(".tar") != string::npos)
    {
        cmd = "tar -xf \"" + file + "\" -C \"" + finalDest + "\"";
    }
    else if (fileLower.find(".rar") != string::npos)
    {
        cmd = "unrar x -o+ \"" + file + "\" \"" + finalDest + "/\"";
    }
    else if (fileLower.find(".7z") != string::npos)
    {
        cmd = "7z x \"" + file + "\" -o\"" + finalDest + "\"";
    }
    else
    {
        cout << "Error: Unsupported archive format.\n";
        return;
    }
    cout << "Extracting " << file << "...\n";
    int res = system(cmd.c_str());
    if (res == 0)
    {
        cout << "Successfully extracted to: " << finalDest << "\n";
    }
    else
    {
        cout << "Error during extraction.\n";
    }
}
