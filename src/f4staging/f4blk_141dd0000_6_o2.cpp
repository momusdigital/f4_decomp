// src/f4staging/f4blk_141dd0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x141dd60f0
namespace f4m_141dd60f0 {
class bhkBipedOrientationController;

// src: RTTI (slot 9 of bhkBipedOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dd60f0(bhkBipedOrientationController* object)
{
}
}   // namespace f4m_141dd60f0

// @f4 0x141dd6100
namespace f4m_141dd6100 {
class bhkBipedOrientationController;

bool FUN_141dd6100(const bhkBipedOrientationController*)
{
    return false;
}
}   // namespace f4m_141dd6100

// @f4 0x141dd6110
namespace f4m_141dd6110 {
struct Head_141dd6110 {
    char bytes[0x8];
};

struct Interface_141dd6110 {
    void* vtable;
};

struct Instance_141dd6110 : public Head_141dd6110, public Interface_141dd6110 {
};

extern Instance_141dd6110* DAT_1465434b0;  // the current instance

// Records the full object behind the interface pointer as the current instance (null for null) and returns the
// interface pointer.
Interface_141dd6110* FUN_141dd6110(Interface_141dd6110* object)
{
    DAT_1465434b0 = static_cast<Instance_141dd6110*>(object);
    return object;
}
}   // namespace f4m_141dd6110

// @f4 0x141dd6140
namespace f4m_141dd6140 {
struct Head_141dd6110 {
    char bytes[0x8];
};

struct Interface_141dd6110 {
    void* vtable;
};

struct Instance_141dd6110 : public Head_141dd6110, public Interface_141dd6110 {
};

extern Instance_141dd6110* DAT_1465434b0;  // the current instance

// Records the full object behind the interface pointer as the current instance (null for null) and returns the
// interface pointer.
Interface_141dd6110* FUN_141dd6140(Interface_141dd6110* object)
{
    DAT_1465434b0 = static_cast<Instance_141dd6110*>(object);
    return object;
}
}   // namespace f4m_141dd6140

// @f4 0x141dd6170
namespace f4m_141dd6170 {
void* FUN_141dd6170(void* value)
{
    return value;
}
}   // namespace f4m_141dd6170

// @f4 0x141dd6180
namespace f4m_141dd6180 {
struct DispatchObject141dd6180 { const void* dispatch; };
extern const char DAT_142e42ae8[];

DispatchObject141dd6180* FUN_141dd6180(DispatchObject141dd6180* self)
{
    self->dispatch = DAT_142e42ae8;
    return self;
}
}   // namespace f4m_141dd6180

// @f4 0x141dd6190
namespace f4m_141dd6190 {
extern void* DAT_1465434b0;

void FUN_141dd6190()
{
    DAT_1465434b0 = 0;
}
}   // namespace f4m_141dd6190

// @f4 0x141dd61a0
namespace f4m_141dd61a0 {
extern void* DAT_1465434b0;

void FUN_141dd61a0()
{
    DAT_1465434b0 = 0;
}
}   // namespace f4m_141dd61a0

// @f4 0x141dd61b0
namespace f4m_141dd61b0 {
// Does nothing (an empty override or callback).
void FUN_141dd61b0()
{
}
}   // namespace f4m_141dd61b0

