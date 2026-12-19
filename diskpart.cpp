#include "diskpart.h"
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cstdio>
#include <array>
#include <iomanip>
#include <set>
using namespace std;

DiskPartManager::DiskPartManager() {
}

// Helper to rip exact values out of lsblk output
static std::string getKey(const std::string& line, const std::string& key) {
    std::string search = key + "=\"";
    size_t pos = line.find(search);
    if (pos == std::string::npos) return "";
    pos += search.length();
    size_t end = line.find("\"", pos);
    if (end == std::string::npos) return "";
    return line.substr(pos, end - pos);
}

void DiskPartManager::listDisks() {
    physicalDisks.clear();

    // -b for exact bytes, -P so empty columns don't break the scanner
    FILE* pipe = popen("lsblk -b -P -e 7,11 -o TYPE,NAME,SIZE,FSAVAIL,FSTYPE", "r");
    if (!pipe) {
        std::cout << "  Error: couldn't run lsblk. Are we on a potato?\n";
        return;
    }

    std::array<char, 512> buffer;
    int diskId = 0;

    long long currentDiskBytes = 0;
    long long totalPartBytes = 0;
    long long totalFreeBytes = 0;
    bool hiddenSpace = false;
    std::set<std::string> formats;

    while (fgets(buffer.data(), buffer.size(), pipe) != nullptr) {
        std::string line = buffer.data();

        std::string type = getKey(line, "TYPE");
        std::string name = getKey(line, "NAME");
        std::string sizeStr = getKey(line, "SIZE");
        std::string availStr = getKey(line, "FSAVAIL");
        std::string fsStr = getKey(line, "FSTYPE");

        if (type == "disk") {
            // Process the previous disk before moving to the next one
            if (!physicalDisks.empty()) {
                // Add any raw, unallocated space on the physical drive
                long long unallocated = currentDiskBytes - totalPartBytes;
                if (unallocated > 0) totalFreeBytes += unallocated;

                std::string finalFree = std::to_string(totalFreeBytes / 1024 / 1024 / 1024) + " GB";
                if (hiddenSpace) finalFree += "*"; 
                physicalDisks.back().freeSpace = finalFree;

                // Format the File System string so it doesn't look like garbage
                std::string combinedFs = "";
                for (const auto& f : formats) {
                    if (!combinedFs.empty()) combinedFs += "/";
                    combinedFs += f;
                }
                if (formats.size() > 1) combinedFs = "Mixed (" + combinedFs + ")";
                if (combinedFs.empty()) combinedFs = "RAW";
                
                physicalDisks.back().fileSystem = combinedFs;
            }

            // Reset all counters for the new physical disk
            currentDiskBytes = sizeStr.empty() ? 0 : std::stoll(sizeStr);
            totalPartBytes = 0;
            totalFreeBytes = 0;
            hiddenSpace = false;
            formats.clear();

            std::string diskSizeGB = std::to_string(currentDiskBytes / 1024 / 1024 / 1024) + " GB";
            physicalDisks.push_back({diskId, name, diskSizeGB, "0 GB", ""});
            diskId++;
        } 
        else if (type == "part" && !physicalDisks.empty()) {
            long long partBytes = sizeStr.empty() ? 0 : std::stoll(sizeStr);
            totalPartBytes += partBytes;

            if (!fsStr.empty()) {
                formats.insert(fsStr);
                
                // COMBINED FREE SPACE LOGIC:
                if (availStr.empty()) {
                    // If a partition has a format but no free space is reported, 
                    // the OS locked it out (unmounted). Flag it.
                    hiddenSpace = true; 
                } else {
                    // Add the free space from INSIDE the partition to the grand total
                    totalFreeBytes += std::stoll(availStr);
                }
            }
        }
    }

    // Process the final disk in the loop
    if (!physicalDisks.empty()) {
        long long unallocated = currentDiskBytes - totalPartBytes;
        if (unallocated > 0) totalFreeBytes += unallocated;

        std::string finalFree = std::to_string(totalFreeBytes / 1024 / 1024 / 1024) + " GB";
        if (hiddenSpace) finalFree += "*";
        physicalDisks.back().freeSpace = finalFree;

        std::string combinedFs = "";
        for (const auto& f : formats) {
            if (!combinedFs.empty()) combinedFs += "/";
            combinedFs += f;
        }
        if (formats.size() > 1) combinedFs = "Mixed (" + combinedFs + ")";
        if (combinedFs.empty()) combinedFs = "RAW";
        
        physicalDisks.back().fileSystem = combinedFs;
    }

    pclose(pipe);

    std::cout << "\n";
    std::cout << "  Disk ###  Name          Size        Free        FS\n";
    std::cout << "  --------  ------------  ----------  ----------  ----------------------\n";

    if (physicalDisks.empty()) {
        std::cout << "  Bro... no disks found at all. Are we running on RAM?\n";
        return;
    }

    for (const auto& d : physicalDisks) {
        std::cout << "  Disk " << d.id << "    " 
                  << std::left << std::setw(14) << d.name 
                  << std::left << std::setw(12) << d.size 
                  << std::left << std::setw(12) << d.freeSpace 
                  << std::left << d.fileSystem << "\n";
    }
    
    std::cout << "\n  * Note: If Free space has a '*', it means a partition (like Windows)\n";
    std::cout << "    is unmounted. The OS locked us out, so we couldn't add its free space.\n\n";
}

void DiskPartManager::startMode() {
    std::cout << "\n=========================================\n";
    std::cout << " VeryOS DiskPart v-caca (Real Hardware Edition)\n";
    std::cout << " Type 'help' to get started.\n";
    std::cout << "=========================================\n\n";

    std::string input;
    while (true) {
        std::cout << "DISKPART> ";
        std::getline(std::cin, input);
        
        std::transform(input.begin(), input.end(), input.begin(), ::tolower);

        std::stringstream ss(input);
        std::string command;
        ss >> command;

        if (command.empty()) {
            continue;
        }

        if (command == "exit") {
            std::cout << "Exiting DiskPart... back to the terminal.\n";
            break;
        }
        else if (command == "help") {
            std::cout << "\n======== DISKPART HELP ========\n";
            std::cout << "help         - shows this garbage menu\n";
            std::cout << "list disks   - shows actual hardware drives from your pc\n";
            std::cout << "exit         - get out of here\n";
            std::cout << "===============================\n";
        }
        else if (command == "list") {
            std::string subCommand;
            ss >> subCommand;
            if (subCommand == "disks" || subCommand == "disk") {
                listDisks();
            } else {
                std::cout << "Unknown command: list " << subCommand << ". Did you mean 'list disks'?\n";
            }
        }
        else {
            std::cout << "Unknown command: " << command << ". Type 'help' if you are lost.\n";
        }
    }
}
