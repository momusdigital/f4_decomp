// Functions of Havok/behavior/custom/generator/bsretargetbodyblend/BSRetargetBodyBlend in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <math.h>
#include "shared/DispatchObject.h"
#include "shared/HashSlot.h"
#include "havok_base.h"

// @f4 0x141f72bf0  Havok/behavior/custom/generator/bsretargetbodyblend/bsretargetbodyblend.cpp:28
// Havok node type tags.  src: PC_PDB_2019 (hkbNodeType)
enum hkbNodeType
{
    HKB_NODE_TYPE_GENERATOR = 0x17
};

// Per-generator partition data.  src: PC_PDB_2019
class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo() throw();
    char m_pad000[0x28];
};

// The base node.  src: PC_PDB_2019 (hkbNode)
class hkbNode
{
public:
    hkbNode(hkbNodeType eType);

    virtual ~hkbNode() {}

    char m_pad008[0x28];
    uint64_t m_uFlags;      // 0x30
    char m_pad038[0x18];
};

// A generator node.  src: PC_PDB_2019 (hkbGenerator)
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkbNodeType eType) : hkbNode(eType)
    {
        m_pSomething78 = NULL;
        m_uFlags |= 1;
    }

    virtual ~hkbGenerator() {}

    hkbGeneratorPartitionInfo m_PartitionInfo;   // 0x50
    hkbGeneratorSyncInfo* m_pSomething78;                        // 0x78
    char m_pad080[0x10];                         // 0x80
};

// A retargeting generator.  src: PC_PDB_2019 (BSRetargetBodyBlend)
class BSRetargetBodyBlend : public hkbGenerator
{
public:
    BSRetargetBodyBlend();

    virtual ~BSRetargetBodyBlend() {}

    hkbGenerator* m_pDefaultGenerator;   // 0x90
    void* m_pad098;                      // 0x98
    hkbGenerator* m_pTargetGenerator;    // 0xa0
    char m_pad0a8[8];
};

// src: PC_PDB_2019 0x141f72bf0
BSRetargetBodyBlend::BSRetargetBodyBlend()
    : hkbGenerator(HKB_NODE_TYPE_GENERATOR)
{
    m_pDefaultGenerator = NULL;
    m_pTargetGenerator = NULL;
}

// @f4 0x141f72c50  Havok/behavior/custom/generator/bsretargetbodyblend/bsretargetbodyblend.cpp:35
namespace ns_BSRetargetBodyBlend_ctor_hkFinishLoadedObjectFlag {
// Vtables of the base and derived behaviour classes.  src: reasoned name
extern "C" char hkbGenerator_vftable[];   // ??_7hkbGenerator@@6B@
extern "C" char BSRetargetBodyBlend_vftable[];   // ??_7BSRetargetBodyBlend@@6B@

// Base constructor.  src: reasoned name
void hkbNode_ctor_hkFinishLoadedObjectFlag(void* self);

// Constructs the generator data at +0x50.  src: reasoned name
void hkbGeneratorPartitionInfo_ctor(void* data);

// Options passed to the constructor.  src: reasoned name
struct hkFinishLoadedObjectFlag {
    uint32_t m_finishing;
};

// Body-blend behaviour attached to a character.  src: reasoned name
struct BSRetargetBodyBlend {
    void** vtable;      // +0
    char pad008[0x28];
    uint64_t m_userData;   // +0x30
    char pad038[0xb];
    uint8_t m_type;     // +0x43
    char pad044[0xc];
    char generator50[1];// +0x50
};

// Constructs the retarget body blend; the mode byte is set for non-zero flags.  src: reasoned name
BSRetargetBodyBlend* BSRetargetBodyBlend_ctor_hkFinishLoadedObjectFlag(BSRetargetBodyBlend* self, hkFinishLoadedObjectFlag aFlag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(self);
    self->vtable = (void**)hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor(self->generator50);
    self->m_userData |= 1;
    self->vtable = (void**)BSRetargetBodyBlend_vftable;
    if (aFlag.m_finishing)
        self->m_type = 0x17;
    return self;
}
}   // namespace ns_BSRetargetBodyBlend_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f72ca0  Havok/behavior/custom/generator/bsretargetbodyblend/bsretargetbodyblend.cpp:54
extern const char BSRetargetBodyBlend_vftable[];
void hkbGenerator_dtor(DispatchObject* self);

void BSRetargetBodyBlend_dtor(DispatchObject* self)
{
    self->dispatch = BSRetargetBodyBlend_vftable;
    hkbGenerator_dtor(self);
}

