#include "findtext.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
using namespace std;
namespace fs = filesystem;
void findText(string command)
{
    string args = command.substr(9);
    string searchTerm;
    string fileName;
    if(args.empty())
    {
        cout <<"Usage: findtext <word/sentence> <file>"<< endl;
        return;
    }
    if(args[0] == '"')
    {
        size_t secondQuote = args.find('"',1);
        if(secondQuote == string::npos)
        {
            cout <<"You forgot the second quote, captain!"<< endl;
            return;
        }
        searchTerm = args.substr(1, secondQuote - 1);
        string rest = args.substr(secondQuote + 1);
        stringstream ss(rest);
        ss >> fileName;
    }
    else
    {
        stringstream ss(args);
        ss >> searchTerm >> fileName;
    }
    if(searchTerm.empty() || fileName.empty())
    {
        cout <<"Usage: findtext <word/sentence> <file>"<<endl;
        return;
    }
    try
    {
        if(!fs::exists(fileName))
        {
            cout <<"File not found, captain!"<< endl;
            return;
        }
        if(!fs::is_regular_file(fileName))
        {
            cout <<"That's not a file, captain!"<< endl;
            return;
        }
        ifstream file(fileName);
        if(!file.is_open())
        {
            cout <<"Could not open file."<< endl;
            return;
        }
        string line;
        int lineNumber = 1;
        bool found = false;
        while(getline(file,line))
        {
            if(line.find(searchTerm) != string::npos)
            {
                cout
                    << "  Line "
                    << lineNumber
                    << ": "
                    << line
                    << endl;
                found = true;
            }
            lineNumber++;
        }
        if(!found)
        {
            cout
                << "No matches found for '"
                << searchTerm
                << "'."
                << endl;
        }
        file.close();
    }
    catch(...)
    {
        cout <<"Error reading file, womp womp."<< endl;
    }
}
