#ifndef HISTORY_H
#define HISTORY_H
#include <string>
#include <vector>
class CommandHistory{
private:
    std::vector<std::string> historyList;
public:
    void addCommand(const std::string& cmd);
    void showHistory(int limit) const;
};
#endif
