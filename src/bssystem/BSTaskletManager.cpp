// Functions of bssystem/BSTaskletManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include "types/BSSemaphoreBase.h"

// @f4 0x141b6c670  bssystem/BSTaskletManager.cpp:225
namespace ns_BSTaskletManagerCallback_ctor {

// src: PDB 1.10.155
struct BSCountedSemaphore : BSSemaphoreBase
{
    volatile int iCount;
    int iMaxCount;
};

// src: PDB 1.10.155
class BSTaskletManager
{
public:
    void *__vftable;
    bool bAvailable;
    bool bSignaled;
    BSCountedSemaphore InstanceSema;

    static BSTaskletManager &QInstance();
};

// src: PDB 1.10.155
class BSTaskletManagerCallback
{
public:
    enum Phase
    {
        TMCB_STARTUP = 0,
        TMCB_EXIT = 1
    };

    BSTaskletManagerCallback(Phase aePhase);

    void *__vftable;
};

extern const void *const BSTaskletManagerCallback_vftable[];   // the class vftable
extern unsigned char lambda_1472f570_operator_call_helper[];       // the image base the callback arrays are addressed from
extern int BSTaskletManager_siNumStartup;                   // src: PDB 1.10.155 BSTaskletManager::siNumStartup
extern int BSTaskletManager_siNumExit;                   // src: PDB 1.10.155 BSTaskletManager::siNumExit

// src: PC_PDB_2019 0x141b6c670
BSTaskletManagerCallback::BSTaskletManagerCallback(Phase aePhase)
{
    __vftable = (void *)BSTaskletManagerCallback_vftable;

    if (aePhase != TMCB_STARTUP)
    {
        BSCountedSemaphore &rSema = BSTaskletManager::QInstance().InstanceSema;

        if (rSema.iCount == 0)
        {
            if (BSTaskletManager_siNumExit < 16)
                *(BSTaskletManagerCallback **)(lambda_1472f570_operator_call_helper + 0x5c05f60 + BSTaskletManager_siNumExit++ * 8) = this;
        }
    }
    else
    {
        BSCountedSemaphore &rSema = BSTaskletManager::QInstance().InstanceSema;

        if (rSema.iCount == 0)
        {
            if (BSTaskletManager_siNumStartup < 16)
                *(BSTaskletManagerCallback **)(lambda_1472f570_operator_call_helper + 0x5c05ee0 + BSTaskletManager_siNumStartup++ * 8) = this;
        }
    }
}
}   // namespace ns_BSTaskletManagerCallback_ctor

// @f4 0x141b6c730  bssystem/BSTaskletManager.cpp:47
namespace ns_BSTaskletManager_dtor {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle); // src: kernel32 import

extern void* BSTaskletManager_vftable[]; // ??_7BSTaskletManager@@6B@

// src: RTTI
class BSTaskletManager
{
public:
    void BSTaskletManager_dtor(); // destructor

    void**   vtable; // 0x00
    uint64_t unk08;
    void*    event;  // 0x10
};

void BSTaskletManager::BSTaskletManager_dtor()
{
    vtable = BSTaskletManager_vftable;
    CloseHandle(event);
}
}   // namespace ns_BSTaskletManager_dtor

// @f4 0x141b6c750  bssystem/BSTaskletManager.cpp:69
struct ObjectBase
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual bool unknown020(void** value);
};

struct Object : ObjectBase
{
    uint8_t unknown008;
};

bool BSTaskletManager_CreateTaskGroup(Object* object, void** result)
{
    if (object->unknown008 != 0)
    {
        void* value;
        bool success = object->unknown020(&value);
        *result = value;
        return success;
    }
    *result = NULL;
    return false;
}

// @f4 0x141b6c800  bssystem/BSTaskletManager.cpp:144
class DispatchInterface_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_48 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_3c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

