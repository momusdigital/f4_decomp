// Functions of bshavok/bhkMemory in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <math.h>
#include "havok_base.h"
#include <windows.h>
#include "BSTArray.h"
#include <intrin.h>
#include "shared/DispatchObject.h"
#include "BSFixedString.h"
#include "fields/hkMemoryRouter.h"

// @f4 0x141dd62b0  bshavok/bhkMemory.cpp:72
namespace ns_bhkThreadMemoryRouter_ctor {
void hkThreadMemory_ctor(uint64_t);
void hkMemoryRouter_ctor(uint64_t);
void BSFixedString_ctor_2(uint64_t, uint64_t);
void bhkThreadMemoryRouter_Init(uint64_t);

uint32_t *
bhkThreadMemoryRouter_ctor(uint32_t *self,uint64_t arName,uint32_t auiStackSize,char abPostponeInit,
             uint32_t aeMemFlags)

{
  *self = 0;
  hkThreadMemory_ctor((uint64_t)(self + 2));
  hkMemoryRouter_ctor((uint64_t)(self + 0x70));
  self[0x90] = aeMemFlags;
  BSFixedString_ctor_2((uint64_t)(self + 0x92),(uint64_t)(arName));
  self[0x94] = auiStackSize;
  self[0x95] = 0;
  *(uint8_t *)(self + 0x96) = 0;
  if (abPostponeInit == '\0') {
    bhkThreadMemoryRouter_Init((uint64_t)(self));
  }
  return self;
}
}   // namespace ns_bhkThreadMemoryRouter_ctor

// @f4 0x141dd6350  bshavok/bhkMemory.cpp:81
namespace ns_bhkThreadMemoryRouter_dtor {
extern "C" void bhkThreadMemoryRouter_Quit(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void hkMemoryAllocator_dtor(void* self);
extern "C" void hkThreadMemory_releaseCachedMemory(void* self);
extern "C" void* hkThreadMemory_vftable;

struct hkThreadMemory {
    uint8_t unk00[8];
    void* vtable;
    uint8_t unk10[0x1b0];
    uint64_t unk1c0[17];
    uint8_t unk248[8];
};

extern "C" void bhkThreadMemoryRouter_dtor(hkThreadMemory* self)
{
    bhkThreadMemoryRouter_Quit(self);
    BSFixedString_dtor(&self->unk248);
    hkMemoryAllocator_dtor(&self->unk1c0);
    self->vtable = &hkThreadMemory_vftable;
    hkThreadMemory_releaseCachedMemory(&self->vtable);
    hkMemoryAllocator_dtor(&self->vtable);
}
}   // namespace ns_bhkThreadMemoryRouter_dtor

// @f4 0x141dd63a0  bshavok/bhkMemory.cpp:89
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_bhkThreadMemoryRouter_Init {
#define HK_DISABLE_MATH_CONSTRUCTORS

class BSFixedString
{
public:
    const char* QString() const;
    operator const char*() const { return QString(); }

    void* pData;
};

class hkMemorySystem
{
public:
    enum FlagBits
    {
        FLAG_PERSISTENT = 1,
        FLAG_TEMPORARY = 2
    };

    static hkMemorySystem& getInstance();

    virtual ~hkMemorySystem();
    virtual hkMemoryRouter* mainInit(void* a, void* b);
    virtual hkResult mainQuit(hkFlags<FlagBits, int> aFlags) = 0;
    virtual void threadInit(hkMemoryRouter& r, const char* name, hkFlags<FlagBits, int> f);
    virtual void threadQuit(hkMemoryRouter& r, hkFlags<FlagBits, int> f);
};

namespace hkBaseSystem
{
    hkResult initThread(hkMemoryRouter* memoryRouter);
}

class hkThreadMemory
{
public:
    char m_pad[0x1b8];
};

class bhkMemoryRouterAccess : public hkMemoryRouter
{
public:
    void setUserData(void* p) { m_userData = p; }
};

class bhkThreadMemoryRouter
{
public:
    void Init();

    void* m_refCount;
    hkThreadMemory ThreadMemory;
    hkMemoryRouter Router;
    hkMemorySystem::FlagBits eMemFlags;
    BSFixedString Name;
    unsigned int uiStackSize;
    unsigned int iThreadID;
    bool bInit;
};

extern unsigned int uibhkSystemMainThreadInitCalled;
extern BSSpinLock bhkThreadMemoryRouter_LockS;

// src: PC_PDB_2019 0x141dd63a0
void bhkThreadMemoryRouter::Init()
{
    while (!uibhkSystemMainThreadInitCalled)
        Sleep(1);
    if (!bInit && !hkMemoryRouter::getInstancePtr())
    {
        bhkThreadMemoryRouter_LockS.Lock();
        if (eMemFlags & hkMemorySystem::FLAG_PERSISTENT)
            Router.setUserData(&ThreadMemory);
        hkMemorySystem& system = hkMemorySystem::getInstance();
        system.threadInit(Router, Name, eMemFlags);
        hkBaseSystem::initThread(&Router);
        bhkThreadMemoryRouter_LockS.Unlock();
        iThreadID = GetCurrentThreadId();
        bInit = true;
    }
}
}   // namespace ns_bhkThreadMemoryRouter_Init
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141dd64c0  bshavok/bhkMemory.cpp:125
namespace ns_bhkThreadMemoryRouter_Quit {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();


namespace hkBaseSystem
{
	hkResult quitThread();
}

class hkThreadMemory
{
public:
	uint64_t unk000;
	uint64_t m_memory;
	uint64_t unk010;
	uint64_t unk018;
	uint64_t unk020;
	uint64_t unk028;
	uint64_t unk030;
	uint64_t unk038;
	uint64_t unk040;
	uint64_t unk048;
	uint64_t unk050;
	uint64_t unk058;
	uint64_t unk060;
	uint64_t unk068;
	uint64_t unk070;
	uint64_t unk078;
	uint64_t unk080;
	uint64_t unk088;
	uint64_t unk090;
	uint64_t unk098;
	uint64_t unk0A0;
	uint64_t unk0A8;
	uint64_t unk0B0;
	uint64_t unk0B8;
	uint64_t unk0C0;
	uint64_t unk0C8;
	uint64_t unk0D0;
	uint64_t unk0D8;
	uint64_t unk0E0;
	uint64_t unk0E8;
	uint64_t unk0F0;
	uint64_t unk0F8;
	uint64_t unk100;
	uint64_t unk108;
	uint64_t unk110;
	uint64_t unk118;
	uint64_t unk120;
	uint64_t unk128;
	uint64_t unk130;
	uint64_t unk138;
	uint64_t unk140;
	uint64_t unk148;
	uint64_t unk150;
	uint64_t unk158;
	uint64_t unk160;
	uint64_t unk168;
	uint64_t unk170;
	uint64_t unk178;
	uint64_t unk180;
	uint64_t unk188;
	uint64_t unk190;
	uint64_t unk198;
	uint64_t unk1A0;
	uint64_t unk1A8;
	uint64_t unk1B0;
};



class hkMemorySystem
{
public:
	enum FlagBits
	{
		FLAG_PERSISTENT = 1,
		FLAG_TEMPORARY = 2
	};

