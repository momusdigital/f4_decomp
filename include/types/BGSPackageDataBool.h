// BGSPackageDataBool: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSNamedPackageData.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/IPackageData.h"

class BGSLoadFormBuffer;
class BGSPackageDataValidationContext;
class BGSSaveFormBuffer;
class BSFixedString;
class IPackageData;
class TESFile;
class TESForm;

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData>
{
public:
    virtual ~BGSPackageDataBool();
    virtual void GetDescription(BSStringT<char,-1,DynamicMemoryManagementPol> &, TESForm *) const;
    virtual bool Compare(const IPackageData *) const;
    virtual void Load(TESFile *);
    virtual bool Validate(BGSPackageDataValidationContext &) const;
    virtual const BSFixedString &QType() const;
    void SetData(bool);
    bool QData() const;
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void InitLoadGame(BGSLoadFormBuffer *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QTypeS();
};   // 0x10
