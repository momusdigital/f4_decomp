// BGSProcessContext: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Actor;
class BGSPackageDataList;
class IProcedureTreeExecState;
class TESQuest;

class ActorPackage;
class IVisitProcedures;
class BGSProcessContext
{
public:
    IProcedureTreeExecState &QExecState() const;
    Actor &QActor() const;
    TESQuest *QQuest() const;
    BGSPackageDataList &QPackageData();
    const BGSPackageDataList &QPackageData() const;
    float QSeconds() const;
    void SetNodeSucceeded();
    void SetNodeFailed();

    __declspec(align(8)) uint8_t rParams[0x8];   // BGSProcessParams &, 0x0
    __declspec(align(8)) uint8_t rExecState[0x8];   // IProcedureTreeExecState &, 0x8
    bool bNodeDone;   // 0x10
    bool bNodeSucceeded;   // 0x11
    bool bSuccessCompletesPackage;   // 0x12

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QIsNodeDone() const;
    bool QNodeSucceeded() const;
    bool QNodeFailed() const;
    ActorPackage &QActorPackage();
    const ActorPackage &QActorPackage() const;
    IVisitProcedures &QVisitor() const;
    bool QLoadIntoFurniture() const;
    void SetPackageDone(bool);
    void SetContinueProcessing(bool);
    void SetProcedureControlsSpeedAtPathEnd();
};   // 0x18
