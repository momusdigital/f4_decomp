// ExtraTextDisplayData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/BSFixedStringCS.h"

class BGSLoadFormBuffer;
class BGSMessage;
class BGSSaveFormBuffer;
class BSFixedString;
class BSFixedStringCS;
class TESBoundObject;
class TESForm;
class TESQuest;

class ExtraTextDisplayData : public BSExtraData
{
public:
    virtual ~ExtraTextDisplayData();
    static void ParseDisplayName(BSStringT<char,-1,DynamicMemoryManagementPol> &, const BGSMessage &, const TESBoundObject *, const TESQuest *, unsigned int);
    const BSFixedStringCS &GetDisplayName(TESBoundObject *);
    void ReplaceTagsInString(BSStringT<char,-1,DynamicMemoryManagementPol> &) const;
    void SetTextPair(const BSFixedString &, TESForm *);
    const TESForm *GetTextPairValue(const BSFixedString &) const;
    void LoadGame(BGSLoadFormBuffer *);
    void SaveGame(BGSSaveFormBuffer *);
    void StripCustomNameSuffix();

    BSFixedStringCS DisplayName;   // 0x18
    BGSMessage *pDisplayNameText;   // 0x20
    TESQuest *pOwnerQuest;   // 0x28
    unsigned int uiOwnerInstance;   // 0x30
    void *pTextPairA;   // BSTArray<BSTTuple<BSFixedString,TESForm *>,BSTArrayHeapAllocator> *, 0x38
    unsigned short usCustomNameLength;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetCustomName(ExtraTextDisplayData &);
    void SetCustomName(const char *);
    bool QCanHaveCustomName() const;
    void BuildDisplayName(BSStringT<char,-1,DynamicMemoryManagementPol> &, TESBoundObject *) const;
};   // 0x48