	static hkMemorySystem& getInstance();

	virtual ~hkMemorySystem();
	virtual void mainInit();
	virtual void mainQuit();
	virtual void threadInit();
	virtual void threadQuit(hkMemoryRouter& arRouter, hkFlags<FlagBits, int> aFlags);
};


class bhkThreadMemoryRouter : public BSIntrusiveRefCounted
{
public:
	void Quit();

	hkThreadMemory ThreadMemory;
	hkMemoryRouter Router;
	hkMemorySystem::FlagBits eMemFlags;
	const char* Name;
	uint32_t uiStackSize;
	uint32_t iThreadID;
	bool bInit;
};

extern BSSpinLock bhkThreadMemoryRouter_LockS;

// src: PC_PDB_2019 0x141dd64c0
void bhkThreadMemoryRouter::Quit()
{
	if (bInit)
	{
		bhkThreadMemoryRouter_LockS.Lock();
		if (GetCurrentThreadId() == iThreadID)
			hkBaseSystem::quitThread();
		hkMemorySystem::getInstance().threadQuit(Router, eMemFlags);
		bhkThreadMemoryRouter_LockS.Unlock();
		bInit = false;
	}
}
}   // namespace ns_bhkThreadMemoryRouter_Quit

// @f4 0x141dd6570  bshavok/bhkMemory.cpp:52
namespace ns_bhkThreadMemoryRouter_WaitMainInit {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern int uibhkSystemMainThreadInitCalled;  // set once the worker is ready

// Waits, sleeping a millisecond at a time, until uibhkSystemMainThreadInitCalled is set.
void bhkThreadMemoryRouter_WaitMainInit()
{
    while (uibhkSystemMainThreadInitCalled == 0) {
        Sleep(1);
    }
}
}   // namespace ns_bhkThreadMemoryRouter_WaitMainInit

// @f4 0x141dd65a0  bshavok/bhkMemory.cpp:60
namespace ns_bhkThreadMemoryRouter_SetMainInit {
extern int uibhkSystemMainThreadInitCalled;

void bhkThreadMemoryRouter_SetMainInit()
{
    uibhkSystemMainThreadInitCalled = 1;
}
}   // namespace ns_bhkThreadMemoryRouter_SetMainInit

// @f4 0x141dd65c0  bshavok/bhkMemory.cpp:194
namespace ns_bhkMemoryAllocator_blockAlloc {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Allocate(void*, uint64_t, uint32_t, bool);
void MemoryManager_UpdateInitState(void*, void*);

void bhkMemoryAllocator_blockAlloc(void*, int32_t ainBytes)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Allocate(MemoryManager_Instance_cbuffer, ainBytes, 16, true);
}
}   // namespace ns_bhkMemoryAllocator_blockAlloc

