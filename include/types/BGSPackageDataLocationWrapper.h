// BGSPackageDataLocationWrapper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IPackageDataAIWorldLocationHandle.h"

class BGSLoadFormBuffer;
class BGSPackageDataValidationContext;
class IAIWorldLocation;
class IPackageData;
class TESFile;
class TESForm;

class BSFixedString;
class BGSPackageDataLocationWrapper : public IPackageDataAIWorldLocationHandle
{
public:
    virtual ~BGSPackageDataLocationWrapper();
    virtual void InitItem(TESForm *);
    virtual void Load(TESFile *);
    virtual bool Compare(const IPackageData *) const;
    virtual bool Validate(BGSPackageDataValidationContext &) const;
    virtual void InitLoadGame(BGSLoadFormBuffer *);

    const IAIWorldLocation *pLocation;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QTypeS();
};   // 0x18
