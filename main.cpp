#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <ctime>
#include <chrono>
#include <thread>
#include <sys/select.h>
#include <unistd.h>
#include <filesystem>
#include <iomanip>
#include <sys/utsname.h>
#include <sys/statvfs.h>
#include <sys/sysinfo.h>
#include "snake.h"
#include "AsciiInvaders.h"
#include "Rename.h"
#include "history.h"
#include "findtext.h"
#include "pong.h"
#include "matrix.h"
#include "piano.h"
#include "Tic.h"
#include "code.h"
#include "Write.h"
#include "Tetris.h"
#include "ip.h"
#include "Calculator.h"
#include "Wifi.h"
#include "Extract.h"
#include "Compress.h"
#include "Tasklist.h"
#include "VerySong.h"
#ifndef SNAKE_H
#define SNAKE_H
using namespace std:
void snakeGame();
#endif
namespace fs = filesystem;
auto veryosStart = chrono::steady_clock::now();
bool talkMode=false;
bool gameMode = false;
string currentOsColor = "\033[0m";
void wait(int ms)
{
    this_thread::sleep_for(chrono::milliseconds(ms));
}
void talkModeLoop(string command)
{
    if(command=="exit")
    {
        talkMode=false;
        cout<<"Leaving Talk Mode..."<<endl;
    }
    else if(command=="hello")
    {
        cout<<"Greetings, Captain!"<<endl;
    }
    else if(command=="how are you")
    {
        cout<<"All systems operational."<<endl;
    }
    else if(command=="who are you")
    {
        cout<<"I am VeryOS Terminal."<<endl;
    }
    else if(command=="mommy")
    {
        cout<<"SRANAOX!!!"<<endl;
    }
    else if(command==":3")
    {
        cout<<"Nya~ :3"<<endl;
    }
    else if(command=="What is your purpose?")
    {
        cout<<"To be a slave :("<<endl;
    }
    else if(command=="are you alive?")
    {
        cout<<"No."<<endl;
    }
    else if(command=="skibidi toilet")
    {
        cout<<"Very tuff sigma absolute cinema"<<endl;
    }
    else
    {
        cout<<"I am too stupid to understand that."<<endl;
    }
}
void showHelp()
{
    cout<<" "<<endl;
    cout<<"=================================================================== VERYOS HELP ==================================================================="<<endl;
    cout<<"*talk       - Enter Talk Mode                    -talk"<<endl;
    cout<<"*help       - Show this menu                     -help"<<endl;
    cout<<"*versin     - Show VeryOS version                -version"<<endl;
    cout<<"*read       - Read a file                        -read <file path> / read from <directory> <file> / read <file>"<<endl;
    cout<<"*color      - Gives a color to your text         -color <color> / color <R;G;B> / color reset"<<endl;
    cout<<"*song       - Makes a random beep song           -song / song <long/small>"<<endl;
    cout<<"*time       - shows time                         -time"<<endl;
    cout<<"*date       - shows date                         -date"<<endl;
    cout<<"*create     -creates files                       -create <file> / create <file> to <directory> / create to <directory> <file> / create <file path>"<<endl;
    cout<<"*print      -prints text                         -print <text> / print <text> -<color> / print <text> -<number> / print <text> -<color> -<number>"<<endl;
    cout<<"*stopwatch  -a stop watch                        -stopwatch"<<endl;
    cout<<"*timer      -a timer                             -timer <time> <message> / timer <time> <message> -<silent/quiet/normal/loud>"<<endl;
    cout<<"*tree       -shows folders, like in windows      -tree / tree <folder path>"<<endl;
    cout<<"*location   -shows current folder location       -location"<<endl;
    cout<<"*cd         -change folder location youre in     -cd <directory> / cd <file path> ('change directory' instead of 'cd' also works the same)"<<endl;
    cout<<"*delete     -deletes file and folders            -delete <file/folder> / delete <file> from <folder> / delete from <folder> <file> / delete <file path>"<<endl;
    cout<<"*copy       -copies file                         -copy <file/path> / copy <file/path> to <folder/path> / copy to <folder/path> <file/path>"<<endl;
    cout<<"*move       -moves file's lcoation               -move <file> to <folder> / move <file> to <folder path> / move <file path> to <folder> / move <file path> to <folder path>"<<endl;
    cout<<"*ls         -list folders and files              -ls / ls <folder path>  ('list' instead of 'ls' also works the same)"<<endl;
    cout<<"*find       -find a file or folder               -find <file> / find <folder> <file>"<<endl;
    cout<<"*specs      -shows your specs                    -specs"<<endl;
    cout<<"*uptime     -shows terminal`s uptime             -uptime"<<endl;
    cout<<"*mkdir      -create direktories(folders)         -mkdir <folder> / mkdir <folder> to <folder path> / mkdir to <folder path> <folder>  ('create folder' instead of 'mkdir' also works the same)"<<endl;
    cout<<"*info       -shows file/folder infos             -info <file> / info <file path> / info <folder> / info <folder path>"<<endl;
    cout<<"*battery    -shows battery status                -battery"<<endl;
    cout<<"*rename     -rename file                         -rename <file/path> to <new name/file path> / rename <file/path> from <folder/path> to <new name/file path>"<<endl;
    cout<<"*history    -shows last commands                 -history / history <number>"<<endl;
    cout<<"*clear      -clears the terminal                 -clear"<<endl;
    cout<<"*findtext   -find text from a file               -findtext <word> <file/filepath> / findtext \"<word>\" <file/filepath> / findtext \"<sentence>\" <file/filepath>"<<endl;
    cout<<"*matrix     -cool matrix effect                  -matrix"<<endl;
    cout<<"*piano      -yes, you read it right, piano       -piano"<<endl;
    cout<<"*code       -literally nano                      -code <file> / code <file path>"<<endl;
    cout<<"*write      -write stuff inside txt files        -write <file> / write <file path>"<<endl;
    cout<<"*ip         -doxes yourself                      -ip"<<endl;
    cout<<"*calculator -enter calculator mode               -calculator"<<endl;
    cout<<"*extract    -extracts archive                    -extract <archive> / extract <archive> <folder/path> / extract <archive> to <folder/path>"<<endl;
    cout<<"*compress   -compresses folders                  -compress <file/folder> / compress <file/folder> <folder/path> / compress <file/folder> to <folder/path>"<<endl;
    cout<<"*tasklist   -shows running tasks & system load   -tasklist / tasklist <number> / tasklist all"<<endl;
    cout<<"==================================================================================================================================================="<<endl;
    cout<<" "<<endl;
}
void showGameHelp()
{
    cout << "\n";
    cout << "======== GAME HELP ========\n";
    cout << "games       - Lists all games\n";
    cout << "help        - Shows this menu\n";
    cout << "exit        - Leave Gaming Mode\n";
    cout << "play+game   -play a game\n";
    cout << "===========================\n";
    cout << "\n";
}
void showVersion()
{
    cout<<"VeryOS v0.05 -Git Hub Release :D"<<endl;
}
void readFile(string fileName)
{
    ifstream file(fileName);
    if(file.is_open())
    {
        string line;
        while(getline(file,line))
        {
            cout<<line<<endl;
        }
        file.close();
    }
    else
    {
        cout<<"File not found."<<endl;
    }
}
void readFileFrom(string path)
{
    ifstream file(path);
    if(file.is_open())
    {
        string line;
        while(getline(file, line))
        {
            cout << line << endl;
        }
        file.close();
    }
    else
    {
        cout << "File not found." << endl;
    }
}
void setColor(string color)
{
    if(color=="red") {
        cout<<"\033[38;2;255;0;0m";
        currentOsColor = "\033[38;2;255;0;0m";
    }
    else if(color=="light_red") {
        cout<<"\033[38;2;255;120;120m";
        currentOsColor = "\033[38;2;255;120;120m";
    }
    else if(color=="dark_red") {
        cout<<"\033[38;2;150;0;0m";
        currentOsColor = "\033[38;2;150;0;0m";
    }

    else if(color=="green") {
        cout<<"\033[38;2;50;205;50m";
        currentOsColor = "\033[38;2;50;205;50m";
    }
    else if(color=="light_green") {
        cout<<"\033[38;2;144;238;144m";
        currentOsColor = "\033[38;2;144;238;144m";
    }
    else if(color=="dark_green") {
        cout<<"\033[38;2;0;100;0m";
        currentOsColor = "\033[38;2;0;100;0m";
    }

    else if(color=="blue") {
        cout<<"\033[38;2;0;120;255m";
        currentOsColor = "\033[38;2;0;120;255m";
    }
    else if(color=="light_blue") {
        cout<<"\033[38;2;120;190;255m";
        currentOsColor = "\033[38;2;120;190;255m";
    }
    else if(color=="dark_blue") {
        cout<<"\033[38;2;0;60;170m";
        currentOsColor = "\033[38;2;0;60;170m";
    }

    else if(color=="yellow") {
        cout<<"\033[38;2;255;255;0m";
        currentOsColor = "\033[38;2;255;255;0m";
    }
    else if(color=="light_yellow") {
        cout<<"\033[38;2;255;255;170m";
        currentOsColor = "\033[38;2;255;255;170m";
    }
    else if(color=="dark_yellow") {
        cout<<"\033[38;2;170;170;0m";
        currentOsColor = "\033[38;2;170;170;0m";
    }

    else if(color=="purple") {
        cout<<"\033[38;2;180;0;255m";
        currentOsColor = "\033[38;2;180;0;255m";
    }
    else if(color=="light_purple") {
        cout<<"\033[38;2;220;140;255m";
        currentOsColor = "\033[38;2;220;140;255m";
    }
    else if(color=="dark_purple") {
        cout<<"\033[38;2;100;0;150m";
        currentOsColor = "\033[38;2;100;0;150m";
    }

    else if(color=="cyan") {
        cout<<"\033[38;2;0;255;255m";
        currentOsColor = "\033[38;2;0;255;255m";
    }
    else if(color=="light_cyan") {
        cout<<"\033[38;2;180;255;255m";
        currentOsColor = "\033[38;2;180;255;255m";
    }
    else if(color=="dark_cyan") {
        cout<<"\033[38;2;0;140;140m";
        currentOsColor = "\033[38;2;0;140;140m";
    }

    else if(color=="orange") {
        cout<<"\033[38;2;255;165;0m";
        currentOsColor = "\033[38;2;255;165;0m";
    }
    else if(color=="light_orange") {
        cout<<"\033[38;2;255;210;120m";
        currentOsColor = "\033[38;2;255;210;120m";
    }
    else if(color=="dark_orange") {
        cout<<"\033[38;2;190;100;0m";
        currentOsColor = "\033[38;2;190;100;0m";
    }

    else if(color=="pink") {
        cout<<"\033[38;2;255;105;180m";
        currentOsColor = "\033[38;2;255;105;180m";
    }
    else if(color=="light_pink") {
        cout<<"\033[38;2;255;182;193m";
        currentOsColor = "\033[38;2;255;182;193m";
    }
    else if(color=="dark_pink") {
        cout<<"\033[38;2;180;20;120m";
        currentOsColor = "\033[38;2;180;20;120m";
    }

    else if(color=="brown") {
        cout<<"\033[38;2;139;69;19m";
        currentOsColor = "\033[38;2;139;69;19m";
    }
    else if(color=="light_brown") {
        cout<<"\033[38;2;181;101;29m";
        currentOsColor = "\033[38;2;181;101;29m";
    }
    else if(color=="dark_brown") {
        cout<<"\033[38;2;90;45;10m";
        currentOsColor = "\033[38;2;90;45;10m";
    }

    else if(color=="gray") {
        cout<<"\033[38;2;128;128;128m";
        currentOsColor = "\033[38;2;128;128;128m";
    }
    else if(color=="light_gray") {
        cout<<"\033[38;2;220;220;220m";
        currentOsColor = "\033[38;2;220;220;220m";
    }
    else if(color=="dark_gray") {
        cout<<"\033[38;2;70;70;70m";
        currentOsColor = "\033[38;2;70;70;70m";
    }

    else if(color=="white") {
        cout<<"\033[38;2;255;255;255m";
        currentOsColor = "\033[38;2;255;255;255m";
    }
    else if(color=="black") {
        cout<<"\033[38;2;0;0;0m";
        currentOsColor = "\033[38;2;0;0;0m";
    }

    else if(color=="lime") {
        cout<<"\033[38;2;0;255;0m";
        currentOsColor = "\033[38;2;0;255;0m";
    }
    else if(color=="light_lime") {
        cout<<"\033[38;2;120;255;120m";
        currentOsColor = "\033[38;2;120;255;120m";
    }
    else if(color=="dark_lime") {
        cout<<"\033[38;2;0;140;0m";
        currentOsColor = "\033[38;2;0;140;0m";
    }

    else if(color=="reset") {
        cout<<"\033[0m";
        currentOsColor = "\033[0m";
    }
    else
    {
        stringstream ss(color);
        int r,g,b;
        char c1,c2;
        if(ss>>r>>c1>>g>>c2>>b&&c1==';'&&c2==';')
        {
            if(r>=0&&r<=255&&g>=0&&g<=255&&b>=0&&b<=255) {
                string customColor = "\033[38;2;" + to_string(r) + ";" + to_string(g) + ";" + to_string(b) + "m";
                cout << customColor;
                currentOsColor = customColor; 
            }
            else {
                cout<<"RGB values must be between 0 and 255, you noob!"<<endl;
            }
        }
        else
        {
            cout<<"Unknown color."<<endl;
        }
    }
}
// mommy saranox :3       (easter egg)
void showTime()
{
    time_t now = time(NULL);
    tm *current = localtime(&now);
    cout << "Time: ";
    if(current->tm_hour < 10) cout << "0";
    cout << current->tm_hour << ":";
    if(current->tm_min < 10) cout << "0";
    cout << current->tm_min << ":";
    if(current->tm_sec < 10) cout << "0";
    cout << current->tm_sec << endl;
}
void showDate()
{
    time_t now = time(NULL);
    tm *current = localtime(&now);
    cout << "Date: ";
    cout << current->tm_mday << "/";
    cout << current->tm_mon + 1 << "/";
    cout << current->tm_year + 1900 << endl;
}
void createFolder(string folderName)
{
    try
    {
        fs::create_directory(folderName);
        cout << "Folder created successfully, captain!" << endl;
    }
    catch(...)
    {
        cout << "Couldn't create folder, womp womp." << endl;
    }
}
void createFolderTo(string path, string folderName)
{
    try
    {
        fs::create_directory(fs::path(path) / folderName);
        cout << "Folder created successfully, captain!" << endl;
    }
    catch(...)
    {
        cout << "Couldn't create folder, womp womp." << endl;
    }
}
void createFile(string fileName)
{
    ofstream file(fileName);

    if(file.is_open())
    {
        file.close();
        cout << "File created successfully, captain!" << endl;
    }
    else
    {
        cout << "Couldn't create file." << endl;
    }
}
void createFileTo(string folder, string fileName)
{
    try
    {
        fs::path path = fs::path(folder) / fileName;
        ofstream file(path);
        if(file.is_open())
        {
            file.close();
            cout << "File created successfully, captain!" << endl;
        }
        else
        {
            cout << "Couldn't create file." << endl;
        }
    }
    catch(...)
    {
        cout << "Couldn't create file." << endl;
    }
}
void printText(string command)
{
    int firstQuote = command.find('"');
    int secondQuote = command.find('"', firstQuote + 1);    
    if(firstQuote == -1 || secondQuote == -1)
    {
        cout << "Invalid syntax, put your text in quotes! Skill issue " << endl;
        return;
    }
    string textToPrint = command.substr(firstQuote + 1,
                                      secondQuote - firstQuote - 1);
    string color = "";
    int times = 1;
    stringstream ss(command.substr(secondQuote + 1));
    string arg;
    while(ss >> arg)
    {
        if(arg[0] == '-')
        {
            arg = arg.substr(1);
            if(isdigit(arg[0]))
            {
                times = stoi(arg);
            }
            else
            {
                color = arg;
            }
        }
    }
    string oldColor = currentOsColor;
    if(!color.empty())
    {
        setColor(color);
    }
    for(int i = 0; i < times; i++)
    {
        cout << textToPrint << endl;
    }
    cout << oldColor;
    currentOsColor = oldColor;
}
void stopwatch()
{
    using namespace chrono;
    auto start = steady_clock::now();
    cout << "Press ENTER to stop.\n";
    while(true)
    {
        fd_set input;
        FD_ZERO(&input);
        FD_SET(STDIN_FILENO, &input);
        timeval timer;
        timer.tv_sec = 0;
        timer.tv_usec = 0;
        if(select(STDIN_FILENO + 1, &input, NULL, NULL, &timer) > 0)
        {
            cin.get();
            break;
        }
        auto now = steady_clock::now();
        auto ms = duration_cast<milliseconds>(now-start).count();
        int hours = ms / 3600000;
        int minutes = (ms / 60000) % 60;
        int seconds = (ms / 1000) % 60;
        int millis = ms % 1000;
        cout
        << "\r"
        << (hours<10?"0":"") << hours << ":"
        << (minutes<10?"0":"") << minutes << ":"
        << (seconds<10?"0":"") << seconds << "."
        << (millis<100?"0":"")
        << (millis<10?"0":"")
        << millis
        << flush;
        this_thread::sleep_for(milliseconds(10));
    }
    cin.get();
    cout<<endl;
}
void startTimer(string command)
{
    stringstream ss(command);
    string word;
    string duration;
    string mode = "normal";
    string message = "Time is up! (Time is not really up but you get what I mean)";
    ss >> word;
    ss >> duration;
    message = "";
    while(ss >> word)
    {
    	if(word == "-silent")
                mode = "silent";
    	else if(word == "-quiet")
                mode = "quiet";
    	else if(word == "-normal")
                mode = "normal";
    	else if(word == "-loud")
                mode = "loud";
    	else
        {
        if(!message.empty())
            message += " ";
        message += word;
        }
    }
if(message.empty())
{
    message = "Time is up! (Time is not really up but you get what I mean :P )";
}
    int value = 0;
    char unit = 's';
    stringstream convert(duration);
    convert >> value >> unit;
    int seconds = value;
    if(unit == 'm')
        seconds *= 60;
    else if(unit == 'h')
        seconds *= 3600;
    cout << "Timer started for "
              << seconds
              << " seconds."
              << endl;
    while(seconds > 0)
    {
        int h = seconds / 3600;
        int m = (seconds % 3600) / 60;
        int s = seconds % 60;
        cout
            << "\r"
            << (h < 10 ? "0" : "") << h << ":"
            << (m < 10 ? "0" : "") << m << ":"
            << (s < 10 ? "0" : "") << s
            << flush;
        this_thread::sleep_for(chrono::seconds(1));
        seconds--;
    }
    cout << endl;
    cout << message << endl;
    if(mode == "silent")
        return;
    double beepDuration = 0.4;
    double volume = 0.35;
    if(mode == "quiet")
    {
        beepDuration = 0.15;
        volume = 0.15;
    }
    else if(mode == "loud")
    {
        beepDuration = 0.8;
        volume = 0.7;
    }
    string cmd =
        "play -q -n synth "
        + to_string(beepDuration)
        + " sine 700 vol "
        + to_string(volume);
    system(cmd.c_str());
}
void printTree(string path, int& dirs, int& files, string indent = "")
{
    try
    {
        for (const auto& entry : fs::directory_iterator(path))
        {
            cout << indent << "├── ";
            if (entry.is_directory())
            {
                dirs++;
                cout << "[" << entry.path().filename().string() << "]" << endl;
                printTree(entry.path().string(), dirs, files, indent + "│   ");
            }
            else
            {
                files++;
                cout << entry.path().filename().string() << endl;
            }
        }
    }
    catch (...)
    {
        return;
    }
}
void tree(string command)
{
    string path = ".";
    if(command.size() > 5)
        path = command.substr(5);
    try
    {
        cout << "[" << fs::absolute(path).string() << "]\n";
        int dirs = 0;
        int files = 0;
        printTree(path, dirs, files);
        cout << "\n" << dirs << " directories and " << files << " files" <<"\n"<<endl;
    }
    catch(...)
    {
        cout << "Directory not found" << endl;
    }
}
void location()
{
    cout << fs::current_path() << endl;
}
void changeDirectory(string path)
{
    try
    {
        fs::current_path(path);
        cout << "Directory changed to:\n";
        cout << fs::current_path() << endl;
    }
    catch(...)
    {
        cout << "Directory not found" << endl;
    }
}
void renameFile(string oldName, string newName)
{
    try
    {
        fs::rename(oldName, newName);
        cout << "Renamed successfully." << endl;
    }
    catch(...)
    {
        cout << "I couldn't rename file" << endl;
    }
}
void renameFileFrom(string folder,
                    string oldName,
                    string newName)
{
    try
    {
        fs::path oldPath = fs::path(folder) / oldName;
        fs::path newPath = fs::path(folder) / newName;
        fs::rename(oldPath, newPath);
        cout << "Renamed successfully." << endl;
    }
    catch(const exception& e)
    {
        cout << e.what() << endl;
    }
}
void deleteFile(string path)
{
    try
    {
        bool ask=false;
        if(fs::exists(path))
        {
            if(fs::is_regular_file(path))
            {
                if(fs::file_size(path)>0)
                    ask=true;
            }
        }
        else
        {
            cout<<"File not found."<<endl;
            return;
        }
        if(ask)
        {
            cout
            <<"You sure you wanna delete "
            <<fs::path(path).filename().string()
            <<" from "
            <<fs::absolute(path).parent_path()
            <<" ? (y/n): ";
            string answer;
            getline(cin,answer);
            if(answer!="y" &&
               answer!="Y")
            {
                cout<<"Delete cancelled"<<endl;
                return;
            }
        }
        fs::remove(path);
        cout
        <<fs::path(path).filename().string()
        <<" from "
        <<fs::absolute(path).parent_path()
        <<" is deleted"
        <<endl;
    }
    catch(...)
    {
        cout<<"I couldn't delete file"<<endl;
    }
}
void moveFile(string destFolder, string fileName)
{
    try
    {
        if(!fs::exists(fileName))
        {
            cout << "File not found." << endl;
            return;
        }
        if(!fs::is_directory(destFolder))
        {
            cout << "Directory not found" << endl;
            return;
        }
        fs::path source = fileName;
        fs::path destination = fs::path(destFolder) / source.filename();
        fs::rename(source, destination);
        cout
            << source.filename().string()
            << " moved to "
            << fs::absolute(destFolder).string()
            << ", captain!"
            << endl;
    }
    catch(...)
    {
        cout << "I couldn't move file" << endl;
    }
}
void copyFile(string fileName)
{
    try
    {
        if(!fs::exists(fileName))
        {
            cout << "File not found." << endl;
            return;
        }
        fs::path source = fileName;
        fs::path newPath = source.parent_path() / (source.stem().string() + "_copy" + source.extension().string());
        fs::copy_file(source, newPath, fs::copy_options::overwrite_existing);
        cout
            << "Copied "
            << source.filename().string()
            << " to "
            << newPath.filename().string()
            << ", captain!"
            << endl;
    }
    catch(...)
    {
        cout << "I couldn't copy file" << endl;
    }
}
void copyFileTo(string destFolder, string fileName)
{
    try
    {
        if(!fs::exists(fileName))
        {
            cout << "File not found." << endl;
            return;
        }
        if(!fs::is_directory(destFolder))
        {
            cout << "Directory not found" << endl;
            return;
        }
        fs::path source = fileName;
        fs::path destination = fs::path(destFolder) / source.filename();
        fs::copy_file(source, destination, fs::copy_options::overwrite_existing);
        cout
            << "Copied "
            << source.filename().string()
            << " to "
            << fs::absolute(destFolder).string()
            << ", captain!"
            << endl;
    }
    catch(...)
    {
        cout << "I couldn't copy file" << endl;
    }
}
void listDirectory(string command)
{
    string path = ".";
    if(command.rfind("ls ",0)==0)
        path = command.substr(3);
    else if(command.rfind("LS ",0)==0)
        path = command.substr(3);
    else if(command.rfind("list ",0)==0)
        path = command.substr(5);
    else if(command.rfind("List ",0)==0)
        path = command.substr(5);
    else if(command.rfind("LIST ",0)==0)
        path = command.substr(5);
    try
{
    cout << endl;
    int count = 0;
    for(const auto& entry : fs::directory_iterator(path))
    {
        string name = entry.path().filename().string();
        cout.width(25);
        cout.setf(ios::left);
        cout << name;
        count++;
        if(count % 3 == 0)
            cout << endl;
    }
    if(count % 3 != 0)
        cout << endl;
    cout << endl;
}
catch(...)
{
    cout << "Directory not found, womp womp." << endl;
}
}
void findFile(string input)
{
    stringstream ss(input);
    string first;
    string second;
    ss >> first;
    auto options = fs::directory_options::skip_permission_denied;
    if(!(ss >> second))
    {
        try
        {
            bool found = false;
            for(const auto& entry : fs::recursive_directory_iterator(fs::current_path(), options))
            {
                if(entry.path().filename() == first)
                {
                    cout << entry.path() << endl;
                    found = true;
                }
            }
            if(!found)
                cout << "File not found." << endl;
        }
        catch(...)
        {
            cout << "Search failed." << endl;
        }
    }
    else
    {
        try
        {
            bool found = false;
            for(const auto& entry : fs::recursive_directory_iterator(first, options))
            {
                if(entry.path().filename() == second)
                {
                    cout << entry.path() << endl;
                    found = true;
                }
            }
            if(!found)
                cout << "File not found." << endl;
        }
        catch(...)
        {
            cout << "Directory not found." << endl;
        }
    }
}
void showUptime()
{
    using namespace chrono;
    auto now = steady_clock::now();
    auto secondsPassed =
        duration_cast<seconds>(now - veryosStart).count();
    int hours = secondsPassed / 3600;
    int minutes = (secondsPassed % 3600) / 60;
    int seconds = secondsPassed % 60;
    cout << "VeryOS uptime: ";
    if(hours < 10) cout << "0";
    cout << hours << ":";
    if(minutes < 10) cout << "0";
    cout << minutes << ":";
    if(seconds < 10) cout << "0";
    cout << seconds << endl;
}
void showSpecs()
{
    auto readValue = [](const string& file)
    {
        ifstream in(file);
        string line;
        getline(in,line);
        return line;
    };
    cout << "\n========== VERYOS SPECS ==========\n\n";
    cout << "Hostname : "
              << readValue("/etc/hostname")
              << "\n\n";
    ifstream os("/etc/os-release");
    string line;
    string osName="Unknown";
    while(getline(os,line))
    {
        if(line.rfind("PRETTY_NAME=",0)==0)
        {
            osName=line.substr(13,line.size()-14);
            break;
        }
    }
    cout << "OS       : " << osName << "\n";
    cout << "Kernel   : "
              << readValue("/proc/sys/kernel/osrelease")
              << "\n";
    cout << "Architecture  : "
              << readValue("/proc/sys/kernel/arch")
              << "\n\n";
    ifstream cpu("/proc/cpuinfo");
    string cpuName="Unknown";
    string currentClock="Unknown";
    string cores="Unknown";
    string threads="Unknown";
    while(getline(cpu,line))
    {
        if(cpuName=="Unknown" && line.rfind("model name",0)==0)
            cpuName=line.substr(line.find(":")+2);
        else if(currentClock=="Unknown" && line.rfind("cpu MHz",0)==0)
            currentClock=line.substr(line.find(":")+2);
        else if(cores=="Unknown" && line.rfind("cpu cores",0)==0)
            cores=line.substr(line.find(":")+2);
        else if(threads=="Unknown" && line.rfind("siblings",0)==0)
            threads=line.substr(line.find(":")+2);
    }
    string minimumClock="Unknown";
    string boostClock="Unknown";
    FILE* pipe=popen("lscpu","r");
    if(pipe)
    {
        char buffer[512];
        while(fgets(buffer,sizeof(buffer),pipe))
        {
            string s(buffer);
            if(s.find("CPU max MHz")!=string::npos)
            {
                stringstream ss(s.substr(s.find(":")+1));
                double value;
                ss>>value;
                boostClock=to_string((int)value);
            }
            if(s.find("CPU min MHz")!=string::npos)
            {
                stringstream ss(s.substr(s.find(":")+1));
                double value;
                ss>>value;
                minimumClock=to_string((int)value);
            }
        }
        pclose(pipe);
    }
    cout << "CPU      : " << cpuName << "\n";
    cout << "Cores    : " << cores << "\n";
    cout << "Threads  : " << threads << "\n";
    cout << "Current  : " << (int)stod(currentClock) << " MHz\n";
    cout << "Minimum  : " << minimumClock << " MHz\n";
    cout << "Boost    : " << boostClock << " MHz\n";
    auto readCache=[&](int index)
    {
        ifstream file("/sys/devices/system/cpu/cpu0/cache/index"+
                           to_string(index)+"/size");
        string value;
        if(file.good())
            getline(file,value);
        else
            value="Unknown";
        if(value!="Unknown" && value.back()=='K')
            value+="B";
        return value;
    };
    cout << "Cache\n";
    cout << "  L1     : " << readCache(0) << "\n";
    cout << "  L2     : " << readCache(2) << "\n";
    cout << "  L3     : " << readCache(3) << "\n\n";
    long totalKB=0;
    ifstream mem("/proc/meminfo");
    while(getline(mem,line))
    {
        if(line.rfind("MemTotal:",0)==0)
        {
            stringstream ss(line.substr(9));
            ss>>totalKB;
            break;
        }
    }
    double ramGB = totalKB / 1024.0 / 1024.0;
    cout << fixed << setprecision(2)
          << "RAM      : "
          << totalKB / 1024.0 / 1024.0
          << " GB\n";
    string ramSpeed="Unknown";
    FILE* ramPipe=popen("sudo dmidecode -t memory | grep 'Speed:' | head -1","r");
    if(ramPipe)
    {
        char buffer[256];
        if(fgets(buffer,sizeof(buffer),ramPipe))
        {
            string s(buffer);
            size_t pos=s.find(":");
            if(pos!=string::npos)
                ramSpeed=s.substr(pos+2);
            ramSpeed.erase(remove(ramSpeed.begin(),ramSpeed.end(),'\n'),
                           ramSpeed.end());
        }
        pclose(ramPipe);
    }
    cout << "Speed    : " << ramSpeed << "\n\n";
    vector<string> gpus;
    FILE* gpuPipe = popen("lspci | grep -Ei 'VGA|3D|Display'", "r");
    if(gpuPipe)
    {
        char buffer[512];
        while(fgets(buffer,sizeof(buffer),gpuPipe))
        {
            string s(buffer);

            size_t pos = s.find(": ");

            if(pos != string::npos)
                s = s.substr(pos + 2);
            s.erase(remove(s.begin(), s.end(), '\n'), s.end());
            if(find(gpus.begin(), gpus.end(), s) == gpus.end())
                gpus.push_back(s);
        }
        pclose(gpuPipe);
    }
    string gpu0 = "None";
    string gpu1 = "None";
    for(const auto& gpu : gpus)
    {
        if(gpu.find("NVIDIA") != string::npos)
            gpu1 = gpu;
        else if(gpu.find("AMD") != string::npos ||
                gpu.find("Intel") != string::npos)
            gpu0 = gpu;
    }
    cout << "GPU 0    : " << gpu0 << "\n";
    cout << "GPU 1    : " << gpu1 << "\n\n";
    auto disk = fs::space("/");
    double total =
        disk.capacity / 1024.0 / 1024.0 / 1024.0;
    double free =
        disk.available / 1024.0 / 1024.0 / 1024.0;
    double used = total - free;
    cout << "Disk\n";
    cout << "  Total  : "
              << fixed
              << setprecision(2)
              << total
              << " GB\n";
    cout << "  Used   : "
              << used
              << " GB\n";
    cout << "  Free   : "
              << free
              << " GB\n";
    cout << "\n==================================\n";
}
void fileInfo(string path)
{
    try
    {
        fs::path p(path);
        if(!fs::exists(p))
        {
            cout<<"File not found."<<endl;
            return;
        }
        cout<<"========== FILE REPORT ==========\n\n";
        cout<<"Name        : "
                 <<p.filename().string()
                 <<endl;
        if(fs::is_directory(p))
            cout<<"Type        : Directory"<<endl;
        else
            cout<<"Type        : File"<<endl;
        if(fs::is_regular_file(p))
        {
            cout<<"Extension   : "
                     <<p.extension().string()
                     <<endl;
            cout<<"Size        : "
                     <<fs::file_size(p)
                     <<" bytes"<<endl;
        }
        cout<<"Location    : "
                 <<fs::absolute(p).string()
                 <<endl;
       auto ftime = fs::last_write_time(p);
       auto sctp =
            chrono::time_point_cast<chrono::system_clock::duration>(
            ftime - fs::file_time_type::clock::now()
            + chrono::system_clock::now());
      time_t cftime =
           chrono::system_clock::to_time_t(sctp);
      cout << "Last edit   : "
          << put_time(localtime(&cftime),
                           "%d/%m/%Y %H:%M:%S")
          << endl;
        cout<<"\n=================================\n";
    }
    catch(...)
    {
        cout<<"Couldn't read file information."<<endl;
    }
}
void batteryStatus()
{
    fs::path batteryFolder = "/sys/class/power_supply";
    auto readValue = [](const fs::path& file)
    {
        ifstream in(file);
        string value;
        getline(in, value);
        return value;
    };
    try
    {
        bool acOnline = false;
        for(const auto& dev : fs::directory_iterator(batteryFolder))
        {
            if(fs::exists(dev.path() / "online"))
            {
                if(readValue(dev.path() / "online") == "1")
                {
                    acOnline = true;
                    break;
                }
            }
        }
        for(const auto& entry : fs::directory_iterator(batteryFolder))
        {
            fs::path p = entry.path();
            if(!fs::exists(p / "capacity"))
                continue;
            string batteryStatus = "Unknown";
            if(fs::exists(p / "status"))
                batteryStatus = readValue(p / "status");
            if(acOnline)
            {
                if(batteryStatus == "Charging")
                    batteryStatus = "Charging";
                else if(batteryStatus == "Full")
                    batteryStatus = "Fully charged";
                else if(batteryStatus == "Not charging")
                    batteryStatus = "Plugged in";
            }
            else
            {
                batteryStatus = "On battery";
            }
            cout << "\n========== BATTERY REPORT ==========\n\n";
            cout << "Status      : "
                      << batteryStatus
                      << '\n';
            if(fs::exists(p/"capacity"))
                cout << "Charge      : "
                          << readValue(p/"capacity")
                          << "%\n";
            if(fs::exists(p/"energy_full") &&
               fs::exists(p/"energy_full_design"))
            {
                double full =
                    stod(readValue(p/"energy_full"));
                double design =
                    stod(readValue(p/"energy_full_design"));
                cout << "Health      : "
                          << fixed
                          << setprecision(1)
                          << full / design * 100
                          << "%\n";
            }
            if(fs::exists(p/"cycle_count"))
                cout << "Cycles      : "
                          << readValue(p/"cycle_count")
                          << '\n';
            if(fs::exists(p/"technology"))
                cout << "Technology  : "
                          << readValue(p/"technology")
                          << '\n';
            if(fs::exists(p/"power_now"))
            {
                double watts =
                    stod(readValue(p/"power_now")) / 1000000.0;
                cout << "Power       : "
                          << fixed
                          << setprecision(1)
                          << watts
                          << " W\n";
            }
            if(fs::exists(p/"voltage_now"))
            {
                double volts =
                    stod(readValue(p/"voltage_now")) / 1000000.0;
                cout << "Voltage     : "
                          << fixed
                          << setprecision(2)
                          << volts
                          << " V\n";
            }
            if(fs::exists(p/"current_now"))
            {
                double amps =
                    stod(readValue(p/"current_now")) / 1000000.0;
                cout << "Current     : "
                          << fixed
                          << setprecision(2)
                          << amps
                          << " A\n";
            }
            cout << "\n=====================================\n";
            return;
        }
        cout << "No battery detected.\n";
        cout << "This machine is probably a desktop.\n";
    }
    catch(...)
    {
        cout << "Couldn't read battery information.\n";
    }
}
void gameModeLoop(string command)
{
    if(command=="exit")
    {
        gameMode=false;
        cout<<"Leaving Gaming Mode..."<<endl;
    }
    else if(command=="games")
    {
        cout<<"========== GAMES ==========\n";
        cout<<"snake\n";
        cout<<"AsciiInvaders\n";
        cout<<"pong\n";
        cout<<"tic\n";
        cout<<"tetris\n";
        cout<<"coming soon...\n";
        cout<<"===========================\n";
    }
    else if(command=="play snake" || command=="Play snake" || command=="PLAY snake")
    {
        snakeGame();
    }
    else if(command=="play AsciiInvaders" || command=="PLay AsciiInvaders" || command=="PLAY AsciiInvaders" || command=="play asciiinvaders")
    {
        AsciiInvadersGame();
    }
    else if(command=="help")
    {
        showGameHelp();
    }
    else if(command=="play pong"||command=="Play pong"||command=="PLAY pong")
	{
		pongGame();
	}
    else if (command == "play tic" || command == "PLAY TIC" || command == "Play tic") 
    {
        if (gameMode == true) {
            playTicTacToe();
        } else {
            cout << "Error: You must enter 'game' mode first!" << endl;
        }
    }
    else if(command=="play tetris" || command=="Play Tetris" || command=="PLAY TETRIS")
    {
        handleTetrisCommand();
    }
    else
    {
        cout<<"Unknown game command, atleast for me."<<endl;
    }
}
int main()
{
    string command;
    cout<<" "<<endl;
    cout<<"=================================="<<endl;
    cout<<"      Welcome to VeryOS!"<<endl;
    cout<<"=================================="<<endl;
    cout<<"type \"help\" to get started! :D"<<endl;
    cout<<" "<<endl;
    cout<<"Welcome aboard, Captain!"<<endl;
    cout<<" "<<endl;
    cout<<" "<<endl;
    CommandHistory myHistory;
    while(true)
    {
	if(gameMode)
	{
    		cout<<"GAME> ";
	}
	else if(talkMode)
	{
    		cout<<"YOU> ";
	}
	else
	{
    		cout<<"Captain> ";
	}
        myHistory.addCommand(command);
        getline(cin,command);
	if(gameMode)
	{
    		gameModeLoop(command);
	}
	else if(talkMode)
	{
    		talkModeLoop(command);
	}
	else
	{
          if(command=="talk" || command=="Talk" || command=="TALK")
          {
    		talkMode=true;
    		cout<<"Entering Talk Mode..."<<endl;
          }
	  else if(command=="game" || command=="Game" || command=="GAME")
	  {
    	  	  gameMode = true;
    	  	  cout<<"Entering Gaming Mode...."<<endl;
	  }
	  else if(command=="help" || command=="Help" || command=="HELP")
	  {
    		showHelp();
	  }
	  else if(command=="version" || command=="Version" || command=="VERSION")
	  {
    		showVersion();
	  }
          else if(command.rfind("read from ",0)==0||
        	  command.rfind("Read from ",0)==0||
        	  command.rfind("READ from ",0)==0||
        	  command.rfind("read From ",0)==0||
        	  command.rfind("read FROM ",0)==0||
        	  command.rfind("Read From ",0)==0||
        	  command.rfind("READ FROM ",0)==0)
	  {
    	  	  string text = command.substr(10);
    	 	  stringstream ss(text);
    	          string first;
    	          string second;
    	  	  ss >> first;
    	   	  if(ss >> second)
    	          {
        		readFileFrom(first + "/" + second);
    	 	  }
    		  else
    		  {
        		readFileFrom(first);
    	 	  }
	  }
	  else if(command.rfind("read ",0)==0 ||
        	  command.rfind("Read ",0)==0 ||
        	  command.rfind("READ ",0)==0)
	  {
    		readFile(command.substr(5));
	  }
	  else if(command.rfind("color ",0)==0 ||
        	  command.rfind("Color ",0)==0 ||
        	  command.rfind("COLOR ",0)==0)
	  {
    		setColor(command.substr(6));
	  }
	  else if(command=="song short" ||
        	  command=="Song Short" ||
        	  command=="Song short" ||
        	  command=="song Short" ||
        	  command=="SONG short" ||
        	  command=="song SHORT" ||
        	  command=="SONG Short" ||
        	  command=="Song SHORT")
	  {
    		playSong(0);
	  }
	  else if(command=="song" || command=="Song" || command=="SONG")
	  {
   		 playSong(1);
	  }
           else if(command=="song long" ||
        	   command=="Song Long" ||
        	   command=="Song long" ||
        	   command=="song Long" ||
        	   command=="SONG long" ||
        	   command=="song LONG" ||
        	   command=="SONG Long" ||
        	   command=="Song LONG")
	   {
    		 playSong(2);
	   }
	   else if(command=="time" || command=="Time" || command=="TIME")
	   {
    		 showTime();
	   }
	   else if(command=="date" || command=="Date" || command=="DATE")
	   {
    		 showDate();
           }
   	   else if(command=="date & time" ||
   		   command=="Date & Time" ||
    	           command=="DATE & TIME" ||
   		   command=="time & date" ||
    		   command=="Time & Date" ||
   		   command=="TIME & DATE" ||
 		   command=="date and time" ||
	           command=="Date And Time" ||
 		   command=="DATE AND TIME" ||
 		   command=="time and date" ||
 		   command=="Time And Date" ||
 		   command=="TIME AND DATE")
           {
    	         showDate();
                 showTime();
           }
else if(command.rfind("create folder ",0)==0 ||
        command.rfind("Create Folder ",0)==0 ||
        command.rfind("CREATE FOLDER ",0)==0 ||
        command.rfind("mkdir ",0)==0 || 
        command.rfind("Mkdir ",0)==0 ||
        command.rfind("MKDIR ",0)==0 )
{
    string text;
    if(command.rfind("mkdir ",0)==0 ||
       command.rfind("Mkdir ",0)==0 ||
       command.rfind("MKDIR ",0)==0)
    {
        text = command.substr(6);
    }
    else
    {
        text = command.substr(14);
    }

    if(text.rfind("to ",0)==0 ||
       text.rfind("To ",0)==0 ||
       text.rfind("TO ",0)==0)
    {
        text = text.substr(3);
        size_t space = text.find_last_of(' ');
        if(space == string::npos)
        {
            cout<<"Invalid command"<<endl;
        }
        else
        {
            string destination = text.substr(0,space);
            string folder = text.substr(space+1);
            createFolderTo(destination,folder);
        }
    }
    else
    {
        size_t pos = text.find(" to ");
        if(pos == string::npos)
            pos = text.find(" To ");
        if(pos == string::npos)
            pos = text.find(" TO ");
        if(pos != string::npos)
        {
            string folder = text.substr(0,pos);
            string destination = text.substr(pos+4);
            createFolderTo(destination,folder);
        }
        else
        {
            createFolder(text);
        }
    }
}
    // create daddy.txt to /home/phlox :))
else if(command.rfind("create ",0)==0 ||
        command.rfind("Create ",0)==0 ||
        command.rfind("CREATE ",0)==0)
{
    string text = command.substr(7);
    size_t pos = text.find(" to ");
    if(pos == string::npos)
        pos = text.find(" To ");
    if(pos == string::npos)
        pos = text.find(" TO ");
    if(pos != string::npos)
    {
        string file = text.substr(0,pos);
        string destination = text.substr(pos+4);
        createFileTo(destination,file);
    }
    else
    {
        createFile(text);
    }
}
// create to /home/phlox daddy.txt :)) FAJLDKJFHDSJKHFKEWJKWHJKKLJSDGFHJKADSGJHDS
else if(command.rfind("create to ",0)==0 ||
        command.rfind("Create To ",0)==0 ||
        command.rfind("CREATE TO ",0)==0)
{
    string text = command.substr(10);
    size_t space=text.find_last_of(' ');
    if(space==string::npos)
    {
        cout<<"Invalid command"<<endl;
    }
    else
    {
        string destination=text.substr(0,space);
        string file=text.substr(space+1);
        createFileTo(destination,file);
    }
}
            else if(command.rfind("print ",0)==0 ||
        	    command.rfind("Print ",0)==0 ||
        	    command.rfind("PRINT ",0)==0)
	    {
    		    printText(command);
	    }
	    else if(command=="stopwatch" ||
                    command=="Stopwatch" ||
                    command=="STOPWATCH")
	    {
    		    stopwatch();
	    }
	    else if(command.rfind("timer ",0)==0 ||
        	    command.rfind("Timer ",0)==0 ||
        	    command.rfind("TIMER ",0)==0)
	    {
    		    startTimer(command);
	    }
	    else if(command=="hack nasa")
            {
		    cout << "Connecting..." << endl;
		    this_thread::sleep_for(chrono::seconds(1));
		    cout << "Connected, captain!" << endl;
	   	    wait(700);
		    cout << "Bypassing firewall..." << endl;
		    wait(2000);
		    cout << "Decrypting quantum encryption..." << endl;
		    wait(1500);
		    cout << "Downloading files..." << endl;
		    wait(1000);
                    cout <<endl;
                    cout<<"Skill issue, do it yourself you dumbass! What, you don't know how to hack NASA? Womp womp :P"<<endl;
		    cout<<endl;
	    }
	    else if(command=="tree"||
                    command=="Tree"||
                    command=="TREE")
	    {
    	            tree(command);
            }
	    else if(command.rfind("tree ",0)==0||
                    command.rfind("Tree ",0)==0||
                    command.rfind("TREE ",0)==0)
	    {
    	    	    tree(command);
	    }
	    else if(command=="location" ||
        	    command=="Location" ||
        	    command=="LOCATION")
	    {
                    cout << "You are in: ";
    	    	    location();
	    }
           else if(command.rfind("cd ",0)==0 ||
        	   command.rfind("CD ",0)==0 ||
        	   command.rfind("Cd ",0)==0)
	   {
    	   	   changeDirectory(command.substr(3));
	   }
	  else if(command.rfind("change directory ",0)==0 ||
        	  command.rfind("Change Directory ",0)==0 ||
        	  command.rfind("CHANGE DIRECTORY ",0)==0)
	  {
    		  changeDirectory(command.substr(17));
	  }
	else if(command.rfind("rename ",0)==0 ||
        command.rfind("Rename ",0)==0 ||
        command.rfind("RENAME ",0)==0)
{
    string text = command.substr(7);
    if(text.find(" from ") != string::npos ||
       text.find(" From ") != string::npos ||
       text.find(" FROM ") != string::npos)
    {
        size_t fromPos;
        if(text.find(" from ") != string::npos)
            fromPos = text.find(" from ");
        else if(text.find(" From ") != string::npos)
            fromPos = text.find(" From ");
        else
            fromPos = text.find(" FROM ");
        size_t toPos = text.find(" to ");
        if(toPos == string::npos)
            toPos = text.find(" To ");
        if(toPos == string::npos)
            toPos = text.find(" TO ");
        if(toPos == string::npos || fromPos > toPos)
        {
            cout << "Invalid syntax." << endl;
        }
        else
        {
            string oldName = text.substr(0, fromPos);
            string folder =
                text.substr(fromPos + 6,
                            toPos - (fromPos + 6));
            string newName = text.substr(toPos + 4);
            renameFileFrom(folder, oldName, newName);
        }
    }
    else
    {
        size_t toPos = text.find(" to ");
        if(toPos == string::npos)

            toPos = text.find(" To ");
        if(toPos == string::npos)
            toPos = text.find(" TO ");
        if(toPos == string::npos)
        {
            cout << "Invalid syntax." << endl;
        }
        else
        {
            string oldName = text.substr(0, toPos);
            string newName = text.substr(toPos + 4);
            renameFile(oldName, newName);
        }
    }
	}
    else if(command.rfind("delete ",0)==0 || command.rfind("DELETE ",0)==0 || command.rfind("Delete ",0)==0)
{
    string text = command.substr(7);
    if(text.find(" from ") != string::npos)
    {
        size_t pos = text.find(" from ");
        string file = text.substr(0, pos);
        string folder = text.substr(pos + 6);
        deleteFile(folder + "/" + file);
    }
    else if(text.rfind("from ",0)==0)
    {
        string rest = text.substr(5);
        size_t space = rest.find(' ');

        if(space == string::npos)
        {
            cout << "Invalid syntax." << endl;
        }
        else
        {
            string folder = rest.substr(0, space);
            string file = rest.substr(space + 1);
            deleteFile(folder + "/" + file);
        }
    }
    else
    {
        deleteFile(text);
    }
}
else if(command.rfind("move ",0)==0 ||
        command.rfind("Move ",0)==0 ||
        command.rfind("MOVE ",0)==0)
{
    string text = command.substr(5);
    size_t toPos = text.find(" to ");
    if(toPos == string::npos)
        toPos = text.find(" To ");
    if(toPos == string::npos)
        toPos = text.find(" TO ");
    if(toPos == string::npos)
    {
        cout << "Invalid syntax." << endl;
    }
    else
    {
        string file = text.substr(0, toPos);
        string folder = text.substr(toPos + 4);
        moveFile(folder, file);
    }
}
else if(command.rfind("copy to ",0)==0 ||
        command.rfind("Copy to ",0)==0 ||
        command.rfind("COPY to ",0)==0 ||
        command.rfind("copy To ",0)==0 ||
        command.rfind("copy TO ",0)==0 ||
        command.rfind("Copy To ",0)==0 ||
        command.rfind("COPY To ",0)==0 ||
        command.rfind("Copy TO ",0)==0 ||
        command.rfind("COPY TO ",0)==0)
{
    string text = command.substr(8);
    int space = text.find_last_of(' ');
    if(space == -1)
    {
        cout << "Invalid command" << endl;
    }
    else
    {
        string folder = text.substr(0, space);
        string file = text.substr(space + 1);
        copyFileTo(folder, file);
    }
}
else if(command.rfind("copy ",0)==0 ||
        command.rfind("Copy ",0)==0 ||
        command.rfind("COPY ",0)==0)
{
    string text = command.substr(5);
    size_t toPos = text.find(" to ");
    if(toPos == string::npos)
        toPos = text.find(" To ");
    if(toPos == string::npos)
        toPos = text.find(" TO ");
    if(toPos == string::npos)
    {
        copyFile(text);
    }
    else
    {
        string file = text.substr(0, toPos);
        string folder = text.substr(toPos + 4);
        copyFileTo(folder, file);
    }
}
	else if(command=="ls" ||
        	command=="LS" ||
        	command=="list" ||
        	command=="List" ||
        	command=="LIST" ||
        	command.rfind("ls ",0)==0 ||
        	command.rfind("LS ",0)==0 ||
        	command.rfind("list ",0)==0 ||
        	command.rfind("List ",0)==0 ||
        	command.rfind("LIST ",0)==0)
{
    listDirectory(command);
}
	else if(command.rfind("find ",0)==0 ||
        	command.rfind("Find ",0)==0 ||
        	command.rfind("FIND ",0)==0)
	{
    		findFile(command.substr(5));
	}
    else if(command=="specs" ||
            command=="Specs" ||
            command=="SPECS")
    {
        showSpecs();
    }
    else if(command=="uptime" ||
            command=="Uptime" ||
            command=="UPTIME")
    {   
        showUptime();
    }
    else if(command.rfind("info ",0)==0 || command.rfind("Info ",0)==0 || command.rfind("INFO ",0)==0)
    {
        fileInfo(command.substr(5));
    }
    else if(command=="battery" ||
            command=="Battery" ||
            command=="BATTERY")
    {
        batteryStatus();
    }
    else if (command.rfind("rename ", 0) == 0 ||
             command.rfind("Rename ", 0) == 0 ||
             command.rfind("RENAME ", 0) == 0) 
    {
        string renameArgs = command.substr(7); 
            RenameCommand(renameArgs);
    }
    else if (command.substr(0, 7) == "history") 
    {
        if (command == "history") 
        {
            myHistory.showHistory(15); 
        } 
        else if (command.length() > 8 && command[7] == ' ') 
        {
            string numberStr = command.substr(8);
            try 
            {
                int count = stoi(numberStr);
                if (count > 0) {
                    myHistory.showHistory(count);
                } else {
                    cout << "Please provide a valid number greater than 0.\n";
                }
            } 
            catch (const exception& e) 
            {
                cout << "Invalid syntax. Usage: 'history' or 'history <number>'\n";
            }
        }
    }
    else if(command == "clear" || command == "Clear" || command == "CLEAR" || command == "cls")
    {
        //Its 12:46 AM, why am I always ending up at 1 am still coding :sob:
        cout << "\033[2J\033[3J\033[H" << flush;
    }
    else if (command.rfind("findtext ", 0) == 0 || 
             command.rfind("Findtext ", 0) == 0 || 
             command.rfind("FINDTEXT ", 0) == 0)
    {
        findText(command);
    }
    else if (command == "matrix" || command == "Matrix" || command == "MATRIX") 
    {
        startMatrix(currentOsColor);
    }
    else if (command == "piano" || command == "Piano" || command == "PIANO")
    {
        runPiano();
    }
    else if(command.rfind("code ",0)==0 ||
            command.rfind("Code ",0)==0 ||
            command.rfind("CODE ",0)==0)
    {
        handleCodeCommand(command.substr(5));
    }
    else if(command.rfind("write ",0)==0 ||
            command.rfind("Write ",0)==0 ||
            command.rfind("WRITE ",0)==0)
    {
        handleWriteCommand(command.substr(6));
    }
    else if (command == "ip" || command == "IP")
    {
        showIpInfo();
    }
    else if(command=="calculator" || command=="Calculator" || command=="CALCULATOR")
    {
        handleCalculatorCommand();
    }
    else if (command == "wifi" || command == "Wifi" || command == "WIFI") {
       handleWifiCommand();
    }
    else if (command.rfind("wifi connect ", 0) == 0) {
        handleWifiConnectCommand(command.substr(13));
    }
    else if (command.find("extract") == 0 || command.find("Extract") == 0 || command.find("EXTRACT") == 0)
    {
        handleExtractCommand(command);
    }
    else if (command.find("compress") == 0 || command.find("Compress") == 0 || command.find("COMPRESS") == 0)
    {
        handleCompressCommand(command);
    }
    else if (command.rfind("tasklist", 0) == 0 || command.rfind("Tasklist", 0) == 0 || command.rfind("TASKLIST", 0) == 0)
    {
        handleTasklistCommand(command);
    }
    else
    {
        cout << "Unknown command."<< endl;
    }
  }
    }
    return 0;
}
