// LipSynchAnim: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "SEX.h"

class BSIStream;

class BSOStream;
class LipSynchAnim
{
public:
    static LipSynchAnim *LoadFromStream(BSIStream &);
    bool IsOldVersion() const;
    bool GetPhonemesForTime(float, float *, unsigned int, SEX);
    static LipSynchAnim *Scatter(const char *, unsigned int, bool, bool);
    static bool Decompress(BSIStream &, char *, unsigned int, unsigned int);
    bool Compress(char *, unsigned int &) const;

    unsigned int iNumFrames;   // 0x0
    int iStartingFrame;   // 0x4
    unsigned int uiNumPhonemeTargets;   // 0x8
    float **ppPhonemes;   // 0x10
    float **ppModifiers;   // 0x18
    float *pPhonemes;   // 0x20
    bool bHasGestures;   // 0x28
    unsigned int uiVersionNumber;   // 0x2c
    __declspec(align(8)) uint8_t VoiceData[0x18];   // BSExternalAudioIO::ExternalLoad, 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static LipSynchAnim *LoadFromFile(const char *);
    bool SaveToFile(BSOStream *, bool, unsigned int, bool) const;
    bool SaveToFile(const char *, unsigned int, bool, bool) const;
    bool Gather(char *, unsigned int, bool) const;
};   // 0x48
