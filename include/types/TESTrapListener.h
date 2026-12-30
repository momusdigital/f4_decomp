// TESTrapListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSZoneTargetListener.h"
#include "types/bhkTrapListener.h"

class TESObjectREFR;
class hknpBSWorld;
struct hknpBodyId;
struct hknpCollisionResult;

class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener
{
public:
    virtual ~TESTrapListener();
    static TESTrapListener *GetListener(TESObjectREFR *);
    static bool CheckTargetValid(TESObjectREFR *, TESObjectREFR *);
    void ForceUpdateAll();
    virtual void Update(float);
    static void Revert();
    virtual bool contactPointAddedCallback(const hknpCollisionResult &);
    virtual bool contactPointRemovedCallback(const hknpCollisionResult &);
    virtual void onBodyRemovedSignalImpl(hknpBSWorld *, hknpBodyId);
    virtual void onBodyAddedSignalImpl(hknpBSWorld *, hknpBodyId);

    bool bForceUpdateAll;   // 0x20
};   // 0x28
