#include "VerySong.h"
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <cstdio>
#include <cerrno>
#include <cctype>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sound/asound.h>
using namespace std;
int soundCardNumber = -1;
int lastSoundError = 0;
struct SongMemory
{
    vector<int> motif;
    int currentNote;
    int mood;
    int repeats;
};
void setMask(struct snd_pcm_hw_params *p, int which, int bit)
{
    struct snd_mask *m = &p->masks[which - SNDRV_PCM_HW_PARAM_FIRST_MASK];
    memset(m, 0, sizeof(*m));
    m->bits[bit / 32] = 1u << (bit % 32);
}

void setNumber(struct snd_pcm_hw_params *p, int which, unsigned int value)
{
    struct snd_interval *iv = &p->intervals[which - SNDRV_PCM_HW_PARAM_FIRST_INTERVAL];
    iv->min = value;
    iv->max = value;
    iv->integer = 1;
}
bool setSound(int fd, int rate)
{
    struct snd_pcm_hw_params p;
    memset(&p, 0, sizeof(p));
    for (int i = 0; i <= SNDRV_PCM_HW_PARAM_LAST_MASK - SNDRV_PCM_HW_PARAM_FIRST_MASK; i++)
        memset(&p.masks[i], 0xff, sizeof(p.masks[i]));
    for (int i = 0; i <= SNDRV_PCM_HW_PARAM_LAST_INTERVAL - SNDRV_PCM_HW_PARAM_FIRST_INTERVAL; i++)
    {
        p.intervals[i].min = 0;
        p.intervals[i].max = 0xffffffff;
    }
    p.rmask = 0xffffffff;
    setMask(&p, SNDRV_PCM_HW_PARAM_ACCESS, SNDRV_PCM_ACCESS_RW_INTERLEAVED);
    setMask(&p, SNDRV_PCM_HW_PARAM_FORMAT, SNDRV_PCM_FORMAT_S16_LE);
    setMask(&p, SNDRV_PCM_HW_PARAM_SUBFORMAT, SNDRV_PCM_SUBFORMAT_STD);
    setNumber(&p, SNDRV_PCM_HW_PARAM_CHANNELS, 2);
    setNumber(&p, SNDRV_PCM_HW_PARAM_RATE, rate);
    if (ioctl(fd, SNDRV_PCM_IOCTL_HW_PARAMS, &p) < 0)
    {
        lastSoundError = errno;
        return false;
    }
    if (ioctl(fd, SNDRV_PCM_IOCTL_PREPARE) < 0)
    {
        lastSoundError = errno;
        return false;
    }
    return true;
}
int deviceScore(string name)
{
    for (size_t i=0;i<name.size();i++)
         name[i] = (char)tolower((unsigned char)name[i]);
    int score = 0;
    if (name.find("analog") != string::npos) score += 100;
    if (name.find("speaker") != string::npos) score += 80;
    if (name.find("headphone") != string::npos) score += 60;
    if (name.find("alc") != string::npos) score += 40;
    if (name.find("hdmi") != string::npos) score -= 1000;
    if (name.find("displayport") != string::npos) score -= 1000;
    return score;
}
int openSound(int *rate)
{
    struct Device
    {
        int card;
        int number;
        int score;
    };
    vector<Device> devices;
    ifstream file("/proc/asound/pcm");
    string line;
    while (getline(file, line))
    {
        int card, number;
        if (line.find("playback") == string::npos) continue;
        if (sscanf(line.c_str(), "%d-%d:", &card, &number) != 2) continue;
        if (soundCardNumber != -1 && card != soundCardNumber) continue;
        Device d;
        d.card = card;
        d.number = number;
        d.score = deviceScore(line);
        devices.push_back(d);
    }
    for (size_t i = 0; i < devices.size(); i++)
        for (size_t j = i + 1; j < devices.size(); j++)
            if (devices[j].score > devices[i].score)
            {
                Device temp = devices[i];
                devices[i] = devices[j];
                devices[j] = temp;
            }
    int rates[2] = { 44100, 48000 };
    for (size_t i = 0; i < devices.size(); i++)
    {
        if (devices[i].score <= -100) continue;
        char path[64];
        sprintf(path, "/dev/snd/pcmC%dD%dp", devices[i].card, devices[i].number);
        int fd = open(path, O_WRONLY);
        if (fd < 0)
        {
            if (errno != ENOENT) lastSoundError = errno;
            continue;
        }
        for (int r = 0; r < 2; r++)
            if (setSound(fd, rates[r]))
            {
                *rate = rates[r];
                return fd;
            }
        close(fd);
    }
    return -1;
}
void addTone(vector<short> &song, int rate, int frequency, double seconds)
{
    int count = (int)(seconds * rate);
    int fade = rate / 1000;
    for (int i = 0; i < count; i++)
    {
        double t = (double)i / rate;
        double volume = 0.75;
        if (i < fade) volume *= (double)i / fade;
        if (count - i <= fade) volume *= (double)(count - i) / fade;
        double sample = sin(6.283185307179586 * frequency * t) * volume;
        song.push_back((short)(sample * 32767));
    }
}
//hello world
void addSilence(vector<short> &song, int rate, double seconds)
{
    int count = (int)(seconds * rate);
    for (int i = 0; i < count; i++)
        song.push_back(0);
}
void saveWav(const char *name, const vector<short> &song, int rate)
{
    FILE *f = fopen(name,"wb");
    if (!f) return;
    int dataSize = (int)(song.size() * sizeof(short));
    int fileSize = dataSize + 36;
    int fmtSize = 16;
    short format = 1, channels = 1, align = 2, bits = 16;
    int byteRate = rate * 2;
    fwrite("RIFF", 1, 4, f);
    fwrite(&fileSize, 4, 1, f);
    fwrite("WAVEfmt ", 1, 8, f);
    fwrite(&fmtSize, 4, 1, f);
    fwrite(&format, 2, 1, f);
    fwrite(&channels, 2, 1, f);
    fwrite(&rate, 4, 1, f);
    fwrite(&byteRate, 4, 1, f);
    fwrite(&align, 2, 1, f);
    fwrite(&bits, 2, 1, f);
    fwrite("data", 1, 4, f);
    fwrite(&dataSize, 4, 1, f);
    fwrite(song.data(), sizeof(short), song.size(), f);
    fclose(f);
}
bool playSamples(int fd, const vector<short> &song)
{
    vector<short> stereo;
    stereo.reserve(song.size() * 2);
    for (size_t i = 0; i < song.size(); i++)
    {
        stereo.push_back(song[i]);
        stereo.push_back(song[i]);
    }
    int done = 0;
    int total = (int)song.size();
    int errors = 0;

    while (done < total)
    {
        struct snd_xferi x;
        memset(&x, 0, sizeof(x));
        x.buf = &stereo[done * 2];
        x.frames = total - done > 2048 ? 2048 : total - done;

        if (ioctl(fd, SNDRV_PCM_IOCTL_WRITEI_FRAMES, &x) < 0)
        {
            lastSoundError = errno;
            if (errno == EPIPE && errors < 5)
            {
                errors++;
                if (ioctl(fd, SNDRV_PCM_IOCTL_PREPARE) < 0) break;
                continue;
            }
            close(fd);
            return false;
        }
        if (x.result <= 0)
        {
            close(fd);
            return false;
        }
        done += (int)x.result;
        errors = 0;
    }
    if (done == total)
    {
        ioctl(fd, SNDRV_PCM_IOCTL_DRAIN);
        close(fd);
        return true;
    }
    close(fd);
    return false;
}

