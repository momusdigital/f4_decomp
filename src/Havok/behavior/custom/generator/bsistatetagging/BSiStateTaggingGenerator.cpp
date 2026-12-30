// Functions of Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <windows.h>
#include <cstring>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/DispatchObject.h"
#include "shared/HashSlot.h"
#include "shared/hkObj.h"
#include "shared/hkbEvent.h"
#include "hkbContext.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkbStateListener.h"
#include "types/BSiStateTaggingStateListener.h"

// @f4 0x14171c540  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:45
namespace ns_BSiStateTaggingGenerator_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (BSiStateTaggingGenerator : hkbGenerator : hkbNode) and Havok's serialization shape: the
// hkFinishLoadedObjectFlag constructor. Rebuilds the node part (hkbNode_ctor_hkFinishLoadedObjectFlag) and the generator part (member at
// +0x50 rebuilt by hkbGeneratorPartitionInfo_ctor, bit 0 of the node flags), and when the object is being finished, sets the node
// type 0x14 (+0x43).


class hkbNode;
void hkbNode_ctor_hkFinishLoadedObjectFlag(hkbNode* node, hkFinishLoadedObjectFlag flag) throw();   // hkbNode(hkFinishLoadedObjectFlag)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag) { hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x43 - 0x38];
    uint8_t m_type;   // 43
    char unk44[0x50 - 0x44];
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
    hkbGenerator(hkFinishLoadedObjectFlag flag) : hkbNode(flag) { flags |= 1; }
    virtual ~hkbGenerator();

    hkbGeneratorPartitionInfo unk50;          // 50
    hkbGeneratorSyncInfo* m_syncInfo;                    // 78
};

// src: RTTI (BSiStateTaggingGenerator)
class BSiStateTaggingGenerator : public hkbGenerator
{
public:
    BSiStateTaggingGenerator(hkFinishLoadedObjectFlag flag);
    virtual ~BSiStateTaggingGenerator();
};

BSiStateTaggingGenerator::BSiStateTaggingGenerator(hkFinishLoadedObjectFlag aFlag) : hkbGenerator(aFlag)
{
    if (aFlag.m_finishing)
        m_type = 0x14;
}
}   // namespace ns_BSiStateTaggingGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x14171c590  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:68
namespace ns_BSiStateTaggingGenerator_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSiStateTaggingGenerator_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xa0);
    return mem ? BSiStateTaggingGenerator_ctor(mem, arg) : 0;
}
}   // namespace ns_BSiStateTaggingGenerator_cloneNode

// @f4 0x14171c5e0  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:75
namespace ns_BSiStateTaggingGenerator_getMaxNumChildren {
class hkbGenerator;
struct BSiStateTaggingGenerator {
    char m_pad_0x0[0x90];
    hkbGenerator* m_pDefaultGenerator;
};

#ifdef __clang__
// GraphTraverser::Next reads the full child count in EAX.
int BSiStateTaggingGenerator_getMaxNumChildren(BSiStateTaggingGenerator* self)
    __asm__("?BSiStateTaggingGenerator_getMaxNumChildren@ns_BSiStateTaggingGenerator_getMaxNumChildren@@YA_NPEAUBSiStateTaggingGenerator@1@@Z");
int BSiStateTaggingGenerator_getMaxNumChildren(BSiStateTaggingGenerator* self) { return self->m_pDefaultGenerator != 0; }
#else
bool BSiStateTaggingGenerator_getMaxNumChildren(BSiStateTaggingGenerator* self) { return self->m_pDefaultGenerator != 0; }
#endif
}   // namespace ns_BSiStateTaggingGenerator_getMaxNumChildren

// @f4 0x14171c600  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:84
namespace ns_BSiStateTaggingGenerator_getChildren {

class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int capacity, int elemSize);
};

class hkbGenerator;

struct hkbNodeChildInfo
{
    hkbNodeChildInfo() throw() : m_node(0), m_nodeInfo(0), m_word(0), m_flag(0), m_pad(0) {}
    hkbGenerator* m_node;
    hkbNode* m_nodeInfo;
    uint16_t m_word;
    uint8_t m_flag;
    uint8_t m_pad;
};

template <class T>
struct hkArray
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode
{
public:
    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>& m_childInfos;
    };
    virtual void v0();  virtual void v1();  virtual void getClassType();  virtual void deleteThisReferencedObject();
    virtual void collectBindables();  virtual void copyVariablesToMembers();  virtual void copyVariableToEnable();  virtual void activate();
    virtual void update();  virtual void handleEvent();  virtual void deactivate(); virtual void getMaxNumChildren();
    virtual void getChildren(int, ChildrenInfo& arChildrenInfo);
};

class hkbGenerator : public hkbNode
{
public:
    char pad[0x88];
};

class BSiStateTaggingGenerator : public hkbGenerator
{
public:
    virtual void getChildren(int, ChildrenInfo& arChildrenInfo);

    hkbGenerator* m_pDefaultGenerator;    // 0x90
    int m_iStateToSetAs;
    int m_iPriority;
};

// src: PC_PDB_2019 0x14171c600
void BSiStateTaggingGenerator::getChildren(int, ChildrenInfo& arChildrenInfo)
{
    if (m_pDefaultGenerator)
    {
        hkArray<hkbNodeChildInfo>& infos = arChildrenInfo.m_childInfos;
        if (infos.getCapacity() < 1)
        {
            int cap2 = infos.getCapacity() * 2;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &infos, cap2 > 1 ? cap2 : 1, sizeof(hkbNodeChildInfo));
        }
        int oldSize = infos.m_size;
        int numNew = 1 - oldSize;
        hkbNodeChildInfo* p = infos.m_data + oldSize;
        for (int i = 0; i < numNew; ++i)
            new (p + i) hkbNodeChildInfo();
        infos.m_size = 1;
        arChildrenInfo.m_childInfos.m_data[0].m_node = m_pDefaultGenerator;
        arChildrenInfo.m_childInfos.m_data[0].m_flag = 1;
    }
}
}   // namespace ns_BSiStateTaggingGenerator_getChildren

