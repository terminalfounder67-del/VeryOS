#include "Tasklist.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <filesystem>
#include <algorithm>
#include <iomanip>
#include <thread>
#include <chrono>
#include <map>
#include <set>
#include <cctype>
using namespace std;
namespace fs = filesystem;
void getCoreInfo(unsigned int &physicalCores, unsigned int &logicalProcessors)
{
    logicalProcessors = thread::hardware_concurrency();
    if (logicalProcessors == 0) logicalProcessors = 1;
    set<pair<int, int>> uniqueCores;
    ifstream cpuinfo("/proc/cpuinfo");
    string line;
    int physId = 0, coreId = -1;
    while (getline(cpuinfo, line))
    {
        if (line.rfind("physical id", 0) == 0)
        {
            stringstream ss(line.substr(line.find(':') + 1));
            ss >> physId;
        }
        else if (line.rfind("core id", 0) == 0)
        {
            stringstream ss(line.substr(line.find(':') + 1));
            ss >> coreId;
            uniqueCores.insert({physId, coreId});
        }
    }
    physicalCores = uniqueCores.empty() ? logicalProcessors : (unsigned int)uniqueCores.size();
}
long getTotalCpu(long &idleOut)
{
    ifstream statFile("/proc/stat");
    string line;
    idleOut = 0;
    if (getline(statFile,line))
    {
        stringstream ss(line);
        string cpu;
        long user, nice, system, idle, iowait, irq, softirq;
        ss >> cpu >> user >> nice >> system >> idle >> iowait >> irq >> softirq;
        idleOut = idle;
        return user + nice + system + idle + iowait + irq + softirq;
    }
    return 0;
}
long getProcessTicks(const string& path,bool &ok)
{
    ok = false;
    ifstream stat(path + "/stat");
    if (!stat.is_open()) return 0;
    string line;
    if (getline(stat, line))
    {
        size_t rparen = line.find_last_of(')');
        if (rparen != string::npos)
        {
            stringstream ss(line.substr(rparen + 2));
            string dummy;
            for (int i = 0; i < 11; i++) ss >> dummy;
            long utime = 0, stime = 0;
            ss >> utime >> stime;
            ok = true;
            return utime + stime;
        }
    }
    return 0;
}
void getSystemMemory(long &totalKb,long &usedKb)
{
    totalKb = 0;
    long availKb = 0;
    ifstream mem("/proc/meminfo");
    string line;
    while (getline(mem, line))
    {
        stringstream ss(line);
        string key;
        long val;
        ss >> key >> val;
        if (key == "MemTotal:") totalKb = val;
        else if (key == "MemAvailable:") availKb = val;
    }
    usedKb = totalKb - availKb;
    if (usedKb < 0) usedKb = 0;
}
bool isKernelThread(const string& path)
{
    ifstream cmdline(path + "/cmdline");
    if (!cmdline.is_open()) return false;
    return cmdline.peek() == ifstream::traits_type::eof();
}
string getPowerUsage(double cpuPct, bool dataOk)
{
    if (!dataOk) return "N/A";
    if (cpuPct < 1.0)  return "Very Low";
    if (cpuPct < 5.0)  return "Low";
    if (cpuPct < 15.0) return "Medium";
    if (cpuPct < 40.0) return "High";
    return "Very High";
}
static string friendlyState(const string &raw)
{
    if (raw == "S") return "Sleeping";
    if (raw == "R") return "Running";
    if (raw == "Z") return "Zombie";
    if (raw == "I") return "Idle";
    if (raw == "D") return "Disk Wait";
    if (raw == "T") return "Stopped";
    if (raw == "t") return "Tracing";
    if (raw.empty()) return "N/A";
    return raw; //state code idk about
}
struct Task
{
    int pid;
    string name;
    string state;
    double cpuPct;
    long ram;
    string power;
};
void handleTasklistCommand(const string& command)
{
    stringstream ss(command);
    string cmd;
    int limit = 15;
    bool showKernelThreads = false;
    ss >> cmd;
    if (cmd != "tasklist" and cmd != "Tasklist" and cmd != "TASKLIST")
    {
        cout << "Error: Unknown command '" << cmd << "'. Did you mean 'tasklist'?\n\n";
        return;
    }
    string arg;
    if (ss >> arg)
    {
        if (arg == "all" || arg == "All" || arg == "ALL")
        {
            showKernelThreads = true;
            limit = 999999; //
        }
        else
        {
            try
            {
                limit = stoi(arg);
                if (limit <= 0) limit = 15;
            }
            catch (...)
            {
                limit = 15;
            }
        }
    }
    if (!fs::exists("/proc"))
    {
        cout << "Captain, /proc is missing. Only Linux has /proc\n";
        return;
    }

    unsigned int physicalCores, logicalProcessors;
    getCoreInfo(physicalCores, logicalProcessors);

    long idleBefore = 0;
    long sysCpuBefore = getTotalCpu(idleBefore);
    map<int, long> procTicksBefore;
    for (const auto& entry : fs::directory_iterator("/proc"))
    {
        if (!entry.is_directory()) continue;
        string name = entry.path().filename().string();
        bool isNumber = true;
        for (char c : name) if (!isdigit(c)) isNumber = false;
        if (!isNumber) continue;
        int pid = stoi(name);
        bool ok;
        procTicksBefore[pid] = getProcessTicks(entry.path().string(), ok);
    }
    this_thread::sleep_for(chrono::milliseconds(1000));
    long idleAfter = 0;
    long sysCpuAfter = getTotalCpu(idleAfter);
    long sysCpuDiff = sysCpuAfter - sysCpuBefore;
    if (sysCpuDiff == 0) sysCpuDiff = 1;
    long idleDiff = idleAfter - idleBefore;
    double overallCpuPct = ((double)(sysCpuDiff - idleDiff) / sysCpuDiff) * 100.0;
    if (overallCpuPct < 0) overallCpuPct = 0;
    if (overallCpuPct > 100) overallCpuPct = 100;
    vector<Task> myTasks;
    int kernelThreadCount = 0;
    for (const auto& entry : fs::directory_iterator("/proc"))
    {
        if (!entry.is_directory()) continue;
        string folderName = entry.path().filename().string();
        bool isNumber = true;
        for (char c : folderName) if (!isdigit(c)) isNumber = false;
        if (!isNumber) continue;
        int pid = stoi(folderName);
        string path = entry.path().string();
        if (!showKernelThreads && isKernelThread(path))
        {
            kernelThreadCount++;
            continue;
        }
        string appName = "unknown";
        ifstream comm(path + "/comm");
        if (comm.is_open()) getline(comm, appName);
        string rawState = "";
        long ramKb = -1;
        bool statusOk = false;
        ifstream status(path + "/status");
        if (status.is_open())
        {
            string line;
            while (getline(status, line))
            {
                if (line.rfind("State:", 0) == 0)
                {
                    stringstream lineSs(line);
                    string garbage;
                    lineSs >> garbage >> rawState;
                    statusOk = true;
                }
                else if (line.rfind("VmRSS:", 0) == 0)
                {
                    stringstream lineSs(line);
                    string garbage;
                    lineSs >> garbage >> ramKb;
                }
            }
            if (ramKb < 0 && statusOk) ramKb = 0;
        }
        bool ticksOk = false;
        long procTicksAfter = getProcessTicks(path, ticksOk);
        double cpuPercent = -1;
        if (ticksOk && procTicksBefore.count(pid))
        {
            long procTicksDiff = procTicksAfter - procTicksBefore[pid];
            if (procTicksDiff < 0) procTicksDiff = 0;
            cpuPercent = ((double)procTicksDiff / sysCpuDiff) * 100.0;
            if (cpuPercent < 0) cpuPercent = 0;
            if (cpuPercent > 100) cpuPercent = 100;
        }
        string state = statusOk ? friendlyState(rawState) : "N/A";
        string power = getPowerUsage(cpuPercent < 0 ? 0 : cpuPercent, statusOk);
        myTasks.push_back({pid, appName, state, cpuPercent, ramKb, power});
    }
    sort(myTasks.begin(), myTasks.end(), [](const Task& a, const Task& b)
    {
        return a.ram > b.ram;
    });
    long totalMemKb = 0, usedMemKb = 0;
    getSystemMemory(totalMemKb, usedMemKb);
    double totalMemGb = totalMemKb / 1024.0 / 1024.0;
    double usedMemGb = usedMemKb / 1024.0 / 1024.0;
    double memPct = totalMemKb > 0 ? ((double)usedMemKb / totalMemKb) * 100.0 : 0;
    cout << "\n=========== VERYOS TASK MANAGER ===========\n";
    cout << "CPU:  " << fixed << setprecision(2) << overallCpuPct << "% used across ";
    if (physicalCores != logicalProcessors)
        cout << physicalCores << " cores (" << logicalProcessors << " threads)\n";
    else
        cout << physicalCores << (physicalCores == 1 ? " core\n" : " cores\n");
    cout << "RAM:  " << fixed << setprecision(2) << usedMemGb << " GB / "
              << totalMemGb << " GB used (" << memPct << "%)\n";
    cout << "============================================\n\n";
    cout << left
              << setw(8)  << "PID"
              << setw(20) << "APP NAME"
              << setw(12) << "STATE"
              << setw(9)  << "CPU %"
              << setw(11) << "RAM (MB)"
              << setw(12) << "POWER" << "\n";
    cout << "---------------------------------------------------------------------\n";
    int printed = 0;
    for (const auto& t : myTasks)
    {
        if (printed >= limit) break;
        cout << left
                  << setw(8)  << t.pid
                  << setw(20) << (t.name.length() > 17 ? t.name.substr(0, 14) + "..." : t.name)
                  << setw(12) << t.state;
        if (t.cpuPct < 0)
            cout << setw(9) << "N/A";
        else
            cout << fixed << setprecision(2) << setw(9) << t.cpuPct;
        if (t.ram < 0)
            cout << setw(11) << "N/A";
        else
            cout << fixed << setprecision(2) << setw(11) << (t.ram / 1024.0);
        cout << setw(12) << t.power << "\n";
        printed++;
    }
    cout << "---------------------------------------------------------------------\n";
    cout << "Total tasks: " << myTasks.size() << " | Showing top " << min(limit, (int)myTasks.size());
    if (kernelThreadCount > 0)
        cout << " | (" << kernelThreadCount << " kernel threads hidden, type 'tasklist all' to see them)";
    cout << "\n\n";

    cout << defaultfloat << setprecision(6);
}
