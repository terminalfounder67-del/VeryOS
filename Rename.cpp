#include "Rename.h"
#include <iostream>
#include <filesystem>
#include <cstdio>
using namespace std;
namespace fs = std::filesystem;
vector<string> undoOldNames;
vector<string> undoNewNames;
void RenameCommand(string input)
    {
    if (input == "undo")
    {
        if (undoOldNames.empty())
        {
            cout << "Nothing to undo, Captain!" << endl;
            return;
        }
        string lastOld = undoOldNames.back();
        string lastNew = undoNewNames.back();
        undoOldNames.pop_back();
        undoNewNames.pop_back();
        rename(lastNew.c_str(), lastOld.c_str());
        cout << "Reverted! " << lastNew << " is back to " << lastOld << endl;
        return;
    }
    if (input.find("prefix ") == 0)
    {
        string rest = input.substr(7); 
        int spaceIndex = rest.find(" ");
        if (spaceIndex != string::npos)
        {
            string pref = rest.substr(0, spaceIndex);
            string targetFile = rest.substr(spaceIndex + 1);
            if (fs::exists(targetFile))
            {
                string newName = pref + targetFile;
                rename(targetFile.c_str(), newName.c_str());
                undoOldNames.push_back(targetFile);
                undoNewNames.push_back(newName);
                cout << "Done! Added prefix to make: " << newName << endl;
            } 
            else
            {
                cout << "File doesn't exist, Captain." << endl;
            }
        }
        else
        {
            cout << "Syntax error! Try: rename prefix [text] [file]" << endl;
        }
        return;
    }
    if (input.find("suffix ") == 0)
    {
        string rest = input.substr(7);
        int spaceIndex = rest.find(" ");
        if (spaceIndex != string::npos)
        {
            string suff = rest.substr(0, spaceIndex);
            string targetFile = rest.substr(spaceIndex + 1);
            if (fs::exists(targetFile))
            {
                fs::path p = targetFile;
                string newName = p.stem().string() + suff + p.extension().string();
                rename(targetFile.c_str(), newName.c_str());
                undoOldNames.push_back(targetFile);
                undoNewNames.push_back(newName);
                cout << "Done! Added suffix to make: " << newName << endl;
            }
            else
            {
                cout << "File doesn't exist, Captain." << endl;
            }
        } else {
             cout << "Syntax error! Try: rename suffix [text] [file]" << endl;
        }
        return;
    }
    int spacePos = input.find(" ");
    if (spacePos != string::npos)
    {
        string oldFile = input.substr(0, spacePos);
        string newFile = input.substr(spacePos + 1);
        if (fs::exists(oldFile))
        {
            rename(oldFile.c_str(), newFile.c_str());
            undoOldNames.push_back(oldFile);
            undoNewNames.push_back(newFile);
            cout << "Success! Renamed " << oldFile << " to " << newFile << endl;
        }
        else
        {
            cout << "Captain, I can't find " << oldFile << "!" << endl;
        }
        return;
    } 
    string oldFile = input;
    if (fs::exists(oldFile))
    {
        cout << "What should we rename " << oldFile << " to? ";
        string newFile;
        getline(cin, newFile);       
        if (newFile != "")
        {
            rename(oldFile.c_str(), newFile.c_str());
            undoOldNames.push_back(oldFile);
            undoNewNames.push_back(newFile);
            cout << "Renamed to " << newFile << endl;
        }
        else
        {
            cout << "Rename cancelled." << endl;
        }
    }
    else
    {
        cout << "Invalid syntax or file not found!" << endl;
    }
}
