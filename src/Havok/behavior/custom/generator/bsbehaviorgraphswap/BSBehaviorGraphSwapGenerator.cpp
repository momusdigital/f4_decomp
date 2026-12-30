// Functions of Havok/behavior/custom/generator/bsbehaviorgraphswap/BSBehaviorGraphSwapGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/ChildInfo.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkbNodeInfo.h"

// @f4 0x1418a4790  Havok/behavior/custom/generator/bsbehaviorgraphswap/BSBehaviorGraphSwapGenerator.cpp:28
// The destructor of IBehaviorGraphSwapSingleton: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IBehaviorGraphSwapSingleton {
public:
    virtual ~IBehaviorGraphSwapSingleton();
};

IBehaviorGraphSwapSingleton::~IBehaviorGraphSwapSingleton()
{
}

// @f4 0x1418a47b0  Havok/behavior/custom/generator/bsbehaviorgraphswap/BSBehaviorGraphSwapGenerator.cpp:37
namespace ns_BSBehaviorGraphSwapGenerator_ctor {
// src: RTTI (BSBehaviorGraphSwapGenerator : hkbGenerator : hkbNode) and Havok's class shape. Constructor: the
// generator part for node type 0x16 (its vtable is stored before the member at +0x50 is built by hkbGeneratorPartitionInfo_ctor, so
// that member, the flag bit and +0x78 belong to the generator part), then no swapped generator at +0x90.

class hkbNode;
void hkbNode_ctor_hkbNodeType(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { hkbNode_ctor_hkbNodeType(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x50 - 0x38];
};

struct hkbGeneratorPartitionInfo
{
    hkbGeneratorPartitionInfo() { hkbGeneratorPartitionInfo_ctor(); }
    void hkbGeneratorPartitionInfo_ctor() throw();

    char unk00[0x28];
};

// src: Havok (hkbGenerator)
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(int nodeType) : hkbNode(nodeType), m_syncInfo(0) { flags |= 1; }
    virtual ~hkbGenerator();

    hkbGeneratorPartitionInfo unk50;          // 50
    hkbGeneratorSyncInfo* m_syncInfo;                    // 78
};

// src: RTTI (BSBehaviorGraphSwapGenerator)
class BSBehaviorGraphSwapGenerator : public hkbGenerator
{
public:
    BSBehaviorGraphSwapGenerator();
    virtual ~BSBehaviorGraphSwapGenerator();