// @f4 0x14171c6e0  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:97
namespace ns_BSiStateTaggingGenerator_isValid {
struct BSiStateTaggingGenerator
{
    uint8_t unknown000[0x90];
    uint64_t m_pDefaultGenerator;
};

void hkStringPtr_operator_assign_char(void* context, const char* message);
int hkStringPtr_getLength(void* context);

bool BSiStateTaggingGenerator_isValid(const BSiStateTaggingGenerator* object, int flags, void* arErrorString)
{
    if (object->m_pDefaultGenerator == 0)
        hkStringPtr_operator_assign_char(arErrorString, "Default Generator not set.");
    return hkStringPtr_getLength(arErrorString) == 0;
}
}   // namespace ns_BSiStateTaggingGenerator_isValid

// @f4 0x14171c720  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:111
namespace ns_BSiStateTaggingGenerator_generate {
// TtBSiStateTaggingGenerator::generate
// src: STRING "TtBSiStateTaggingGenerator::generate"

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

// Thread-local slot id of hkMonitorStream and the stream's end marker.
extern uint32_t hkMonitorStream_m_instance;
extern char str_Et;

void hkbGeneratorOutputUtils_copyGeneratorOutput(void* oldValue, void* newValue);

struct hkMonitorStream {
    char* m_start;      // 0x00
    char* m_current;    // 0x08
    char* m_bufferEnd;  // 0x10
    char* m_capacity;   // 0x18
};

// Appends one 16-byte record: a payload pointer and a 32-bit time stamp.
static __forceinline void AddMonitorEvent(const void* payload)
{
    hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    char* p = stream->m_current;
    if (p < stream->m_capacity) {
        *(const void**)p = payload;
        *(uint32_t*)(p + 8) = (uint32_t)__rdtsc();
        stream->m_current = p + 16;
    }
}

void BSiStateTaggingGenerator_generate(void*, void*, void** apActiveChildrenOutput, void* arOutput)
{
    AddMonitorEvent("TtBSiStateTaggingGenerator::generate");

    void* oldValue = *apActiveChildrenOutput;
    if (arOutput != oldValue && oldValue != 0) {
        hkbGeneratorOutputUtils_copyGeneratorOutput(oldValue, arOutput);
    }

    AddMonitorEvent(&str_Et);
}
}   // namespace ns_BSiStateTaggingGenerator_generate

// @f4 0x14171c7d0  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:125
class BSiStateTaggingGenerator;

bool BSiStateTaggingGenerator_canRecycleOutput(const BSiStateTaggingGenerator*)
{
    return true;
}

// @f4 0x14171c7e0  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:132
namespace ns_BSiStateTaggingGenerator_updateSync {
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
struct BSiStateTaggingGenerator {
    uint64_t unk00[15];
    hkbGeneratorSyncInfo* m_syncInfo;
    uint64_t unk80[2];
    hkbGenerator* m_pDefaultGenerator;
};

extern "C" hkbGeneratorSyncInfo* hkbBehaviorGraph_getNodeClone(void* a, void* b);
extern "C" hkbGeneratorSyncInfo* hkbGeneratorSyncInfo_ctor(void* mem);
extern "C" void hkString_memCpy(hkbGeneratorSyncInfo* dst, void* src, uint32_t sz);
extern "C" void hkbGenerator_updateSync(BSiStateTaggingGenerator* self);

void BSiStateTaggingGenerator_updateSync(BSiStateTaggingGenerator* self, const hkbContext& arContext) {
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
}   // namespace ns_BSiStateTaggingGenerator_updateSync

// @f4 0x14171c890  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:61
namespace ns_BSiStateTaggingGenerator_ctor_2 {
struct BSiStateTaggingGenerator;
struct Arg1;


struct BSiStateTaggingGenerator
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 m_userData;
	char pad38[0x18];
	hkbGeneratorPartitionInfo m_partitionInfo;
	unsigned __int64 m_syncInfo;
	char pad80[0x10];
	unsigned __int64 m_pDefaultGenerator;
	unsigned int m_iStateToSetAs;
	unsigned int m_iPriority;
};

struct Arg1
{
	char pad00[0x90];
	unsigned __int64 u90;
	unsigned int u98;
	unsigned int u9c;
};

extern void* hkbGenerator_vftable[];
extern void* BSiStateTaggingGenerator_vftable[];
void hkbNode_ctor();
void hkbGeneratorPartitionInfo_ctor(void*);

BSiStateTaggingGenerator* BSiStateTaggingGenerator_ctor(BSiStateTaggingGenerator* apThis, Arg1* arToCopy)
{
	hkbNode_ctor();
	apThis->pVtable = hkbGenerator_vftable;
	hkbGeneratorPartitionInfo_ctor(&apThis->m_partitionInfo);
	apThis->m_syncInfo = 0;
	apThis->pVtable = BSiStateTaggingGenerator_vftable;
	apThis->m_pDefaultGenerator = arToCopy->u90;
	apThis->m_iStateToSetAs = arToCopy->u98;
	unsigned int u9c2 = arToCopy->u9c;
	apThis->m_userData = apThis->m_userData | 1;
	apThis->m_iPriority = u9c2;
	return apThis;
}
}   // namespace ns_BSiStateTaggingGenerator_ctor_2

