#include "Tic.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <string>
using namespace std;
static bool checkWin(const char sq[], char mark)
{
    if (sq[1] == mark && sq[2] == mark && sq[3] == mark) return true;
    if (sq[4] == mark && sq[5] == mark && sq[6] == mark) return true;
    if (sq[7] == mark && sq[8] == mark && sq[9] == mark) return true;
    if (sq[1] == mark && sq[4] == mark && sq[7] == mark) return true;
    if (sq[2] == mark && sq[5] == mark && sq[8] == mark) return true;
    if (sq[3] == mark && sq[6] == mark && sq[9] == mark) return true;
    if (sq[1] == mark && sq[5] == mark && sq[9] == mark) return true;
    if (sq[3] == mark && sq[5] == mark && sq[7] == mark) return true;
    return false;
}
static int getGameStatus(const char sq[])
{
    if (checkWin(sq, 'X')) return 1;
    if (checkWin(sq, 'O')) return 2;
    bool full = true;
    for (int i=1; i <=9; ++i)
    {
        if (sq[i] >= '1' && sq[i] <= '9')
        {
            full = false;
            break;
        }
    }
    if (full) return -1;
    return 0;
}
static int getAIMove(char sq[], char aiMark, char playerMark, string &flavorMessage)
{
    // fart
    if (rand() % 100 < 35)
    {
        vector<int> available;
        for (int i =1; i <=9; ++i)
        {
            if (sq[i] >= '1' && sq[i] <= '9') available.push_back(i);
        }
        if (!available.empty())
        {
            flavorMessage = "AI tripped over its own code and made a random move ._. ";
            return available[rand() % available.size()];
        }
    }
    for (int i =1; i <=9; ++i)
    {
        if (sq[i] >= '1' && sq[i] <= '9')
        {
            char temp = sq[i];
            sq[i] = aiMark;
            if (checkWin(sq, aiMark))
            {
                sq[i] = temp;
                flavorMessage = "AI smells blood and goes for the throat!";
                return i;
            }
            sq[i] = temp;
        }
    }
    for (int i =1; i <=9; ++i)
    {
        if (sq[i] >= '1' && sq[i] <= '9')
        {
            char temp = sq[i];
            sq[i] = playerMark;
            if (checkWin(sq, playerMark))
            {
                sq[i] = temp;
                flavorMessage = "AI panic-blocked your winning spot.";
                return i;
            }
            sq[i] = temp;
        }
    }  
    if (sq[5] =='5')
    {
        flavorMessage = "AI aggressively claims the center.";
        return 5;
    }
    vector<int> available;
    for (int i =1; i <=9; ++i)
    {
        if (sq[i] >='1' && sq[i] <='9')
        {
            available.push_back(i);
        }
    }
    if (!available.empty())
    {
        flavorMessage = "AI made a standard move.";
        return available[rand() % available.size()];
    }
    return 0;
}
void playTicTacToe()
{
    bool playing = true; 
    srand(time(nullptr));
    while (playing) {
        char square[10] = {'o', '1', '2', '3', '4', '5', '6', '7', '8', '9'};       
        char playerMark = (rand() % 2 == 0) ? 'X' : 'O';
        char aiMark = (playerMark == 'X') ? 'O' : 'X';  
        char currentMark = 'X'; 
        int status = 0;
        string message = "Match started. Don't lose to a stupid script.";
        do {
            cout << "\033[2J\033[1;1H"; 
            cout << "========================================" << endl;
            cout << "         3x3 TIC-TAC-TOE (vs AI)        " << endl;
            cout << "========================================" << endl;
            cout << " You are: [" << playerMark << "]  |  AI is: [" << aiMark << "]" << endl << endl;
            cout << "       +-------+-------+-------+" << endl;
            cout << "       |       |       |       |" << endl;
            cout << "       |   " << square[1] << "   |   " << square[2] << "   |   " << square[3] << "   |" << endl;
            cout << "       |       |       |       |" << endl;
            cout << "       +-------+-------+-------+" << endl;
            cout << "       |       |       |       |" << endl;
            cout << "       |   " << square[4] << "   |   " << square[5] << "   |   " << square[6] << "   |" << endl;
            cout << "       |       |       |       |" << endl;
            cout << "       +-------+-------+-------+" << endl;
            cout << "       |       |       |       |" << endl;
            cout << "       |   " << square[7] << "   |   " << square[8] << "   |   " << square[9] << "   |" << endl;
            cout << "       |       |       |       |" << endl;
            cout << "       +-------+-------+-------+" << endl << endl;
            cout << " [VIBE CHECK] " << message << endl << endl;
            status = getGameStatus(square);
            if (status !=0) break;
            if (currentMark == playerMark)
            {
                string input;
                cout << "Your turn (" << playerMark << ") - Pick [1-9] or 'q' to bail: ";
                cin >> input;
                if (input =="q" || input =="Q")
                {
                    cout << "\nFine, running away. Back to VeryOS..." << endl;
                    return;
                }
                int choice = 0;
                try
                {
                    choice = stoi(input);
                } 
                catch (...)
                {
                    message = "That's not a number, bro. Try 1 through 9.";
                    continue;
                }
                if (choice >=1 && choice <=9 && square[choice] == (char)('0' + choice))
                {
                    square[choice] = playerMark;
                    message = "Nice placement at " + to_string(choice) + ".";
                    currentMark = aiMark; 
                }
                else
                {
                    message = "Spot's already taken or out of bounds. Wake up";
                }
            }
            else
            {
                cout << "AI is sweating over its keyboard..." << endl;
                string aiFlavor = "";
                int aiChoice = getAIMove(square, aiMark, playerMark, aiFlavor);
                if (aiChoice != 0)
                {
                    square[aiChoice] = aiMark;
                    message = aiFlavor;
                }
                currentMark = playerMark; 
            }
        } while (status == 0);
        cout << "\033[2J\033[1;1H"; 
        cout << "========================================" << endl;
        cout << "              MATCH OVER                " << endl;
        cout << "========================================" << endl;
        cout << " You are: [" << playerMark << "]  |  AI is: [" << aiMark << "]" << endl << endl;
        cout << "       +-------+-------+-------+" << endl;
        cout << "       |       |       |       |" << endl;
        cout << "       |   " << square[1] << "   |   " << square[2] << "   |   " << square[3] << "   |" << endl;
        cout << "       |       |       |       |" << endl;
        cout << "       +-------+-------+-------+" << endl;
        cout << "       |       |       |       |" << endl;
        cout << "       |   " << square[4] << "   |   " << square[5] << "   |   " << square[6] << "   |" << endl;
        cout << "       |       |       |       |" << endl;
        cout << "       +-------+-------+-------+" << endl;
        cout << "       |       |       |       |" << endl;
        cout << "       |   " << square[7] << "   |   " << square[8] << "   |   " << square[9] << "   |" << endl;
        cout << "       |       |       |       |" << endl;
        cout << "       +-------+-------+-------+" << endl << endl;
        if ((status == 1 && playerMark == 'X') || (status == 2 && playerMark == 'O'))
        {
            cout << " ==> YOU WON. The machine has been humbled, humans yet again defeated AI. <==\n\n";
        }
        else if ((status == 1 && aiMark == 'X') || (status == 2 && aiMark == 'O'))
        {
            cout << " ==> AI WON. Absolute bot behavior from you :/ <==\n\n";
        }
        else
        {
            cout << " ==> Yawn, a draw. Nobody wins. <==\n\n";
        }        
        char playAgain;
        cout << "Run it back? (y/n): ";
        cin >> playAgain;  
        if (playAgain =='n' || playAgain =='N')
        {
            playing = false;
        }
    }
}
