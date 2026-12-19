#include "ip.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cstring>
#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #include <iphlpapi.h>
    #pragma comment(lib, "ws2_32.lib")
    #pragma comment(lib, "iphlpapi.lib")
    typedef int socklen_t;
#else
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <netdb.h>
    #include <ifaddrs.h>
    #include <unistd.h>
    #define closesocket close
#endif
using namespace std;
void wakeUpSockets()
{
#ifdef _WIN32
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif
}
void killSockets()
{
#ifdef _WIN32
    WSACleanup();
#endif
}
string getNativeCardName()
{
#ifdef _WIN32
    PIP_ADAPTER_INFO pAdapterInfo = (IP_ADAPTER_INFO *) malloc(sizeof(IP_ADAPTER_INFO));
    ULONG ulOutBufLen = sizeof(IP_ADAPTER_INFO);
    if (GetAdaptersInfo(pAdapterInfo, &ulOutBufLen) == ERROR_BUFFER_OVERFLOW)
    {
        free(pAdapterInfo);
        pAdapterInfo = (IP_ADAPTER_INFO *) malloc(ulOutBufLen);
    }
    if (GetAdaptersInfo(pAdapterInfo, &ulOutBufLen) == NO_ERROR)
    {
        PIP_ADAPTER_INFO pAdapter = pAdapterInfo;
        while (pAdapter)
        {
            string name = pAdapter->Description;
            free(pAdapterInfo);
            return name;
        }
    }
    if (pAdapterInfo) free(pAdapterInfo);
    return "N/A";
#else
    struct ifaddrs *ifaddr, *ifa;
    string cardName = "N/A";
    if (getifaddrs(&ifaddr) == 0)
    {
        for (ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next)
        {
            if (ifa->ifa_addr && ifa->ifa_addr->sa_family == AF_INET)
            {
                string name = ifa->ifa_name;
                if (name != "lo")
                {
                    cardName = name;
                    break;
                }
            }
        }
        freeifaddrs(ifaddr);
    }
    return cardName;
#endif
}
string getNativeRouterIp()
{
#ifdef _WIN32
    PIP_ADAPTER_INFO pAdapterInfo = (IP_ADAPTER_INFO *) malloc(sizeof(IP_ADAPTER_INFO));
    ULONG ulOutBufLen = sizeof(IP_ADAPTER_INFO);
    if (GetAdaptersInfo(pAdapterInfo, &ulOutBufLen) == ERROR_BUFFER_OVERFLOW)
    {
        free(pAdapterInfo);
        pAdapterInfo = (IP_ADAPTER_INFO *) malloc(ulOutBufLen);
    }
    if (GetAdaptersInfo(pAdapterInfo, &ulOutBufLen) == NO_ERROR)
    {
        PIP_ADAPTER_INFO pAdapter = pAdapterInfo;
        while (pAdapter)
        {
            string gw = pAdapter->GatewayList.IpAddress.String;
            if (!gw.empty() && gw != "0.0.0.0")
            {
                free(pAdapterInfo);
                return gw;
            }
            pAdapter = pAdapter->Next;
        }
    }
    if (pAdapterInfo) free(pAdapterInfo);
    return "N/A";
#else
    ifstream routeFile("/proc/net/route");
    if (!routeFile.is_open()) return "N/A";
    string line;
    getline(routeFile, line);
    while (getline(routeFile, line))
    {
        stringstream ss(line);
        string iface, destination, gatewayHex;
        ss >> iface >> destination >> gatewayHex;
        if (destination == "00000000")
        {
            unsigned int gwAddr;
            stringstream hexStream;
            hexStream << hex << gatewayHex;
            hexStream >> gwAddr;
            struct in_addr addr;
            addr.s_addr = gwAddr;
            return string(inet_ntoa(addr));
        }
    }
    return "N/A";
#endif
}
string getSigmaLocalIp()
{
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) return "127.0.0.1";
    struct sockaddr_in serv{};
    serv.sin_family = AF_INET;
    serv.sin_port = htons(53);
    inet_pton(AF_INET, "8.8.8.8", &serv.sin_addr);
    connect(sock, (const struct sockaddr*)&serv, sizeof(serv));
    struct sockaddr_in name{};
    socklen_t namelen = sizeof(name);
    getsockname(sock, (struct sockaddr*)&name, &namelen);
    char buffer[100];
    inet_ntop(AF_INET, &name.sin_addr, buffer, sizeof(buffer));
    closesocket(sock);
    return string(buffer);
}
string stealPublicIp(bool useIpv6)
{
    int af_type = useIpv6 ? AF_INET6 : AF_INET;
    int sock = socket(af_type, SOCK_STREAM, 0);
    if (sock < 0) return "";
    struct timeval tv;
    tv.tv_sec = 2; tv.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv, sizeof(tv));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&tv, sizeof(tv));
    struct addrinfo hints{}, *res = nullptr;
    hints.ai_family = af_type;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo("ifconfig.me", "80", &hints, &res) != 0 || !res)
    {
        closesocket(sock);
        return "";
    }
    if (connect(sock, res->ai_addr, res->ai_addrlen) < 0)
    {
        freeaddrinfo(res);
        closesocket(sock);
        return "";
    }
    freeaddrinfo(res);
    string request = "GET /ip HTTP/1.1\r\nHost: ifconfig.me\r\nUser-Agent: curl/7.81.0\r\nAccept: */*\r\nConnection: close\r\n\r\n";
    send(sock, request.c_str(), request.length(), 0);
    char buf[1024];
    string response = "";
    int bytes = 0;
    while ((bytes = recv(sock, buf, sizeof(buf) - 1, 0)) > 0)
    {
        buf[bytes] = '\0';
        response += buf;
    }
    closesocket(sock);
    size_t bodyPos = response.find("\r\n\r\n");
    if (bodyPos != string::npos)
    {
        string ip = response.substr(bodyPos + 4);
        while (!ip.empty() && (ip.back() == '\r' || ip.back() == '\n' || ip.back() == ' ')) 
        {
            ip.pop_back();
        }
        while (!ip.empty() && (ip.front() == '\r' || ip.front() == '\n' || ip.front() == ' '))
        {
            ip.erase(0, 1);
        }
        return ip;
    }
    return "";
}
bool checkOnlineStatus()
{
    int sock = socket(AF_INET,SOCK_STREAM,0);
    if (sock < 0) return false;
    struct sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(53); 
    inet_pton(AF_INET, "1.1.1.1", &addr.sin_addr);
    bool online = (connect(sock, (struct sockaddr*)&addr, sizeof(addr)) == 0);
    closesocket(sock);
    return online;
}
void showIpInfo() 
{
    wakeUpSockets();
    cout << "\n==== VERYOS NETWORK DOXER 67000 ====" << endl;
    string localIp = getSigmaLocalIp();
    cout << "Local IP:    " << localIp << endl;
    string card = getNativeCardName();
    cout << "Card:        " << card << endl;
    string routerIp = getNativeRouterIp();
    cout << "Router IP:   " << routerIp << endl;
    cout << "Stealing public IPs... " << flush;
    string publicIp4 = stealPublicIp(false);
    string publicIp6 = stealPublicIp(true);
    cout << "\rPublic IPv4:  ";
    if (publicIp4.empty())
    {
        cout << "No connection / Firewalled (Womp womp :P)" << endl;
    }
    else
     {
        cout << publicIp4 << " (Doxxed!)" << endl;
    }
    cout << "Public IPv6:  ";
    if (publicIp6.empty())
    {
        cout << "No connection / Firewalled (Womp womp :P)" << endl;
    }
    else
    {
        cout << publicIp6 << " (Doxxed!)" << endl;
    }
    bool isOnline = checkOnlineStatus();
    cout << "Status:     " << (isOnline ? "Online!" : "Offline") << endl;
    cout << "=====================================\n" << endl;
    killSockets();
}
