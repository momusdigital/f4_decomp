// AcquirePartnerLock: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CombatAutoSwapSpinlocks.h"

class Actor;
class AcquirePartnerLock : public CombatAutoSwapSpinlocks
{
public:
    bool Lock();

    __declspec(align(8)) uint8_t spActor[0x10];   // CombatHandlePtr<Actor>, 0x10
    __declspec(align(8)) uint8_t spPartner[0x10];   // CombatHandlePtr<Actor>, 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Clear();
    Actor &QActor() const;
};   // 0x30
