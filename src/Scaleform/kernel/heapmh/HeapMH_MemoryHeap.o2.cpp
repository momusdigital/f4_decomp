// Functions of Scaleform/kernel/heapmh/HeapMH_MemoryHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/_RTL_CRITICAL_SECTION.h"

// @f4 0x14203a520  Scaleform/kernel/heapmh/HeapMH_MemoryHeap.cpp:234
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(struct _RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct _RTL_CRITICAL_SECTION* lpCriticalSection);


namespace Scaleform
{
// Scaleform's critical-section lock and its scoped locker.
class Lock
{
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* plock)
        {
            pLock = plock;
            pLock->DoLock();
        }
        ~Locker() { pLock->Unlock(); }
    };

private:
    _RTL_CRITICAL_SECTION cs;
};

namespace HeapMH
{
class AllocEngineMH
{
public:
    void SetLimitHandler(void* handler) { *(void**)(this + 0x248) = handler; }   // pLimHandler at +0x248
};
}

class MemoryHeap
{
public:
    struct LimitHandler;

    virtual void SetLimitHandler(LimitHandler* handler);
};

// src: PC_PDB_2019 (HeapLock at +0x98, pEngine at +0xc8)
class MemoryHeapMH : public MemoryHeap
{
public:
    virtual void SetLimitHandler(LimitHandler* handler);

private:
    Lock& GetHeapLock() { return *(Lock*)((char*)this + 0x98); }
    HeapMH::AllocEngineMH* GetEngine() const { return *(HeapMH::AllocEngineMH* const*)((const char*)this + 0xc8); }
};

// src: PC_PDB_2019 0x14203a520
void MemoryHeapMH::SetLimitHandler(LimitHandler* handler)
{
    Lock::Locker lock(&GetHeapLock());
    GetEngine()->SetLimitHandler(handler);
}
}