void BSTaskletManager_DestroyTaskGroup(uint64_t self, uint64_t aGroup, uint8_t abPoll)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(aGroup);
    if (!(value181 == 0)) {
        const uint64_t value331 = *reinterpret_cast<const uint64_t*>(value181);
        reinterpret_cast<DispatchInterface_24*>(value181)->Invoke();
        const uint64_t value391 = *reinterpret_cast<const uint64_t*>(aGroup);
        if (!(value391 == 0)) {
            const uint8_t value471 = *reinterpret_cast<const uint8_t*>(value391 + 0x8);
            if (!(value471 != 0)) {
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(value391);
                reinterpret_cast<DispatchInterface_3c*>(value391)->Invoke(static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(abPoll))));
            }
        }
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t value661 = *reinterpret_cast<const uint64_t*>(aGroup);
        reinterpret_cast<DispatchInterface_48*>(self)->Invoke(value661);
        *reinterpret_cast<uint64_t*>(aGroup) = 0;
    }
}

// @f4 0x141b6c870  bssystem/BSTaskletManager.cpp:181
namespace ns_BSTaskletManager_RegisterOnStartupCallback {
class BSTaskletManagerCallback;

struct BSCountedSemaphore
{
    void* semaphore;
    // SignalInstanceAvailable updates this shared count with an interlocked increment.
    volatile long count;
    int maximumCount;
    long GetCount() const { return count; }
};

class BSTaskletManager
{
public:
    virtual ~BSTaskletManager();
    static BSTaskletManager& QInstance();
    static bool RegisterOnStartupCallback(BSTaskletManagerCallback* apCallback);

private:
    bool bAvailable;
    bool bSignaled;
    BSCountedSemaphore InstanceSema;
};

extern int BSTaskletManager_siNumStartup;
extern BSTaskletManagerCallback* BSTaskletManager_spOnStartup[16];

// src: PC_PDB_2019 0x141b6c870
bool BSTaskletManager::RegisterOnStartupCallback(BSTaskletManagerCallback* apCallback)
{
    if (QInstance().InstanceSema.GetCount() == 0 && BSTaskletManager_siNumStartup < 16)
    {
        BSTaskletManager_spOnStartup[BSTaskletManager_siNumStartup++] = apCallback;
        return true;
    }
    return false;
}
}   // namespace ns_BSTaskletManager_RegisterOnStartupCallback

// @f4 0x141b6c8c0  bssystem/BSTaskletManager.cpp:198
namespace ns_BSTaskletManager_RegisterOnExitCallback {
class BSTaskletManagerCallback;

struct BSCountedSemaphore
{
    void* semaphore;
    // SignalInstanceAvailable updates this shared count with an interlocked increment.
    volatile long count;
    int maximumCount;
    long GetCount() const { return count; }
};

class BSTaskletManager
{
public:
    virtual ~BSTaskletManager();
    static BSTaskletManager& QInstance();
    static bool RegisterOnExitCallback(BSTaskletManagerCallback* apCallback);

private:
    bool bAvailable;
    bool bSignaled;
    BSCountedSemaphore InstanceSema;
};

extern int BSTaskletManager_siNumExit;
extern BSTaskletManagerCallback* BSTaskletManager_spOnExit[16];

// src: PC_PDB_2019 0x141b6c8c0
bool BSTaskletManager::RegisterOnExitCallback(BSTaskletManagerCallback* apCallback)
{
    if (QInstance().InstanceSema.GetCount() == 0 && BSTaskletManager_siNumExit < 16)
    {
        BSTaskletManager_spOnExit[BSTaskletManager_siNumExit++] = apCallback;
        return true;
    }
    return false;
}
}   // namespace ns_BSTaskletManager_RegisterOnExitCallback