// @f4 0x141dd6610  bshavok/bhkMemory.cpp:157
namespace ns_bhkMemoryAllocator_bufAlloc {
struct Arg1;

struct Arg1
{
	int u0;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned int MemoryManager_Size(void*, unsigned __int64);

unsigned __int64 bhkMemoryAllocator_bufAlloc(void*, Arg1* aiReqNumInOut)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(aiReqNumInOut->u0, 0x10, true);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned int size = MemoryManager_Size(&MemoryManager_Instance_cbuffer, r1);
	aiReqNumInOut->u0 = (unsigned int)size;
	return r1;
}
}   // namespace ns_bhkMemoryAllocator_bufAlloc

// @f4 0x141dd66a0  bshavok/bhkMemory.cpp:175
namespace ns_bhkMemoryAllocator_blockAllocBatch {
class bhkMemoryAllocator;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t alignment, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void bhkMemoryAllocator_blockAllocBatch(bhkMemoryAllocator* self, void** apPtrsOut, int aiNumPtrs, int32_t aiBlockSize)
{
    if (aiNumPtrs == 0) {
        return;
    }
    uint32_t n = aiNumPtrs;
    int64_t sz = aiBlockSize;
    do {
        --n;
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* p = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<uint64_t>(sz), 0x10U, true);
        *apPtrsOut = p;
        ++apPtrsOut;
    } while (n != 0);
}
}   // namespace ns_bhkMemoryAllocator_blockAllocBatch

// @f4 0x141dd6720  bshavok/bhkMemory.cpp:213
namespace ns_bhkMemoryAllocator_blockFree {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkMemoryAllocator_blockFree(void*, void* apPtr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, true);
}
}   // namespace ns_bhkMemoryAllocator_blockFree

// @f4 0x141dd6780  bshavok/bhkMemory.cpp:229
namespace ns_bhkMemoryAllocator_getAllocatedSize {
// Allocates a_size bytes from the pooled heap, initialising the pool on first use.

struct HeapPool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void* MemoryManager_Size(size_t a_size);
};

extern HeapPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct bhkMemoryAllocator
{
	void* bhkMemoryAllocator_getAllocatedSize(size_t a_size);
};

void* bhkMemoryAllocator::bhkMemoryAllocator_getAllocatedSize(size_t apPtr)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer.MemoryManager_Size(apPtr);
}
}   // namespace ns_bhkMemoryAllocator_getAllocatedSize

// @f4 0x141dd67c0  bshavok/bhkMemory.cpp:263
namespace ns_bhkMemorySystem_ctor {
struct bhkMemorySystem;

struct bhkThreadMemorySource
{
	char data[0xe0];
};

struct hkSolverAllocator
{
	char data[0x470];
};

struct hkThreadMemory
{
	char data[0x1c0];
};


struct FrameInfo
{
	char data[0x8];
};

struct bhkMemorySystem
{
	void** pVtable;
	char pad08[0x8];
	bhkThreadMemorySource ThreadMemorySource;
	hkSolverAllocator SolverAllocator;
	hkThreadMemory MainThreadMemory;
	hkMemoryRouter MainRouter;
	FrameInfo FrameInfoData;
};

extern void* bhkMemorySystem_vftable[];
void bhkThreadMemorySource_ctor(void*, unsigned int);
void hkSolverAllocator_ctor(void*);
void hkThreadMemory_ctor(void*);
void hkMemoryRouter_ctor(void*);
void hkMemorySystem_FrameInfo_ctor(void*, unsigned int);

bhkMemorySystem* bhkMemorySystem_ctor(bhkMemorySystem* apThis)
{
	apThis->pVtable = bhkMemorySystem_vftable;
	bhkThreadMemorySource_ctor(&apThis->ThreadMemorySource, 0x20000000);
	hkSolverAllocator_ctor(&apThis->SolverAllocator);
	hkThreadMemory_ctor(&apThis->MainThreadMemory);
	hkMemoryRouter_ctor(&apThis->MainRouter);
	hkMemorySystem_FrameInfo_ctor(&apThis->FrameInfoData, 0);
	return apThis;
}
}   // namespace ns_bhkMemorySystem_ctor

