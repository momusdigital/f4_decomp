// Functions of Havok/cloth/cloth/simcloth/hclSimClothInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>
#include "shared/ValueBuffer.h"
#include "shared/RefCounted.h"
#include "havok_base.h"
#include "shared/hclCollidable.h"
#include "types/hclShape.h"

// @f4 0x141dda810  Havok/cloth/cloth/simcloth/hclSimClothInstance.cpp:151
namespace ns_hclSimClothInstance_createCurrentPositionsPlug {
// Havok cloth setup: allocates a 0x110-byte buffer set from the thread block allocator,
// points its buffers at the source data and resets its two transforms to identity.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int size);
    virtual void BlockFree(void* p, int size);
};

struct ThreadMemory {
    uint8_t unk00[0x58];
    hkMemoryAllocator* allocator;  // +0x58
};

extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;

struct hkMatrix4f {
    __m128 col0;
    __m128 col1;
    __m128 col2;
    __m128 col3;
};

struct hclSimClothData {
    uint8_t unk00[0x58];
    void* triangles;        // +0x58
    int32_t m_triangleIndices_m_size;     // +0x60
    uint8_t unk64[0xe8];
    bool m_doNormals;        // +0x14c
};

class hkVector4f;
struct hclSimClothInstance {
    uint8_t unk00[0x10];
    hclSimClothData* setup;      // +0x10
    hkVector4f* positions;        // +0x18
    int32_t m_particlePositions_m_size;         // +0x20
    uint8_t unk24[0x14];
    hkVector4f* normals;          // +0x38
};

struct hclBuffer {
    uint8_t unk00[0x10];
    void* positions;        // +0x10
    int32_t m_positions_m_numElements; // +0x18
    uint8_t m_positions_m_stride;   // +0x1c
    int32_t m_positions_m_flags;   // +0x20
    void* triangles;        // +0x28
    int32_t m_triangles_m_numElements;  // +0x30
    uint8_t m_triangles_m_stride;   // +0x34
    uint8_t m_triangles_m_use16BitsIndices;  // +0x35
    void* normals;          // +0x38
    int32_t m_normals_m_numElements;   // +0x40
    uint8_t m_normals_m_stride;     // +0x44
    int32_t m_normals_m_flags;     // +0x48
    uint8_t unk4c[0x34];
    hkMatrix4f m_worldFromMesh;     // +0x80
    hkMatrix4f m_meshFromWorld;     // +0xc0
};

hclBuffer* hclBuffer_ctor(void* mem);

hclBuffer* hclSimClothInstance_createCurrentPositionsPlug(hclSimClothInstance* src)
{
    ThreadMemory* tm = (ThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = tm->allocator->BlockAlloc(0x110);
    hclBuffer* b = mem ? hclBuffer_ctor(mem) : 0;
    b->positions = src->positions;
    b->m_positions_m_numElements = src->m_particlePositions_m_size;
    b->m_positions_m_stride = 0x10;
    b->m_positions_m_flags = 1;
    if (src->setup->m_doNormals) {
        b->normals = src->normals;
        b->m_normals_m_numElements = src->m_particlePositions_m_size;
        b->m_normals_m_stride = 0x10;
        b->m_normals_m_flags = 1;
    } else {
        b->normals = 0;
        b->m_normals_m_numElements = 0;
        b->m_normals_m_stride = 0;
    }
    if (src->setup->m_triangleIndices_m_size > 0) {
        b->triangles = src->setup->triangles;
        b->m_triangles_m_numElements = src->setup->m_triangleIndices_m_size / 3;
        b->m_triangles_m_stride = 6;
        b->m_triangles_m_use16BitsIndices = 1;
    } else {
        b->triangles = 0;
        b->m_triangles_m_numElements = 0;
        b->m_triangles_m_stride = 0;
        b->m_triangles_m_use16BitsIndices = 0;
    }
    b->m_worldFromMesh.col0 = g_vectorfConstants_29_m128_f32_0;
    b->m_worldFromMesh.col1 = g_vectorfConstants_30_m128_f32_0;
    b->m_worldFromMesh.col2 = g_vectorfConstants_31_m128_f32_0;
    b->m_worldFromMesh.col3 = g_vectorfConstants_32_m128_f32_0;
    b->m_meshFromWorld.col0 = g_vectorfConstants_29_m128_f32_0;
    b->m_meshFromWorld.col1 = g_vectorfConstants_30_m128_f32_0;
    b->m_meshFromWorld.col2 = g_vectorfConstants_31_m128_f32_0;
    b->m_meshFromWorld.col3 = g_vectorfConstants_32_m128_f32_0;
    return b;
}
}   // namespace ns_hclSimClothInstance_createCurrentPositionsPlug