// @f4 0x141dd61c0
namespace f4m_141dd61c0 {
extern void* DAT_1465434b0;
extern const void* const DAT_142e45458[];
void FUN_141d9fa00(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI bhkBipedOrientationController; REASONED; destroys the object and conditionally releases its storage.
void* DeletebhkBipedOrientationController(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e45458;
    DAT_1465434b0 = nullptr;
    FUN_141d9fa00(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141dd61c0

// @f4 0x141dd62b0
namespace f4m_141dd62b0 {
void FUN_141e21210(uint64_t);
void FUN_1414ae8e0(uint64_t);
void FUN_141b41d70(uint64_t, uint64_t);
void FUN_141dd63a0(uint64_t);

uint32_t *
FUN_141dd62b0(uint32_t *argument1,uint64_t argument2,uint32_t argument3,char argument4,
             uint32_t argument5)

{
  *argument1 = 0;
  FUN_141e21210((uint64_t)(argument1 + 2));
  FUN_1414ae8e0((uint64_t)(argument1 + 0x70));
  argument1[0x90] = argument5;
  FUN_141b41d70((uint64_t)(argument1 + 0x92),(uint64_t)(argument2));
  argument1[0x94] = argument3;
  argument1[0x95] = 0;
  *(uint8_t *)(argument1 + 0x96) = 0;
  if (argument4 == '\0') {
    FUN_141dd63a0((uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace f4m_141dd62b0

// @f4 0x141dd6350
namespace f4m_141dd6350 {
extern "C" void FUN_141dd64c0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_14174c980(void* self);
extern "C" void FUN_141e21300(void* self);
extern "C" void* DAT_142e454d8;

struct hkThreadMemory_141dd6350 {
    uint8_t unk00[8];
    void* vtable;
    uint8_t unk10[0x1b0];
    uint64_t unk1c0[17];
    uint8_t unk248[8];
};

extern "C" void FUN_141dd6350(hkThreadMemory_141dd6350* self)
{
    FUN_141dd64c0(self);
    FUN_141b41e60(&self->unk248);
    FUN_14174c980(&self->unk1c0);
    self->vtable = &DAT_142e454d8;
    FUN_141e21300(&self->vtable);
    FUN_14174c980(&self->vtable);
}
}   // namespace f4m_141dd6350

// @f4 0x141dd64c0
namespace f4m_141dd64c0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct hkResult
{
	hkResult() {}

	int m_enum;
};

namespace hkBaseSystem
{
	hkResult quitThread();
}

class hkThreadMemory
{
public:
	uint64_t unk000;
	uint64_t unk008;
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

class hkMemoryRouter
{
public:
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
	uint64_t unk50;
	uint64_t unk58;
	uint64_t unk60;
	uint64_t unk68;
	uint64_t unk70;
	uint64_t unk78;
};

template <class Bits, class Storage>
class hkFlags
{
public:
	hkFlags(Bits aValue) : m_storage(static_cast<Storage>(aValue)) {}

	Storage m_storage;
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
	virtual void V01();
	virtual void V02();
	virtual void V03();
	virtual void threadQuit(hkMemoryRouter& arRouter, hkFlags<FlagBits, int> aFlags);
};

class BSIntrusiveRefCounted
{
public:
	volatile uint32_t uiRefCount;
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

extern BSSpinLock DAT_1465655c8;

// src: PC_PDB_2019 0x141dd64c0
void bhkThreadMemoryRouter::Quit()
{
	if (bInit)
	{
		DAT_1465655c8.Lock();
		if (GetCurrentThreadId() == iThreadID)
			hkBaseSystem::quitThread();
		hkMemorySystem::getInstance().threadQuit(Router, eMemFlags);
		DAT_1465655c8.Unlock();
		bInit = false;
	}
}
}   // namespace f4m_141dd64c0

// @f4 0x141dd6570
namespace f4m_141dd6570 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern int DAT_1465655c0;  // set once the worker is ready

// Waits, sleeping a millisecond at a time, until DAT_1465655c0 is set.
void FUN_141dd6570()
{
    while (DAT_1465655c0 == 0) {
        Sleep(1);
    }
}
}   // namespace f4m_141dd6570

// @f4 0x141dd65a0
namespace f4m_141dd65a0 {
extern int DAT_1465655c0;

void FUN_141dd65a0()
{
    DAT_1465655c0 = 1;
}
}   // namespace f4m_141dd65a0

// @f4 0x141dd65c0
namespace f4m_141dd65c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0efd0(void*, uint64_t, uint32_t, bool);
void FUN_141b0f450(void*, void*);

void FUN_141dd65c0(void*, int32_t value2)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0efd0(DAT_1438cc980, value2, 16, true);
}
}   // namespace f4m_141dd65c0

// @f4 0x141dd6610
namespace f4m_141dd6610 {
struct Arg1;

struct Arg1
{
	int u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
unsigned int FUN_141b0e7d0(void*, unsigned __int64);

unsigned __int64 FUN_141dd6610(void*, Arg1* apArg1)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(apArg1->u0, 0x10, true);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned int r3 = FUN_141b0e7d0(&DAT_1438cc980, r1);
	apArg1->u0 = (unsigned int)r3;
	return r1;
}
}   // namespace f4m_141dd6610

// @f4 0x141dd66a0
namespace f4m_141dd66a0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t alignment, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void FUN_141dd66a0(void* self, void** out, uint32_t count, int32_t size)
{
    if (count == 0) {
        return;
    }
    uint32_t n = count;
    int64_t sz = size;
    do {
        --n;
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* p = FUN_141b0efd0(&DAT_1438cc980, static_cast<uint64_t>(sz), 0x10U, true);
        *out = p;
        ++out;
    } while (n != 0);
}
}   // namespace f4m_141dd66a0

// @f4 0x141dd6720
namespace f4m_141dd6720 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141dd6720(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141dd6720

// @f4 0x141dd6780
namespace f4m_141dd6780 {
// Allocates a_size bytes from the pooled heap, initialising the pool on first use.

struct HeapPool
{
	void FUN_141b0f450(int32_t* a_initState);
	void* FUN_141b0e7d0(size_t a_size);
};

extern HeapPool DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct PooledAllocator
{
	void* FUN_141dd6780(size_t a_size);
};

void* PooledAllocator::FUN_141dd6780(size_t a_size)
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	return DAT_1438cc980.FUN_141b0e7d0(a_size);
}
}   // namespace f4m_141dd6780

// @f4 0x141dd67c0
namespace f4m_141dd67c0 {
struct Object;

struct Member10_Object
{
	char data[0xe0];
};

struct Memberf0_Object
{
	char data[0x470];
};

struct Member560_Object
{
	char data[0x1c0];
};

struct Member720_Object
{
	char data[0x80];
};

struct Member7a0_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
	Memberf0_Object kf0;
	Member560_Object k560;
	Member720_Object k720;
	Member7a0_Object k7a0;
};

extern void* DAT_142e45548[];
void FUN_141e21b10(void*, unsigned int);
void FUN_141e207d0(void*);
void FUN_141e21210(void*);
void FUN_1414ae8e0(void*);
void FUN_141a7ea00(void*, unsigned int);

Object* FUN_141dd67c0(Object* apThis)
{
	apThis->pVtable = DAT_142e45548;
	FUN_141e21b10(&apThis->k10, 0x20000000);
	FUN_141e207d0(&apThis->kf0);
	FUN_141e21210(&apThis->k560);
	FUN_1414ae8e0(&apThis->k720);
	FUN_141a7ea00(&apThis->k7a0, 0);
	return apThis;
}
}   // namespace f4m_141dd67c0

// @f4 0x141dd6830
namespace f4m_141dd6830 {
struct MemBase_FUN_14174c980
{
    ~MemBase_FUN_14174c980() throw();
    virtual void v0();
};

struct Part_FUN_141e208c0
{
    ~Part_FUN_141e208c0() throw();
    char data[0x560 - 0xf0];
};

struct Part_FUN_141e21cd0
{
    ~Part_FUN_141e21cd0() throw();
    char data[0xe0];
};

class hkThreadMemory : public MemBase_FUN_14174c980
{
public:
    virtual ~hkThreadMemory() throw();
    void FUN_141e21300() throw();
    char data[0x720 - 0x560 - 8];
};

hkThreadMemory::~hkThreadMemory() throw()
{
    FUN_141e21300();
}

class Base_FUN_141a7ea10
{
public:
    virtual ~Base_FUN_141a7ea10() throw();
    char pad08[8];
};

class bhkMemorySystem : public Base_FUN_141a7ea10
{
public:
    virtual ~bhkMemorySystem() throw();

    Part_FUN_141e21cd0 part10;          // 0x10
    Part_FUN_141e208c0 partf0;          // 0xf0
    hkThreadMemory threadMemory;        // 0x560
    MemBase_FUN_14174c980 member720;    // 0x720
};

bhkMemorySystem::~bhkMemorySystem() throw()
{
}
}   // namespace f4m_141dd6830

// @f4 0x141dd68b0
namespace f4m_141dd68b0 {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(
    void* lpAddress,
    size_t dwSize,
    unsigned long flAllocationType,
    unsigned long flProtect);

extern BSFixedString DAT_1465655d0;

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
                DAT_1465655d0.QString();
                void* pBuffer = VirtualAlloc(0, iSize, 0x2000, 4);
                DAT_1465655d0.QString();
                VirtualAlloc(pBuffer, iSize, 0x1000, 4);
                pSolver->setBuffer(pBuffer, iSize);
            }
        }
    }
    MainRouter.setUserData(MainThreadMemory);
    threadInit(MainRouter, "main", aFlags);
    return &MainRouter;
}
}   // namespace f4m_141dd68b0

// @f4 0x141dd6a50
namespace f4m_141dd6a50 {
extern char DAT_143855970;
void FUN_141e212e0(void* a, void* b, uint32_t n);
void FUN_141506b90(void* obj, void* a, void* b, void* c);

struct Opts_141dd6a50 { uint32_t v; };
struct Target_141dd6a50 {
    char pad0[0x50];
    void* f50;
    void* f58;
    void* f60;
    void* f68;
    void* f70;
};

struct bhkMemorySystem {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void FUN_141dd6a50(Target_141dd6a50* obj, void* unused, Opts_141dd6a50 o);
    char pad[0x08];
    char f10[0xe0];
    char ff0[1];
};

void bhkMemorySystem::FUN_141dd6a50(Target_141dd6a50* obj, void* unused, Opts_141dd6a50 o)
{
    uint32_t flags;
    void* a = obj->f70;
    void* x = f10;
    if (a) {
        FUN_141e212e0(a, x, 8);
        x = a;
    }
    flags = o.v;
    if (flags & 1) {
        obj->f58 = x;
        obj->f60 = x;
        obj->f50 = 0;
        obj->f68 = 0;
    }
    if (flags & 2) {
        FUN_141506b90(obj, &DAT_143855970, &DAT_143855970, x);
        obj->f50 = &DAT_143855970;
        obj->f68 = ff0;
    }
}
}   // namespace f4m_141dd6a50

// @f4 0x141dd6af0
namespace f4m_141dd6af0 {
class hkMemoryAllocator;

class hkLifoAllocator
{
public:
    void quit(hkMemoryAllocator* allocators[]);

