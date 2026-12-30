// BGSLoadGameSubBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSSaveLoadBuffer.h"

class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class TESForm;

class BGSSaveFormBuffer;
class BGSLoadGameSubBuffer
{
public:
    void DeleteBuffer();
    void LoadCharController(TESForm *);
    void SaveAnimation(TESForm *);
    void SaveHavokData(TESForm *);
    void SaveGame(BGSSaveGameBuffer *);
    void LoadGame(BGSLoadGameBuffer *);
    void CreateLoadFormData(BGSLoadFormBuffer &, TESForm *);

    BGSSaveLoadBuffer Buffer;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadAnimation(TESForm *);
    void LoadHavokData(TESForm *);
    void CopyBuffer(BGSSaveFormBuffer *);
};   // 0x8