// @f4 0x141dd6830  bshavok/bhkMemory.cpp:267
namespace ns_bhkMemorySystem_dtor {
struct hkMemoryRouter
{
    ~hkMemoryRouter() throw();
    virtual void v0();
};

struct hkSolverAllocator
{
    ~hkSolverAllocator() throw();
    char data[0x560 - 0xf0];
};

struct bhkThreadMemorySource
{
    ~bhkThreadMemorySource() throw();
    char data[0xe0];
};

class hkThreadMemory : public hkMemoryRouter
{
public:
    virtual ~hkThreadMemory() throw();
    void hkThreadMemory_releaseCachedMemory() throw();
    char data[0x720 - 0x560 - 8];
};

hkThreadMemory::~hkThreadMemory() throw()
{
    hkThreadMemory_releaseCachedMemory();
}

class Base_hkMemorySystem_dtor
{
public:
    virtual ~Base_hkMemorySystem_dtor() throw();
    char pad08[8];
};

class bhkMemorySystem : public Base_hkMemorySystem_dtor
{
public:
    virtual ~bhkMemorySystem() throw();

    bhkThreadMemorySource part10;          // 0x10
    hkSolverAllocator partf0;          // 0xf0
    hkThreadMemory threadMemory;        // 0x560
    hkMemoryRouter member720;    // 0x720
};

bhkMemorySystem::~bhkMemorySystem() throw()
{
}
}   // namespace ns_bhkMemorySystem_dtor

// @f4 0x141dd68b0  bshavok/bhkMemory.cpp:273
namespace ns_bhkMemorySystem_mainInit {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(
    void* lpAddress,
    size_t dwSize,
    unsigned long flAllocationType,
    unsigned long flProtect);

extern BSFixedString AllocNameC_bhkMemory;

class hkSolverAllocator
{
public:
    void setBuffer(void* apBuffer, int aiSize);

    void* m_vtable;         // 0x00
    int m_bufferSize;       // 0x08
    int m_reserved0C;       // 0x0C
    int m_freeBytes;        // 0x10
    int m_reserved14;       // 0x14
};

class hkMemorySystem
{
public:
    enum FlagBits
    {
        FLAG_PERSISTENT = 1,
        FLAG_TEMPORARY = 2,
    };

    struct FrameInfo
    {
        int m_solverBufferSize;
    };

    virtual ~hkMemorySystem();
    virtual hkMemoryRouter* mainInit(const FrameInfo& arInfo, hkFlags<FlagBits, int> aFlags);
    virtual void mainQuit(hkFlags<FlagBits, int> aFlags);
    virtual void threadInit(hkMemoryRouter& arRouter, const char* apName, hkFlags<FlagBits, int> aFlags);
};

class bhkMemorySystem : public hkMemorySystem
{
public:
    virtual hkMemoryRouter* mainInit(const FrameInfo& arInfo, hkFlags<FlagBits, int> aFlags);

    uint8_t cThreadMemorySource[0xF0 - 0x08];       // 0x008
    hkSolverAllocator SolverAllocator;              // 0x0F0
    uint8_t cSolverTailPadding[0x560 - 0x108];      // 0x108
    uint8_t MainThreadMemory[0x720 - 0x560];        // 0x560
    hkMemoryRouter MainRouter;                      // 0x720
    FrameInfo FrameInfoData;                        // 0x7A0
};

// src: PC_PDB_2019 0x141dd68b0
hkMemoryRouter* bhkMemorySystem::mainInit(const FrameInfo& arInfo, hkFlags<FlagBits, int> aFlags)
{
    int iSize = arInfo.m_solverBufferSize;
    FrameInfoData.m_solverBufferSize = iSize;
    if (aFlags.get(FLAG_TEMPORARY))
    {
        iSize = (iSize + 0xFFFFF) & 0xFFF00000;
        if (iSize)
        {
            hkSolverAllocator* pSolver = &SolverAllocator;
            if (pSolver->m_freeBytes - pSolver->m_bufferSize == 0)
            {
                AllocNameC_bhkMemory.QString();
                void* pBuffer = VirtualAlloc(0, iSize, 0x2000, 4);
                AllocNameC_bhkMemory.QString();
                VirtualAlloc(pBuffer, iSize, 0x1000, 4);
                pSolver->setBuffer(pBuffer, iSize);
            }
        }
    }
    MainRouter.setUserData(MainThreadMemory);
    threadInit(MainRouter, "main", aFlags);
    return &MainRouter;
}
}   // namespace ns_bhkMemorySystem_mainInit

