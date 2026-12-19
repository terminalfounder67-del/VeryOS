#include "history.h"
#include <iostream>
#include <algorithm>
void CommandHistory::addCommand(const std::string& cmd)
{
    if (!cmd.empty())
    {
        historyList.push_back(cmd);
    }
}
void CommandHistory::showHistory(int limit) const
{
    int totalCommands = historyList.size();
    int renderCount = std::min(limit, totalCommands);
    if (renderCount == 0)
    {
        std::cout << "0 commands rendered. (History is empty!)\n";
        return;
    }
    std::cout << renderCount << " commands rendered\n";
    std::cout << "------------------------\n";
    int startIndex = totalCommands - renderCount;
    for (int i = startIndex; i < totalCommands; ++i)
    {
        std::cout << "  " << (i + 1) << "  " << historyList[i] << "\n";
    }
}