// @f4 0x14171c910  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:142
namespace ns_BSiStateTaggingStateListener_ctor_int {
struct BSiStateTaggingStateListener;

struct BSiStateTaggingStateListener
{
	void** pVtable;
	unsigned int m_memSizeAndRefCount;
	char pad0c[0x4];
	unsigned int m_iStateToSetAs;
	unsigned int m_iPriority;
};

extern void* BSiStateTaggingStateListener_vftable[];

BSiStateTaggingStateListener* BSiStateTaggingStateListener_ctor_int(BSiStateTaggingStateListener* apThis, int aiStateToSetAs, int aiPriority)
{
	apThis->m_memSizeAndRefCount = 0xffff0001;
	apThis->m_iStateToSetAs = (unsigned int)aiStateToSetAs;
	apThis->pVtable = BSiStateTaggingStateListener_vftable;
	apThis->m_iPriority = (unsigned int)aiPriority;
	return apThis;
}
}   // namespace ns_BSiStateTaggingStateListener_ctor_int

// @f4 0x14171c940  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:147
extern const char BSiStateTaggingStateListener_vftable[];

DispatchObject* BSiStateTaggingStateListener_ctor_hkFinishLoadedObjectFlag(DispatchObject* self)
{
    self->dispatch = BSiStateTaggingStateListener_vftable;
    return self;
}