// @f4 0x141dd69b0  bshavok/bhkMemory.cpp:298
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_bhkMemorySystem_mainQuit {
#define HK_DISABLE_MATH_CONSTRUCTORS


class hkMemorySystem
{
public:
    enum FlagBits
    {
        FLAG_PERSISTENT = 1,
        FLAG_TEMPORARY = 2
    };

    virtual ~hkMemorySystem();
    virtual hkMemoryRouter* mainInit(void* a, void* b);
    virtual hkResult mainQuit(hkFlags<FlagBits, int> aFlags) = 0;
    virtual void threadInit(hkMemoryRouter& r, const char* name, hkFlags<FlagBits, int> f);
    virtual void threadQuit(hkMemoryRouter& r, hkFlags<FlagBits, int> f);

    char m_pad8[0x10 - 0x8];
};

class hkSolverAllocator
{
public:
    void setBuffer(void* apBuffer, int aiSize);
    __forceinline int getBufferSize() const { return int(m_bufferEnd - m_bufferStart); }

    void* m_vtable;
    char* m_bufferStart;
    char* m_bufferEnd;
};

class bhkMemorySystem : public hkMemorySystem
{
public:
    virtual hkResult mainQuit(hkFlags<hkMemorySystem::FlagBits, int> aFlags);

    char ThreadMemorySource[0xf0 - 0x10];
    hkSolverAllocator SolverAllocator;
    char m_pad108[0x720 - 0x108];
    hkMemoryRouter MainRouter;
};

// src: PC_PDB_2019 0x141dd69b0
hkResult bhkMemorySystem::mainQuit(hkFlags<hkMemorySystem::FlagBits, int> aFlags)
{
    threadQuit(MainRouter, aFlags);
    if (aFlags.anyIsSet(FLAG_TEMPORARY))
    {
        if (SolverAllocator.getBufferSize())
        {
            VirtualFree(SolverAllocator.m_bufferStart, 0, MEM_RELEASE);
            SolverAllocator.setBuffer(0, 0);
        }
    }
    return HK_SUCCESS;
}
}   // namespace ns_bhkMemorySystem_mainQuit
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141dd6a50  bshavok/bhkMemory.cpp:316
namespace ns_bhkMemorySystem_threadInit {
extern char tempAlloc;
void hkThreadMemory_setMemory(void* a, void* b, uint32_t n);
void hkLifoAllocator_init(void* obj, void* a, void* b, void* c);

struct Opts { uint32_t v; };
struct hkMemoryRouter {
    char pad0[0x50];
    void* m_temp;
    void* m_heap;
    void* m_debug;
    void* m_solver;
    void* m_userData;
};

struct bhkMemorySystem {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void threadInit(hkMemoryRouter& obj, void* unused, Opts o);
    char pad[0x08];
    char f10[0xe0];
    char ff0[1];
};

void bhkMemorySystem::threadInit(hkMemoryRouter& arRouter, void* unused, Opts aFlags)
{
    uint32_t flags;
    void* a = arRouter.m_userData;
    void* x = f10;
    if (a) {
        hkThreadMemory_setMemory(a, x, 8);
        x = a;
    }
    flags = aFlags.v;
    if (flags & 1) {
        arRouter.m_heap = x;
        arRouter.m_debug = x;
        arRouter.m_temp = 0;
        arRouter.m_solver = 0;
    }
    if (flags & 2) {
        hkLifoAllocator_init(&arRouter, &tempAlloc, &tempAlloc, x);
        arRouter.m_temp = &tempAlloc;
        arRouter.m_solver = ff0;
    }
}
}   // namespace ns_bhkMemorySystem_threadInit

// @f4 0x141dd6af0  bshavok/bhkMemory.cpp:359
namespace ns_bhkMemorySystem_threadQuit {


class hkMemoryRouter
{
public:
    hkLifoAllocator m_stack;
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
    hkMemoryAllocator* m_debug;
    hkMemoryAllocator* m_solver;
    void* m_userData;
    unsigned int m_refObjLocalStore;
};

namespace hkMemUtil
{
    void memSet(void* dst, int value, int size);
}

template <typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE Masked(STORAGE mask) const { return bits & mask; }

    STORAGE bits;
};

class hkMemorySystem
{
public:
    enum FlagBits
    {
        FLAG_PERSISTENT = 1,
        FLAG_TEMPORARY = 2
    };

    typedef hkFlags<FlagBits, int> Flags;

    virtual ~hkMemorySystem();
    virtual hkMemoryRouter* mainInit(const void* info, Flags f);
    virtual int mainQuit(Flags f);
    virtual void threadInit(hkMemoryRouter& r, const char* name, Flags f);
    virtual void threadQuit(hkMemoryRouter& r, Flags f);
    virtual int setHeapSoftLimit(int nbytes);
    virtual int getHeapSoftLimit() const;
    virtual bool solverCanAllocSingleBlock(int numBytes);
    virtual bool heapCanAllocTotal(int numBytes);
    virtual void printStatistics(void* ostr) const;
    virtual void getMemoryStatistics(void* stats);
    virtual hkMemoryAllocator* getUncachedLockedHeapAllocator();
    virtual void garbageCollectThread(hkMemoryRouter& router);
};

