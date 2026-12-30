// Functions of Havok/behavior/custom/modifier/bsspeedsampler/BSSpeedSamplerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkbContext.h"

// @f4 0x141f75b40  Havok/behavior/custom/modifier/bsspeedsampler/BSSpeedSamplerModifier.cpp:29
namespace ns_BSSpeedSamplerModifier_ctor {
enum hkbNodeType { HKB_NODE_TYPE_BS_SPEED_SAMPLER = 0x7a };


class hkbNode
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual void Update();
protected:
    unsigned char nodeBody0[0x30 - 8];
    uint64_t m_flags;                   // 0x30
    unsigned char nodeBody1[0x50 - 0x38];
};

// src: RTTI
class hkbModifier : public hkbNode {
protected:
    hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
    hkBool m_enable;            // 0x50
    hkBool m_padModifier[3];
    char pad54[4];
};

// src: PC_PDB_2019 0x141f75b40
class BSSpeedSamplerModifier : public hkbModifier {
public:
    BSSpeedSamplerModifier();
private:
    int m_state;                // 0x58
    float m_direction;          // 0x5c
    float m_goalSpeed;          // 0x60
    float m_speedOut;           // 0x64
};

BSSpeedSamplerModifier::BSSpeedSamplerModifier()
    : hkbModifier(HKB_NODE_TYPE_BS_SPEED_SAMPLER), m_state(-1), m_direction(0.0f), m_goalSpeed(0.0f), m_speedOut(0.0f)
{
    m_flags |= 2;
}
}   // namespace ns_BSSpeedSamplerModifier_ctor

// @f4 0x141f75b90  Havok/behavior/custom/modifier/bsspeedsampler/BSSpeedSamplerModifier.cpp:37
namespace ns_BSSpeedSamplerModifier_ctor_hkFinishLoadedObjectFlag {
// The modifier's virtual table.  src: reasoned name
extern "C" char BSSpeedSamplerModifier_vftable[];

// Initialises the base modifier.  src: reasoned name
extern "C" void hkbNode_ctor_hkFinishLoadedObjectFlag(void* aSelf, int a2);

// The mode passed by value.  src: reasoned name
struct hkFinishLoadedObjectFlag
{
    int m_finishing;  // 0x00
};

// The modifier object.  src: reasoned name
struct BSSpeedSamplerModifier
{
    void* m_pVtbl;           // 0x00
    char pad008[0x28];
    unsigned long long m_u30; // 0x30
    char pad038[0x0b];
    unsigned char m_type;      // 0x43
};

// Initialises the modifier.
// src: reasoned name
BSSpeedSamplerModifier* BSSpeedSamplerModifier_ctor_hkFinishLoadedObjectFlag(BSSpeedSamplerModifier* self, hkFinishLoadedObjectFlag flag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(self, flag.m_finishing);
    self->m_u30 |= 2;
    self->m_pVtbl = BSSpeedSamplerModifier_vftable;
    if (flag.m_finishing != 0)
        self->m_type = 0x7a;
    return self;
}
}   // namespace ns_BSSpeedSamplerModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f75bd0  Havok/behavior/custom/modifier/bsspeedsampler/BSSpeedSamplerModifier.cpp:62
namespace ns_BSSpeedSamplerModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSSpeedSamplerModifier_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x68);
    return mem ? BSSpeedSamplerModifier_ctor(mem, arg) : 0;
}
}   // namespace ns_BSSpeedSamplerModifier_cloneNode

// @f4 0x141f75c20  Havok/behavior/custom/modifier/bsspeedsampler/BSSpeedSamplerModifier.cpp:70
namespace ns_BSSpeedSamplerModifier_update {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkMonitorStream;
// hkMonitorStream::m_instance
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// src: Havok (hkMonitorStream)
class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		void setTime() { m_time0 = (unsigned int)__rdtsc(); }

		unsigned int m_time0;
	};

	static hkMonitorStream& getInstance() { return *hkMonitorStream_m_instance.getData(); }

	bool memoryAvailable() const { return m_end < m_capacityMinus16; }

	void timerCommand(const char* name)
	{
		if (memoryAvailable())
		{
			TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
			h->m_commandAndMonitor = name;
			h->setTime();
			m_end = (char*)(h + 1);
		}
	}

	char* m_start;              // 00
	char* m_end;                // 08
	char* m_capacity;           // 10
	char* m_capacityMinus16;    // 18
};


// src: reasoned (game-side callback the behavior modifier asks for the sampled speed)
class BSISpeedSamplerDB
{
public:
	virtual ~BSISpeedSamplerDB();
	virtual float GetSpeed(const hkbContext& arContext, int aiState, float afDirection, float afGoalSpeed);
};

// the registered speed sampler callback
extern BSISpeedSamplerDB* BSISpeedSamplerDB_pInstanceS;

// src: Havok (hkbNode, layout reduced to its size)
class hkbModifier
{
public:
	virtual ~hkbModifier();
	virtual void update(const hkbContext& arContext, float afTimestep);

	char m_nodeData[0x50];
};