// @f4 0x141dda970  Havok/cloth/cloth/simcloth/hclSimClothInstance.cpp:200
char* hclSimClothInstance_createCurrentPositionsPlug(void* object);

// Creates the object's entry with hclSimClothInstance_createCurrentPositionsPlug and initialises it: the owner pointer (from +0x28) and cleared state;
// returns the entry.
char* hclSimClothInstance_createPreviousPositionsPlug(char* object)
{
    char* entry = hclSimClothInstance_createCurrentPositionsPlug(object);
    *reinterpret_cast<void**>(entry + 0x10) = *reinterpret_cast<void**>(object + 0x28);
    *reinterpret_cast<void**>(entry + 0x38) = 0;
    *reinterpret_cast<uint32_t*>(entry + 0x40) = 0;
    entry[0x44] = 0;
    return entry;
}

// @f4 0x141dda9a0  Havok/cloth/cloth/simcloth/hclSimClothInstance.cpp:216
namespace ns_hclSimClothInstance_addAction {
struct ArrayAllocator;
struct hclAction;

struct hclAction
{
    void* vtable;

    union ReferenceState
    {
        long word;
        struct
        {
            uint32_t references : 16;
            uint32_t ownership : 16;
        };
    } state;

    void AddReference()
    {
        if (state.ownership == 0)
            return;

        long expected;
        long desired;
        do
        {
            expected = state.word;
            desired = (expected & ~0xffff) | ((expected + 1) & 0xffff);
        } while (_InterlockedCompareExchange(&state.word, desired, expected) != expected);
    }
};
struct ObjectArray;
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(ArrayAllocator* allocator, ObjectArray* array, int32_t elementSize);

struct ObjectArray
{
    hclAction** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Append(hclAction* object)
    {
        if (count == (capacityAndFlags & 0x3fffffff))
        {
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(hclAction*));
        }
        entries[count] = object;
        ++count;
    }
};

struct hclSimClothInstance
{
    uint8_t reserved[0x110];
    ObjectArray objects;

    void hclSimClothInstance_addAction(hclAction* object);
};

// Takes a reference to the object and appends it to the container's object array.
void hclSimClothInstance::hclSimClothInstance_addAction(hclAction* action)
{
    action->AddReference();
    objects.Append(action);
}
}   // namespace ns_hclSimClothInstance_addAction

// @f4 0x141ddaad0  Havok/cloth/cloth/simcloth/hclSimClothInstance.cpp:463
namespace ns_hclSimClothInstance_updateParticlesAabb {
// One timer mark in a thread's monitor stream.
struct hkMonitorTimerCommand
{
    const char* m_commandAndMonitor;
    hkUint32 m_time0;

    void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
};

// The per-thread stream the profiling marks are written to.
struct hkMonitorStreamData
{
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    char* getEnd() const { return m_end; }
    void setEnd(char* apEnd) { m_end = apEnd; }

    void mark(const char* apCommandAndMonitor)
    {
        if (memoryAvailable())
        {
            hkMonitorTimerCommand* pCommand = reinterpret_cast<hkMonitorTimerCommand*>(getEnd());
            pCommand->m_commandAndMonitor = apCommandAndMonitor;
            pCommand->setTime();
            setEnd(reinterpret_cast<char*>(pCommand + 1));
        }
    }
};

extern hkThreadLocalData<hkMonitorStreamData*> hkMonitorStream_m_instance; // the calling thread's monitor stream
extern const char str_Et[];                             // the timer end command

class hclSimClothData;

class hclSimClothInstance : public hkReferencedObject
{
public:
    void updateParticlesAabb();

    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
    hkArray<hkVector4f> m_particleNormals;
    hkAabb m_particlesAabb;
    hkAabb m_collisionParticlesAabb;
    hkAabb m_landscapeCollisionParticlesAabb;
};

// src: PC_PDB_2019 0x141ddaad0
void hclSimClothInstance::updateParticlesAabb()
{
    hkMonitorStreamData& rStream = *hkMonitorStream_m_instance.getData();
    rStream.mark("TtUpdate Particles AABB");

    hkAabb aabb;
    aabb.setEmpty();
    const int numParticles = m_particlePositions.getSize();
    const hkVector4f* position = m_particlePositions.begin();
    for (int i = 0; i < numParticles; ++i, ++position)
    {
        aabb.includePoint(*position);
    }
    m_particlesAabb = aabb;

    rStream.mark(str_Et);
}
}   // namespace ns_hclSimClothInstance_updateParticlesAabb

