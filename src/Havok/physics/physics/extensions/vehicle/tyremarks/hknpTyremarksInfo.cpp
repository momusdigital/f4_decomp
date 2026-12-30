// Functions of Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include "shared/HashSlot.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hknpSolverIdDiscriminant.h"
#include "types/hknpTyremarksWheel.h"

// @f4 0x141f94670  Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo.cpp:35
namespace ns_hknpTyremarkPoint_ctor_hknpTyremarksInfo {
// src: PC_PDB_2019 0x141f94670
//
// hknpTyremarkPoint::hknpTyremarkPoint: a tyremark point starts at the origin on
// both sides.


class hknpTyremarkPoint
{
public:
	hknpTyremarkPoint();

	hkVector4f m_pointLeft;    // +0
	hkVector4f m_pointRight;   // +16
};

hknpTyremarkPoint::hknpTyremarkPoint()
{
	m_pointLeft.m_quad = _mm_setzero_ps();
	m_pointRight.m_quad = _mm_setzero_ps();
}
}   // namespace ns_hknpTyremarkPoint_ctor_hknpTyremarksInfo

// @f4 0x141f94690  Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo.cpp:49
// Pathing movement parameter block (RTTI: MovementParameters).
class MovementParameters {
public:
    virtual float hknpTyremarkPoint_getTyremarkStrength();

    int uiRefCount;
    int unk0C;
    int MaxRotationSpeedMult_x;
    int MaxRotationSpeedMult_y;
    int MaxRotationSpeedMult_z;
    float fMaxSpeed;
};

// Read-only accessor for the float stored at +0x1c.
float MovementParameters::hknpTyremarkPoint_getTyremarkStrength() {
    return fMaxSpeed;
}

// @f4 0x141f946a0  Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo.cpp:15
// hknpTyremarksWheel: refcounted tyre-mark container.  src: PC_PDB_2019 0x141f946a0
struct Wheel {
    void* volatile vptr;             // +0x00
    volatile uint32_t refCount;      // +0x08
    volatile uint64_t positions;     // +0x10
    volatile uint64_t points;        // +0x18
    volatile uint32_t size;          // +0x20
    volatile uint32_t capacity;      // +0x24
};

extern unsigned char hknpTyremarksWheel_vftable[];

// src: PC_PDB_2019 0x141f946a0
Wheel* hknpTyremarksWheel_ctor_hknpTyremarksInfo(Wheel* self)
{
    self->refCount = 0xffff0001;
    self->vptr = hknpTyremarksWheel_vftable;
    self->capacity = 0x80000000;
    self->points = 0;
    self->positions = 0;
    self->size = 0;
    return self;
}

// @f4 0x141f946d0  Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo.cpp:22
namespace ns_hknpTyremarksWheel_setNumPoints {
class hkMemoryAllocator;

struct hknpTyremarkPoint
{
    __m128 data0;
    __m128 data1;
};

struct hkTyremarkPointArray
{
    hknpTyremarkPoint* data;
    int size;
    int capacityAndFlags;
};

class hknpTyremarksWheel : public hkReferencedObject
{
public:
    void setNumPoints(int num_points);  // src: PC_PDB_2019 0x141f946d0

