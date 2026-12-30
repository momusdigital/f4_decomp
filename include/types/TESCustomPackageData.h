// TESCustomPackageData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSPackageDataList.h"
#include "shared/TESPackageData.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class IPackageDataAIWorldLocationHandle;
class IProcedureTreeItem;
class TESForm;
class TESObjectREFR;
class TESPackage;
class TESPackageData;

class BGSPackageDataList;
class IPackageData;
class TESCustomPackageData : public TESPackageData
{
public:
    virtual ~TESCustomPackageData();
    virtual void Copy(TESPackageData *, TESForm *);
    virtual void InitItem(TESForm *);
    const IProcedureTreeItem *GetProcedureTree() const;
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void LoadGame(BGSLoadFormBuffer *);
    void BuildKeepAnEyeOnProcedureTree();
    void InitKeepAnEyeOnPackageData(Actor *, const IPackageDataAIWorldLocationHandle *, const IPackageDataAIWorldLocationHandle *);
    void BuildWarnToLeaveProcedureTree();
    void InitWarnToLeavePackageData(Actor *, const IPackageDataAIWorldLocationHandle *);
    void BuildWaitForDialogueProcedureTree();
    void InitWaitForDialoguePackageData();
    void CreateEscortFollowerPackage(Actor &, const IPackageDataAIWorldLocationHandle *, float, float, bool, bool);
    void InitFleePackageData(TESObjectREFR *, float, float, float, bool, bool);

    BGSPackageDataList Data;   // 0x8
    IProcedureTreeItem *pProcedureTree;   // 0x20
    __declspec(align(8)) uint8_t spNameMap[0x8];   // BSTSmartPointer<BGSPackageDataNameMap,BSTSmartPointerIntrusiveRefCount>, 0x28
    TESPackage *pTemplateParent;   // 0x30
    unsigned short iVersion;   // 0x38
    bool bAlwaysRecheckConditions;   // 0x3a

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const BGSPackageDataList &QData() const;
    const TESPackage *QTemplateParent() const;
    const char *GetName(const IPackageData *) const;
    void SetName(const IPackageData *, const char *);
    bool IsVersionCurrent(unsigned int) const;
    unsigned int QVersion() const;
    void BuildFleeProcedureTree();
};   // 0x40