// @f4 0x141b6c910  bssystem/BSTaskletManager.cpp:217
namespace ns_BSTaskletManager_SignalInstanceAvailable {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(
    void* hSemaphore, long releaseCount, long* previousCount);


struct BSCountedSemaphore : BSSemaphoreBase
{
    volatile long iCount;
    long iMaxCount;
};

struct BSTaskletGroupData;
struct BSTaskletData;

struct BSTaskletManager;
struct BSTaskletManager_vtbl
{
    void (__fastcall* dtr_BSTaskletManager)(BSTaskletManager*);
    void (__fastcall* SetTaskletThreadPriority)(BSTaskletManager*, unsigned int, int);
    void (__fastcall* ShutdownAllTasks)(BSTaskletManager*);
    bool (__fastcall* IsTaskletThread)(BSTaskletManager*, unsigned int);
    bool (__fastcall* CreateTaskGroupData)(BSTaskletManager*, BSTaskletGroupData**);
    bool (__fastcall* OpenTaskGroupData)(BSTaskletManager*, BSTaskletGroupData*);
    bool (__fastcall* AttachTaskData)(BSTaskletManager*, BSTaskletGroupData*, BSTaskletData*, bool);
    bool (__fastcall* CloseTaskGroupData)(BSTaskletManager*, BSTaskletGroupData*);
    void (__fastcall* DestroyTaskGroupData)(BSTaskletManager*, BSTaskletGroupData*);
    void (__fastcall* InstanceAvailable)(BSTaskletManager*);
};

struct BSTaskletManager
{
    BSTaskletManager_vtbl* __vftable;
    bool bAvailable;
    bool bSignaled;
    BSCountedSemaphore InstanceSema;

    void SignalInstanceAvailable();
};

// BSTaskletManager::SignalInstanceAvailable  // src: PDB 1.10.155
void BSTaskletManager::SignalInstanceAvailable()
{
    if (ReleaseSemaphore(InstanceSema.hSemaphore, 1, nullptr))
        _InterlockedIncrement(&InstanceSema.iCount);
    BSTaskletManager_vtbl* vtbl = __vftable;
    bSignaled = true;
    vtbl->InstanceAvailable(this);
}
}   // namespace ns_BSTaskletManager_SignalInstanceAvailable

// @f4 0x141b6c950  bssystem/BSTaskletManager.cpp:51
class BSTaskletManager;

void BSTaskletManager_SetTaskletThreadPriority(BSTaskletManager*)
{
}

// @f4 0x141b6c960  bssystem/BSTaskletManager.cpp:155
namespace ns_BSTaskletManager_OnStartup {
// Calls virtual slot 1 on each non-null entry of a global table
struct BSTaskletManagerCallback {
    virtual void Slot0();
    virtual void Slot1();
};

extern int BSTaskletManager_siNumStartup;
extern BSTaskletManagerCallback* BSTaskletManager_spOnStartup[];

void BSTaskletManager_OnStartup() {
    for (int i = 0; i < BSTaskletManager_siNumStartup; ++i) {
        BSTaskletManagerCallback* e = BSTaskletManager_spOnStartup[i];
        if (e) {
            e->Slot1();
        }
    }
}
}   // namespace ns_BSTaskletManager_OnStartup

// @f4 0x141b6c9b0  bssystem/BSTaskletManager.cpp:167
namespace ns_BSTaskletManager_OnExit {
extern "C" int BSTaskletManager_siNumExit;
extern "C" void* BSTaskletManager_spOnExit;

struct BSTaskletManagerCallback {
    virtual void vfunc0();
    virtual void vfunc8();
};

extern "C" void BSTaskletManager_OnExit()
{
    int count = BSTaskletManager_siNumExit;
    int i = 0;
    if (count > 0) {
        void** slot = &BSTaskletManager_spOnExit;
        do {
            BSTaskletManagerCallback* obj = static_cast<BSTaskletManagerCallback*>(*slot);
            if (obj != nullptr) {
                obj->vfunc8();
                count = BSTaskletManager_siNumExit;
            }
            ++i;
            ++slot;
        } while (i < count);
    }
}
}   // namespace ns_BSTaskletManager_OnExit

// @f4 0x141b6ca00  bssystem/BSTaskletManager.cpp:55
class BSTaskletManager;

void BSTaskletManager_InstanceAvailable(BSTaskletManager*)
{
}

// @f4 0x141b6ca10  bssystem/BSTaskletManager.cpp:40
namespace ns_BSTaskletGroupData_dtor {
// The destructor of BSTaskletGroupData: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSTaskletGroupData {
public:
    virtual ~BSTaskletGroupData();
};

