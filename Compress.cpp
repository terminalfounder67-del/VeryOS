#include "Compress.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <filesystem>
#include <cstring>
#include <algorithm>
using namespace std;
namespace fs = filesystem;
static string toLower(string str)
{
    for (char &c : str) c = tolower(c);
    return str;
}
// dude, why is oil so expensive
static void writeTarHeader(ofstream& tar, const string& relPath, size_t fileSize, bool isDir)
{
    char header[512];
    memset(header, 0, 512);
    strncpy(header, relPath.c_str(), 99);
    snprintf(header + 100, 8, "%07o", isDir ? 0777 : 0666);
    snprintf(header + 108, 8, "%07o", 0);
    snprintf(header + 116, 8, "%07o", 0);
    snprintf(header + 124, 12, "%011zo", isDir ? (size_t)0 : fileSize);
    snprintf(header + 136, 12, "%011o", 0);
    header[156] = isDir ? '5' : '0';
    memcpy(header + 257, "ustar", 5);
    header[263] = '0';
    header[264] = '0';
    memset(header + 148, ' ', 8);
    unsigned int checksum = 0;
    for (int i = 0; i < 512; ++i)
{
        checksum += (unsigned char)header[i];
    }
    snprintf(header + 148, 7, "%06o", checksum);
    header[154] = '\0';
    header[155] = ' ';
    
    tar.write(header, 512);
}
static void packItem(ofstream& tar, const fs::path& sourcePath, const fs::path& baseParent)
{
    fs::path absSource = fs::absolute(sourcePath);
    fs::path absBase = fs::absolute(baseParent);
    string relPath = fs::relative(absSource, absBase).string();
    replace(relPath.begin(), relPath.end(), '\\', '/');
    if (fs::is_directory(absSource)) {
        if (relPath.back() != '/') relPath += '/';
        writeTarHeader(tar, relPath, 0, true);
        for (const auto& entry : fs::directory_iterator(absSource))
    {
            packItem(tar, entry.path(), baseParent);
        }
    } else if (fs::is_regular_file(absSource)) {
        size_t fileSize = fs::file_size(absSource);
        writeTarHeader(tar, relPath, fileSize, false);
        ifstream inFile(absSource, ios::binary);
        char buffer[512];
        while (inFile.read(buffer, 512) || inFile.gcount() > 0)
    {
            streamsize bytesRead = inFile.gcount();
            tar.write(buffer, bytesRead);
            if (bytesRead < 512) {
                char zeroPadding[512] = {0};
                tar.write(zeroPadding, 512 - bytesRead);
            }
        }
        cout << "  [+] Packed: " << relPath << "\n";
    }
}
void handleCompressCommand(const string& command)
    {
    stringstream ss(command);
    string word;
    vector<string> args;
    while (ss >> word) args.push_back(word);
    if (args.size() < 2) {
        cout << "Usage: compress <file/folder> [to] [destination_path/archive_name]\n";
        return;
    }
    string sourceStr = args[1];
    string destStr = ".";
    if (args.size() == 3) {
        destStr = args[2];
    } else if (args.size() >= 4 && toLower(args[2]) == "to")
    {
        destStr = args[3];
    }
    fs::path sourcePath(sourceStr);
    if (!fs::exists(sourcePath)) {
        cout << "Error: '" << sourceStr << "' doesn't exist, can't compress phantom files lol\n";
        return;
    }
    string archiveName = sourcePath.filename().string();
    if (archiveName.find('.') != string::npos)
    {
        archiveName = archiveName.substr(0, archiveName.find_last_of('.'));
    }
    fs::path targetPath(destStr);
    if (fs::is_directory(targetPath) || destStr == ".")
    {
        targetPath /= (archiveName + ".tar");
    } else if (toLower(targetPath.string()).find(".tar") == string::npos &&
               toLower(targetPath.string()).find(".zip") == string::npos)
    {
        targetPath += ".tar";
    }
    if (targetPath.has_parent_path())
    {
        fs::create_directories(targetPath.parent_path());
    }
    cout << "Compressing " << sourceStr << " natively into " << targetPath.string() << "...\n";
    ofstream tar(targetPath, ios::binary);
    if (!tar) {
        cout << "Error: Could not create output archive file.\n";
        return;
    }
    fs::path absSource = fs::absolute(sourcePath);
    packItem(tar, absSource, absSource.parent_path());
    char endMarker[1024] = {0};
    tar.write(endMarker, 1024);
    cout << "\nSuccess! Compressed to: " << targetPath.string() << "\n";
}
