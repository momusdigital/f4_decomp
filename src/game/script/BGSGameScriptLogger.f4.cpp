// Functions of game/script/BGSGameScriptLogger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x14131bd70  bsmain/BSLog.h:43
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}


struct LockGuard {
    __forceinline explicit LockGuard(BSSpinLock* lock) : lock(lock) {
        BSSpinLock_Lock(lock, 0);
    }
    __forceinline ~LockGuard() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct EventRegistry {
    bool BSLog_FlushBufferToFile(uint32_t id, bool enable);
    bool BSLog_FlushBuffer(uint32_t id, bool enable);

    uint8_t unk00[0x18];
    BSSpinLock lock;
};

// Locked wrapper around the registration update.
bool EventRegistry::BSLog_FlushBuffer(uint32_t id, bool enable) {
    LockGuard guard(&lock);
    return BSLog_FlushBufferToFile(id, enable);
}

// @f4 0x142ad3380  game/script/BGSGameScriptLogger.cpp:12
namespace ns_init_bVMEnableLogging {
// src: PC_PDB_2019 0x142ad3380: bVMEnableLogging. One definition, two functions: its dynamic initializer 0x142ad3380 and its atexit
// destructor 0x142bf7430.
SettingT<INISettingCollection> bVMEnableLogging("bEnableLogging:Papyrus", false);
}   // namespace ns_init_bVMEnableLogging

// @f4 0x142bf7430
// src: PC_PDB_2019 0x142ad3380: bVMEnableLogging. One definition, two functions: its dynamic initializer 0x142ad3380 and its atexit
// destructor 0x142bf7430.
SettingT<INISettingCollection> bVMEnableLogging("bEnableLogging:Papyrus", false);
