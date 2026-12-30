// PackageLocation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/IAIWorldLocationHandle.h"

class AIWorldLocationContext;
class Actor;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class IAIWorldLocation;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;

class PackageLocation : public IAIWorldLocationHandle
{
public:
    virtual ~PackageLocation();
    int GetLocType() const;
    void SetLocType(int);
    void SetRadius(unsigned int);
    TESObjectREFR *GetLocReference() const;
    TESObjectCELL *GetLocCell() const;
    TESForm *GetLocObject() const;
    int GetLocInterruptData() const;
    int GetLocObjectType() const;
    BGSKeyword *GetLocLinkedRefKeyword() const;
    void SetLocReference(TESObjectREFR *);
    void SetLocCell(TESObjectCELL *);
    void SetLocObject(TESForm *);
    void SetLocObjectType(int);
    void SetLocLinkedRefKeyword(BGSKeyword *);
    void Copy(const PackageLocation *, bool);
    bool Compare(PackageLocation *);
    void InitItem(TESForm *);
    bool IsLocationGeneric();
    bool GetIsValidLocation(TESForm *) const;
    TESObjectCELL *GetAsInteriorCell(Actor &) const;
    virtual const IAIWorldLocation *AllocateLocation(AIWorldLocationContext &) const;
    virtual bool IsRefAtLocation(AIWorldLocationContext &, TESObjectREFR *) const;
    void GetDescription(BSStringT<char,-1,DynamicMemoryManagementPol> &, TESForm *) const;
    TESObjectREFR *GetRunningPackageLocReference(Actor *);
    bool IsRefAtLocationTrigger(Actor *, TESObjectREFR *, bool &);
    bool IsAtLocation(Actor *, unsigned int);
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);
    unsigned int GetRadius() const;

    char eLocType;   // 0x8
    unsigned int iRad;   // 0xc
    unsigned int uiRefCollectionIndex;   // 0x10
    union
    {
        TESForm *pObject;   // 0x18
        int eObjType;   // 0x18
        unsigned int iRefHandle;   // 0x18
        TESObjectCELL *pCell;   // 0x18
        TESForm *pLocForm;   // 0x18
        unsigned int uiAliasID;   // 0x18
        int eInterruptLoc;   // 0x18
        unsigned char uiPackDataUID;   // 0x18
    };

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned char GetPackageTargetUID() const;
    unsigned int QRefCollectionIndex() const;
    void SetRefAlias(unsigned int);
    void SetRefCollectionAlias(unsigned int, unsigned int);
    void SetLocAlias(unsigned int);
    void SetInterruptLoc(int);
    void SetPackageTargetUID(unsigned char);
    bool IsRadiusNonZero() const;
};   // 0x20