// @f4 0x14171c960  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:155
namespace ns_BSiStateTaggingStateListener_ctor_BSiStateTaggingGenerator {
struct BSiStateTaggingStateListener;
struct Arg1;

struct BSiStateTaggingStateListener
{
	void** pVtable;
	unsigned int m_memSizeAndRefCount;
	char pad0c[0x4];
	unsigned int m_iStateToSetAs;
	unsigned int m_iPriority;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

extern void* BSiStateTaggingStateListener_vftable[];

BSiStateTaggingStateListener* BSiStateTaggingStateListener_ctor_BSiStateTaggingGenerator(BSiStateTaggingStateListener* apThis, Arg1* arListener)
{
	apThis->m_memSizeAndRefCount = 0xffff0001;
	apThis->pVtable = BSiStateTaggingStateListener_vftable;
	apThis->m_iStateToSetAs = arListener->u10;
	apThis->m_iPriority = arListener->u14;
	return apThis;
}
}   // namespace ns_BSiStateTaggingStateListener_ctor_BSiStateTaggingGenerator

// @f4 0x14171c990  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:159
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword10To10And14To14(uint32_t* dest, const uint32_t* src) {
    dest[4] = src[4];
    dest[5] = src[5];
    return dest;
}

// @f4 0x14171c9b0  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:168
void BSiStateTaggingStateListener_staticClass();

void BSiStateTaggingStateListener_getClassType(void)
{
    BSiStateTaggingStateListener_staticClass();
    return;
}

// @f4 0x14171c9c0  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:174
class BSiStateTaggingStateListener;

int BSiStateTaggingStateListener_clone(const BSiStateTaggingStateListener*)
{
    return 0;
}

// @f4 0x14171c9d0  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:181
namespace ns_BSiStateTaggingStateListener_onEnterImplementation {
class IiStateTaggingListenerSingleton {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t OnStateListenerEnterImpl(uint64_t, uint64_t, uint32_t, uint32_t) = 0;
};

extern uint64_t IiStateTaggingListenerSingleton_pInstance;

void BSiStateTaggingStateListener_onEnterImplementation(BSiStateTaggingStateListener* self, uint64_t arContext, uint64_t arStateMachine)
{
    const uint64_t value1 = IiStateTaggingListenerSingleton_pInstance;
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = self->m_iPriority;
    const uint32_t value4 = self->m_iStateToSetAs;
    reinterpret_cast<IiStateTaggingListenerSingleton*>(value1)->OnStateListenerEnterImpl(arContext, arStateMachine, value4, value2);
    return;
}
}   // namespace ns_BSiStateTaggingStateListener_onEnterImplementation

// @f4 0x14171ca10  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:188
namespace ns_BSiStateTaggingStateListener_onExitImplementation {
class IiStateTaggingListenerSingleton {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t OnStateListenerExitImpl(uint64_t, uint64_t, uint32_t, uint32_t) = 0;
};

extern uint64_t IiStateTaggingListenerSingleton_pInstance;

void BSiStateTaggingStateListener_onExitImplementation(BSiStateTaggingStateListener* self, uint64_t arContext, uint64_t arStateMachine)
{
    const uint64_t value1 = IiStateTaggingListenerSingleton_pInstance;
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = self->m_iPriority;
    const uint32_t value4 = self->m_iStateToSetAs;
    reinterpret_cast<IiStateTaggingListenerSingleton*>(value1)->OnStateListenerExitImpl(arContext, arStateMachine, value4, value2);
    return;
}
}   // namespace ns_BSiStateTaggingStateListener_onExitImplementation

// @f4 0x14171ca50  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.cpp:26
struct LocalC {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char IiStateTaggingListenerSingleton_vftable;

void IiStateTaggingListenerSingleton_dtor(LocalC* self)
{
    self->vptr = &IiStateTaggingListenerSingleton_vftable;
}

// @f4 0x14171ca60  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.inl:246
namespace ns_hkbBehaviorGraph_accessSyncInfo_1 {
// src: PC_PDB_2019 0x14171ca60

struct hkbGeneratorSyncInfo;

struct hkMemoryAllocator {
    virtual void* Reserved() = 0;
    virtual void* Allocate(unsigned int size) = 0;
};

struct hkbThreadContext {
    char pad_00[0x58];
    hkMemoryAllocator* allocator;
};

struct hkbGenerator {
    char pad_00[0x78];
    hkbGeneratorSyncInfo* m_syncInfo;
};

extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;

extern hkbGeneratorSyncInfo* hkbGeneratorSyncInfo_ctor(void* mem);

hkbGeneratorSyncInfo& hkbBehaviorGraph_accessSyncInfo_1(void* self, hkbGenerator* gen)
{
    (void)self;
    if (gen->m_syncInfo == nullptr) {
        hkbThreadContext* ctx = (hkbThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* mem = ctx->allocator->Allocate(0xa8);
        gen->m_syncInfo = (mem != nullptr) ? hkbGeneratorSyncInfo_ctor(mem) : nullptr;
    }
    return *gen->m_syncInfo;
}
}   // namespace ns_hkbBehaviorGraph_accessSyncInfo_1

// @f4 0x14171caf0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.inl:290
namespace ns_hkbBehaviorGraph_copySyncInfo_0_1 {
extern "C" void* hkbBehaviorGraph_getNodeClone(void* self);
extern "C" void* hkbGeneratorSyncInfo_ctor(void* self);
extern "C" void hkString_memCpy(void* dst, void* src, uint32_t size);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct Cls {
    uint8_t unk00[0x78];
    void* unk78;
};

struct Tls {
    uint8_t unk00[0x58];
    void* unk58;
};

extern "C" void hkbBehaviorGraph_copySyncInfo_0_1(Cls* self, void* from, Cls* to)
{
    void* rax = hkbBehaviorGraph_getNodeClone(self);
    void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x78);
    if (to->unk78 == nullptr) {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        void* mem = reinterpret_cast<hkMemoryAllocator*>(obj)->blockAlloc(0xa8);
        if (mem != nullptr) {
            mem = hkbGeneratorSyncInfo_ctor(mem);
        }
        to->unk78 = mem;
    }
    void* dst = to->unk78;
    hkString_memCpy(dst, rdi, 0xa8);
    *(reinterpret_cast<uint8_t*>(dst) + 0x8e) = 0;
}
}   // namespace ns_hkbBehaviorGraph_copySyncInfo_0_1

// @f4 0x14171cb60  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.inl:262
namespace ns_hkbBehaviorGraph_getSyncInfo_0 {
struct Ret {
    char m_pad_0x0[0x78];
    void* m_value;
};

extern "C" void* hkbBehaviorGraph_getNodeClone();
void* hkbBehaviorGraph_getSyncInfo_0() { return *(void**)((char*)hkbBehaviorGraph_getNodeClone() + 0x78); }
}   // namespace ns_hkbBehaviorGraph_getSyncInfo_0

// @f4 0x14171cb80  Havok/behavior/behavior/generator/hkbGenerator.h:37
namespace ns_hkbGenerator_ctor_BSiStateTaggingGenerator {
struct hkbGeneratorPartitionInfo
{
	char data[0x28];
};

struct hkbGenerator
{
	void** pVtable;
	char pad08[0x48];
	hkbGeneratorPartitionInfo m_partitionInfo;
	unsigned __int64 m_syncInfo;
};
void hkbNode_ctor(hkbGenerator* apThis);
extern void* hkbGenerator_vftable[];
void hkbGeneratorPartitionInfo_ctor(void* apThis);

hkbGenerator* hkbGenerator_ctor_BSiStateTaggingGenerator(hkbGenerator* apThis)
{
	hkbNode_ctor(apThis);
	apThis->pVtable = hkbGenerator_vftable;
	hkbGeneratorPartitionInfo_ctor(&apThis->m_partitionInfo);
	apThis->m_syncInfo = 0;
	return apThis;
}
}   // namespace ns_hkbGenerator_ctor_BSiStateTaggingGenerator

// @f4 0x14171cbc0  Havok/behavior/behavior/generator/hkbGenerator.h:115
namespace ns_hkbGenerator_ctor_hkFinishLoadedObjectFlag {

struct hkbGenerator
{
	void** pVtable;
	char pad08[0x48];
	hkbGeneratorPartitionInfo m_partitionInfo;
};
void hkbNode_ctor_hkFinishLoadedObjectFlag(hkbGenerator* apThis);
extern void* hkbGenerator_vftable[];
void hkbGeneratorPartitionInfo_ctor(void* apThis);

hkbGenerator* hkbGenerator_ctor_hkFinishLoadedObjectFlag(hkbGenerator* apThis)
{
	hkbNode_ctor_hkFinishLoadedObjectFlag(apThis);
	apThis->pVtable = hkbGenerator_vftable;
	hkbGeneratorPartitionInfo_ctor(&apThis->m_partitionInfo);
	return apThis;
}
}   // namespace ns_hkbGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x14171cbf0  Havok/behavior/behavior/generator/hkbGenerator.h:32
namespace ns_hkbGenerator_ctor_hkbNodeType {
struct hkbGeneratorPartitionInfo
{
	char data[0x28];
};

struct hkbGenerator
{
	void** pVtable;
	char pad08[0x48];
	hkbGeneratorPartitionInfo m_partitionInfo;
	unsigned __int64 m_syncInfo;
};
void hkbNode_ctor_hkbNodeType(hkbGenerator* apThis);
extern void* hkbGenerator_vftable[];
void hkbGeneratorPartitionInfo_ctor(void* apThis);

hkbGenerator* hkbGenerator_ctor_hkbNodeType(hkbGenerator* apThis)
{
	hkbNode_ctor_hkbNodeType(apThis);
	apThis->pVtable = hkbGenerator_vftable;
	hkbGeneratorPartitionInfo_ctor(&apThis->m_partitionInfo);
	apThis->m_syncInfo = 0;
	return apThis;
}
}   // namespace ns_hkbGenerator_ctor_hkbNodeType

// @f4 0x14171ccb0  Havok/behavior/behavior/node/hkbNode.h:207
namespace ns_hkbNode_dtor {
extern "C" void hkStringPtr_dtor(void* self);
extern "C" void hkbBindable_dtor(void* self);
extern "C" void* hkbNode_vftable;
extern "C" void* imp_TlsGetValue;
extern "C" void* hkContainerHeapAllocator_s_alloc;
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkbNode {
    void* vftable;
    uint8_t unk08[0x30];
    uint8_t unk38[0x10];
    void* unk48;
};

struct Sub {
    uint8_t unk00[0x28];
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
};

extern "C" void hkbNode_dtor(hkbNode* self)
{
    Sub* sub = static_cast<Sub*>(self->unk48);
    self->vftable = &hkbNode_vftable;
    if (sub != nullptr) {
        uint32_t eax = sub->unk34;
        sub->unk30 = 0;
        if (static_cast<int32_t>(eax) >= 0) {
            void* rdx = sub->unk28;
            uint32_t count = (eax & 0x3fffffffU) * 3;
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(rdx, count << 3);
        }
        sub->unk28 = nullptr;
        sub->unk34 = 0x80000000U;
        void* tls = reinterpret_cast<void*(__stdcall*)(uint32_t)>(imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
        void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        reinterpret_cast<hkMemoryAllocator*>(obj)->blockFree(sub, 0x40);
        self->unk48 = nullptr;
    }
    hkStringPtr_dtor(&self->unk38);
    hkbBindable_dtor(self);
}
}   // namespace ns_hkbNode_dtor

// @f4 0x14171cd60
namespace ns_hkbNodeInfo_dtor {
// The global Havok memory allocator singleton: RTTI ??_R0?AVhkMemoryAllocator@@@8 at 0x14382a4e0,
// vtable ??_7hkMemoryAllocator@@6B@ at 0x142dbce88.  src: RTTI in the executable.
struct AllocVTable {
    void* rtti;                                     // +0x00
    void* (*BlockAlloc)(void*, int);                // +0x08
    void (*BlockFree)(void*, void*, int);           // +0x10
    void* (*BufAlloc)(void*, int);                  // +0x18
    void (*BufFree)(void*, void*, int);             // +0x20
};

struct AllocObject {
    AllocVTable* vtable;                            // +0x00
};

extern AllocObject hkContainerHeapAllocator_s_alloc;

class hkbNode;
class hkbBehaviorGraph;
class hkbNodeChildInfo;
struct hkbNodeInfo {
    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    hkbBehaviorGraph* m_behavior;
    hkbNode* m_rootwardmostParentClone;
    hkbNode* m_parentClone;
    hkbNodeChildInfo* m_activeChildren_m_data;       // +0x28
    uint32_t m_activeChildren_m_size;  // +0x30
    int32_t m_activeChildren_m_capacityAndFlags;  // +0x34
};

void hkbNodeInfo_dtor(hkbNodeInfo* self) {
    int32_t count = self->m_activeChildren_m_capacityAndFlags;
    self->m_activeChildren_m_size = 0;
    if (count >= 0) {
        hkContainerHeapAllocator_s_alloc.vtable->BufFree(&hkContainerHeapAllocator_s_alloc, self->m_activeChildren_m_data, (count & 0x3fffffff) * 24);
    }
    self->m_activeChildren_m_data = nullptr;
    self->m_activeChildren_m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkbNodeInfo_dtor

// @f4 0x14171cde0  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.h:33
namespace ns_BSiStateTaggingGenerator_operator_new {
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
void* BSiStateTaggingGenerator_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSiStateTaggingGenerator_operator_new

// @f4 0x14171ce10  Havok/behavior/behavior/generator/hkbGeneratorSyncInfo.h:27
namespace ns_hkbGeneratorSyncInfo_operator_new {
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


// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkbGeneratorSyncInfo_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xa8);
}
}   // namespace ns_hkbGeneratorSyncInfo_operator_new

// @f4 0x14171ce40  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.h:33
namespace ns_BSiStateTaggingGenerator_operator_delete {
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
void BSiStateTaggingGenerator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSiStateTaggingGenerator_operator_delete

// @f4 0x14171ce90  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.h:102
namespace ns_BSiStateTaggingStateListener_operator_delete {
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
void BSiStateTaggingStateListener_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSiStateTaggingStateListener_operator_delete

// @f4 0x14171cee0  Havok/behavior/behavior/generator/hkbGenerator.h:29
namespace ns_hkbGenerator_operator_delete {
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
void hkbGenerator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbGenerator_operator_delete

// @f4 0x14171cf30  Havok/behavior/behavior/node/hkbNode.h:196
namespace ns_hkbNode_operator_delete {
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
void hkbNode_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbNode_operator_delete

// @f4 0x14171cf80  Havok/behavior/behavior/node/hkbNodeInfo.h:53
namespace ns_hkbNodeInfo_operator_delete {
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


// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkbNodeInfo_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x40);
    }
}
}   // namespace ns_hkbNodeInfo_operator_delete

// @f4 0x14171cfc0  Havok/behavior/behavior/statemachine/hkbStateListener.h:29
namespace ns_hkbStateListener_operator_delete {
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
void hkbStateListener_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbStateListener_operator_delete

// @f4 0x14171d020  Havok/behavior/behavior/generator/hkbGeneratorSyncInfo.inl:17
namespace ns_hkbGeneratorSyncInfo_operator_assign {
struct Object;

struct Object
{
	char pad00[0x8e];
	unsigned char u8e;
};

unsigned __int64 hkString_memCpy(Object*, unsigned __int64, unsigned int);

void hkbGeneratorSyncInfo_operator_assign(Object* apThis, unsigned __int64 syncInfo)
{
	unsigned __int64 memCpy = hkString_memCpy(apThis, syncInfo, 0xa8);
	unsigned __int64 v0 = memCpy;
	apThis->u8e = 0;
}
}   // namespace ns_hkbGeneratorSyncInfo_operator_assign

// @f4 0x14171d060
namespace ns_BSiStateTaggingGenerator_scalar_deleting_dtor {
void hkbGenerator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSiStateTaggingGenerator; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSiStateTaggingGenerator(void* object, uint32_t flags) {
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
}   // namespace ns_BSiStateTaggingGenerator_scalar_deleting_dtor

// @f4 0x14171d0c0
namespace ns_BSiStateTaggingStateListener_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSiStateTaggingStateListener; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSiStateTaggingStateListener(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 24 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSiStateTaggingStateListener_scalar_deleting_dtor

// @f4 0x14171d120
namespace ns_hkbGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbGenerator_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x88 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbGenerator_scalar_deleting_dtor

// @f4 0x14171d180
namespace ns_hkbNode_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbNode_scalar_deleting_dtor

// @f4 0x14171d1e0
namespace ns_hkbNodeInfo_scalar_deleting_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct WorkDispatcher {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

struct ThreadLocalData {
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
    WorkDispatcher* dispatcher;
};

class hkbNodeChildInfo;
struct hkbNodeInfo {
    uint64_t m_nodeTemplate;
    uint64_t m_nodeClone;
    uint64_t m_behavior;
    uint64_t m_rootwardmostParentClone;
    uint64_t m_parentClone;
    hkbNodeChildInfo* m_activeChildren_m_data;
    uint32_t m_activeChildren_m_size;
    int32_t m_activeChildren_m_capacityAndFlags;
};

hkbNodeInfo* hkbNodeInfo_scalar_deleting_dtor(hkbNodeInfo* buffer, uint32_t flags)
{
    int32_t count = buffer->m_activeChildren_m_capacityAndFlags;
    buffer->m_activeChildren_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 24;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_activeChildren_m_data, bytes);
    }
    buffer->m_activeChildren_m_data = 0;
    buffer->m_activeChildren_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);

    if (flags & 1)
    {
        ThreadLocalData* tls = (ThreadLocalData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->dispatcher->blockFree(buffer, 0x40);
    }

    return buffer;
}
}   // namespace ns_hkbNodeInfo_scalar_deleting_dtor

// @f4 0x14171d270
namespace ns_hkbStateListener_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbStateListener_scalar_deleting_dtor

// @f4 0x14171d2d0  Havok/behavior/custom/generator/bsistatetagging/IiStateTaggingListenerSingleton.h:30
namespace ns_IiStateTaggingListenerSingleton_OnStateListenerEnter {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkbStateMachine;

class IiStateTaggingListenerSingleton
{
public:
    virtual void unknown000() = 0;
    virtual void OnStateListenerEnterImpl(const hkbContext& context, const hkbStateMachine& machine, int state, int priority) = 0;
    virtual void OnStateListenerExitImpl(const hkbContext& context, const hkbStateMachine& machine, int state, int priority) = 0;
};

extern IiStateTaggingListenerSingleton* IiStateTaggingListenerSingleton_pInstance;

void IiStateTaggingListenerSingleton_OnStateListenerEnter(const hkbContext& arContext, const hkbStateMachine& arStateMachine, int aiState, int aiPriority)
{
    IiStateTaggingListenerSingleton* instance = IiStateTaggingListenerSingleton_pInstance;
    if (instance != nullptr)
    {
        instance->OnStateListenerEnterImpl(arContext, arStateMachine, aiState, aiPriority);
    }
}
}   // namespace ns_IiStateTaggingListenerSingleton_OnStateListenerEnter

// @f4 0x14171d300  Havok/behavior/custom/generator/bsistatetagging/IiStateTaggingListenerSingleton.h:40
namespace ns_IiStateTaggingListenerSingleton_OnStateListenerExit {
struct IiStateTaggingListenerSingleton
{
    virtual void unknown000() = 0;
    virtual void OnStateListenerEnterImpl() = 0;
    virtual void OnStateListenerExitImpl(void* object, void* data, uint32_t first, uint32_t second) = 0;
};

extern IiStateTaggingListenerSingleton* IiStateTaggingListenerSingleton_pInstance;

void IiStateTaggingListenerSingleton_OnStateListenerExit(void* arContext, void* arStateMachine, int aiState, int aiPriority)
{
    IiStateTaggingListenerSingleton* service = IiStateTaggingListenerSingleton_pInstance;
    if (service != NULL)
    {
        service->OnStateListenerExitImpl(arContext, arStateMachine, aiState, aiPriority);
    }
}
}   // namespace ns_IiStateTaggingListenerSingleton_OnStateListenerExit

// @f4 0x14171d330  Havok/common/base/container/array/hkarray.inl:76
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkbNodeChildInfo_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x14171d410  Havok/behavior/behavior/generator/hkbGenerator.inl:13
namespace ns_hkbGenerator_accessSyncInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)


class hkbGeneratorSyncInfo
{
public:
    hkbGeneratorSyncInfo() throw();

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(0xa8);
    }

    char pad00[0xa8];
};

class hkbGenerator
{
public:
    hkbGeneratorSyncInfo& accessSyncInfo();

    char pad00[0x78];
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
};

// src: PC_PDB_2019 0x14171d410
hkbGeneratorSyncInfo& hkbGenerator::accessSyncInfo()
{
    if (!m_syncInfo)
        m_syncInfo = new hkbGeneratorSyncInfo();
    return *m_syncInfo;
}
}   // namespace ns_hkbGenerator_accessSyncInfo

// @f4 0x14171d470  Havok/behavior/behavior/node/hkbNode.h:229
namespace ns_hkbNode_activate {
class hkbContext;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void activate(const hkbContext& context);
};

// src: PC_PDB_2019 0x14171d470
void hkbNode::activate(const hkbContext& context)
{
}
}   // namespace ns_hkbNode_activate

// @f4 0x14171d480  Havok/behavior/behavior/node/hkbNode.h:250
namespace ns_hkbNode_deactivate {
class hkbContext;

class hkbNode
{
public:
    virtual void deactivate(hkbContext const& context);
};

// src: PC_PDB_2019 0x14171d480
void hkbNode::deactivate(hkbContext const& context)
{
}
}   // namespace ns_hkbNode_deactivate

// @f4 0x14171d490  Havok/behavior/behavior/node/hkbNode.inl:102
namespace ns_hkbNode_discardNodeInfo {
struct hkbNode;
struct hkbNodeInfo;
struct hkMemoryAllocator;
struct Object4;
struct Object5;

struct hkbNode
{
    uint8_t pad0[0x48];
    hkbNodeInfo* m48; // +0x48
    void discardNodeInfo();
};

class hkbNodeChildInfo;
struct hkbNodeInfo
{
    uint8_t pad0[0x28];
    hkbNodeChildInfo* m_activeChildren_m_data; // +0x28
    int m_activeChildren_m_size; // +0x30
    int m_activeChildren_m_capacityAndFlags; // +0x34
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void* bufFree(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58; // +0x58
};

struct Object5
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void* blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void hkbNode::discardNodeInfo()
{
    if (m48 != 0)
    {
        hkbNodeInfo* value = m48;
        int value2 = m48->m_activeChildren_m_capacityAndFlags;
        m48->m_activeChildren_m_size = 0;
        if (value2 >= 0)
        {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(value->m_activeChildren_m_data, ((value2 & 0x3fffffff) + (value2 & 0x3fffffff) * 2) * 8);
        }
        value->m_activeChildren_m_data = 0;
        value->m_activeChildren_m_capacityAndFlags = 0x80000000;
        Object4* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->blockFree(value, 0x40);
        m48 = 0;
        return;
    }
    m48 = 0;
}
}   // namespace ns_hkbNode_discardNodeInfo

// @f4 0x14171d530  Havok/behavior/behavior/node/hkbNode.h:367
namespace ns_hkbNode_getActiveEvents {
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeEvents) const;
};

// src: PC_PDB_2019 0x14171d530
void hkbNode::getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeEvents) const
{
}
}   // namespace ns_hkbNode_getActiveEvents

// @f4 0x14171d540  Havok/behavior/behavior/node/hkbNode.h:374
namespace ns_hkbNode_getActiveVariablesSpecial {
struct hkbContext;
class hkReferencedObject;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

class hkbNode
{
public:
    struct ChildrenInfo;
    virtual void deactivate(const hkbContext& context);
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const;
    virtual void getInternalState(hkReferencedObject& internalState) const;
    virtual void handleEvent(const hkbContext& context, hkbEvent e);
};

// src: PC_PDB_2019 0x14171d540
void hkbNode::getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const
{
}
}   // namespace ns_hkbNode_getActiveVariablesSpecial

// @f4 0x14171d550  Havok/behavior/behavior/node/hkbNode.h:311
namespace ns_hkbNode_getChildren {
// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    struct ChildrenInfo;
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);
};

// src: PC_PDB_2019 0x14171d550
void hkbNode::getChildren(int flags, ChildrenInfo& childrenInfo)
{
}
}   // namespace ns_hkbNode_getChildren