// @f4 0x141ddaf30  Havok/cloth/cloth/simcloth/hclSimClothInstance.cpp:541
// Returns the object's override at +0x1D8, or else the part at +0x10 of the object its +0x10 points to.
char* hclSimClothInstance_getSimulationInfo(const char* object)
{
    char* found = *reinterpret_cast<char* const*>(object + 0x1D8);
    if (!found) {
        found = *reinterpret_cast<char* const*>(object + 0x10) + 0x10;
    }
    return found;
}

// @f4 0x141ddb040  Havok/cloth/cloth/simcloth/hclSimClothInstance.cpp:231
namespace ns_hclSimClothInstance_enableCollisionAabbsUpdate {
struct hclSimClothInstance {
    char m_pad[0x1c8];
    unsigned char m_updateCollisionAabbs;
    void enableCollisionAabbsUpdate(bool v);
};

void hclSimClothInstance::enableCollisionAabbsUpdate(bool enable) { m_updateCollisionAabbs = enable; }
}   // namespace ns_hclSimClothInstance_enableCollisionAabbsUpdate

// @f4 0x141ddb050  Havok/cloth/cloth/simcloth/hclSimClothInstance.cpp:236
namespace ns_hclSimClothInstance_getRuntimeCollidable {
// src: PC_PDB_2019 0x141ddb050
class hclCollidable;
namespace hkString { int strCmp(const char* a, const char* b); }
class hclCollidable { public: char pad0[0x10]; hkStringPtr m_name; char pad1[0x78]; };
class hclSimClothData { public: char pad[0xb0]; unsigned int m_numCollidables; };
class hclSimClothInstance {
public:
    const hclCollidable* getRuntimeCollidable(const char* collidableName) const;
    char pad0[0x10];
    const hclSimClothData* m_simClothData;
    char pad1[0xe8 - 0x18];
    unsigned int m_nWorld;
    char pad2[0x1b8 - 0xec];
    int m_runtimeCollidablesSize;
    int m_runtimeCollidablesCapacity;
    hclCollidable* m_runtimeCollidables;
};
const hclCollidable* hclSimClothInstance::getRuntimeCollidable(const char* collidableName) const
{
    if (!m_runtimeCollidables) return 0;
    unsigned int n0 = m_simClothData->m_numCollidables;
    unsigned int n1 = m_nWorld;
    for (unsigned int i = 0; i < n0; i++) {
        const hclCollidable* c = &m_runtimeCollidables[i];
        const char* nm = c->m_name.cString();
        int r;
        if (nm) { r = collidableName ? hkString::strCmp(nm, collidableName) : 1; }
        else r = collidableName ? -1 : 0;
        if (r == 0) return c;
    }
    for (unsigned int i = 0; i < n1; i++) {
        const hclCollidable* c = &m_runtimeCollidables[n0 + i];
        const char* nm = c->m_name.cString();
        int r;
        if (nm) { r = collidableName ? hkString::strCmp(nm, collidableName) : 1; }
        else r = collidableName ? -1 : 0;
        if (r == 0) return c;
    }
    return 0;
}
}   // namespace ns_hclSimClothInstance_getRuntimeCollidable

// @f4 0x141ddb240  Havok/cloth/cloth/simcloth/hclSimClothInstance.cpp:295
namespace ns_hclSimClothInstance_isPinchDetectionRequired {
template <class T>
struct ObjectArray
{
    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct SlotState
{
    bool enabled;
    uint8_t unk01;
    uint16_t unk02;
    uint32_t unk04;
};

// Owner of the slot table: slot states at +0x118, slot count at +0x148.
struct hclSimClothData
{
    SlotState* GetSlots() const { return *reinterpret_cast<SlotState* const*>(reinterpret_cast<const uint8_t*>(this) + 0x118); }
    uint32_t GetSlotCount() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x148); }
};

struct Member
{
    uint8_t IsActive() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x80); }
};

struct Group
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t count;
};

