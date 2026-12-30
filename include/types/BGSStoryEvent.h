// BGSStoryEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSKeyword;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class TESForm;

class BGSLocation;
class BGSStoryEvent
{
public:
    TESForm *QForm(unsigned int) const;
    unsigned int QValue(unsigned int) const;
    BGSKeyword *QKeyword(unsigned int) const;
    TESForm *QBaseForm(unsigned int) const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    unsigned int uiID;   // 0x0
    unsigned int uiIndex;   // 0x4
    unsigned __int64 MemberArray[6];   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    BGSLocation *QLocation(unsigned int) const;
    unsigned int QEventIndex() const;
    unsigned int QEventID() const;
    unsigned int AssignNextID();
    bool CheckMemberType(unsigned int, int) const;
};   // 0x38
