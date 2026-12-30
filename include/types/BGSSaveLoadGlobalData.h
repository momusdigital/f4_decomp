// BGSSaveLoadGlobalData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSSaveLoadFile;

class BGSSaveLoadGlobalData
{
public:
    static unsigned int SaveGlobalDataRange(BGSSaveLoadFile *, unsigned int, unsigned int);
    static bool SaveGlobalData(unsigned int, BGSSaveLoadFile *);
    static bool SaveGlobalData(unsigned int, BGSSaveGameBuffer *);
    static bool LoadGlobalData(unsigned int, BGSSaveLoadFile *);
    static bool LoadGlobalData(unsigned int, BGSLoadGameBuffer *);
    static void LoadGlobalData(BGSSaveLoadFile *, unsigned int);
    static void InitGlobalDataRange(unsigned int, unsigned int);
    static void FinishLoadGlobalDataRange(unsigned int, unsigned int);
    static bool RevertGlobalData(unsigned int, BGSLoadGameBuffer *, bool);
    static void RevertGlobalData(bool);
    static void SaveLocationData(BGSSaveGameBuffer *);
    static void LoadGlobals(BGSLoadGameBuffer *);
    static void RevertGlobals();
    static void SaveEffects(BGSSaveGameBuffer *);
    static void RevertEffects();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void InitInitialGlobalData();
    static void InitStandardGlobalData();
    static bool InitGlobalData(unsigned int, BGSLoadGameBuffer *);
    static bool FinishLoadGlobalData(unsigned int, BGSLoadGameBuffer *);
    static void RevertGlobalDataRange(unsigned int, unsigned int, bool);
    static void LoadLocationData(BGSLoadGameBuffer *);
    static void SaveGlobals(BGSSaveGameBuffer *);
    static void LoadEffects(BGSLoadGameBuffer *);
};   // 0x1
