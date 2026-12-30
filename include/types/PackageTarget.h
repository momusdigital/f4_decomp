// PackageTarget: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"

class BGSKeyword;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESForm;
class TESObjectREFR;

class PackageTarget
{
public:
    int GetTargType() const;
    TESForm *GetTargObject() const;
    int GetTargObjectType() const;
    int GetTargInterruptData() const;
    int GetTargValue() const;
    BGSKeyword *GetTargLinkedRefKeyword() const;
    BGSKeyword *GetTargKeyword() const;
    void SetTargType(int);
    void SetTargReference(TESObjectREFR *);
    void SetTargObject(TESForm *);
    void SetTargObjectType(int);
    void SetTargValue(int);
    void Copy(PackageTarget *);
    bool Compare(PackageTarget *);
    void InitItem(TESForm *);
    void GetDescription(BSStringT<char,-1,DynamicMemoryManagementPol> &, TESForm *) const;
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);

    unsigned char eTargType;   // 0x0
    union
    {
        unsigned int iRefHandle;   // 0x8
        TESForm *pObject;   // 0x8
        TESForm *pRefOrObj;   // 0x8
        int eObjType;   // 0x8
        unsigned int uiAliasID;   // 0x8
        int eInterruptTarg;   // 0x8
    };
    int iValue;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetTargRefAlias() const;
    unsigned int GetTargRefCollectionAlias() const;
    void SetTargRefAlias(unsigned int);
    void SetTargRefCollectionAlias(unsigned int, int);
    void SetTargInterruptData(int);
    void SetTargLinkedRefKeyword(BGSKeyword *);
    void SetTargKeyword(BGSKeyword *);
};   // 0x18