    int m_currentPosition;
    int m_numPoints;
    hkTyremarkPointArray m_tyremarkPoints;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" void hknpTyremarkPoint_ctor_hknpTyremarksInfo(hknpTyremarkPoint* point);
extern "C" void hkArrayUtil_reserveMore(void* alloc, void* array, int elementSize);

void hknpTyremarksWheel::setNumPoints(int num_points)
{
    m_numPoints = num_points;
    m_currentPosition = 0;
    if (num_points <= 0)
        return;

    hkTyremarkPointArray* arr = &m_tyremarkPoints;
    int index = 0;
    do
    {
        hknpTyremarkPoint tyrePoint;
        hknpTyremarkPoint_ctor_hknpTyremarksInfo(&tyrePoint);

        if (arr->size == (arr->capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, arr, sizeof(hknpTyremarkPoint));

        hknpTyremarkPoint* dest = arr->data + arr->size;
        if (dest != nullptr)
        {
            __m128 data02 = tyrePoint.data0;
            __m128 data12 = tyrePoint.data1;
            _mm_store_ps(reinterpret_cast<float*>(dest), data02);
            _mm_store_ps(reinterpret_cast<float*>(dest) + 4, data12);
        }

        ++arr->size;
        ++index;
    } while (index < m_numPoints);
}
}   // namespace ns_hknpTyremarksWheel_setNumPoints

// @f4 0x141f94760  Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo.cpp:54
namespace ns_hknpTyremarksWheel_addTyremarkPoint {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hknpTyremarkPoint
{
    __m128 unknown000;
    __m128 unknown010;
};

struct hknpTyremarksWheel
{
    uint8_t unknown000[0x10];
    int32_t currentEntry;
    int32_t numEntries;
    hknpTyremarkPoint* entries;
    void addTyremarkPoint(hknpTyremarkPoint& point);
};

void hknpTyremarksWheel::addTyremarkPoint(hknpTyremarkPoint& point)
{
    int32_t count = numEntries;
    int32_t index = currentEntry;
    hknpTyremarkPoint* entries = this->entries;
    __m128 zero = _mm_setzero_ps();
    int32_t slot = ((count - 1) + index) % count;
    hknpTyremarkPoint& previous = entries[slot];

    __m128 pointValue = _mm_shuffle_ps(point.unknown010, point.unknown010, 0xff);
    if (_mm_ucomieq_ss(pointValue, zero))
    {
        __m128 previousValue = _mm_shuffle_ps(previous.unknown010, previous.unknown010, 0xff);
        if (_mm_ucomieq_ss(previousValue, zero))
            return;
    }

    hknpTyremarkPoint& destination = entries[index];
    destination.unknown000 = point.unknown000;
    destination.unknown010 = point.unknown010;
    currentEntry = (currentEntry + 1) % numEntries;
}
}   // namespace ns_hknpTyremarksWheel_addTyremarkPoint

// @f4 0x141f947d0  Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo.cpp:41
namespace ns_hknpTyremarksWheel_getTyremarkPoint {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpTyremarkPoint
{
    uint8_t unknown000[0x20];
};

struct hknpTyremarksWheel
{
    uint8_t unknown000[0x10];
    int32_t m_currentPosition;
    int32_t m_numPoints;
    hknpTyremarkPoint* m_tyremarkPoints;
    const hknpTyremarkPoint& getTyremarkPoint(int point) const;
};

const hknpTyremarkPoint& hknpTyremarksWheel::getTyremarkPoint(int point) const
{
    int32_t index = (m_currentPosition + point) % m_numPoints;
    return m_tyremarkPoints[index];
}
}   // namespace ns_hknpTyremarksWheel_getTyremarkPoint

// @f4 0x141f94cb0  Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo.cpp:170
class hknpVehicleInstance;

struct hknpTyremarkPoint
{
    hkVector4f m_pointLeft;
    hkVector4f m_pointRight;
};



class hknpTyremarksInfo : public hkReferencedObject
{
public:
    virtual void getWheelTyremarksStrips(const hknpVehicleInstance* vehicle, int wheel, hkVector4f* strips_out) const;
    float m_minTyremarkEnergy;
    float m_maxTyremarkEnergy;
    hknpTyremarksWheel** m_tyremarksWheel;
};

// src: PC_PDB_2019 0x141f94cb0
void hknpTyremarksInfo::getWheelTyremarksStrips(const hknpVehicleInstance* vehicle, int wheel, hkVector4f* strips_out) const
{
    const hknpTyremarksWheel* tyremarksWheel = m_tyremarksWheel[wheel];
    int numPoints = tyremarksWheel->m_numPoints;
    for (int i = 0; i < numPoints; i++)
    {
        const hknpTyremarkPoint& point = tyremarksWheel->getTyremarkPoint(i);
        strips_out[2 * i] = point.m_pointLeft;
        strips_out[2 * i + 1] = point.m_pointRight;
    }
}

// @f4 0x141f94e10  Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo.h:58
namespace ns_hknpTyremarksWheel_operator_new {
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

void hknpTyremarksWheel_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpTyremarksWheel_operator_new

// @f4 0x141f94ec0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpTyremarkPoint_pushBack {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow


struct hkArrayUtilBase {};

struct hknpTyremarkPoint
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    hknpTyremarkPoint* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayBase_hknpTyremarkPoint_pushBack(EntryArray* array, hkMemoryAllocator& alloc, const hknpTyremarkPoint* t)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(alloc, array, 0x20);

