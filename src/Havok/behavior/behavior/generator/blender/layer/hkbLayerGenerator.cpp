// Functions of Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <windows.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "hkbGeneratorOutput.h"

// @f4 0x141eea350  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:76
namespace ns_hkbLayerGenerator_collectBindables {
struct hkbBindableCollector {
    virtual void collectBindable(void* arg);
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* arg);
};

struct hkbLayer {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables(void* arg);
};

struct hkbLayerGenerator {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    hkbLayer** m_layers_m_data;
    int m_layers_m_size;
};

void hkbLayerGenerator_collectBindables(hkbLayerGenerator* container, hkbBindableCollector& collector)
{
    collector.collectBindable(container);

    int count = container->m_layers_m_size;
    for (int i = 0; i < count; ++i) {
        hkbLayer* item = container->m_layers_m_data[i];
        item->collectBindables(&collector);
    }
}
}   // namespace ns_hkbLayerGenerator_collectBindables

// @f4 0x141eeaa40  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:213
namespace ns_hkbLayerGenerator_getMaxNumChildren {
struct hkbLayerGenerator;

struct hkbLayerGenerator
{
    uint8_t pad0[0x90];
    int m_layers_m_size; // +0x90
    uint8_t pad94[0x8];
    int m_numActiveLayers; // +0x9c
};


int hkbLayerGenerator_getMaxNumChildren(hkbLayerGenerator* apArg1, unsigned char flags)
{
    if ((flags & 1) != 0)
    {
        return apArg1->m_numActiveLayers;
    }
    return apArg1->m_layers_m_size;
}
}   // namespace ns_hkbLayerGenerator_getMaxNumChildren

// @f4 0x141eeaa60  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:225
namespace ns_hkbLayerGenerator_getChildren {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
class hkbNode : public hkReferencedObject {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
};
class hkbGenerator : public hkbNode {
  char m_generatorState[120];
};
class hkbLayer {
public:
  char m_layerPad[0x30];
  hkbGenerator *m_generator;
};
struct LayerInternalState {
  float m_weight;
  float m_timeElapsed;
  float m_onFraction;
  char m_fadingState;
  hkBool m_useMotion;
  hkBool m_syncNextFrame;
  hkBool m_isActive;
};
class hkbLayerGenerator : public hkbGenerator {
public:
  hkArray<hkbLayer *> m_layers;
  short m_indexOfSyncMasterChild;
  char m_flags;
  int m_numActiveLayers;
  hkArray<LayerInternalState> m_layerInternalStates;
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141eeaa60
void hkbLayerGenerator::getChildren(int flags, ChildrenInfo &childrenInfo) {
  unsigned int activeOnly = flags & 1;
  if (activeOnly && m_layerInternalStates.getSize() != m_layers.getSize())
    return;
  int count = 0;
  long long i = 0;
  const long long n = m_layers.getSize();
  for (; i < n; ++i) {
    if (activeOnly && !m_layerInternalStates.begin()[i].m_isActive)
      continue;
    childrenInfo.m_childInfos.setSize(count + 1);
    childrenInfo.m_childInfos[count++].m_node = m_layers.begin()[i]->m_generator;
  }
}
}   // namespace ns_hkbLayerGenerator_getChildren

// @f4 0x141eeae70  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:408
namespace ns_hkbLayerGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbLayerGenerator_ctor(uint64_t, uint64_t);

void hkbLayerGenerator_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xb8));
  if (value1 == 0) {
    return;
  }
  hkbLayerGenerator_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbLayerGenerator_cloneNode

// @f4 0x141eeaec0  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:413
namespace ns_hkbLayerGenerator_getActiveEvents {
class Object;

extern Object hkContainerHeapAllocator_s_alloc;

void hkMapBase_insert_uint64(void* stream, const char* name, uint64_t value, int flag);

struct hkbLayer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_generator;
    uint64_t unk38;
    uint64_t m_boneWeights;
    uint64_t unk48;
    int32_t m_onEventId;
    int32_t m_offEventId;
};

struct hkbLayerGenerator {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    hkbLayer** m_layers_m_data;
    int32_t m_layers_m_size;
};

void hkbLayerGenerator_getActiveEvents(const hkbLayerGenerator* container, void* activeEvents)
{
    int count = container->m_layers_m_size;
    for (int i = 0; i < count; ++i) {
        hkbLayer* entry = container->m_layers_m_data[i];
        if (entry->m_onEventId >= 0)
            hkMapBase_insert_uint64(activeEvents, reinterpret_cast<char*>(&hkContainerHeapAllocator_s_alloc), entry->m_onEventId, 1);
        if (entry->m_offEventId >= 0)
            hkMapBase_insert_uint64(activeEvents, reinterpret_cast<char*>(&hkContainerHeapAllocator_s_alloc), entry->m_offEventId, 1);
    }
}
}   // namespace ns_hkbLayerGenerator_getActiveEvents

