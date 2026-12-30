// HUDExplosiveAmmoCounter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/BSGFxDisplayObject.h"
#include "types/HUDComponentBase.h"

struct HUDExplosiveAmmoCounterData;

class HUDExplosiveAmmoCounter : public HUDComponentBase, public BSTEventSink<HUDExplosiveAmmoCounterData>
{
public:
    virtual ~HUDExplosiveAmmoCounter();
    virtual void UpdateDisplayObject();
    virtual int ProcessEvent(const HUDExplosiveAmmoCounterData &, BSTEventSource<HUDExplosiveAmmoCounterData> *);

    unsigned int ExplosiveCount;   // 0x100
    int ExplosiveType;   // 0x104
    bool ShowCount;   // 0x108
    BSGFxDisplayObject AvailableCount_tf;   // 0x110
    BSGFxDisplayObject TypeIcon_mc;   // 0x160
};   // 0x1b0
