#include "piano.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <array>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
using namespace std;
static void enableRawMode(termios& oldSettings)
{
    tcgetattr(STDIN_FILENO, &oldSettings);
    termios raw = oldSettings;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
}
static void disableRawMode(termios& oldSettings)
{
    tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags & ~O_NONBLOCK);
}
static const int SAMPLE_RATE = 44100;
static void writeNoteWav(const string& path, double freqHz, double durationSec)
{
    int numSamples = (int)(SAMPLE_RATE * durationSec);
    int fadeSamples = (int)(SAMPLE_RATE * 0.01);
    ofstream f(path, ios::binary);
    int32_t dataSize = numSamples * 2;
    int32_t chunkSize = 36 + dataSize;
    int16_t audioFormat = 1; 
    int16_t numChannels = 1;
    int32_t sampleRate = SAMPLE_RATE;
    int32_t byteRate = SAMPLE_RATE * 2;
    int16_t blockAlign = 2;
    int16_t bitsPerSample = 16;
    f.write("RIFF", 4);
    f.write((char*)&chunkSize, 4);
    f.write("WAVE", 4);
    f.write("fmt ", 4);
    int32_t fmtSize = 16;
    f.write((char*)&fmtSize, 4);
    f.write((char*)&audioFormat, 2);
    f.write((char*)&numChannels, 2);
    f.write((char*)&sampleRate, 4);
    f.write((char*)&byteRate, 4);
    f.write((char*)&blockAlign, 2);
    f.write((char*)&bitsPerSample, 2);
    f.write("data", 4);
    f.write((char*)&dataSize, 4);
    for (int i = 0; i < numSamples; i++)
    {
        double t = (double)i / SAMPLE_RATE;
        double sample = sin(2.0 * M_PI * freqHz * t);
        double envelope = 1.0;
        if (i < fadeSamples) envelope = (double)i / fadeSamples;
        else if (i > numSamples - fadeSamples) envelope = (double)(numSamples - i) / fadeSamples;
        int16_t val = (int16_t)(sample * envelope * 12000);
        f.write((char*)&val, 2);
    }
}
static bool commandExists(const string& cmd)
{
    string check = "command -v " + cmd + " > /dev/null 2>&1";
    return system(check.c_str()) == 0;
}
struct PianoKey
{
    char key;
    string noteName;
    int midiNote;
};
static const array<PianoKey, 8> PIANO_KEYS = { {
    {'a', "C", 60}, {'s', "D", 62}, {'d', "E", 64}, {'f', "F", 65},
    {'g', "G", 67}, {'h', "A", 69}, {'j', "B", 71}, {'k', "C", 72}
} };
static double midiToFreq(int midiNote)
{
    return 440.0 * pow(2.0, (midiNote - 69) / 12.0);
}

void runPiano()
{
    string tmpDir = "/tmp/veryos_piano";
    system(("mkdir -p " + tmpDir).c_str());
    array<string, 8> notePaths;
    for (size_t i = 0; i < PIANO_KEYS.size(); i++)
    {
        notePaths[i] = tmpDir + "/note_" + PIANO_KEYS[i].key + ".wav";
        writeNoteWav(notePaths[i], midiToFreq(PIANO_KEYS[i].midiNote), 0.5);
    }
    string player;
    if (commandExists("aplay")) player = "aplay -q ";
    else if (commandExists("paplay")) player = "paplay ";
    cout << "=====================================\n";
    cout << "   VERYOS PIANO - skibidi edition\n";
    cout << "=====================================\n";
    cout << "  A    S    D    F    G    H    J    K\n";
    cout << "  C    D    E    F    G    A    B    C\n";
    cout << "=====================================\n";
    if (player.empty())
        cout << "(no aplay or paplay found, playing silent. install alsa-utils for sound)\n";
    cout << "press keys to play, q to quit\n\n";
    termios oldSettings;
    enableRawMode(oldSettings);
    bool running = true;
    while (running)
    {
        char c;
        int n = read(STDIN_FILENO, &c, 1);
        if (n <= 0)
        {
            usleep(5000);
            continue;
        }
        if (c == 'q' || c == 'Q')
        {
            running = false;
            continue;
        }
        for (size_t i= 0; i < PIANO_KEYS.size(); i++)
        {
            if (c == PIANO_KEYS[i].key)
            {
                cout << "\r" << PIANO_KEYS[i].noteName << " " << flush;
                if (!player.empty())
                    system((player + notePaths[i] + " &").c_str());
                break;
            }
        }
    }
    disableRawMode(oldSettings);
    system(("rm -rf " + tmpDir).c_str());
    cout << "\nback to the shell\n";
}