// @f4 0x14171d560  Havok/behavior/behavior/node/hkbNode.h:349
namespace ns_hkbNode_getInternalState {
struct hkbContext;
class hkReferencedObject;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

class hkbNode
{
public:
    struct ChildrenInfo;
    virtual void deactivate(const hkbContext& context);
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const;
    virtual void getInternalState(hkReferencedObject& internalState) const;
    virtual void handleEvent(const hkbContext& context, hkbEvent e);
};

// src: PC_PDB_2019 0x14171d560
void hkbNode::getInternalState(hkReferencedObject& internalState) const
{
}
}   // namespace ns_hkbNode_getInternalState

// @f4 0x14171d570  Havok/behavior/behavior/node/hkbNode.h:353
namespace ns_hkbNode_getInternalStateUser {
class hkbBehaviorGraph;
class hkReferencedObject;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void getInternalStateUser(const hkbBehaviorGraph& rootBehavior, hkReferencedObject& internalState) const;
};

// src: PC_PDB_2019 0x14171d570
void hkbNode::getInternalStateUser(const hkbBehaviorGraph& rootBehavior, hkReferencedObject& internalState) const
{
}
}   // namespace ns_hkbNode_getInternalStateUser

// @f4 0x14171d580  Havok/behavior/behavior/node/hkbNode.h:291
namespace ns_hkbNode_getMaxNumChildren {
// src: PC_PDB_2019 (hkbNode), 80 bytes
struct hkbNode
{
public:
    virtual int hkbNode_getMaxNumChildren(int flags);
};

// src: PC_PDB_2019 0x14171d580
int hkbNode::hkbNode_getMaxNumChildren(int flags)
{
    return 2;
}
}   // namespace ns_hkbNode_getMaxNumChildren

