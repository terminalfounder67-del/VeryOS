#include "code.h"
#include <iostream>
#include <cstdlib>
#include <cctype>
#include <sys/stat.h>
using namespace std;
static string shellQuote(const string& s)
{
    string out = "'";
    for (char c : s)
    {
        if (c == '\'') out += "'\\''";
        else out += c;
    }
    out += "'";
    return out;
}
static bool commandExists(const string& name)
{
    string check = "command -v " + name + " > /dev/null 2>&1";
    return system(check.c_str()) == 0;
}
//dang I love shawarma :P
static string getExt(const string& filename)
{
    size_t dot = filename.find_last_of('.');
    if (dot == string::npos) return "";
    string ext = filename.substr(dot);
    for (auto& c : ext) c = (char)tolower((unsigned char)c);
    return ext;
}
static string stripExt(const string& filename)
{
    size_t dot = filename.find_last_of('.');
    if (dot == string::npos) return filename;
    return filename.substr(0, dot);
}
void runFile(const string& filename)
{
    struct stat buffer;
    if (stat(filename.c_str(), &buffer) != 0)
    {
        cout << "hm, " << filename << " doesnt exist, nothing to run" << endl;
        return;
    }
    string ext = getExt(filename);
    string base = stripExt(filename);
    if (ext == ".cpp" || ext == ".cc" || ext == ".cxx")
    {
        cout << "compiling..." << endl;
        string compileCmd = "g++ -std=c++17 " + shellQuote(filename) + " -o " + shellQuote(base) + " 2>&1";
        if (system(compileCmd.c_str()) != 0)
        {
            cout << "didnt compile, check the errors above" << endl;
            return;
        }
        cout << "--- running " << base << " ---" << endl;
        system(("./" + shellQuote(base)).c_str());
    }
    else if (ext == ".c")
    {
        cout << "compiling..." << endl;
        string compileCmd = "gcc " + shellQuote(filename) + " -o " + shellQuote(base) + " 2>&1";
        if (system(compileCmd.c_str()) != 0)
        {
            cout << "didnt compile, check the errors above" << endl;
            return;
        }
        cout << "--- running " << base << " ---" << endl;
        system(("./" + shellQuote(base)).c_str());
    }
    else if (ext == ".py")
    {
        if (!commandExists("python3")) { cout << "no python3 on this machine, cant run it" << endl; return; }
        cout << "--- running " << filename << " ---" << endl;
        system(("python3 " + shellQuote(filename)).c_str());
    }
    else if (ext == ".js")
    {
        if (!commandExists("node")) { cout << "no node on this machine, cant run it" << endl; return; }
        cout << "--- running " << filename << " ---" << endl;
        system(("node " + shellQuote(filename)).c_str());
    }
    else
    {
        cout << "saved. dont know how to run a \"" << (ext.empty() ? "(no extension)" : ext)
             << "\" file yet though, only cpp/c/py/js so far" << endl;
    }
}
void handleCodeCommand(const string& argsIn)
{
    size_t start = argsIn.find_first_not_of(" \t");
    if (start == string::npos)
    {
        cout << "usage: code <filename>   e.g. code snake.cpp" << endl;
        return;
    }
    size_t end = argsIn.find_last_not_of(" \t");
    string filename = argsIn.substr(start, end - start + 1);
    string editor = commandExists("nano") ? "nano" : commandExists("vim") ? "vim" : commandExists("vi") ? "vi" : "";
    if (editor.empty())
    {
        cout << "captain,no editor on this system (checked nano, vim, vi) so i cant open " << filename << endl;
        return;
    }
    system((editor+" "+shellQuote(filename)).c_str());
    runFile(filename);
}
