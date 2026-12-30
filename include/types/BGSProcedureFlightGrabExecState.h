// BGSProcedureFlightGrabExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CustomActorPackageData;

class BGSProcedureFlightGrabExecState : public BGSTypedItem<BGSProcedureFlightGrabExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureFlightGrabExecState();
    virtual void RecycleChildren();
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);

    __declspec(align(4)) uint8_t hTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x8
    __declspec(align(8)) uint8_t spPathRequest[0x8];   // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x10
    bool bInitInFlight;   // 0x18
    bool bGrabStarted;   // 0x19
};   // 0x20