// @f4 0x14171d590  Havok/behavior/behavior/node/hkbNode.h:245
namespace ns_hkbNode_handleEvent {
// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void handleEvent(const hkbContext& context, const hkbEvent e);
};

// src: PC_PDB_2019 0x14171d590
void hkbNode::handleEvent(const hkbContext& context, const hkbEvent e)
{
}
}   // namespace ns_hkbNode_handleEvent

// @f4 0x14171d5a0  Havok/behavior/behavior/node/hkbNode.inl:97
namespace ns_hkbNode_hasNodeInfo {
struct hkbNode;

struct hkbNode
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
    bool hasNodeInfo();
};


bool hkbNode::hasNodeInfo()
{
    return (m48 != 0);
}
}   // namespace ns_hkbNode_hasNodeInfo

// @f4 0x14171d5b0  Havok/behavior/behavior/statemachine/hkbStateListener.h:39
namespace ns_hkbStateListener_onEnterImplementation {
class hkbContext;
class hkbStateMachine;

// src: PC_PDB_2019 (hkbStateListener), 16 bytes
class hkbStateListener
{
public:
    virtual void onEnterImplementation(const hkbContext& context, hkbStateMachine& sm);
};

// src: PC_PDB_2019 0x14171d5b0
void hkbStateListener::onEnterImplementation(const hkbContext& context, hkbStateMachine& sm)
{
}
}   // namespace ns_hkbStateListener_onEnterImplementation

