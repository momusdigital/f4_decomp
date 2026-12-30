#pragma once
#include "f4_common.h"

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};
