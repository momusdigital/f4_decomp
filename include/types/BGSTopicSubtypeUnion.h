// BGSTopicSubtypeUnion: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESObjectREFR;
class TESTopicInfo;

class BGSTopicSubtypeUnion
{
public:
    // src: PC_PDB_2019
    enum TOPIC_MODE
    {
        TOPIC_MODE_SPECIFIC,
        TOPIC_MODE_GENERAL,
    };

    TESTopicInfo *GetTopicInfo(TESObjectREFR *, TESObjectREFR *, bool &) const;
    bool Compare(const BGSTopicSubtypeUnion *) const;
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);

    int eMode;   // 0x0
    union
    {
        int eGeneralTopicSubtype;   // 0x4
        unsigned int uiSpecificTopicID;   // 0x4
    };
};   // 0x8