// @f4 0x14171d5c0  Havok/behavior/behavior/statemachine/hkbStateListener.h:49
class hkbStateMachine;


// src: PC_PDB_2019 0x14171d5c0
void hkbStateListener::onExitImplementation(hkbContext const& context, hkbStateMachine& sm)
{
}

// @f4 0x14171d5d0  Havok/behavior/behavior/statemachine/hkbStateListener.h:44
namespace ns_hkbStateListener_onUpdateImplementation {
class hkbContext;
class hkbStateMachine;

// src: PC_PDB_2019 (hkbStateListener), 16 bytes
class hkbStateListener
{
public:
    virtual void onUpdateImplementation(const hkbContext& context, float timestep, hkbStateMachine& sm);
};

// src: PC_PDB_2019 0x14171d5d0
void hkbStateListener::onUpdateImplementation(const hkbContext& context, float timestep, hkbStateMachine& sm)
{
}
}   // namespace ns_hkbStateListener_onUpdateImplementation

// @f4 0x14171d5e0  Havok/behavior/behavior/generator/hkbGenerator.h:79

class hkbGenerator
{
public:
    virtual void preUpdate(hkbContext const& context, float timestep);
};

// src: PC_PDB_2019 0x14171d5e0
void hkbGenerator::preUpdate(hkbContext const& context, float timestep)
{
}

