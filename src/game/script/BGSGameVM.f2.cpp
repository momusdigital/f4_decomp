// Functions of game/script/BGSGameVM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>
#include "shared/BSPrecisionTimer.h"

// @f4 0x141372150  game/script/BGSGameVM.cpp:1083
// src: PC_PDB_2019


struct IVirtualMachine {
    virtual void VFunc0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update(float rem); // +0x18
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct StatsEvent {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
    uint32_t e;
};

extern "C" float fVMUpdateBudgetMS_uValue_str;
extern "C" float real_3f666666;
extern "C" float BSPrecisionTimer_fFrequencyMS;
extern "C" float BSPrecisionTimer_fFrequencyMSRecip;
extern "C" float real_3dcccccd;

extern "C" void* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
extern "C" void* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
extern "C" void* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;

extern "C" void GameScript_TimerEventHandler_Update(void* mgr, uint32_t& out);
extern "C" void GameScript_LOSEventHandler_Update(void* mgr, uint32_t& out);
extern "C" void GameScript_DistanceEventHandler_Update(void* mgr, uint32_t& out);
extern "C" void BSTEventSource_GameScript_StatsEvent_Notify(void* src, const StatsEvent& ev);
extern "C" void GameScript_HandlePolicy_UpdatePersistence(void* policy);
extern "C" void GameVM_HandleOverflows(void* vm);

struct GameVM {
    uint8_t unk00[0x58];
    uint8_t statsSource[0x58];           // +0x58
    IVirtualMachine* pImpl;              // +0xb0
    uint8_t unkB8[0x29];
    bool kLoggerFlag_e1;                 // +0xe1
    uint8_t unkE2[0x0a];
    uint32_t kLoggerCount_ec;            // +0xec
    uint8_t unkF0[0xf0];
    uint8_t kHandlePolicy[0x08];         // +0x1e0
    BSSpinLock kHandleLock;              // +0x1e8
    uint8_t unk1f0[0x0c];
    uint32_t handleCountA;               // +0x1fc
    uint32_t handleCountB;               // +0x200
    uint8_t unk204[0x3f4];
    BSSpinLock kFreezeLock;              // +0x5f8
    bool bFrozen;                        // +0x600
    uint8_t unk601[0x17];
    bool bUpdateHasBeenRun;              // +0x618
    uint8_t unk619[0x816f];
    BSSpinLock unk8788Lock;              // +0x8788
    uint8_t unk8790[0x10];
    uint32_t unk87a0Flags;               // +0x87a0

    void HandleOverflows();
    void Update(float dt);
};

void GameVM::Update(float dt) {
    bUpdateHasBeenRun = true;
    if (dt <= 0.0f) {
        dt = real_3f666666 * fVMUpdateBudgetMS_uValue_str;
    }
    int64_t startTime = BSPrecisionTimer::GetTimer();
    int64_t maxCycles = static_cast<int64_t>(BSPrecisionTimer_fFrequencyMS * dt);
    bool frozen;
    {
        LockGuard guard(&kFreezeLock);
        frozen = bFrozen;
    }
    if (!frozen) {
        uint32_t c0 = 0;
        uint32_t uilosCount = 0;
        uint32_t uidistanceCount = 0;
        GameScript_TimerEventHandler_Update(BSTSingletonSDMBase_pinstanceS_TimerEventHandler, c0);
        GameScript_LOSEventHandler_Update(BSTSingletonSDMBase_pinstanceS_LOSEventHandler, uilosCount);
        GameScript_DistanceEventHandler_Update(BSTSingletonSDMBase_pinstanceS_DistanceEventHandler, uidistanceCount);
        uint32_t e = kLoggerCount_ec;
        uint32_t d;
        {
            LockGuard guard(&kHandleLock);
            d = handleCountA - handleCountB;
        }
        StatsEvent ev;
        ev.a = c0;
        ev.b = uilosCount;
        ev.c = uidistanceCount;
        ev.d = d;
        ev.e = e;
        BSTEventSource_GameScript_StatsEvent_Notify(statsSource, ev);
        {
            LockGuard guard(&unk8788Lock);
            if (kLoggerFlag_e1) {
                unk87a0Flags |= 8u;
            } else {
                unk87a0Flags &= ~8u;
            }
        }
    }
    if (pImpl) {
        int64_t remCycles = (maxCycles + startTime) - BSPrecisionTimer::GetTimer();
        float rem = static_cast<float>(remCycles) * BSPrecisionTimer_fFrequencyMSRecip * real_3f666666;
        if (rem <= real_3dcccccd) {
            rem = real_3dcccccd;
        }
        pImpl->Update(rem);
    }
    if (!frozen) {
        GameScript_HandlePolicy_UpdatePersistence(kHandlePolicy);
        GameVM_HandleOverflows(this);
    }
}
