// ExtraLinkedRef: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BGSKeyword;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESForm;
class TESObjectREFR;

class ExtraLinkedRef : public BSExtraData
{
public:
    virtual ~ExtraLinkedRef();
    TESObjectREFR *GetLinkedRef(BGSKeyword *, bool) const;
    bool HasLinkedRef(BGSKeyword *) const;
    void SetLinkedRef(BGSKeyword *, TESObjectREFR *, bool);
    void InitItem(TESForm *);
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);
    static bool IsTransientLinkedRefKeyword(const BGSKeyword *);

    __declspec(align(8)) uint8_t LinkedRefsA[0x20];   // BSTSmallArray<ExtraLinkedRef::LinkedRef,1>, 0x18
    bool bTransientRefs;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsEmpty() const;
};   // 0x40