BSTaskletGroupData::~BSTaskletGroupData()
{
}
}   // namespace ns_BSTaskletGroupData_dtor

// @f4 0x141b6ca30  bssystem/BSTaskletManager.cpp:43
class BSTaskletGroupData;

void BSTaskletGroupData_SetMaxConcurrent(BSTaskletGroupData*)
{
}

// @f4 0x141b6ca40  bssystem/BSTaskletManager.cpp:22
namespace ns_BSTasklet_dtor {
// src: RTTI
class BSTasklet
{
public:
    BSTasklet() {}
    virtual ~BSTasklet();

    void BSTasklet_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSTasklet::BSTasklet_dtor()
{
    this->BSTasklet::BSTasklet();
}
}   // namespace ns_BSTasklet_dtor

// @f4 0x141b6ca60  bssystem/BSTaskletManager.cpp:26
namespace ns_BSTaskletData_dtor {
// src: RTTI
class BSTaskletData
{
public:
    BSTaskletData() {}
    virtual ~BSTaskletData();

    void BSTaskletData_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSTaskletData::BSTaskletData_dtor()
{
    this->BSTaskletData::BSTaskletData();
}
}   // namespace ns_BSTaskletData_dtor

// @f4 0x141b6ca80  bssystem/BSTaskletManager.cpp:29
class BSTaskletData;

bool BSTaskletData_OnStartup(const BSTaskletData*)
{
    return true;
}

// @f4 0x141b6ca90  bssystem/BSTaskletManager.cpp:34
class BSTaskletData;

void BSTaskletData_Process(BSTaskletData*)
{
}

// @f4 0x141b6caa0  bssystem/BSTaskletManager.cpp:37
class BSTaskletData;

// src: RTTI (slot 3 of BSTaskletData's vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTaskletData_OnComplete(BSTaskletData* object)
{
}

// @f4 0x141b6cab0
namespace ns_BSTasklet_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSTasklet@@)
class BSTasklet {
public:
    virtual ~BSTasklet() {}
};

// src: RTTI (slot 0 of BSTasklet's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTasklet* object, unsigned int flags)
{
    object->BSTasklet::~BSTasklet();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTasklet_scalar_deleting_dtor

// @f4 0x141b6cb00
namespace ns_BSTaskletData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSTaskletData@@)
class BSTaskletData {
public:
    virtual ~BSTaskletData() {}
};

// src: RTTI (slot 0 of BSTaskletData's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTaskletData* object, unsigned int flags)
{
    object->BSTaskletData::~BSTaskletData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTaskletData_scalar_deleting_dtor

// @f4 0x141b6cb50
namespace ns_BSTaskletGroupData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSTaskletGroupData@@)
class BSTaskletGroupData {
public:
    virtual ~BSTaskletGroupData() {}
};

// src: RTTI (slot 0 of BSTaskletGroupData's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTaskletGroupData* object, unsigned int flags)
{
    object->BSTaskletGroupData::~BSTaskletGroupData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTaskletGroupData_scalar_deleting_dtor

// @f4 0x141b6cba0
namespace ns_BSTaskletManagerCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSTaskletManagerCallback@@)
class BSTaskletManagerCallback {
public:
    virtual ~BSTaskletManagerCallback() {}
};

// src: RTTI (slot 0 of BSTaskletManagerCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTaskletManagerCallback* object, unsigned int flags)
{
    object->BSTaskletManagerCallback::~BSTaskletManagerCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTaskletManagerCallback_scalar_deleting_dtor

// @f4 0x141b6cc70  bscore/win32/bssemaphore_win32.inl:84
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long count, long* previous);

struct BSCountedSemaphore {
    void* hSemaphore;             // 00
    volatile long count;      // 08
    void Signal();
};

// src: Windows import (ReleaseSemaphore); releases one unit of the semaphore and counts it. Name unknown.
void BSCountedSemaphore::Signal()
{
    if (ReleaseSemaphore(hSemaphore, 1, 0)) {
        _InterlockedIncrement(&count);
    }
}