class bhkMemorySystem : public hkMemorySystem
{
public:
    virtual void threadQuit(hkMemoryRouter& arRouter, hkFlags<hkMemorySystem::FlagBits, int> aFlags);
};

// src: PC_PDB_2019 0x141dd6af0
void bhkMemorySystem::threadQuit(hkMemoryRouter& arRouter, hkFlags<hkMemorySystem::FlagBits, int> aFlags)
{
    // Drop the per-thread temporary and solver allocators and shut the stack down.
    if (aFlags.Masked(FLAG_TEMPORARY))
    {
        arRouter.m_solver = 0;
        arRouter.m_temp = 0;
        arRouter.m_stack.quit(0);
    }
    // Clear the whole router when the persistent allocators go away too.
    if (aFlags.Masked(FLAG_PERSISTENT))
    {
        hkMemUtil::memSet(&arRouter, 0, sizeof(hkMemoryRouter));
    }
    garbageCollectThread(arRouter);
}
}   // namespace ns_bhkMemorySystem_threadQuit

// @f4 0x141dd6b60  bshavok/bhkMemory.cpp:375
namespace ns_bhkMemorySystem_walkMemory {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct bhkMemorySystem
{
    Result bhkMemorySystem_walkMemory();
};

// Always returns 1.
Result bhkMemorySystem::bhkMemorySystem_walkMemory()
{
    return Result(1);
}
}   // namespace ns_bhkMemorySystem_walkMemory

// @f4 0x141dd6b70  bshavok/bhkMemory.cpp:380
namespace ns_bhkMemorySystem_printStatistics {
class bhkMemorySystem;

// src: RTTI (slot 9 of bhkMemorySystem's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkMemorySystem_printStatistics(bhkMemorySystem* object)
{
}
}   // namespace ns_bhkMemorySystem_printStatistics

// @f4 0x141dd6b80  bshavok/bhkMemory.cpp:384
class bhkMemorySystem;

// src: RTTI (slot 10 of bhkMemorySystem's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkMemorySystem_getMemoryStatistics(bhkMemorySystem* object)
{
}

// @f4 0x141dd6b90  bshavok/bhkMemory.cpp:390
namespace ns_bhkMemorySystem_getUncachedLockedHeapAllocator {
class hkMemoryAllocator;
class bhkMemorySystem;
// lea rax, [rcx + 0x10]. // src: reasoned name

void* bhkMemorySystem_getUncachedLockedHeapAllocator(bhkMemorySystem* self)
{
    return (char*)self + 0x10;
}
}   // namespace ns_bhkMemorySystem_getUncachedLockedHeapAllocator

// @f4 0x141dd6ba0  bshavok/bhkMemory.cpp:396
namespace ns_bhkMemorySystem_solverCanAllocSingleBlock {
struct bhkMemorySystem;

struct bhkMemorySystem
{
    uint8_t pad0[0xf0];
    unsigned char mf0; // +0xf0
};

void hkSolverAllocator_canAllocSingleBlock(void*);

void bhkMemorySystem_solverCanAllocSingleBlock(bhkMemorySystem* apArg1)
{
    hkSolverAllocator_canAllocSingleBlock(&apArg1->mf0);
}
}   // namespace ns_bhkMemorySystem_solverCanAllocSingleBlock

// @f4 0x141dd6bc0  bshavok/bhkMemory.cpp:402
namespace ns_bhkMemorySystem_heapCanAllocTotal {
class bhkMemorySystem;

bool bhkMemorySystem_heapCanAllocTotal(const bhkMemorySystem*)
{
    return true;
}
}   // namespace ns_bhkMemorySystem_heapCanAllocTotal

// @f4 0x141dd6bd0  bshavok/bhkMemory.cpp:408
namespace ns_bhkMemorySystem_garbageCollectThread {
class bhkMemorySystem;

struct hkThreadMemory {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Run();
};

// src: RTTI (slot 12 of bhkMemorySystem's vtable); the function's name is not known. Forwards the call to the
// thirteenth virtual function of the context's object at +0x70, when there is one.
void bhkMemorySystem_garbageCollectThread(bhkMemorySystem* object, const char* arRouter)
{
    hkThreadMemory* target = *reinterpret_cast<hkThreadMemory* const*>(arRouter + 0x70);
    if (target) {
        target->Run();
    }
}
}   // namespace ns_bhkMemorySystem_garbageCollectThread