// @f4 0x141f72cc0  Havok/behavior/custom/generator/bsretargetbodyblend/bsretargetbodyblend.cpp:73
namespace ns_BSRetargetBodyBlend_getChildren {
class Allocator;

extern Allocator hkContainerHeapAllocator_s_alloc;

struct HashTable {
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

struct ChildrenInfo {
    HashTable* m_childInfos;
};

struct BSRetargetBodyBlend {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual int getMaxNumChildren();
    uint64_t unk08_;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20_;
    uint64_t unk28_;
    uint64_t m_userData;
    uint64_t m_name;
    uint64_t unk40_;
    uint64_t m_nodeInfo;
    uint64_t unk50_;
    uint64_t unk58_;
    uint64_t unk60_;
    uint64_t unk68_;
    uint64_t unk70_;
    uint64_t m_syncInfo;
    uint64_t unk80_;
    uint64_t unk88_;
    hkbGenerator* m_pDefaultGenerator;
    void* unk98;
    hkbGenerator* m_pTargetGenerator;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);
void* AddChildInfo(ChildrenInfo* container, void* value);

void* BSRetargetBodyBlend_getChildren(BSRetargetBodyBlend* state, void* aFlags, ChildrenInfo* arChildrenInfo)
{
    int capacity = state->getMaxNumChildren();
    HashTable* table = arChildrenInfo->m_childInfos;
    int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        int doubled = count * 2;
        int adjusted = capacity < doubled ? doubled : capacity;
        HashSlot slot;
        hkArrayUtil_reserve(&slot, &hkContainerHeapAllocator_s_alloc, table, adjusted, 24);
    }
    AddChildInfo(arChildrenInfo, state->m_pDefaultGenerator);
    return AddChildInfo(arChildrenInfo, state->m_pTargetGenerator);
}
}   // namespace ns_BSRetargetBodyBlend_getChildren

// @f4 0x141f72d40  Havok/behavior/custom/generator/bsretargetbodyblend/bsretargetbodyblend.cpp:86
uint64_t hkStringPtr_getLength(uint64_t);
uint64_t hkStringPtr_operator_assign_char(uint64_t, uint64_t);

extern unsigned char str_A_BSRetargetBodyBlend_must_have_a_target[];
extern unsigned char str_A_BSRetargetBodyBlend_must_have_a_defaul[];

bool BSRetargetBodyBlend_isValid(uint64_t self, uint64_t arg2, uint64_t aspErrorString)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(self + 0x90);
    if (!(value101 != 0)) {
        hkStringPtr_operator_assign_char(aspErrorString, reinterpret_cast<uintptr_t>(str_A_BSRetargetBodyBlend_must_have_a_defaul));
    }
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(self + 0xa0);
    if (!(value411 != 0)) {
        hkStringPtr_operator_assign_char(aspErrorString, reinterpret_cast<uintptr_t>(str_A_BSRetargetBodyBlend_must_have_a_target));
    }
    const uint64_t callResult691 = hkStringPtr_getLength(aspErrorString);
    return static_cast<uint32_t>(callResult691) == 0;
}

// @f4 0x141f72da0  Havok/behavior/custom/generator/bsretargetbodyblend/bsretargetbodyblend.cpp:101
namespace ns_BSRetargetBodyBlend_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSRetargetBodyBlend_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xb0);
    return mem ? BSRetargetBodyBlend_ctor(mem, arg) : 0;
}
}   // namespace ns_BSRetargetBodyBlend_cloneNode

// @f4 0x141f72df0  Havok/behavior/custom/generator/bsretargetbodyblend/bsretargetbodyblend.cpp:114
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};

void hkbGeneratorOutputUtils_copyGeneratorOutput(unsigned __int64, unsigned __int64);
void BSRetargetBodyBlendUtils_generateInternal(unsigned __int64, unsigned __int64, Arg2*, unsigned __int64);

void BSRetargetBodyBlend_generate(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	hkbGeneratorOutputUtils_copyGeneratorOutput(apArg2->u0, auiArg3);
	BSRetargetBodyBlendUtils_generateInternal(auiArg1, auiArg0, apArg2, auiArg3);
}

// @f4 0x141f72e50  Havok/behavior/custom/generator/bsretargetbodyblend/bsretargetbodyblend.cpp:49
namespace ns_BSRetargetBodyBlend_ctor_2 {
struct BSRetargetBodyBlend;
struct Arg1;

struct hkbGeneratorPartitionInfo
{
	char data[0x28];
};

struct BSRetargetBodyBlend
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 m_userData;
	char pad38[0x18];
	hkbGeneratorPartitionInfo m_partitionInfo;
	unsigned __int64 m_syncInfo;
	char pad80[0x10];
	unsigned __int64 m_pDefaultGenerator;
	char pad98[0x8];
	unsigned __int64 m_pTargetGenerator;
};