    char unk80[0x90 - 0x80];
    hkbGenerator* swapGenerator;            // 90
};

BSBehaviorGraphSwapGenerator::BSBehaviorGraphSwapGenerator() : hkbGenerator(0x16), swapGenerator(0)
{
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_ctor

// @f4 0x1418a4810  Havok/behavior/custom/generator/bsbehaviorgraphswap/BSBehaviorGraphSwapGenerator.cpp:46
namespace ns_BSBehaviorGraphSwapGenerator_ctor_hkFinishLoadedObjectFlag {
struct hkFinishLoadedObjectFlag
{
    int32_t m_finishing;
};

struct VariableBindingSet;
struct GeneratorPartitionInfo;
struct BSBehaviorGraphSwapGenerator;

extern const void* const hkbGenerator_vftable[];
extern const void* const BSBehaviorGraphSwapGenerator_vftable[];

void hkbNode_ctor_hkFinishLoadedObjectFlag(BSBehaviorGraphSwapGenerator* node, hkFinishLoadedObjectFlag flag);
void hkbGeneratorPartitionInfo_ctor(GeneratorPartitionInfo* partitions);

struct BSBehaviorGraphSwapGenerator
{
    const void* const* dispatch;
    uint32_t m_memSizeAndRefCount;
    VariableBindingSet* m_variableBindingSet;
    void** m_cachedBindables_m_data;
    uint32_t m_cachedBindables_m_size;
    uint32_t m_cachedBindables_m_capacityAndFlags;
    bool m_areBindablesCached;
    uint64_t m_userData;
    const char* m_name;
    uint16_t m_id;
    uint8_t m_cloneState;
    uint8_t m_type;

    GeneratorPartitionInfo& PartitionInfo()
    {
        return *reinterpret_cast<GeneratorPartitionInfo*>(reinterpret_cast<char*>(this) + 0x50);
    }

    BSBehaviorGraphSwapGenerator* BSBehaviorGraphSwapGenerator_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag flag);
};

BSBehaviorGraphSwapGenerator* BSBehaviorGraphSwapGenerator::BSBehaviorGraphSwapGenerator_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag aFlag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(this, aFlag);
    dispatch = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor(&PartitionInfo());
    m_userData |= 1;

    dispatch = BSBehaviorGraphSwapGenerator_vftable;
    if (aFlag.m_finishing)
    {
        m_type = 0x16;
    }
    return this;
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418a4860  Havok/behavior/custom/generator/bsbehaviorgraphswap/BSBehaviorGraphSwapGenerator.cpp:66
namespace ns_BSBehaviorGraphSwapGenerator_activate {
class BSBehaviorGraphSwapGenerator;
// src: reasoned; the global listener at 0x145b072d0 (slots 1 and 2 take the event and its sender)
class IBehaviorGraphSwapSingleton {
public:
    virtual void Slot00();
    virtual void OnActivateImpl(void* event, void* sender);
    virtual void OnDeactivateImpl(void* event, void* sender);
};

extern IBehaviorGraphSwapSingleton* IBehaviorGraphSwapSingleton_pInstance;

// src: reasoned; passes the event to slot 1 of the global listener, when there is one. Name unknown.
void BSBehaviorGraphSwapGenerator_activate(BSBehaviorGraphSwapGenerator* sender, void* arContext)
{
    IBehaviorGraphSwapSingleton* listener = IBehaviorGraphSwapSingleton_pInstance;
    if (listener) {
        listener->OnActivateImpl(arContext, sender);
    }
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_activate

// @f4 0x1418a4880  Havok/behavior/custom/generator/bsbehaviorgraphswap/BSBehaviorGraphSwapGenerator.cpp:72
namespace ns_BSBehaviorGraphSwapGenerator_deactivate {
class BSBehaviorGraphSwapGenerator;
// src: reasoned; the global listener at 0x145b072d0 (slots 1 and 2 take the event and its sender)
class IBehaviorGraphSwapSingleton {
public:
    virtual void Slot00();
    virtual void OnActivateImpl(void* event, void* sender);
    virtual void OnDeactivateImpl(void* event, void* sender);
};

extern IBehaviorGraphSwapSingleton* IBehaviorGraphSwapSingleton_pInstance;

// src: reasoned; passes the event to slot 2 of the global listener, when there is one. Name unknown.
void BSBehaviorGraphSwapGenerator_deactivate(BSBehaviorGraphSwapGenerator* sender, void* arContext)
{
    IBehaviorGraphSwapSingleton* listener = IBehaviorGraphSwapSingleton_pInstance;
    if (listener) {
        listener->OnDeactivateImpl(arContext, sender);
    }
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_deactivate

// @f4 0x1418a48a0  Havok/behavior/custom/generator/bsbehaviorgraphswap/BSBehaviorGraphSwapGenerator.cpp:79
namespace ns_BSBehaviorGraphSwapGenerator_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSBehaviorGraphSwapGenerator_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xa0);
    return mem ? BSBehaviorGraphSwapGenerator_ctor(mem, arg) : 0;
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_cloneNode

// @f4 0x1418a48f0  Havok/behavior/custom/generator/bsbehaviorgraphswap/BSBehaviorGraphSwapGenerator.cpp:86
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

#ifdef __clang__
// GraphTraverser::Next reads the full child count in EAX.
int BSBehaviorGraphSwapGenerator_getMaxNumChildren(Obj* self)
    __asm__("?BSBehaviorGraphSwapGenerator_getMaxNumChildren@@YA_NPEAUObj@@@Z");
int BSBehaviorGraphSwapGenerator_getMaxNumChildren(Obj* self) { return self->m_value != 0; }
#else
bool BSBehaviorGraphSwapGenerator_getMaxNumChildren(Obj* self) { return self->m_value != 0; }
#endif

// @f4 0x1418a4910  Havok/behavior/custom/generator/bsbehaviorgraphswap/BSBehaviorGraphSwapGenerator.cpp:96
extern "C" {
extern void* hkContainerHeapAllocator_s_alloc;
void __fastcall hkArrayUtil_reserve(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

__forceinline void construct(ChildInfo* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo();
    }
}

struct ChildInfoArray {
    ChildInfo* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            hkArrayUtil_reserve(&res, &hkContainerHeapAllocator_s_alloc, this, newCap, (int)sizeof(ChildInfo));
        }
        construct(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo {
    ChildInfoArray* m_childInfos;
};

struct Node {
    uint8_t pad00[0x90];
    void* m_child;

    void getChildren(int flags, ChildrenInfo& childrenInfo);
};

// Populates the child info list with the swap generator's active child node.
// src: PC_PDB_2019 0x1418a4910
void Node::getChildren(int flags, ChildrenInfo& childrenInfo) {
    (void)flags;
    if (m_child != 0) {
        childrenInfo.m_childInfos->setSize(1);
        childrenInfo.m_childInfos->m_data[0].m_node = m_child;
        childrenInfo.m_childInfos->m_data[0].m_syncToParent = 1;
    }
}

// @f4 0x1418a49f0  Havok/behavior/custom/generator/bsbehaviorgraphswap/BSBehaviorGraphSwapGenerator.cpp:112
extern "C" {
extern uint32_t hkMonitorStream_m_instance;
extern char str_TtBSBehaviorGraphSwapGenerator_generate[];
extern char str_Et[];
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern __m128 g_vectorfConstants_3_m128_f32_0;
void hkbGeneratorOutputUtils_copyGeneratorOutput(void* existing, void* slot);
}

struct ProfileEntry
{
    const char* name;
    uint32_t timestamp;
    uint32_t unk0C;
};

struct ProfileStack
{
    void* unk00;
    ProfileEntry* current;
    void* unk10;
    ProfileEntry* end;
};

static inline void profilePush(const char* name)
{
    ProfileStack* stack = (ProfileStack*)TlsGetValue(hkMonitorStream_m_instance);
    ProfileEntry* entry = stack->current;
    if (entry < stack->end)
    {
        entry->name = name;
        entry->timestamp = (uint32_t)__rdtsc();
        stack->current = entry + 1;
    }
}

struct Generator
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
};

struct GraphState
{
    int32_t unk00;
    int32_t unk04;
    uint64_t unk08;
    uint32_t unk10;
    int16_t unk14;
    uint16_t unk16;
    float unk18;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    int16_t unk30;
    int16_t unk32;
    int16_t unk34;
    uint16_t unk36;
    uint16_t unk38;
    uint16_t unk3A;
    uint8_t unk3C;
};

void BSBehaviorGraphSwapGenerator_generate(Generator* generator, void* unused, void** sourceSlot, GraphState** graphSlot)
{
    profilePush(str_TtBSBehaviorGraphSwapGenerator_generate);

    if (generator->unk90 != 0)
    {
        void* existing = *sourceSlot;
        if (graphSlot != existing && existing != 0)
            hkbGeneratorOutputUtils_copyGeneratorOutput(existing, graphSlot);
    }
    else
    {
        (*graphSlot)->unk18 = 1.0f;
        __m128 zero = _mm_setzero_ps();
        char* block = (char*)(*graphSlot) + (*graphSlot)->unk14;
        *(__m128*)block = zero;
        *(__m128*)(block + 0x10) = g_vectorfConstants_32_m128_f32_0;
        *(__m128*)(block + 0x20) = g_vectorfConstants_3_m128_f32_0;

        char* tail = (char*)(*graphSlot) + (int64_t)(*graphSlot)->unk32 * 0x30 + (*graphSlot)->unk34;
        for (int32_t i = 0; i < (((*graphSlot)->unk04 > 2 && ((*graphSlot)->unk3C & 0x10) == 0) ? (int32_t)(*graphSlot)->unk32 + 1 : 0); )
        {
            *(int32_t*)tail = 0;
            ++i;
            tail += 4;
        }
    }

    profilePush(str_Et);
}

// @f4 0x1418a4b30  Havok/behavior/custom/generator/bsbehaviorgraphswap/BSBehaviorGraphSwapGenerator.cpp:138
class BSBehaviorGraphSwapGenerator;

bool BSBehaviorGraphSwapGenerator_canRecycleOutput(const BSBehaviorGraphSwapGenerator*)
{
    return true;
}

// @f4 0x1418a4b40  Havok/behavior/custom/generator/bsbehaviorgraphswap/BSBehaviorGraphSwapGenerator.cpp:145
namespace ns_BSBehaviorGraphSwapGenerator_updateSync {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

struct hkbGeneratorSyncInfo {
    uint64_t unk00[15];
    void* unk78;
    uint64_t unk80;
    uint32_t m_playbackSpeed;
    uint16_t unk8c;
    uint8_t m_isMirrored;
};

class hkbBehaviorGraph;
struct hkbCharacter {
    void* fn[16];
    hkbBehaviorGraph* m_behaviorGraph;
};

struct hkbContext {
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
};

class hkbGenerator;
struct BSBehaviorGraphSwapGenerator {
    uint64_t unk00[15];
    hkbGeneratorSyncInfo* m_syncInfo;
    uint64_t unk80[2];
    hkbGenerator* m_pDefaultGenerator;
};

extern "C" hkbGeneratorSyncInfo* hkbBehaviorGraph_getNodeClone(void* a, void* b);
extern "C" hkbGeneratorSyncInfo* hkbGeneratorSyncInfo_ctor(void* mem);
extern "C" void hkString_memCpy(hkbGeneratorSyncInfo* dst, void* src, uint32_t sz);
extern "C" void hkbGenerator_updateSync(BSBehaviorGraphSwapGenerator* self);

void BSBehaviorGraphSwapGenerator_updateSync(BSBehaviorGraphSwapGenerator* self, const hkbContext& arContext) {
    void* p90 = self->m_pDefaultGenerator;
    if (p90) {
        void* key = arContext.m_rootBehavior;
        if (!key) {
            key = arContext.m_character->m_behaviorGraph;
        }
        void* src = hkbBehaviorGraph_getNodeClone(key, p90)->unk78;
        if (!self->m_syncInfo) {
            hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            void* mem = r->m_heap->blockAlloc(0xa8);
            self->m_syncInfo = mem ? hkbGeneratorSyncInfo_ctor(mem) : 0;
        }
        hkbGeneratorSyncInfo* dst = self->m_syncInfo;
        hkString_memCpy(dst, src, 0xa8);
        dst->m_isMirrored = 0;
    } else {
        hkbGenerator_updateSync(self);
    }
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_updateSync

// @f4 0x1418a4bf0  Havok/behavior/custom/generator/bsbehaviorgraphswap/BSBehaviorGraphSwapGenerator.cpp:60
namespace ns_BSBehaviorGraphSwapGenerator_ctor_2 {
struct VariableBindingSet;
struct BehaviorGraph;
struct BSBehaviorGraphSwapGenerator;

extern const void* const hkbGenerator_vftable[];
extern const void* const BSBehaviorGraphSwapGenerator_vftable[];

void hkbNode_ctor(BSBehaviorGraphSwapGenerator* node, const BSBehaviorGraphSwapGenerator& source);
void hkbGeneratorPartitionInfo_ctor(hkbGeneratorPartitionInfo* partitions);

struct BSBehaviorGraphSwapGenerator
{
    const void* const* dispatch;
    uint32_t m_memSizeAndRefCount;
    VariableBindingSet* m_variableBindingSet;
    void** m_cachedBindables_m_data;
    uint32_t m_cachedBindables_m_size;
    uint32_t m_cachedBindables_m_capacityAndFlags;
    bool m_areBindablesCached;
    uint64_t m_userData;
    const char* m_name;
    uint16_t m_id;
    uint8_t m_cloneState;
    uint8_t m_type;

    hkbNodeInfo* m_nodeInfo;
    hkbGeneratorPartitionInfo m_partitionInfo;
    BehaviorGraph* m_syncInfo;
    void* graphBinding;
    void* graphMetadata;
    BehaviorGraph* m_pDefaultGenerator;

    BSBehaviorGraphSwapGenerator* BSBehaviorGraphSwapGenerator_ctor(const BSBehaviorGraphSwapGenerator& source);
};

BSBehaviorGraphSwapGenerator* BSBehaviorGraphSwapGenerator::BSBehaviorGraphSwapGenerator_ctor(const BSBehaviorGraphSwapGenerator& arToCopy)
{
    hkbNode_ctor(this, arToCopy);
    dispatch = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor(&m_partitionInfo);

    dispatch = BSBehaviorGraphSwapGenerator_vftable;
    m_syncInfo = 0;
    BehaviorGraph* replacement = arToCopy.m_pDefaultGenerator;
    m_userData |= 1;
    m_pDefaultGenerator = replacement;
    return this;
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_ctor_2

// @f4 0x1418a4c60  Havok/behavior/custom/generator/bsbehaviorgraphswap/BSBehaviorGraphSwapGenerator.h:29
namespace ns_BSBehaviorGraphSwapGenerator_operator_new {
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
void* BSBehaviorGraphSwapGenerator_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_operator_new

// @f4 0x1418a4c90  Havok/behavior/custom/generator/bsbehaviorgraphswap/BSBehaviorGraphSwapGenerator.h:29
namespace ns_BSBehaviorGraphSwapGenerator_operator_delete {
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
void BSBehaviorGraphSwapGenerator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_operator_delete

// @f4 0x1418a4ce0
namespace ns_BSBehaviorGraphSwapGenerator_scalar_deleting_dtor {
void hkbGenerator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSBehaviorGraphSwapGenerator; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSBehaviorGraphSwapGenerator(void* object, uint32_t flags) {
    hkbGenerator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 160 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_scalar_deleting_dtor
