// BGSProcessParams: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Actor;
class BGSPackageDataList;
class TESQuest;

class ActorPackage;
class IVisitProcedures;
class BGSProcessParams
{
public:
    Actor &QActor() const;
    BGSPackageDataList &QPackageData();
    const BGSPackageDataList &QPackageData() const;
    float QSeconds() const;

    __declspec(align(8)) uint8_t rProcessingActor[0x8];   // Actor &, 0x0
    TESQuest *pQuest;   // 0x8
    __declspec(align(8)) uint8_t PackageData[0x8];   // BGSPackageDataList &, 0x10
    __declspec(align(8)) uint8_t rActorPackage[0x8];   // ActorPackage &, 0x18
    __declspec(align(8)) uint8_t rVisitor[0x8];   // IVisitProcedures &, 0x20
    float fSeconds;   // 0x28
    int eProcessLevel;   // 0x2c
    bool bPackageDone;   // 0x30
    bool bEvaluateConditions;   // 0x31
    bool bContinueProcessing;   // 0x32
    bool bProcedureControlsSpeedAtPathEnd;   // 0x33
    bool bLoadIntoFurniture;   // 0x34

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    ActorPackage &QActorPackage();
    const ActorPackage &QActorPackage() const;
    IVisitProcedures &QVisitor() const;
    bool QLoadIntoFurniture() const;
    void SetPackageDone(bool);
    void SetContinueProcessing(bool);
    void SetProcedureControlsSpeedAtPathEnd();
};   // 0x38