void playSong(int mode)
{
    srand((unsigned int)time(NULL));
    vector<int> scale = { 262, 294, 330, 349, 392, 440, 494, 523 };
    int chords[4][3] =
    {
        {0, 2, 4}, // C E G
        {3, 5, 0}, // F A C
        {4, 6, 1}, // G B D
        {0, 2, 4}  // C E G
    };
    float rhythm[] =
    {
        0.25, 0.25, 0.50, 0.25,
        0.25, 0.50, 0.25, 0.75
    };
    vector<int> motif;
    for (int i = 0; i < 8; i++)
    {
        int note = chords[0][rand() % 3];
        if (rand() % 100 < 40)
        {
            note += rand() % 3 - 1;
            if (note < 0) note = 0;
            if (note > 7) note = 7;
        }
        motif.push_back(note);
    }
    cout<<"Composing..."<<endl;
    int chordRepeats;
    if (mode == 0)
        chordRepeats = 2;
    else if (mode == 1)
        chordRepeats = 4;
    else
        chordRepeats = 8;
    int rate = 44100;
    int fd = openSound(&rate);
    vector<short> song;
    for (int c = 0; c < chordRepeats; c++)
    {
        int chord = c % 4;
        for (int i = 0; i < 8; i++)
        {
            int note = motif[i];
            if (rand() % 100 < 55)
                note = chords[chord][rand() % 3];
            if (rand() % 100 < 15)
            {
                note += rand() % 3 - 1;
                if (note < 0) note = 0;
                if (note > 7) note = 7;
            }

            addTone(song, rate, scale[note], rhythm[i]);
        }
    }
    int endingRepeats;
    if (mode == 0)
        endingRepeats = 1;
    else if (mode == 1)
        endingRepeats = 2;
    else
        endingRepeats = 5;
    for (int repeat = 0; repeat < endingRepeats; repeat++)
    {
        for (int i = 0; i < 8; i++)
        {
            int note = motif[i] + 2;
            if (note > 7) note = 7;
            addTone(song, rate, scale[note], rhythm[i]);
        }
        int ending[] = { 4, 2, 1, 0 };
        for (int i = 0; i < 4; i++)
            addTone(song, rate, scale[ending[i]], 0.45);
    }
    if (fd >= 0)
    {
        if (!playSamples(fd, song))
        {
            saveWav("song.wav", song, rate);
            cerr << "direct audio failed, saved it as a file song.wav instead.\n";
        }
    }
    else
    {
        saveWav("song.wav", song, rate);
        cerr << "could not open the sound device, saved it as a file song.wav instead.\n";
    }
}