    void* unk00[10];
};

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
}   // namespace f4m_141dd6af0

// @f4 0x141dd6b60
namespace f4m_141dd6b60 {
// A four-byte result returned through memory.
struct Result_141dd6b60
{
    Result_141dd6b60(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object_141dd6b60
{
    Result_141dd6b60 FUN_141dd6b60();
};

// Always returns 1.
Result_141dd6b60 Object_141dd6b60::FUN_141dd6b60()
{
    return Result_141dd6b60(1);
}
}   // namespace f4m_141dd6b60

// @f4 0x141dd6b70
namespace f4m_141dd6b70 {
class bhkMemorySystem;

// src: RTTI (slot 9 of bhkMemorySystem's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dd6b70(bhkMemorySystem* object)
{
}
}   // namespace f4m_141dd6b70

// @f4 0x141dd6b80
namespace f4m_141dd6b80 {
class bhkMemorySystem;

// src: RTTI (slot 10 of bhkMemorySystem's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dd6b80(bhkMemorySystem* object)
{
}
}   // namespace f4m_141dd6b80

// @f4 0x141dd6b90
namespace f4m_141dd6b90 {
// lea rax, [rcx + 0x10]. // src: reasoned name

void* FUN_141dd6b90(void* self)
{
    return (char*)self + 0x10;
}
}   // namespace f4m_141dd6b90

// @f4 0x141dd6ba0
namespace f4m_141dd6ba0 {
struct Object;

struct Object
{
    uint8_t pad0[0xf0];
    unsigned char mf0; // +0xf0
};

void FUN_141e20bc0(void*);

void FUN_141dd6ba0(Object* apArg1)
{
    FUN_141e20bc0(&apArg1->mf0);
}
}   // namespace f4m_141dd6ba0

// @f4 0x141dd6bc0
namespace f4m_141dd6bc0 {
class bhkMemorySystem;

bool FUN_141dd6bc0(const bhkMemorySystem*)
{
    return true;
}
}   // namespace f4m_141dd6bc0

// @f4 0x141dd6bd0
namespace f4m_141dd6bd0 {
class bhkMemorySystem;

struct Target_141dd6bd0 {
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
void FUN_141dd6bd0(bhkMemorySystem* object, const char* context)
{
    Target_141dd6bd0* target = *reinterpret_cast<Target_141dd6bd0* const*>(context + 0x70);
    if (target) {
        target->Run();
    }
}
}   // namespace f4m_141dd6bd0

// @f4 0x141dd6bf0
namespace f4m_141dd6bf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_141e224c0(void*);

void FUN_141dd6bf0(Object* apArg1)
{
    FUN_141e224c0(&apArg1->m10);
}
}   // namespace f4m_141dd6bf0

// @f4 0x141dd6c00
namespace f4m_141dd6c00 {
struct DispatchObject141dd6c00 { const void* dispatch; };
extern const char DAT_142e45618[];

DispatchObject141dd6c00* FUN_141dd6c00(DispatchObject141dd6c00* self)
{
    self->dispatch = DAT_142e45618;
    return self;
}
}   // namespace f4m_141dd6c00

// @f4 0x141dd6c10
namespace f4m_141dd6c10 {
struct DispatchObject141dd6c10 { const void* dispatch; };
extern const char DAT_142e00988[];

DispatchObject141dd6c10* FUN_141dd6c10(DispatchObject141dd6c10* self)
{
    self->dispatch = DAT_142e00988;
    return self;
}
}   // namespace f4m_141dd6c10

// @f4 0x141dd6c20
namespace f4m_141dd6c20 {
struct DispatchObject141dd6c20 { const void* dispatch; };
extern const char DAT_142e45618[];
void FUN_14174c980(DispatchObject141dd6c20* self);

void FUN_141dd6c20(DispatchObject141dd6c20* self)
{
    self->dispatch = DAT_142e45618;
    FUN_14174c980(self);
}
}   // namespace f4m_141dd6c20

// @f4 0x141dd6c30
namespace f4m_141dd6c30 {
extern void* DAT_142e454d8[];
void FUN_141e21300(void* apThis);
void FUN_14174c980(void* apThis);

void FUN_141dd6c30(void** apThis)
{
	*apThis = DAT_142e454d8;
	FUN_141e21300(apThis);
	FUN_14174c980(apThis);
}
}   // namespace f4m_141dd6c30

// @f4 0x141dd6c70
namespace f4m_141dd6c70 {
extern void* DAT_142e45618[];
void FUN_14174c980(void* apThis);

void** FUN_141dd6c70(void** apThis)
{
	*apThis = DAT_142e45618;
	FUN_14174c980(apThis);
	return apThis;
}
}   // namespace f4m_141dd6c70

// @f4 0x141dd6ca0
namespace f4m_141dd6ca0 {
void FUN_141dd6830(void* apThis);

void* FUN_141dd6ca0(void* apThis)
{
	FUN_141dd6830(apThis);
	return apThis;
}
}   // namespace f4m_141dd6ca0

// @f4 0x141dd6cc0
namespace f4m_141dd6cc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e454d8[];
void FUN_14174c980(void*);
void FUN_141e21300(Object*);

void* FUN_141dd6cc0(Object* apArg1)
{
    apArg1->m0 = DAT_142e454d8;
    FUN_141e21300(apArg1);
    FUN_14174c980(apArg1);
    return apArg1;
}
}   // namespace f4m_141dd6cc0

// @f4 0x141dd6cf0
namespace f4m_141dd6cf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b13f70(void*, uint64_t, uint32_t);

void FUN_141dd6cf0(void*, int32_t value2)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), value2, 16);
}
}   // namespace f4m_141dd6cf0

