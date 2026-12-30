// BGSProcedureFollowExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"
#include "types/CompanionWarpUtil.h"

class Actor;
class BGSLoadFormBuffer;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;

class BGSProcedureFollowExecState : public BGSTypedItem<BGSProcedureFollowExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureFollowExecState();
    void Process(BGSProcessContext &, bool);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    void ProcessHigh(BGSProcessContext &, bool);
    void ProcessLow(BGSProcessContext &, bool);
    void SetTargetNotFollowingPath(bool);
    void ClearTargetNotFollowingPathData();
    bool ValidateTargetNotFollowingPathRequest(BGSProcessContext &, const bool, const Actor *, const float) const;
    void UseTargetNotFollowingPathRequest(const Actor &);
    void CheckForPlayerFollowerWarping(const Actor &, const Actor &);

    __declspec(align(4)) uint8_t hTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x8
    const IAIWorldLocation *pEndWhenFollowerAtLocation;   // 0x10
    const IAIWorldLocation *pEndWhenLeaderAtLocation;   // 0x18
    const IAIWorldLocation *pEndWhenLeaderLeavesLocation;   // 0x20
    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x28
    __declspec(align(8)) uint8_t spTargetNotFollowingPathBuildingQueue[0x8];   // BSTSmartPointer<BSActorPathingMessageQueue,BSTSmartPointerIntrusiveRefCount>, 0x30
    __declspec(align(8)) uint8_t spTargetNotFollowingPathRequest[0x8];   // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x38
    __declspec(align(8)) uint8_t spTargetNotFollowingPathNextPath[0x8];   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>, 0x40
    CompanionWarpUtil WarpUtil;   // 0x48
    float SpliceParameter;   // 0x54
    float fPursueTimer;   // 0x58
    float fFollowRadiusMin;   // 0x5c
    float fFollowRadiusMax;   // 0x60
    float fDelayUntilMove;   // 0x64
    bool bNeedLOS;   // 0x68
    bool bAccompany;   // 0x69
    bool bOnlyNeedLOS;   // 0x6a
    bool bWarnToLeave;   // 0x6b
    bool bProtectLeader;   // 0x6c
    bool TargetNotFollowingPath;   // 0x6d
};   // 0x70