// @f4 0x141eeaf70  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:550
namespace ns_hkbLayerGenerator_generate {
class hkaSkeleton;
struct Tracks {
    uint64_t unk00;
    uint64_t m_masterHeader_m_unused;
    uint32_t unk10;
    int16_t m_poseOffset;   // 14
    const hkQsTransformf* getPose() const { return reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(this) + m_poseOffset); }
};
struct hkbGeneratorOutput { const Tracks* m_data; };
struct hkbCharacterSetup {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_retargetingSkeletonMappers_m_data;
    uint64_t unk18;
    const hkaSkeleton* m_animationSkeleton;   // 20
};
class hkbCharacter {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_nearbyCharacters_m_data;
    uint64_t unk18;
    uint64_t m_userData;
    uint64_t unk28;
    const hkbGeneratorOutput* m_poseHolder;   // 30
    uint64_t m_name_m_stringAndFlag;
    uint64_t m_ragdollDriver_m_pntr;
    uint64_t m_ragdollInterface_m_pntr;
    uint64_t m_characterControllerDriver_m_pntr;
    uint64_t m_footIkDriver_m_pntr;
    uint64_t m_handIkDriver_m_pntr;
    uint64_t m_dockingDriver_m_pntr;
    uint64_t m_aiControlDriver_m_pntr;
    const hkbCharacterSetup* m_setup;    // 78
};
class hkbContext { public: hkbCharacter* m_character; };
class hkbGenerator {
public:
    virtual ~hkbGenerator();
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const;
};
class hkbLayerGenerator : public hkbGenerator {
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const;
};
class hkbLayerGeneratorUtils {
public:
    static void generateInternal(const hkbLayerGenerator& gen, const hkaSkeleton& skeleton, const hkQsTransformf& referencePose, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output);
};

// src: PC_PDB_2019 0x141eeaf70
void hkbLayerGenerator::generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float) const {
    const hkbCharacter* character = context.m_character;
    hkbLayerGeneratorUtils::generateInternal(*this, *character->m_setup->m_animationSkeleton, *character->m_poseHolder->m_data->getPose(), activeChildrenOutput, output);
}
}   // namespace ns_hkbLayerGenerator_generate

// @f4 0x141eeafa0  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:426
namespace ns_hkbLayerGenerator_canRecycleOutput {
struct hkbLayerGenerator;

struct hkbLayerGenerator
{
    uint8_t pad0[0x9c];
    int m_numActiveLayers; // +0x9c
};


bool hkbLayerGenerator_canRecycleOutput(const hkbLayerGenerator* apArg1)
{
    return (apArg1->m_numActiveLayers == 1);
}
}   // namespace ns_hkbLayerGenerator_canRecycleOutput

// @f4 0x141eeba70  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:535
namespace ns_hkbLayerGenerator_setLocalTime {
struct hkbLayerGenerator;

struct hkbLayerGenerator
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual void isValid();
    virtual void precompute();
    virtual void cloneNode();
    virtual void createInternalState();
    virtual void getInternalState();
    virtual void getInternalStateUser();
    virtual void setInternalState();
    virtual void setInternalStateUser();
    virtual void getActiveEvents();
    virtual void getActiveVariablesSpecial();
    virtual void generate();
    virtual void canRecycleOutput();
    virtual void updateSync();
};


void hkbLayerGenerator_setLocalTime(hkbLayerGenerator* apArg1)
{
    apArg1->updateSync();
}
}   // namespace ns_hkbLayerGenerator_setLocalTime

// @f4 0x141eeba80  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:540
namespace ns_hkbLayerGenerator_startEcho {
struct hkbLayerGenerator;

struct hkbLayerGenerator
{
    uint8_t pad0[0xb0];
    unsigned char m_initSync; // +0xb0
};


void hkbLayerGenerator_startEcho(hkbLayerGenerator* apArg1)
{
    apArg1->m_initSync = 1;
}
}   // namespace ns_hkbLayerGenerator_startEcho

// @f4 0x141eebff0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbLayer_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141eebff0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbLayer_hkContainerHeapAllocator_dtor

// @f4 0x141eec060  Havok/behavior/behavior/generator/blender/layer/hkbLayer.h:23
namespace ns_hkbLayer_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbLayer_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbLayer_operator_new

// @f4 0x141eec090  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.h:21
namespace ns_hkbLayerGenerator_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbLayerGenerator_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbLayerGenerator_operator_new

// @f4 0x141eec0c0  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbLayerGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141eec130
namespace ns_hkbLayerGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbLayerGenerator_dtor(void* self);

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
    hkbLayerGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbLayerGenerator_scalar_deleting_dtor

// @f4 0x141eec190  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbLayer_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbLayer_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbLayer_clearAndDeallocate

// @f4 0x141eec1f0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbLayer_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbLayer;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141eec1f0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbLayer*>::_pushBack(hkMemoryAllocator& alloc, hkbLayer* const& t);
}   // namespace ns_hkArrayBase_hkbLayer_pushBack