// @f4 0x141dd6d40
namespace f4m_141dd6d40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class bhkLifoAllocator {
public:
    void FUN_141dd6d40(void* block, int32_t blockSize);
};

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

// src: RTTI and modding community, BlockFree.
void bhkLifoAllocator::FUN_141dd6d40(void* block, int32_t)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_141dd6d40

// @f4 0x141dd6da0
namespace f4m_141dd6da0 {
extern "C" void FUN_141b0f450(void* self, void* arg);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void* DAT_1438cc980;
extern "C" int32_t DAT_1438cce00;

extern "C" void FUN_141dd6da0(void* self, void* arg)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    void** vtable = *reinterpret_cast<void***>(heap);
    typedef void (*Func)(void*, void*);
    Func func = reinterpret_cast<Func>(vtable[1]);
    func(heap, arg);
}
}   // namespace f4m_141dd6da0

// @f4 0x141dd6e00
namespace f4m_141dd6e00 {
// Does nothing (an empty override or callback).
void FUN_141dd6e00()
{
}
}   // namespace f4m_141dd6e00

// @f4 0x141dd6e10
namespace f4m_141dd6e10 {
// mov rax, qword ptr [rcx + 0x70]. // src: reasoned name

void* FUN_141dd6e10(void* self, void* a2)
{
    return *(void**)((char*)self + 0x70);
}
}   // namespace f4m_141dd6e10