// Settings block returned by the controller; flag byte at +0x1d.
struct Settings
{
    uint8_t IsEnabled() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x1d); }
};

struct hclSimClothInstance
{
    void* vtable;
    void* unk08;
    hclSimClothData* owner;
    uint64_t m_particlePositions_m_data;
    uint64_t unk20;
    uint64_t m_particlePositionsPrevious_m_data;
    uint64_t unk30;
    uint64_t m_particleNormals_m_data;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t m_constraintInstanceDatas_m_data;
    uint64_t unkB8;
    uint64_t m_antiPinchConstraintInstanceDatas_m_data;
    uint64_t unkC8;
    ObjectArray<void*> slotObjects;
    ObjectArray<Member*> members;
    hclCollidable* target;
    Group* first;
    Group* second;

    Settings* hclSimClothInstance_getSimulationInfo();
    bool hclSimClothInstance_isPinchDetectionRequired();
};

// Returns whether more than one participant is active.
bool hclSimClothInstance::hclSimClothInstance_isPinchDetectionRequired()
{
    int count = 0;
    for (int i = 0; i < slotObjects.size; ++i)
    {
        if (slotObjects.data[i] && owner->GetSlots()[i].enabled)
            ++count;
    }
    for (int i = 0; i < members.size; ++i)
    {
        Member* member = members.data[i];
        if (member && member->IsActive())
            ++count;
    }
    if (hclSimClothInstance_getSimulationInfo()->IsEnabled())
    {
        if ((first && first->count) || (second && second->count))
        {
            if (owner->GetSlotCount() > 0 && target)
                ++count;
        }
    }
    return count > 1;
}
}   // namespace ns_hclSimClothInstance_isPinchDetectionRequired

// @f4 0x141ddb480  Havok/cloth/cloth/simcloth/hclSimClothInstance.cpp:350
namespace ns_hclSimClothInstance_removeLandscapeCollision {
struct hkReferencedObject {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
};

struct hclCollidable {
    uint8_t unk00[0x08];
    union {
        uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t lockCount;
            uint16_t waiterCount;
        };
    };
};

class hclCollisionTriangles;
class hclCollisionConvexes;
struct hclSimClothInstance {
    uint8_t unk00[0xf0];
    hclCollidable* m_landscapePlanes;
    hclCollisionTriangles* m_landscapeTriangles;
    hclCollisionConvexes* m_landscapeConvexes;
    void removeLandscapeCollision();
};

void hclSimClothInstance_enableCollisionAabbsUpdate(hclSimClothInstance* owner, uint32_t mode);

void hclSimClothInstance::removeLandscapeCollision()
{
    hclCollidable* guard = m_landscapePlanes;
    if (guard->waiterCount != 0) {
        uint32_t observed;
        uint32_t desired;
        do {
            observed = guard->m_memSizeAndRefCount;
            desired = (observed - 1) ^ observed;
            desired = (desired & 0xffff) ^ observed;
        } while (_InterlockedCompareExchange((long*)&guard->m_memSizeAndRefCount, desired, observed) != observed);
        if ((uint16_t)desired == 0) {
            ((hkReferencedObject*)guard)->deleteThisReferencedObject();
        }
    }

    m_landscapePlanes = nullptr;
    m_landscapeTriangles = nullptr;
    m_landscapeConvexes = nullptr;
    hclSimClothInstance_enableCollisionAabbsUpdate(this, 0);
}
}   // namespace ns_hclSimClothInstance_removeLandscapeCollision

// @f4 0x141ddb560  Havok/common/base/memory/router/hkMemoryRouter.h:296
namespace ns_hkDeallocate_hclCollidable {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_easyFree(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void hkDeallocate_hclCollidable(void* ptr) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_easyFree(r->m_heap, ptr);
}
}   // namespace ns_hkDeallocate_hclCollidable

// @f4 0x141ddb710  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_dtor_hclSimClothInstance {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclCollidable_hkContainerHeapAllocator_dtor_hclSimClothInstance(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_dtor_hclSimClothInstance