    hknpTyremarkPoint* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = t->unk00;
        slot->unk10 = t->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArrayBase_hknpTyremarkPoint_pushBack

// @f4 0x141f94f20  Havok/common/base/container/array/hkarray.inl:76
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hknpTyremarksWheel_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141f94f70  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpTyremarksWheel_setSize {
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f94f70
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
}   // namespace ns_hkArrayBase_hknpTyremarksWheel_setSize

// @f4 0x141f94fd0  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.inl:15
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpVehicleInstance_getChassisMotion {
#define g_vectorfConstants g_vectorfConstants_2



struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};




struct hknpMotionId {unsigned value;};
struct ReadAccess { hknpThreadSafetyCheck& check; ReadAccess(hknpThreadSafetyCheck& c):check(c){check.acquireReadAccess();} ~ReadAccess(){check.releaseReadAccess();} };
struct hknpBody { unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; hknpMotionId motionId; unsigned field6c; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; };
class hknpWorld { public:  unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; hknpBody* bodies;  unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; hknpMotion* motions; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; unsigned __int64 field120; unsigned __int64 field128; unsigned __int64 field130; unsigned __int64 field138; unsigned __int64 field140; unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; unsigned __int64 field198; unsigned __int64 field1a0; unsigned __int64 field1a8; unsigned __int64 field1b0; unsigned __int64 field1b8; unsigned __int64 field1c0; unsigned __int64 field1c8; unsigned __int64 field1d0; unsigned __int64 field1d8; unsigned __int64 field1e0; unsigned __int64 field1e8; unsigned __int64 field1f0; unsigned __int64 field1f8; unsigned __int64 field200; unsigned __int64 field208; unsigned __int64 field210; unsigned __int64 field218; unsigned __int64 field220; unsigned __int64 field228; unsigned __int64 field230; unsigned __int64 field238; unsigned __int64 field240; unsigned __int64 field248; unsigned __int64 field250; unsigned __int64 field258; unsigned __int64 field260; unsigned __int64 field268; unsigned __int64 field270; unsigned __int64 field278; unsigned __int64 field280; unsigned __int64 field288; unsigned __int64 field290; unsigned __int64 field298; unsigned __int64 field2a0; unsigned __int64 field2a8; unsigned __int64 field2b0; unsigned __int64 field2b8; unsigned __int64 field2c0; unsigned __int64 field2c8; unsigned __int64 field2d0; unsigned __int64 field2d8; unsigned __int64 field2e0; unsigned __int64 field2e8; unsigned __int64 field2f0; unsigned __int64 field2f8; unsigned __int64 field300; unsigned __int64 field308; unsigned __int64 field310; unsigned __int64 field318; unsigned __int64 field320; unsigned __int64 field328; unsigned __int64 field330; unsigned __int64 field338; unsigned __int64 field340; unsigned __int64 field348; unsigned __int64 field350; unsigned __int64 field358; unsigned __int64 field360; unsigned __int64 field368; unsigned __int64 field370; unsigned __int64 field378; unsigned __int64 field380; unsigned __int64 field388; unsigned __int64 field390; unsigned __int64 field398; unsigned __int64 field3a0; unsigned __int64 field3a8; unsigned __int64 field3b0; unsigned __int64 field3b8; unsigned __int64 field3c0; unsigned __int64 field3c8; unsigned __int64 field3d0; unsigned __int64 field3d8; unsigned __int64 field3e0; unsigned __int64 field3e8; unsigned __int64 field3f0; unsigned __int64 field3f8; unsigned __int64 field400; unsigned __int64 field408; unsigned __int64 field410; unsigned __int64 field418; unsigned __int64 field420; unsigned __int64 field428; unsigned __int64 field430; unsigned __int64 field438; unsigned __int64 field440; unsigned __int64 field448; unsigned __int64 field450; unsigned __int64 field458; unsigned __int64 field460; unsigned __int64 field468; unsigned __int64 field470; unsigned __int64 field478; unsigned __int64 field480; unsigned __int64 field488; unsigned __int64 field490; unsigned __int64 field498; unsigned __int64 field4a0; unsigned __int64 field4a8; unsigned __int64 field4b0; unsigned __int64 field4b8; unsigned __int64 field4c0; unsigned __int64 field4c8; unsigned __int64 field4d0; unsigned __int64 field4d8; unsigned __int64 field4e0; unsigned __int64 field4e8; unsigned __int64 field4f0; unsigned __int64 field4f8; unsigned __int64 field500; unsigned __int64 field508; unsigned __int64 field510; unsigned __int64 field518; unsigned __int64 field520; unsigned __int64 field528; unsigned __int64 field530; unsigned __int64 field538; unsigned __int64 field540; unsigned __int64 field548; unsigned __int64 field550; unsigned __int64 field558; unsigned __int64 field560; unsigned __int64 field568; unsigned __int64 field570; unsigned __int64 field578; unsigned __int64 field580; unsigned __int64 field588; unsigned __int64 field590; unsigned __int64 field598; unsigned __int64 field5a0; unsigned __int64 field5a8; unsigned __int64 field5b0; unsigned __int64 field5b8; unsigned __int64 field5c0; unsigned __int64 field5c8; unsigned __int64 field5d0; unsigned __int64 field5d8; unsigned __int64 field5e0; unsigned __int64 field5e8; unsigned __int64 field5f0; unsigned __int64 field5f8; unsigned __int64 field600; unsigned __int64 field608; unsigned __int64 field610; unsigned __int64 field618; unsigned __int64 field620; unsigned __int64 field628; unsigned __int64 field630; unsigned __int64 field638; unsigned __int64 field640; unsigned __int64 field648; unsigned __int64 field650; unsigned __int64 field658; unsigned __int64 field660; unsigned __int64 field668; unsigned __int64 field670; unsigned __int64 field678; unsigned __int64 field680; unsigned __int64 field688; mutable hknpThreadSafetyCheck threadSafety; const hknpMotion& getMotion(hknpMotionId id) const { ReadAccess access(threadSafety); return motions[static_cast<int>(id.value)]; } const hknpBody& getBody(hknpBodyId id) const { ReadAccess access(threadSafety); return bodies[static_cast<int>(id.m_value)]; } };

struct hknpVehicleInstance:hkReferencedObject {unsigned __int64 field10;hknpBodyId chassisId;unsigned field1c;hknpWorld* world; const hknpMotion& getChassisMotion() const;};
// src: PC_PDB_2019 0x141f94fd0
const hknpMotion& hknpVehicleInstance::getChassisMotion() const {return world->getMotion(world->getBody(chassisId).motionId);}
}   // namespace ns_hknpVehicleInstance_getChassisMotion
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f95060  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.inl:10
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x668];
    unsigned char m690; // +0x690
};

void hknpThreadSafetyCheck_acquireReadAccess(void*);
void hknpThreadSafetyCheck_releaseReadAccess(void*);

void* hknpVehicleInstance_getChassisTransform(Object* apArg1)
{
    Object2* value = apArg1->m20;
    __int64 value2 = (__int64)apArg1->m18;
    hknpThreadSafetyCheck_acquireReadAccess(&apArg1->m20->m690);
    void* value3 = (uint8_t*)value->m20 + (value2 * 144);
    hknpThreadSafetyCheck_releaseReadAccess(&value->m690);
    return value3;
}

// @f4 0x141f950c0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_pushBack {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct hknpTyremarkPoint
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    hknpTyremarkPoint* data;
    int32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_pushBack(EntryArray* array, const hknpTyremarkPoint* e)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    hknpTyremarkPoint* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = e->unk00;
        slot->unk10 = e->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_pushBack

// @f4 0x141f95120  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f95120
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
}   // namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_setSize