// @f4 0x141dd6e20
namespace f4m_141dd6e20 {
// mov qword ptr [rcx + 0x60], rdx. // src: reasoned name

void FUN_141dd6e20(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x60) = a2;
}
}   // namespace f4m_141dd6e20

// @f4 0x141dd6e30
namespace f4m_141dd6e30 {
// mov qword ptr [rcx + 0x58], rdx. // src: reasoned name

void FUN_141dd6e30(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x58) = a2;
}
}   // namespace f4m_141dd6e30

// @f4 0x141dd6e40
namespace f4m_141dd6e40 {
// mov qword ptr [rcx + 0x68], rdx. // src: reasoned name

void FUN_141dd6e40(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x68) = a2;
}
}   // namespace f4m_141dd6e40

// @f4 0x141dd6e50
namespace f4m_141dd6e50 {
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

void FUN_141dd6e50(C* self, void* value)
{
    self->unk50 = value;
}
}   // namespace f4m_141dd6e50

// @f4 0x141dd6e60
namespace f4m_141dd6e60 {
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
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    void* unk70;
};

void FUN_141dd6e60(C* self, void* value)
{
    self->unk70 = value;
}
}   // namespace f4m_141dd6e60

// @f4 0x141dd6e70
namespace f4m_141dd6e70 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void (*pfn50)();
	unsigned char u58;
};