// @f4 0x141ddb770  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclSimClothInstance {
// The Havok container heap allocator; slot 4 frees a buffer.
struct hkMemoryAllocator {
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct ConstraintInstanceData {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    ConstraintInstanceData* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_dtor_hclSimClothInstance();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_dtor_hclSimClothInstance()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(ConstraintInstanceData)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_dtor_hclSimClothInstance

// @f4 0x141ddb7d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclActionSpuDispatchId_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_hclActionSpuDispatchId_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hclActionSpuDispatchId_hkContainerHeapAllocator_dtor

// @f4 0x141ddb860  Havok/cloth/cloth/collide/hclCollidable.inl:26
namespace ns_hclCollidable_dtor {
extern "C" void hkStringPtr_dtor(void* self);
extern "C" void* hclCollidable_vftable;
extern "C" void* hkBaseObject_vftable;

struct hclCollidable {
    void* vtable;
    uint8_t unk08[0x80];
    void* m_shape;
};


extern "C" void hclCollidable_dtor(hclCollidable* self)
{
    self->vtable = &hclCollidable_vftable;
    RefCounted* rc = static_cast<RefCounted*>(self->m_shape);
    if (*reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(rc) + 0xa) != 0) {
        long old;
        long val;
        do {
            old = rc->refCount;
            val = old - 1;
            val ^= old;
            val = (val & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(&rc->refCount, val, old) != old);
        if ((val & 0xffff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[3])(rc);
        }
    }
    hkStringPtr_dtor(&self->unk08[8]);
    self->vtable = &hkBaseObject_vftable;
}
}   // namespace ns_hclCollidable_dtor

// @f4 0x141ddb8d0  Havok/cloth/cloth/simcloth/hclSimClothData.h:147
namespace ns_hclSimClothData_OverridableSimulationInfo_operator_new {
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
void* hclSimClothData_OverridableSimulationInfo_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hclSimClothData_OverridableSimulationInfo_operator_new

// @f4 0x141ddb900  Havok/cloth/cloth/collide/hclCollidable.h:29
namespace ns_hclCollidable_operator_new {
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
void* hclCollidable_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclCollidable_operator_new

// @f4 0x141ddb930  Havok/cloth/cloth/collide/shape/pointcontactplanes/hclPointContactPlanesShape.h:20
namespace ns_hclPointContactPlanesShape_operator_new {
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
void* hclPointContactPlanesShape_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclPointContactPlanesShape_operator_new

// @f4 0x141ddb960  Havok/cloth/cloth/simcloth/hclSimClothData.h:147
namespace ns_hclSimClothData_OverridableSimulationInfo_operator_delete {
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
void hclSimClothData_OverridableSimulationInfo_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hclSimClothData_OverridableSimulationInfo_operator_delete

// @f4 0x141ddb9a0  Havok/cloth/cloth/collide/hclCollidable.h:29
namespace ns_hclCollidable_operator_delete {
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
void hclCollidable_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclCollidable_operator_delete

// @f4 0x141ddb9f0  Havok/cloth/cloth/simcloth/hclSimClothInstance.h:34
namespace ns_hclSimClothInstance_operator_delete {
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
void hclSimClothInstance_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclSimClothInstance_operator_delete

// @f4 0x141ddba90
namespace ns_hclCollidable_scalar_deleting_dtor {
void hclCollidable_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclCollidable; REASONED destroys the object and conditionally releases its storage.
void* DeletehclCollidable(void* object, uint32_t flags) {
    hclCollidable_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 144 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclCollidable_scalar_deleting_dtor

// @f4 0x141ddbaf0
namespace ns_hclSimClothInstance_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)


// Stand-in for hclSimClothInstance (src: RTTI); its destructor is hclSimClothInstance_dtor.
class hclSimClothInstance_dtor_
{
public:
    virtual ~hclSimClothInstance_dtor_();

    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        hclSimClothInstance_dtor_* object = static_cast<hclSimClothInstance_dtor_*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* hclSimClothInstance_scalar_deleting_dtor(uint32_t flags);

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[0x1E0 - 0xC];
};

// Deleting destructor.

void* hclSimClothInstance_dtor_::hclSimClothInstance_scalar_deleting_dtor(uint32_t flags)
{
    this->hclSimClothInstance_dtor_::~hclSimClothInstance_dtor_();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hclSimClothInstance_scalar_deleting_dtor

// @f4 0x141ddbb50  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclCollidable_clearAndDeallocate_hclSimClothInstance {
typedef void* Element;
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hclCollidable_clearAndDeallocate_hclSimClothInstance(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclCollidable_clearAndDeallocate_hclSimClothInstance(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclCollidable_clearAndDeallocate_hclSimClothInstance

// @f4 0x141ddbbb0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hclSimClothInstance {
struct ConstraintInstanceData { void* agent; void* collidable; };

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    ConstraintInstanceData* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_hclSimClothInstance(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_hclSimClothInstance(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(ConstraintInstanceData));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hclSimClothInstance

// @f4 0x141ddbc10  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclActionSpuDispatchId_clearAndDeallocate {
typedef float Element;

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hclActionSpuDispatchId_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclActionSpuDispatchId_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclActionSpuDispatchId_clearAndDeallocate

// @f4 0x141ddbc70  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hclSimClothInstance_ConstraintInstanceData_expandOne {
struct ConstraintInstanceData { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    ConstraintInstanceData* data;
    int count;
    int capacity;
    ConstraintInstanceData& hkArrayBase_hclSimClothInstance_ConstraintInstanceData_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
ConstraintInstanceData& Array::hkArrayBase_hclSimClothInstance_ConstraintInstanceData_expandOne(Allocator& alloc)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, this, sizeof(ConstraintInstanceData));
    return data[count++];
}
}   // namespace ns_hkArrayBase_hclSimClothInstance_ConstraintInstanceData_expandOne

// @f4 0x141ddbcc0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hclCollidable_pushBack_hclSimClothInstance {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hclCollidable_pushBack_hclSimClothInstance(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hclCollidable_pushBack_hclSimClothInstance(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hclCollidable_pushBack_hclSimClothInstance

// @f4 0x141ddbd50  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_clearAndDeallocate_hclSimClothInstance {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclCollidable_hkContainerHeapAllocator_clearAndDeallocate_hclSimClothInstance(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_clearAndDeallocate_hclSimClothInstance

// @f4 0x141ddbdb0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclSimClothInstance {
// The Havok container heap allocator; slot 4 frees a buffer.
struct hkMemoryAllocator {
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct ConstraintInstanceData {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    ConstraintInstanceData* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_hclSimClothInstance();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_hclSimClothInstance()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(ConstraintInstanceData)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hclSimClothInstance

// @f4 0x141ddbe10  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclActionSpuDispatchId {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hclActionSpuDispatchId(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclActionSpuDispatchId

// @f4 0x141ddbe70  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hclSimClothInstance {
struct ConstraintInstanceData
{
    uint64_t first;
    uint64_t m_data;
};

struct Array
{
    ConstraintInstanceData *data;
    int32_t size;
    uint32_t capacity;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void *allocator, Array *array, unsigned int elementSize);

ConstraintInstanceData *hkArray_expandOne_hclSimClothInstance(Array *array)
{
    if (array->size == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 16);
    return &array->data[array->size++];
}
}   // namespace ns_hkArray_expandOne_hclSimClothInstance

// @f4 0x141ddbf60  Havok/cloth/cloth/simcloth/hclSimClothInstance.inl:66
namespace ns_hclSimClothInstance_isLandscapeCollisionEnabled {
// src: PC_PDB_2019 0x141ddbf60
struct hclSimClothData
{
    struct OverridableSimulationInfo
    {
        char pad[0x1d];
        bool m_landscapeCollision; // 0x1d
    };
    char pad[0x148];
    unsigned int m_numLandscapeParticles; // 0x148
};

struct hclCollidableList_x
{
    char pad[0x18];
    int m_size; // 0x18
};

class hclSimClothInstance
{
public:
    bool isLandscapeCollisionEnabled() const;
    const hclSimClothData::OverridableSimulationInfo& getSimulationInfo() const;
    char pad[0x10];
    const hclSimClothData* m_simClothData;  // 0x10
    char pad18[0xd8];
    hclCollidable* m_landscapeCollidable;            // 0xf0
    hclCollidableList_x* m_collidablesA;    // 0xf8
    hclCollidableList_x* m_collidablesB;    // 0x100
};

bool hclSimClothInstance::isLandscapeCollisionEnabled() const
{
    if (!getSimulationInfo().m_landscapeCollision)
        return false;
    return ((m_collidablesA && m_collidablesA->m_size) || (m_collidablesB && m_collidablesB->m_size))
        && m_simClothData->m_numLandscapeParticles > 0 && m_landscapeCollidable != 0;
}
}   // namespace ns_hclSimClothInstance_isLandscapeCollisionEnabled

// @f4 0x141ddbfd0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_pushBack_hclSimClothInstance {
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
}   // namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_pushBack_hclSimClothInstance