// @f4 0x141dd6bf0  bshavok/bhkMemory.cpp:417
namespace ns_bhkMemorySystem_garbageCollectShared {
struct bhkMemorySystem;

struct bhkMemorySystem
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void bhkThreadMemorySource_AttemptMergeAndDecommit(void*);

void bhkMemorySystem_garbageCollectShared(bhkMemorySystem* apArg1)
{
    bhkThreadMemorySource_AttemptMergeAndDecommit(&apArg1->m10);
}
}   // namespace ns_bhkMemorySystem_garbageCollectShared

// @f4 0x141dd6c00  bshavok/bhkMemory.cpp:28
namespace ns_bhkLifoAllocator_ctor {
extern const char bhkLifoAllocator_vftable[];

DispatchObject* bhkLifoAllocator_ctor(DispatchObject* self)
{
    self->dispatch = bhkLifoAllocator_vftable;
    return self;
}
}   // namespace ns_bhkLifoAllocator_ctor

// @f4 0x141dd6c10
extern const char hkMemorySystem_vftable[];

DispatchObject* hkMemorySystem_ctor(DispatchObject* self)
{
    self->dispatch = hkMemorySystem_vftable;
    return self;
}

// @f4 0x141dd6c20  bshavok/bhkMemory.cpp:29
namespace ns_bhkLifoAllocator_dtor {
extern const char bhkLifoAllocator_vftable[];
void hkMemoryAllocator_dtor(DispatchObject* self);

void bhkLifoAllocator_dtor(DispatchObject* self)
{
    self->dispatch = bhkLifoAllocator_vftable;
    hkMemoryAllocator_dtor(self);
}
}   // namespace ns_bhkLifoAllocator_dtor

// @f4 0x141dd6c30  Havok/common/base/memory/allocator/thread/hkThreadMemory.h:83
namespace ns_hkThreadMemory_dtor {
extern void* hkThreadMemory_vftable[];
void hkThreadMemory_releaseCachedMemory(void* apThis);
void hkMemoryAllocator_dtor(void* apThis);

void hkThreadMemory_dtor(void** apThis)
{
	*apThis = hkThreadMemory_vftable;
	hkThreadMemory_releaseCachedMemory(apThis);
	hkMemoryAllocator_dtor(apThis);
}
}   // namespace ns_hkThreadMemory_dtor

// @f4 0x141dd6c70
namespace ns_bhkLifoAllocator_scalar_deleting_dtor {
extern void* bhkLifoAllocator_vftable[];
void hkMemoryAllocator_dtor(void* apThis);

void** bhkLifoAllocator_scalar_deleting_dtor(void** apThis)
{
	*apThis = bhkLifoAllocator_vftable;
	hkMemoryAllocator_dtor(apThis);
	return apThis;
}
}   // namespace ns_bhkLifoAllocator_scalar_deleting_dtor

// @f4 0x141dd6ca0
void bhkMemorySystem_dtor(void* apThis);

void* bhkMemorySystem_scalar_deleting_dtor(void* apThis)
{
	bhkMemorySystem_dtor(apThis);
	return apThis;
}

// @f4 0x141dd6cc0
namespace ns_hkThreadMemory_scalar_deleting_dtor {
struct hkThreadMemory;

struct hkThreadMemory
{
    void* m0; // +0x0
};

extern unsigned char hkThreadMemory_vftable[];
void hkMemoryAllocator_dtor(void*);
void hkThreadMemory_releaseCachedMemory(hkThreadMemory*);

void* hkThreadMemory_scalar_deleting_dtor(hkThreadMemory* apArg1)
{
    apArg1->m0 = hkThreadMemory_vftable;
    hkThreadMemory_releaseCachedMemory(apArg1);
    hkMemoryAllocator_dtor(apArg1);
    return apArg1;
}
}   // namespace ns_hkThreadMemory_scalar_deleting_dtor

// @f4 0x141dd6cf0  bshavok/bhkMemory.cpp:32
namespace ns_bhkLifoAllocator_blockAlloc {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void ScrapHeap_Allocate(void*, uint64_t, uint32_t);

void bhkLifoAllocator_blockAlloc(void*, int32_t ainBytes)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), ainBytes, 16);
}
}   // namespace ns_bhkLifoAllocator_blockAlloc

// @f4 0x141dd6d40  bshavok/bhkMemory.cpp:34
namespace ns_bhkLifoAllocator_blockFree {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class bhkLifoAllocator {
public:
    void blockFree(void* block, int32_t blockSize);
};

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

// src: RTTI and modding community, BlockFree.
void bhkLifoAllocator::blockFree(void* p, int32_t)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, p);
}
}   // namespace ns_bhkLifoAllocator_blockFree