struct Arg1
{
	char pad00[0x90];
	unsigned __int64 u90;
	char pad98[0x8];
	unsigned __int64 ua0;
};

extern void* hkbGenerator_vftable[];
extern void* BSRetargetBodyBlend_vftable[];
void hkbNode_ctor();
void hkbGeneratorPartitionInfo_ctor(void*);

BSRetargetBodyBlend* BSRetargetBodyBlend_ctor(BSRetargetBodyBlend* apThis, Arg1* arToCopy)
{
	hkbNode_ctor();
	apThis->pVtable = hkbGenerator_vftable;
	hkbGeneratorPartitionInfo_ctor(&apThis->m_partitionInfo);
	apThis->pVtable = BSRetargetBodyBlend_vftable;
	apThis->m_syncInfo = 0;
	apThis->m_pDefaultGenerator = arToCopy->u90;
	unsigned __int64 ua02 = arToCopy->ua0;
	apThis->m_userData = apThis->m_userData | 1;
	apThis->m_pTargetGenerator = ua02;
	return apThis;
}
}   // namespace ns_BSRetargetBodyBlend_ctor_2

// @f4 0x141f72ec0  Havok/behavior/custom/generator/bsretargetbodyblend/bsretargetbodyblend.cpp:59
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

void AddChildInfo(int64_t *arChildrenInfo,int64_t apGenerator)

{

  uint64_t *destination1;

  int64_t *destination2;

  if (apGenerator != 0) {

    arChildrenInfo = (int64_t *)*arChildrenInfo;

    if (*(uint32_t *)(arChildrenInfo + 1) == (*(uint32_t *)((int64_t)arChildrenInfo + 0xc) & 0x3fffffff)) {

      hkArrayUtil_reserveMore((uint64_t)(reinterpret_cast<uintptr_t>(hkContainerHeapAllocator_s_alloc)),(uint64_t)(arChildrenInfo),(uint64_t)(0x18));

    }

    destination1 = (uint64_t *)(*arChildrenInfo + (int64_t)(int)arChildrenInfo[1] * 0x18);

    if (destination1 != (uint64_t *)0x0) {

      *destination1 = 0;

      destination1[1] = 0;

      *(uint32_t *)(destination1 + 2) = 0;

    }

    destination2 = (int64_t *)(*arChildrenInfo + (int64_t)(int)arChildrenInfo[1] * 0x18);

    *(int *)(arChildrenInfo + 1) = (int)arChildrenInfo[1] + 1;

    *destination2 = apGenerator;

    *(uint8_t *)((int64_t)destination2 + 0x12) = 0;

  }

  return;

}

// @f4 0x141f72f40  Havok/behavior/custom/generator/bsretargetbodyblend/bsretargetbodyblend.h:28
namespace ns_BSRetargetBodyBlend_operator_new {
struct hkMemoryAllocator
{
    virtual void Destroy();
    virtual void* Allocate(int32_t size);
};

struct ThreadMemoryRouter
{
    void* temporaryAllocator;
    void* heapAllocator;
    void* debugAllocator;
    void* solverAllocator;
    void* frameAllocator;
    uint64_t allocationState[6];
    hkMemoryAllocator* activeAllocator;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

void* BSRetargetBodyBlend_operator_new(size_t nbytes)
{
    ThreadMemoryRouter* router = static_cast<ThreadMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return router->activeAllocator->Allocate(static_cast<int32_t>(nbytes));
}
}   // namespace ns_BSRetargetBodyBlend_operator_new

// @f4 0x141f72f70  Havok/behavior/custom/generator/bsretargetbodyblend/bsretargetbodyblend.h:28
namespace ns_BSRetargetBodyBlend_operator_delete {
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




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSRetargetBodyBlend_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSRetargetBodyBlend_operator_delete

// @f4 0x141f72fc0
namespace ns_BSRetargetBodyBlend_scalar_deleting_dtor {
void BSRetargetBodyBlend_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSRetargetBodyBlend; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSRetargetBodyBlend(void* object, uint32_t flags) {
    BSRetargetBodyBlend_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 176 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSRetargetBodyBlend_scalar_deleting_dtor

// @f4 0x141f73020  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkbNodeChildInfo_hkContainerHeapAllocator_reserve {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hkbNodeChildInfo_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hkbNodeChildInfo_hkContainerHeapAllocator_reserve