// @f4 0x14171d5f0  Havok/behavior/behavior/node/hkbNode.h:336
namespace ns_hkbNode_precompute {
class hkbContext;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void precompute(const hkbContext& context);
};

// src: PC_PDB_2019 0x14171d5f0
void hkbNode::precompute(const hkbContext& context)
{
}
}   // namespace ns_hkbNode_precompute

// @f4 0x14171d600  Havok/behavior/behavior/node/hkbNode.h:357
namespace ns_hkbNode_setInternalState {
class hkReferencedObject;

class hkbNode
{
public:
    virtual void setInternalState(hkReferencedObject const& internalState);
};

// src: PC_PDB_2019 0x14171d600
void hkbNode::setInternalState(hkReferencedObject const& internalState)
{
}
}   // namespace ns_hkbNode_setInternalState

// @f4 0x14171d610  Havok/behavior/behavior/node/hkbNode.h:363
class hkbNodeInternalStateInfo;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& internalState,
        hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>& nodeIdToInternalStateMap);
};

// The base node stores no user state.
// src: PC_PDB_2019 0x14171d610
void hkbNode::setInternalStateUser(const hkbContext& context, const hkReferencedObject& internalState,
    hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>& nodeIdToInternalStateMap)
{
}

// @f4 0x14171d620  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkbNodeChildInfo_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

class hkBool
{
public:
    hkBool() : m_bool(0) {}

private:
    char m_bool;
};

class hkbNode;

struct hkbNodeChildInfo
{
    hkbNodeChildInfo() : m_node(0), m_nodeClone(0) {}

    hkbNode* m_node;
    hkbNode* m_nodeClone;
    hkBool m_ignoreEvents;
    hkBool m_reset;
    hkBool m_syncToParent;
    hkBool m_stopped;
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size);
};

// src: PC_PDB_2019 0x14171d620
template <>
void hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkbNodeChildInfo));
    }
    int count = size - m_size;
    hkbNodeChildInfo* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hkbNodeChildInfo();
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkbNodeChildInfo_hkContainerHeapAllocator_setSize

// @f4 0x14171d6b0  Havok/behavior/behavior/generator/hkbGenerator.h:66
namespace ns_hkbGenerator_startEcho {
// src: PC_PDB_2019 (hkbGenerator), 136 bytes
class hkbGenerator
{
public:
    virtual void startEcho(float echoDuration);
};

// src: PC_PDB_2019 0x14171d6b0
void hkbGenerator::startEcho(float echoDuration)
{
}
}   // namespace ns_hkbGenerator_startEcho

// @f4 0x14171d6c0  Havok/behavior/behavior/node/hkbNode.h:237
namespace ns_hkbNode_update {
class hkbContext;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode {
public:
    virtual void update(const hkbContext& context, float timestep);
};

// The base node has no update of its own.
// src: PC_PDB_2019 0x14171d6c0
void hkbNode::update(const hkbContext& context, float timestep)
{
}
}   // namespace ns_hkbNode_update