// @f4 0x141dd6da0  bshavok/bhkMemory.cpp:38
namespace ns_bhkLifoAllocator_getAllocatedSize {
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" int32_t MemoryManager_Instance_uiinitFence;

extern "C" void bhkLifoAllocator_getAllocatedSize(void* self, void* apPtr)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void** vtable = *reinterpret_cast<void***>(heap);
    typedef void (*Func)(void*, void*);
    Func func = reinterpret_cast<Func>(vtable[1]);
    func(heap, apPtr);
}
}   // namespace ns_bhkLifoAllocator_getAllocatedSize

// @f4 0x141dd6e00  bshavok/bhkMemory.cpp:36
// Does nothing (an empty override or callback).
void bhkLifoAllocator_getMemoryStatistics()
{
}

// @f4 0x141dd6e10  Havok/common/base/memory/router/hkMemoryRouter.h:111
// mov rax, qword ptr [rcx + 0x70]. // src: reasoned name

void* hkMemoryRouter_getUserData(void* self, void* a2)
{
    return *(void* *)&((fields::hkMemoryRouter *)self)->m_userData;
}

// @f4 0x141dd6e20  Havok/common/base/memory/router/hkMemoryRouter.h:103
// mov qword ptr [rcx + 0x60], rdx. // src: reasoned name

void hkMemoryRouter_setDebug(void* self, void* a, void* a3, void* a4)
{
    *(void* *)&((fields::hkMemoryRouter *)self)->m_debug = a;
}

// @f4 0x141dd6e30  Havok/common/base/memory/router/hkMemoryRouter.h:98
// mov qword ptr [rcx + 0x58], rdx. // src: reasoned name

void hkMemoryRouter_setHeap(void* self, void* a, void* a3, void* a4)
{
    *(void* *)&((fields::hkMemoryRouter *)self)->m_heap = a;
}

// @f4 0x141dd6e40  Havok/common/base/memory/router/hkMemoryRouter.h:108
// mov qword ptr [rcx + 0x68], rdx. // src: reasoned name

void hkMemoryRouter_setSolver(void* self, void* a, void* a3, void* a4)
{
    *(void* *)&((fields::hkMemoryRouter *)self)->m_solver = a;
}

// @f4 0x141dd6e50  Havok/common/base/memory/router/hkMemoryRouter.h:93
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    void* unk50;
};

void hkMemoryRouter_setTemp(C* self, void* value)
{
    self->unk50 = value;
}

// @f4 0x141dd6e60  Havok/common/base/memory/router/hkMemoryRouter.h:117
namespace ns_hkMemoryRouter_setUserData {
struct hkMemoryRouter {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    void* m_userData;
    void setUserData(void* value);
};

void hkMemoryRouter::setUserData(void* p)
{
    m_userData = p;
}
}   // namespace ns_hkMemoryRouter_setUserData

// @f4 0x142af9330  bshavok/bhkMemory.cpp:16
extern uint32_t bhkThreadMemoryRouter_LockS_uiLockCount;

// Static initialiser: clears the value.
void init_bhkThreadMemoryRouter_LockS()
{
    bhkThreadMemoryRouter_LockS_uiLockCount = 0;
}

// @f4 0x142af9340  bshavok/bhkMemory.cpp:22
class BSFixedString;

extern BSFixedString AllocNameC_bhkMemory;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_AllocNameC_bhkMemory();

// src: The initializer's string literal supplies the name.
void InitializeBhkMemorySystemFixedString()
{
    BSFixedString_ctor_char(&AllocNameC_bhkMemory, "bhkMemorySystem");
    atexit_atonexit(atexit_AllocNameC_bhkMemory);
}

// @f4 0x142af9370  bshavok/bhkMemory.cpp:49
namespace ns_init_tempAlloc {
void atexit_tempAlloc();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_tempAlloc()
{
    atexit_atonexit(atexit_tempAlloc);
}
}   // namespace ns_init_tempAlloc

// @f4 0x142c008f0
namespace ns_atexit_AllocNameC_bhkMemory {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllocNameC_bhkMemory;
void BSFixedString_dtor(void *object);

void atexit_AllocNameC_bhkMemory() { BSFixedString_dtor(&AllocNameC_bhkMemory); }
}   // namespace ns_atexit_AllocNameC_bhkMemory

// @f4 0x142c00900
namespace ns_atexit_tempAlloc {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char bhkLifoAllocator_vftable[];
extern void* tempAlloc;
void hkMemoryAllocator_dtor(void*);

void atexit_tempAlloc()
{
    tempAlloc = bhkLifoAllocator_vftable;
    hkMemoryAllocator_dtor(&tempAlloc);
}
}   // namespace ns_atexit_tempAlloc