// @f4 0x141eec240  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbLayer_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkbLayer_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbLayer_reserve

// @f4 0x141eec290  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbLayerGenerator_LayerInternalState_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141eec290
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkbLayerGenerator_LayerInternalState_reserve

// @f4 0x141eec2e0  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_hkbLayer_reserveExactly {
// src: placeholder name hkArrayBase_hkbLayer_reserveExactly (the real member is an hkArray method; shape and callee from local disassembly)
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub {
    void *data; int size; int capacityAndFlags;
    hkResult hkArrayBase_hkbLayer_reserveExactly(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub::hkArrayBase_hkbLayer_reserveExactly(hkMemoryAllocator &alloc, int n)
{
    if ((capacityAndFlags & 0x3fffffff) < n)
        return hkArrayUtil::_reserve(alloc, this, n, 8);
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkbLayer_reserveExactly

// @f4 0x141eec330  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_hkbLayerGenerator_LayerInternalState_reserveExactly {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkbLayerGenerator_LayerInternalState_reserveExactly(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 0x10);
    else
        slot->value = 0;
    return slot;
}
}   // namespace ns_hkArrayBase_hkbLayerGenerator_LayerInternalState_reserveExactly

// @f4 0x141eec380  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_hkbLayer_setSize {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = bufAlloc(numBytes);
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkbLayer;

// src: PC_PDB_2019 0x141eec380
template <>
void hkArrayBase<hkbLayer*>::_setSize(hkMemoryAllocator& alloc, int n, hkbLayer* const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(hkbLayer*)));
    }
    hkArrayUtil::destruct<hkbLayer*>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<hkbLayer*>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkbLayer_setSize

// @f4 0x141eec410  Havok/common/base/container/array/hkarray.inl:310
// src: PDB 1.10.155


extern "C" {
// hkArrayUtil::_reserve  // src: PDB 1.10.155
void hkArrayUtil_reserve(hkResult* result, void* allocator, void** ppData, uint32_t capacity, uint32_t itemSize);
}

// src: PDB 1.10.155
struct hkArrayBase_hkbLayerGenerator_LayerInternalState {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<hkbLayerGenerator::LayerInternalState>::_setSize  // src: PC_PDB_2019 0x141eec410
void hkArrayBase_hkbLayerGenerator_LayerInternalState_setSize(hkArrayBase_hkbLayerGenerator_LayerInternalState* thisPtr, hkMemoryAllocator& alloc, int n)
{
    int capacity = thisPtr->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n;
        if (n < doubled)
            newCapacity = doubled;
        hkResult result;
        hkArrayUtil_reserve(&result, &alloc, &thisPtr->m_data, newCapacity, 16);
    }
    thisPtr->m_size = n;
}

// @f4 0x141eec4a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbLayer_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141eec4a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbLayer_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141eec510  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbLayer_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbLayer_hkContainerHeapAllocator_pushBack

// @f4 0x141eec570  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_hkbLayer_hkContainerHeapAllocator_reserveExactly {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator;

enum hkResultEnum
{
    HK_SUCCESS
};

struct hkResult
{
    hkResult(hkResultEnum result) : m_enum(result) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkbLayer;

// src: PC_PDB_2019 0x141eec570
template <>
hkResult hkArray<hkbLayer*, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, sizeof(hkbLayer*));
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_hkbLayer_hkContainerHeapAllocator_reserveExactly

// @f4 0x141eec5c0  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_reserveExactly_hkbLayerGenerator {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;




class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkbLayerGenerator { public: struct LayerInternalState; };

// src: PC_PDB_2019 0x141eec5c0
template <>
hkResult hkArray<hkbLayerGenerator::LayerInternalState, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    const int elementSize = 16;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, elementSize);
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_reserveExactly_hkbLayerGenerator

// @f4 0x141eec610  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_hkbLayer_hkContainerHeapAllocator_setSize {

class hkMemoryAllocator;
class hkbLayer;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int capacity, int sizeElem);
};

template <class T, class Allocator>
struct hkArray
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _setSize(int n)
    {
        int cap = getCapacity();
        if (cap < n)
        {
            int cap2 = 2 * cap;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCap, sizeof(T));
        }
    }

    void setSize(int size, const T& fill);

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

// src: PC_PDB_2019 0x141eec610
template <class T, class Allocator>
void hkArray<T, Allocator>::setSize(int size, const T& fill)
{
    _setSize(size);
    int old = m_size;
    int diff = size - old;
    T* p = m_data + old;
    for (int i = 0; i < diff; ++i)
        p[i] = fill;
    m_size = size;
}

template void hkArray<hkbLayer*, hkContainerHeapAllocator>::setSize(int, hkbLayer* const&);
}   // namespace ns_hkArray_hkbLayer_hkContainerHeapAllocator_setSize

// @f4 0x141eec6b0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hkbLayerGenerator {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141eec6b0
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_setSize_hkbLayerGenerator