extern void* DAT_142e45688[];
void FUN_141dd6f60();
void FUN_141e24c50();

Object* FUN_141dd6e70(Object* apThis)
{
	FUN_141e24c50();
	apThis->pVtable = DAT_142e45688;
	apThis->u58 = 0;
	apThis->pfn50 = FUN_141dd6f60;
	return apThis;
}
}   // namespace f4m_141dd6e70

// @f4 0x141dd6eb0
namespace f4m_141dd6eb0 {
struct hclBSClothParameterizedWindAction_141dd6eb0;

void FUN_141dd6ed0(hclBSClothParameterizedWindAction_141dd6eb0* action, float time);

// src: RTTI (slot 7 of hclBSClothParameterizedWindAction's vtable); the function's name is not known. Advances the
// action's time (+0x40) by the step; while it is active (+0x58) continues in FUN_141dd6ed0 with the new time.
void FUN_141dd6eb0(hclBSClothParameterizedWindAction_141dd6eb0* action, float step)
{
    char* bytes = reinterpret_cast<char*>(action);
    bool active = bytes[0x58] != 0;
    float time = *reinterpret_cast<float*>(bytes + 0x40) + step;
    *reinterpret_cast<float*>(bytes + 0x40) = time;
    if (active) {
        FUN_141dd6ed0(action, time);
    }
}
}   // namespace f4m_141dd6eb0

// @f4 0x141dd6ed0
namespace f4m_141dd6ed0 {
extern "C" float DAT_142c48d60;
extern "C" float DAT_142c4b1a0;

struct hclBSClothParameterizedWindAction {
    char pad0[0x10];
    float vec[4];
    float f20, f24;
    float f28;
    char pad2[4];
    float out[4];
    float f40;
    char pad1[0xc];
    float (*cb)(float);

protected:
    void _updateAirVelocity();
};

// src: PC_PDB_2019 0x141dd6ed0
void hclBSClothParameterizedWindAction::_updateAirVelocity() {
    float b = f20;
    float r = (DAT_142c48d60 + cb(f40 * f28)) * DAT_142c4b1a0 * (f24 - b) + b;
    _mm_store_ps(out, _mm_mul_ps(_mm_load_ps(vec), _mm_set1_ps(r)));
}
}   // namespace f4m_141dd6ed0

// @f4 0x141dd6f60
namespace f4m_141dd6f60 {
extern float DAT_142c49dd8;
extern float DAT_142c4b1b0;
extern float DAT_142c49180;

float goodNoiseFunction(float angle)
{
    float input = angle;
    float thirdHarmonic = sinf(sinf(input) * DAT_142c49dd8) * DAT_142c4b1b0;
    float fundamental = cosf(cosf(input) * DAT_142c49dd8) * DAT_142c49180;
    return thirdHarmonic - fundamental;
}
}   // namespace f4m_141dd6f60

// @f4 0x141dd6fd0
namespace f4m_141dd6fd0 {
extern "C" float sinf(float value);
extern "C" float cosf(float value);

float fastNoiseFunction(float x)
{
    return sinf(x * 3.14159274f) * 3.0f
         - cosf(cosf(x) * 3.14159274f) * 2.0f
         + 1.0f;
}
}   // namespace f4m_141dd6fd0
