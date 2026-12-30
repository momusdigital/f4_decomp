// ExtraFlags: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

class ExtraFlags : public BSExtraData
{
public:
    virtual ~ExtraFlags();
    void SetFlag(int, bool);
    bool QFlag(int) const;
    void LoadGame(BGSLoadFormBuffer *);
    void SaveGame(BGSSaveFormBuffer *);

    unsigned int uiFlags;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QAnyFlagsSet() const;
    void Copy(const ExtraFlags &);
};   // 0x20
