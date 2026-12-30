// PathingRequestFlyAction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/PathingRequestFly.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class TESIdleForm;

class PathingRequestFlyAction : public PathingRequestFly
{
public:
    virtual ~PathingRequestFlyAction();
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);

    int eActionType;   // 0x160
    __declspec(align(4)) uint8_t hTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x164
    NiPoint3 TargetLocation;   // 0x168
    const TESIdleForm *pFormEntry;   // 0x178
    const TESIdleForm *pFormAction;   // 0x180
    const TESIdleForm *pFormActionFailed;   // 0x188
    bool bDisableCollisionChecks;   // 0x190
    unsigned int uiTargetCollisionGroup;   // 0x194

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
    void SetActionType(int);
    const TESIdleForm *QEntryIdle() const;
    const TESIdleForm *QActionIdle() const;
    const TESIdleForm *QActionFailedIdle() const;
    void SetDisableCollisionChecks(bool);
    unsigned int QTargetCollisionGroup() const;
};   // 0x198
