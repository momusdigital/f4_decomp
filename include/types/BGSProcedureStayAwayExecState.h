// BGSProcedureStayAwayExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BSPathingAvoidNodeArray;
class CustomActorPackageData;

class BGSProcedureStayAwayExecState : public BGSTypedItem<BGSProcedureStayAwayExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureStayAwayExecState();
    void ProcessHigh(BGSProcessContext &);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    BSPathingAvoidNodeArray *CreateAvoidNodeArray();

    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x8
    float fStayAwayDist;   // 0x10
    float fDestinationRadius;   // 0x14
    float fAvoidNodeRadius;   // 0x18
    __declspec(align(8)) uint8_t AvoidRefsA[0x18];   // BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocato, 0x20
    bool bQuiet;   // 0x38
    bool bFaceTarget;   // 0x39
};   // 0x40
