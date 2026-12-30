// Functions of Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <new>
#include "hkMultiMap.h"
#include "shared/HashSlot.h"
#include "shared/hkObj.h"
#include "hknpCollisionTypes.h"
#include "types/hknpRagdoll.h"
#include "types/hknpRagdollController.h"

// @f4 0x141a767a0  Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyController.cpp:33
namespace ns_hknpRagdollKeyFrameHierarchyController_ctor_hkArrayBase {
struct hknpRagdollKeyFrameArray
{
    void* data;
    int size;
    int capacityAndFlags;
    void Init() { data = 0; size = 0; capacityAndFlags = 0x80000000; }
};

struct hknpRagdollKeyFrameHierarchyController
{
    const void* vtable;
    char base08[0x38];
    hknpRagdollKeyFrameArray bones;
    char pad50[0x18];
    void* rootTarget;
    void* rootSource;
    char pad78[0x48];
    hknpRagdollKeyFrameArray targets;
    hknpRagdollKeyFrameArray outputs;
};

extern const void* const hknpRagdollKeyFrameHierarchyController_vftable;
void hknpRagdollController_ctor(hknpRagdollKeyFrameHierarchyController* controller, void* ragdoll, bool flag);
void hknpRagdollKeyFrameHierarchyController_init(hknpRagdollKeyFrameHierarchyController* controller, void* ragdoll, void* skeleton, bool flag);
void hknpRagdollKeyFrameHierarchyController_updateControlData_hkArrayBase(hknpRagdollKeyFrameHierarchyController* controller, void* params, void* world);

// src: RTTI hknpRagdollKeyFrameHierarchyController (constructor)
hknpRagdollKeyFrameHierarchyController* ConstructRagdollKeyFrameHierarchyController(hknpRagdollKeyFrameHierarchyController* controller, void* ragdoll, void* world, void* datas, void* controlDataIndices)
{
    hknpRagdollController_ctor(controller, ragdoll, true);
    controller->vtable = &hknpRagdollKeyFrameHierarchyController_vftable;
    controller->bones.Init();
    controller->rootTarget = 0;
    controller->rootSource = 0;
    controller->targets.Init();
    controller->outputs.Init();
    hknpRagdollKeyFrameHierarchyController_init(controller, ragdoll, world, true);
    hknpRagdollKeyFrameHierarchyController_updateControlData_hkArrayBase(controller, datas, controlDataIndices);
    return controller;
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_ctor_hkArrayBase

// @f4 0x141a76860  Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyController.cpp:99
struct Inner {
    uint8_t unk00[0x20];
    int32_t* firstValues;
    int32_t firstCount;
    uint8_t unk2c[0x1c];
    int32_t* secondValues;
    int32_t secondCount;
};

struct Container {
    uint8_t unk00[0x10];
    Inner* inner;
    uint8_t unk18[0xb8];
    int32_t* results;
};

static inline int32_t findIndex(Inner* inner, int32_t* Inner::*valuesField, int64_t count, int32_t target)
{
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0)
    {
        const int32_t* values = inner->*valuesField;
        do
        {
            if (*values == target)
                return index;
            ++i;
            ++index;
            ++values;
        } while (i < count);
    }
    return -1;
}

int32_t* hknpRagdollKeyFrameHierarchyController_getOutput(Container* container, int32_t value)
{
    Inner* inner = container->inner;
    int32_t result = 0;
    int32_t first = findIndex(inner, &Inner::firstValues, inner->firstCount, value);
    if (first == -1)
        result = -1;
    else
        result = findIndex(inner, &Inner::secondValues, inner->secondCount, first);
    return &container->results[result];
}

// @f4 0x141a768f0  Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyController.cpp:85
namespace ns_hknpRagdollKeyFrameHierarchyController_updateControlData {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hknpWorld;

namespace hknpRagdollKeyFrameHierarchyUtility {
struct ControlData {
    float m_hierarchyGain;
    float m_velocityDamping;
    float m_accelerationGain;
    float m_velocityGain;
    float m_positionGain;
    float m_positionMaxLinearVelocity;
    float m_positionMaxAngularVelocity;
    float m_snapGain;
    float m_snapMaxLinearVelocity;
    float m_snapMaxAngularVelocity;
    float m_snapMaxLinearDistance;
    float m_snapMaxAngularDistance;
};

struct RagdollControl {
    hknpRagdoll* m_ragdoll;
    hknpWorld* m_world;
    float m_deltaTime;
    const int* m_controlDataIndices;
    const float* m_boneWeights;
};
}


class hknpRagdollKeyFrameHierarchyController : public hknpRagdollController {
    hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData> m_controlDatas;
    hknpRagdollKeyFrameHierarchyUtility::RagdollControl m_ragdollControl;

public:
    void updateControlData(const hknpRagdollKeyFrameHierarchyUtility::ControlData& data);
};

// src: PC_PDB_2019 0x141a768f0
void hknpRagdollKeyFrameHierarchyController::updateControlData(
    const hknpRagdollKeyFrameHierarchyUtility::ControlData& data)
{
    m_controlDatas.clear();
    m_controlDatas._pushBack(hkContainerHeapAllocator_s_alloc, data);
    m_ragdollControl.m_controlDataIndices = nullptr;
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_updateControlData

// @f4 0x141a769b0  Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyController.cpp:92
namespace ns_hknpRagdollKeyFrameHierarchyController_updateControlData_hkArrayBase {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hknpWorld;

namespace hknpRagdollKeyFrameHierarchyUtility
{
struct ControlData
{
    float m_hierarchyGain;
    float m_velocityDamping;
    float m_accelerationGain;
    float m_velocityGain;
    float m_positionGain;
    float m_positionMaxLinearVelocity;
    float m_positionMaxAngularVelocity;
    float m_snapGain;
    float m_snapMaxLinearVelocity;
    float m_snapMaxAngularVelocity;
    float m_snapMaxLinearDistance;
    float m_snapMaxAngularDistance;
};

struct RagdollControl
{
    hknpRagdoll* m_ragdoll;
    hknpWorld* m_world;
    float m_deltaTime;
    const int* m_controlDataIndices;
    const float* m_boneWeights;
};
}


class hknpRagdollKeyFrameHierarchyController : public hknpRagdollController
{
public:
    void updateControlData(const hkArrayBase<const hknpRagdollKeyFrameHierarchyUtility::ControlData>& controlData,
                           const int* controlDataIndices);

private:
    hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData> m_controlData;
    hknpRagdollKeyFrameHierarchyUtility::RagdollControl m_ragdollControl;
};

// src: PC_PDB_2019 0x141a769b0
void hknpRagdollKeyFrameHierarchyController::updateControlData(
    const hkArrayBase<const hknpRagdollKeyFrameHierarchyUtility::ControlData>& datas,
    const int* controlDataIndices)
{
    m_controlData.clear();
    m_controlData._append(hkContainerHeapAllocator_s_alloc, datas.begin(), datas.getSize());
    m_ragdollControl.m_controlDataIndices = controlDataIndices;
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_updateControlData_hkArrayBase

// @f4 0x141a76a20  Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyController.cpp:75
namespace ns_hknpRagdollKeyFrameHierarchyController_reinitialize {

class hknpWorld;

namespace hknpRagdollKeyFrameHierarchyUtility
{
struct WorkElem { char pad[0x40]; };
void initialize(const hknpWorld* world, hknpBodyId bodyId, WorkElem& elem);
}

struct hknpRagdoll
{
    char pad00[0x20];
    hknpBodyId* m_bodyIds;      // 0x20
    char pad28[0x48 - 0x28];
    int* m_boneToBodyMap;       // 0x48
};


class hknpRagdollKeyFrameHierarchyController : public hknpRagdollController
{
public:
    void reinitialize(int boneIndex);

    char pad40[0x10];
    const hknpRagdoll* m_ragdoll;           // 0x50
    hknpWorld* m_world;                     // 0x58
    char pad60[0xc0 - 0x60];
    hknpRagdollKeyFrameHierarchyUtility::WorkElem* m_buffer;    // 0xc0
};

// src: PC_PDB_2019 0x141a76a20
void hknpRagdollKeyFrameHierarchyController::reinitialize(int boneIndex)
{
    int bodyIndex = m_ragdoll->m_boneToBodyMap[boneIndex];
    hknpBodyId bodyId = (bodyIndex != -1) ? m_ragdoll->m_bodyIds[bodyIndex] : hknpBodyId::invalid();
    if (bodyId.isValid())
        hknpRagdollKeyFrameHierarchyUtility::initialize(m_world, bodyId, m_buffer[boneIndex]);
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_reinitialize

// @f4 0x141a76ad0  Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyController.cpp:40
namespace ns_hknpRagdollKeyFrameHierarchyController_ctor_bool {
class hknpRagdoll;
class hknpWorld;
// src: reasoned - hknpRagdollKeyFrameHierarchyController constructor.

extern "C" char hknpRagdollKeyFrameHierarchyController_vftable[];

struct hknpRagdollKeyFrameHierarchyController
{
    void* m_vtbl;
    char m_pad0[0x40 - 8];
    void* m_controlDatas_m_data;
    int m_controlDatas_m_size;
    volatile int m_i4c;
    char m_pad1[0x68 - 0x50];
    void* m_ragdollControl_m_boneIndexToDataIndexMap;
    void* m_ragdollControl_m_boneWeights;
    char m_pad2[0xc0 - 0x78];
    void* m_buffer_m_data;
    int m_buffer_m_size;
    volatile int m_icc;
    void* m_latestOutput_m_data;
    int m_latestOutput_m_size;
    volatile int m_idc;
};

void hknpRagdollController_ctor(void* self, void* arg, bool flag);
void hknpRagdollKeyFrameHierarchyController_init(void* self, void* a, void* b, bool flag);

hknpRagdollKeyFrameHierarchyController* hknpRagdollKeyFrameHierarchyController_ctor_bool(hknpRagdollKeyFrameHierarchyController* self, hknpRagdoll* ragdoll, hknpWorld* world, bool initializeBuffers)
{
    hknpRagdollController_ctor(self, ragdoll, initializeBuffers);

    self->m_vtbl = hknpRagdollKeyFrameHierarchyController_vftable;
    self->m_i4c = 0x80000000;
    self->m_controlDatas_m_data = 0;
    self->m_controlDatas_m_size = 0;
    self->m_ragdollControl_m_boneIndexToDataIndexMap = 0;
    self->m_ragdollControl_m_boneWeights = 0;
    self->m_buffer_m_data = 0;
    self->m_buffer_m_size = 0;
    self->m_icc = 0x80000000;
    self->m_idc = 0x80000000;
    self->m_latestOutput_m_data = 0;
    self->m_latestOutput_m_size = 0;

    hknpRagdollKeyFrameHierarchyController_init(self, ragdoll, world, initializeBuffers);
    return self;
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_ctor_bool

// @f4 0x141a76b90  Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyController.cpp:45
namespace ns_hknpRagdollKeyFrameHierarchyController_init {
class hkMemoryAllocator;

// Shared heap allocator used by the container classes.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;




// src: reasoned name
struct hkaBone
{
    uint64_t m_name_m_stringAndFlag; // src: reasoned name
    uint64_t unk08; // src: reasoned name
};

// src: reasoned name
class hkaSkeleton
{
public:
    uint64_t unk00;              // src: reasoned name
    uint64_t unk08;              // src: reasoned name
    uint64_t m_name_m_stringAndFlag;              // src: reasoned name
    uint64_t m_parentIndices_m_data;              // src: reasoned name
    uint64_t unk20;              // src: reasoned name
    hkArray<hkaBone> m_bones;    // src: reasoned name
};

class hknpRagdoll
{
public:
    uint64_t unk00;          // src: reasoned name
    uint64_t unk08;          // src: reasoned name
    uint64_t m_data_m_pntr;          // src: reasoned name
    uint64_t m_world_m_pntr;          // src: reasoned name
    uint64_t m_bodyIds_m_data;          // src: reasoned name
    uint64_t unk28;          // src: reasoned name
    uint64_t m_constraintIds_m_data;          // src: reasoned name
    uint64_t unk38;          // src: reasoned name
    hkaSkeleton* m_skeleton; // src: reasoned name
};

class hknpWorld;

namespace hknpRagdollKeyFrameHierarchyUtility
{
    struct WorkElem
    {
        uint64_t unk00; // src: reasoned name
        uint64_t unk08; // src: reasoned name
        uint64_t unk10; // src: reasoned name
        uint64_t unk18; // src: reasoned name
        uint64_t unk20; // src: reasoned name
        uint64_t unk28; // src: reasoned name
        uint64_t unk30; // src: reasoned name
        uint64_t unk38; // src: reasoned name
    };

    struct RagdollControl
    {
        hknpRagdoll* m_ragdoll; // src: reasoned name
        hknpWorld* m_world;     // src: reasoned name
        uint64_t unk10;         // src: reasoned name
        uint64_t unk18;         // src: reasoned name
        uint64_t unk20;         // src: reasoned name
        uint64_t unk28;         // src: reasoned name
        uint64_t unk30;         // src: reasoned name
        uint64_t unk38;         // src: reasoned name
        uint64_t m_controlDatas_m_data;         // src: reasoned name
        uint64_t unk48;         // src: reasoned name
        uint64_t unk50;         // src: reasoned name
        uint64_t unk58;         // src: reasoned name
        uint64_t unk60;         // src: reasoned name
        WorkElem* m_workElems;  // src: reasoned name
    };

    // src: PC_PDB_2019 0x141a75490
    void initialize(const RagdollControl& control, WorkElem* workElems);
}

class hknpRagdollKeyFrameHierarchyController
{
public:
    virtual ~hknpRagdollKeyFrameHierarchyController();

private:
    void init(hknpRagdoll* ragdoll, hknpWorld* world, bool initializeWorkElems);

public:
    uint64_t unk08;                                                  // src: reasoned name
    hknpRagdoll* m_ragdoll;                                          // src: reasoned name
    uint64_t unk18;                                                  // src: reasoned name
    uint64_t m_desiredPose_m_data;                                                  // src: reasoned name
    uint64_t unk28;                                                  // src: reasoned name
    uint64_t m_boneStrengths_m_data;                                                  // src: reasoned name
    uint64_t unk38;                                                  // src: reasoned name
    uint64_t m_controlDatas_m_data;                                                  // src: reasoned name
    uint64_t unk48;                                                  // src: reasoned name
    hknpRagdollKeyFrameHierarchyUtility::RagdollControl m_control;   // src: reasoned name
    hkArray<hknpRagdollKeyFrameHierarchyUtility::WorkElem> m_workElems; // src: reasoned name
    hkArray<int> m_boneStates;                                       // src: reasoned name
};

// src: PC_PDB_2019 0x141a76b90
void hknpRagdollKeyFrameHierarchyController::init(hknpRagdoll* ragdoll, hknpWorld* world, bool initializeBuffers)
{
    m_control.m_ragdoll = ragdoll;
    m_control.m_world = world;
    if (initializeBuffers)
    {
        m_workElems.setSize(m_ragdoll->m_skeleton->m_bones.getSize());
        m_control.m_workElems = m_workElems.begin();
        hknpRagdollKeyFrameHierarchyUtility::initialize(m_control, m_workElems.begin());

        m_boneStates.setSize(m_ragdoll->m_skeleton->m_bones.getSize());
        for (int i = 0; i < m_boneStates.getSize(); i++)
        {
            m_boneStates[i] = 0;
        }
    }
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_init

// @f4 0x141a76ee0
namespace ns_hknpRagdollKeyFrameHierarchyController_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpRagdollKeyFrameHierarchyController_dtor(void* self);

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
    hknpRagdollKeyFrameHierarchyController_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_scalar_deleting_dtor

// @f4 0x141a77030  Havok/common/base/container/array/hkarray.inl:274
struct LocalEntryArray;

struct Object
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,LocalEntryArray*,int32_t);

void hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_ControlData_pushBack(EntryArray* array, void* lock, const Object* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (LocalEntryArray*)array, 0x30);

    Object* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    ++array->size;
}

// @f4 0x141a770d0  Havok/common/base/container/array/hkarray.inl:76
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_Output_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141a77120  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_Output_setSize {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a77120
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_Output_setSize

// @f4 0x141a771f0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hknpRagdollKeyFrameHierarchyUtility {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

struct hknpRagdollKeyFrameHierarchyUtility
{
    struct ControlData
    {
        float m_hierarchyGain;
        float m_velocityDamping;
        float m_accelerationGain;
        float m_velocityGain;
        float m_positionGain;
        float m_positionMaxLinearVelocity;
        float m_positionMaxAngularVelocity;
        float m_snapGain;
        float m_snapMaxLinearVelocity;
        float m_snapMaxAngularVelocity;
        float m_snapMaxLinearDistance;
        float m_snapMaxAngularDistance;
    };
};


template <typename T, typename A>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& e);
};

// src: PC_PDB_2019 0x141a771f0
template <>
void hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData, hkContainerHeapAllocator>::pushBack(const hknpRagdollKeyFrameHierarchyUtility::ControlData& e)
{
    typedef hknpRagdollKeyFrameHierarchyUtility::ControlData T;
    if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
    new (m_data + m_size) T(e);
    m_size++;
}
}   // namespace ns_hkArray_pushBack_hknpRagdollKeyFrameHierarchyUtility

// @f4 0x141a77290  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_Output {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem); };   // hkContainerTempAllocator::s_alloc
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int size);
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hknpRagdollKeyFrameHierarchyUtility {
public:
    struct Output { float m_value; };
};

// src: PC_PDB_2019 0x141a77290
template <>
void hkArray<hknpRagdollKeyFrameHierarchyUtility::Output, hkContainerHeapAllocator>::setSize(int size) {
    const int cap = this->getCapacity();
    if (cap < size) {
        int cc = (size < 2 * cap) ? 2 * cap : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, cc, sizeof(hknpRagdollKeyFrameHierarchyUtility::Output));
    }
    this->m_size = size;
}
}   // namespace ns_hkArray_setSize_Output