// src: PC_PDB_2019 0x141f75c20
class BSSpeedSamplerModifier : public hkbModifier
{
public:
	virtual void update(const hkbContext& arContext, float afTimestep);

	int m_state;            // 58
	float m_direction;      // 5c
	float m_goalSpeed;      // 60
	float m_speedOut;       // 64
};

// src: PC_PDB_2019 0x141f75c20
void BSSpeedSamplerModifier::update(const hkbContext& arContext, float afTimestep)
{
	hkMonitorStream::getInstance().timerCommand("TtBSSpeedSamplerModifier");
	float fSpeed = m_goalSpeed;
	if (BSISpeedSamplerDB_pInstanceS)
		fSpeed = BSISpeedSamplerDB_pInstanceS->GetSpeed(arContext, m_state, m_direction, fSpeed);
	m_speedOut = fSpeed;
	hkMonitorStream::getInstance().timerCommand("Et");
}
}   // namespace ns_BSSpeedSamplerModifier_update

// @f4 0x141f75ce0  Havok/behavior/custom/modifier/bsspeedsampler/BSSpeedSamplerModifier.cpp:54
namespace ns_BSSpeedSamplerModifier_ctor_2 {
struct BSSpeedSamplerModifier;
struct Arg1;

struct BSSpeedSamplerModifier
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 m_userData;
	char pad38[0x18];
	unsigned char m_enable;
	char pad51[0x7];
	unsigned int m_state;
	unsigned int m_direction;
	unsigned int m_goalSpeed;
	unsigned int m_speedOut;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
};

extern void* hkbModifier_vftable[];
extern void* BSSpeedSamplerModifier_vftable[];
void hkbNode_ctor();

BSSpeedSamplerModifier* BSSpeedSamplerModifier_ctor(BSSpeedSamplerModifier* apThis, Arg1* mod)
{
	hkbNode_ctor();
	apThis->pVtable = hkbModifier_vftable;
	apThis->m_enable = (unsigned char)mod->u50;
	apThis->pVtable = BSSpeedSamplerModifier_vftable;
	apThis->m_state = mod->u58;
	apThis->m_direction = mod->u5c;
	apThis->m_goalSpeed = mod->u60;
	unsigned int u642 = mod->u64;
	apThis->m_userData = apThis->m_userData | 2;
	apThis->m_speedOut = u642;
	return apThis;
}
}   // namespace ns_BSSpeedSamplerModifier_ctor_2

// @f4 0x141f75d50  Havok/behavior/custom/modifier/bsspeedsampler/BSSpeedSamplerModifier.h:26
namespace ns_BSSpeedSamplerModifier_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSSpeedSamplerModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSSpeedSamplerModifier_operator_new

// @f4 0x141f75d80  Havok/behavior/custom/modifier/bsspeedsampler/BSSpeedSamplerModifier.h:26
namespace ns_BSSpeedSamplerModifier_operator_delete {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct AllocatedBlock
{
    const void* vtable;
    uint16_t allocationFlags;
    uint16_t allocationSize;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t bytes);
    virtual void BlockFree(void* block, int32_t bytes);
};

struct StackAllocator
{
    void* dispatch;
    void* implementation;
    int32_t slabSize;
    void* cursor;
    void* limit;
    void* firstNonLifoEnd;
    void* cachedEmptySlab;
    hkMemoryAllocator* slabAllocator;
    hkMemoryAllocator* largeAllocator;
    hkMemoryAllocator* internalAllocator;
};

struct MemoryRouter
{
    StackAllocator stack;
    hkMemoryAllocator* temporary;
    hkMemoryAllocator* heap;
};

void BSSpeedSamplerModifier_operator_delete(AllocatedBlock* p, size_t nbytes)
{
    const uint16_t size = p->allocationSize;
    if (size != 0xffffu)
        nbytes = size;
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return router->heap->BlockFree(p, static_cast<int32_t>(nbytes));
}
}   // namespace ns_BSSpeedSamplerModifier_operator_delete

// @f4 0x141f75dd0
namespace ns_BSSpeedSamplerModifier_scalar_deleting_dtor {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSSpeedSamplerModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSSpeedSamplerModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 104 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSSpeedSamplerModifier_scalar_deleting_dtor

// @f4 0x141f75e30  Havok/behavior/custom/modifier/bsspeedsampler/BSISpeedSamplerDB.h:24
namespace ns_BSISpeedSamplerDB_QuerySpeed {
class BSISpeedSamplerDB {
public:
    virtual ~BSISpeedSamplerDB();
    virtual float GetValue(void* object, uint32_t id, float value, float defaultValue);
};

extern BSISpeedSamplerDB* BSISpeedSamplerDB_pInstanceS;

// Asks the installed provider for the value, or returns the default when none is installed.
float BSISpeedSamplerDB_QuerySpeed(void* arContext, int aiState, float afDir, float afGoalSpeed)
{
    if (BSISpeedSamplerDB_pInstanceS)
        return BSISpeedSamplerDB_pInstanceS->GetValue(arContext, aiState, afDir, afGoalSpeed);
    return afGoalSpeed;
}
}   // namespace ns_BSISpeedSamplerDB_QuerySpeed
