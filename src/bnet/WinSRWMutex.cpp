// Functions of bnet/WinSRWMutex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <string.h>
#include <windows.h>
#include <Windows.h>
#include <memory>
#include <new>
#include <intrin.h>

// @f4 0x142649ad0
namespace ns_bnet_impl_WinSRWMutex_ctor {
// Reference: saved FNV lock-initialization wrapper. Target IAT proves InitializeSRWLock, distinct from reference critical-section initialization.
struct Lock {SRWLOCK value;Lock* bnet_impl_WinSRWMutex_ctor();};
Lock* Lock::bnet_impl_WinSRWMutex_ctor(){InitializeSRWLock(&value);return this;}
}   // namespace ns_bnet_impl_WinSRWMutex_ctor

// @f4 0x142649af0
namespace ns_bnet_impl_WinSRWMutex_lock {
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* lock);

// src: reasoned tail-call wrapper for AcquireSRWLockExclusive
void __cdecl AcquireSrwLockThunk(void* lock)
{
    AcquireSRWLockExclusive(lock);
}
}   // namespace ns_bnet_impl_WinSRWMutex_lock

// @f4 0x142649b00
namespace ns_bnet_impl_WinSRWMutex_lock_shared {
extern void (*imp_AcquireSRWLockShared)(void);

void bnet_impl_WinSRWMutex_lock_shared(void)
{
    imp_AcquireSRWLockShared();
    return;
}
}   // namespace ns_bnet_impl_WinSRWMutex_lock_shared

// @f4 0x142649b10
namespace ns_bnet_impl_WinSRWMutex_try_lock {
bool bnet_impl_WinSRWMutex_try_lock(void* lock)
{
    return TryAcquireSRWLockExclusive((PSRWLOCK)lock) != 0;
}
}   // namespace ns_bnet_impl_WinSRWMutex_try_lock

// @f4 0x142649b30
namespace ns_bnet_impl_WinSRWMutex_try_lock_shared {
extern "C" __declspec(dllimport) unsigned char __stdcall TryAcquireSRWLockShared(void* lock); // src: kernel32 import

// Reasoned: tries to take a shared (read) lock.
bool bnet_impl_WinSRWMutex_try_lock_shared(void* lock)
{
    return TryAcquireSRWLockShared(lock) != 0;
}
}   // namespace ns_bnet_impl_WinSRWMutex_try_lock_shared

// @f4 0x142649b50
namespace ns_bnet_impl_WinSRWMutex_unlock {
extern void (*imp_ReleaseSRWLockExclusive)(void);

void bnet_impl_WinSRWMutex_unlock(void)
{
    imp_ReleaseSRWLockExclusive();
    return;
}
}   // namespace ns_bnet_impl_WinSRWMutex_unlock

// @f4 0x142649b60
namespace ns_bnet_impl_WinSRWMutex_unlock_shared {
extern void (*imp_ReleaseSRWLockShared)(void);

void bnet_impl_WinSRWMutex_unlock_shared(void)
{
    imp_ReleaseSRWLockShared();
    return;
}
}   // namespace ns_bnet_impl_WinSRWMutex_unlock_shared
