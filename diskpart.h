#pragma once
#include <iostream>
#include <string>
#include <vector>
struct RealDisk {
    int id;
    std::string name;
    std::string size;
    std::string freeSpace;
    std::string fileSystem;
};

class DiskPartManager {
private:
    std::vector<RealDisk> physicalDisks;
    void listDisks();

public:
    DiskPartManager();
    void startMode();
};
