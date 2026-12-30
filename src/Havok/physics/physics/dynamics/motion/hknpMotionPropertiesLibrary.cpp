// Functions of Havok/physics/physics/dynamics/motion/hknpMotionPropertiesLibrary in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include <new>
#include "BSTArray.h"
#include <stdlib.h>
#include "shared/Vector4.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "hknpCollisionTypes.h"
#include "shared/hkPtrAndInt.h"
#include "types/hknpMotionPropertiesIdBaseDiscriminant.h"

// @f4 0x1416e6f40  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hknpMotionPropertiesLibrary(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x1416e6f70  Havok/physics/physics/dynamics/motion/hknpMotionPropertiesLibrary.cpp:18
namespace ns_hknpMotionPropertiesLibrary_ctor_int {

struct hkSignal {
    hkSignal() throw() : slots(0) {}
    void* slots;
};

struct hkFreeListArray {
    hkFreeListArray() throw() : elements(0), numElements(0), firstFree(0x80000000), lastFree(-1) {}
    void* elements;
    int numElements;
    uint32_t firstFree;
    int lastFree;
};

class hknpMotionPropertiesLibrary : public hkReferencedObject {
public:
    hknpMotionPropertiesLibrary(int initialCapacity) throw();
    virtual ~hknpMotionPropertiesLibrary();

    hkSignal m_entryAddedSignal;
    hkSignal m_entryModifiedSignal;
    hkSignal m_entryRemovedSignal;
    hkFreeListArray m_entries;
};

// src: PC_PDB_2019 0x1416e6f70
hknpMotionPropertiesLibrary::hknpMotionPropertiesLibrary(int initialCapacity) throw()
{
}
}   // namespace ns_hknpMotionPropertiesLibrary_ctor_int

// @f4 0x1416e6fb0  Havok/physics/physics/dynamics/motion/hknpMotionPropertiesLibrary.cpp:33
namespace ns_hknpMotionPropertiesLibrary_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (??_7hknpMotionPropertiesLibrary@@6B@ at 0x142dc1398) — default
// constructor of the motion-properties library.

extern "C" char hknpMotionPropertiesLibrary_vftable[];  // ??_7hknpMotionPropertiesLibrary@@6B@

struct hknpMotionPropertiesLibrary
{
    void* m_pVtable;         // 0x00
    uint8_t m_auGap08[0x08]; // 0x08
    void* m_p10;             // 0x10
    void* m_p18;             // 0x18
    void* m_p20;             // 0x20

    hknpMotionPropertiesLibrary();
};

hknpMotionPropertiesLibrary::hknpMotionPropertiesLibrary()
{
    m_pVtable = hknpMotionPropertiesLibrary_vftable;
    m_p10 = 0;
    m_p18 = 0;
    m_p20 = 0;
}
}   // namespace ns_hknpMotionPropertiesLibrary_ctor_hkFinishLoadedObjectFlag

// @f4 0x1416e6fe0  Havok/physics/physics/dynamics/motion/hknpMotionPropertiesLibrary.cpp:38
namespace ns_hknpMotionPropertiesLibrary_initialize {
extern const __m128 hkMath_hkSse_floatThree;
extern const __m128 hkMath_hkSse_floatHalf;


class hknpWorld {
public:
    const hkVector4f& getGravity() const
    {
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_gravity;
    }

    const hkSimdFloat32& getCollisionTolerance() const
    {
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_collisionTolerance;
    }

private:
    unsigned char m_worldState[0x3c0];
    hkSimdFloat32 m_collisionTolerance;
    unsigned char m_simulationState[0x1e0];
    hkVector4f m_gravity;
    unsigned char m_worldExtensions[0xd0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct hknpMotionPropertiesId : hkHandle<hkUint16, 65535, hknpMotionPropertiesIdBaseDiscriminant> {
    enum Preset { PRESET_DYNAMIC = 1, PRESET_COUNT = 5 };
};

class __declspec(align(16)) hknpMotionProperties {
public:
    hknpMotionProperties() : m_flags(0) {}
    void setPreset(hknpMotionPropertiesId::Preset preset, hkReal gravity, hkReal collisionTolerance);

    hkUint32 m_flags;
    unsigned char m_parameters[0x3c];
};

class hknpMotionPropertiesLibrary : public hkReferencedObject {
public:
    void initialize(const hknpWorld* world);
    hknpMotionPropertiesId addEntry(const hknpMotionProperties& entry);

private:
    unsigned char m_entrySignals[0x18];
    hkArray<hknpMotionProperties> m_entries;
};

// src: PC_PDB_2019 0x1416e6fe0
void hknpMotionPropertiesLibrary::initialize(const hknpWorld* world)
{
    m_entries.clear();
    const hkSimdFloat32 square = world->getGravity().lengthSquared<3>();
    // Refine the reciprocal square root and scale it back to the length.
    const hkSimdFloat32 estimate = hkSimdFloat32::convert(_mm_rsqrt_ps(square.m_real));
    const hkSimdFloat32 three = hkSimdFloat32::convert(hkMath_hkSse_floatThree);
    const hkSimdFloat32 half = hkSimdFloat32::convert(hkMath_hkSse_floatHalf);
    const hkVector4fComparison nonpositive = square.lessEqualZero();
    const hkSimdFloat32 correction = three - (estimate * square) * estimate;
    hkSimdFloat32 magnitude = correction * (estimate * half) * square;
    magnitude.zeroIfTrue(nonpositive);
    const hkReal gravity = magnitude.getReal();
    const hkReal tolerance = world->getCollisionTolerance().getReal();
    for (int index = 0; index < hknpMotionPropertiesId::PRESET_COUNT; ++index) {
        hknpMotionProperties props;
        props.setPreset(hknpMotionPropertiesId::PRESET_DYNAMIC, 9.81f, 1.0f);
        props.setPreset(static_cast<hknpMotionPropertiesId::Preset>(index), gravity, tolerance);
        props.m_flags = 1;
        addEntry(props);
    }
}
}   // namespace ns_hknpMotionPropertiesLibrary_initialize

// @f4 0x1416e7140  Havok/physics/physics/dynamics/motion/hknpMotionPropertiesLibrary.cpp:57
namespace ns_hknpMotionPropertiesLibrary_addEntry {
struct hknpMotionPropertiesIdBaseDiscriminant;

template <class Arg>
class hkSignal1 {
    struct Slot {
        virtual ~Slot();
        virtual void* getObject() const = 0;
        virtual void call(Arg arg) = 0;
        hkUlong m_next;

        bool isDisconnected() const
        {
            return (reinterpret_cast<const hkUint8&>(m_next) & 3) != 0;
        }
    };

    hkUlong m_slots;

public:
    __forceinline void _fire(Arg arg)
    {
        const unsigned mask = 3;
        m_slots &= ~hkUlong(2);
        m_slots |= 1;
        hkUlong* link = &m_slots;
        for (Slot* slot = reinterpret_cast<Slot*>(m_slots & ~hkUlong(mask)); slot;) {
            Slot* next = reinterpret_cast<Slot*>(slot->m_next & ~hkUlong(mask));
            if (slot->isDisconnected()) {
                delete slot;
                *link = (static_cast<unsigned>(*link) & mask) | reinterpret_cast<hkUlong>(next);
            } else {
                slot->call(arg);
                if (slot->isDisconnected()) {
                    delete slot;
                    *link = (static_cast<unsigned>(*link) & mask) | reinterpret_cast<hkUlong>(next);
                } else {
                    link = &slot->m_next;
                }
            }
            slot = next;
        }
        m_slots &= ~hkUlong(mask);
    }
};

class __declspec(align(16)) hknpMotionProperties {
public:
    __forceinline bool operator==(const hknpMotionProperties& other) const
    {
        hkLong word = 0;
        const hkUint32* entryWords = reinterpret_cast<const hkUint32*>(this);
        const hkUint32* candidateWords = reinterpret_cast<const hkUint32*>(&other);
        do {
            const hkUint32 candidateWord = *candidateWords;
            if ((candidateWord - *entryWords) != 0) {
                return false;
            }
            ++word;
            ++entryWords;
            ++candidateWords;
        } while (word < static_cast<hkLong>(sizeof(*this) / sizeof(*entryWords)));
        return true;
    }

    struct FreeListArrayOperations {
        static int getNext(const hknpMotionProperties& properties) { return properties.m_flags; }
    };

    hkUint32 m_flags;
    unsigned char m_parameters[0x3c];
};

template <class T, class Id, int GrowSize, class Operations>
class hkFreeListArray {
public:
    __forceinline int indexOf(const T& entry) const
    {
        const hkLong count = m_elements.getSize();
        int index = 0;
        hkLong position = 0;
        if (position < count) {
            const T* candidate = m_elements.begin();
            do {
                if (entry == *candidate) {
                    return index;
                }
                ++position;
                ++index;
                ++candidate;
            } while (position < count);
        }
        return -1;
    }
    void grow(int count);

    __forceinline Id allocate(const T& entry)
    {
        if (m_firstFree < 0) {
            grow(GrowSize);
        }
        const int firstFree = m_firstFree;
        T* slot = &m_elements[static_cast<typename Id::Type>(firstFree)];
        m_firstFree = Operations::getNext(*slot);
        new (slot) T(entry);
        return Id(firstFree);
    }

private:
    hkArray<T> m_elements;
    int m_firstFree;
};

class hknpMotionPropertiesLibrary : public hkReferencedObject {
public:
    hknpMotionPropertiesId addEntry(const hknpMotionProperties& entry);

private:
    hkSignal1<hknpMotionPropertiesId> m_entryAddedSignal;
    hkSignal1<hknpMotionPropertiesId> m_entryModifiedSignal;
    hkSignal1<hknpMotionPropertiesId> m_entryRemovedSignal;
    hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations> m_entries;
};

// src: PC_PDB_2019 0x1416e7140
hknpMotionPropertiesId hknpMotionPropertiesLibrary::addEntry(const hknpMotionProperties& motionProperties)
{
    if (motionProperties.m_flags == 0) {
        const int existing = m_entries.indexOf(motionProperties);
        if (existing != -1) {
            return hknpMotionPropertiesId(existing);
        }
    }
    const hknpMotionPropertiesId id = m_entries.allocate(motionProperties);
    m_entryAddedSignal._fire(id);
    return id;
}
}   // namespace ns_hknpMotionPropertiesLibrary_addEntry

// @f4 0x1416e72c0  Havok/physics/physics/dynamics/motion/hknpMotionPropertiesLibrary.cpp:82
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpMotionPropertiesLibrary_updateEntry {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?updateEntry@hknpMotionPropertiesLibrary@@QEAAXUhknpMotionPropertiesId@@AEBVhknpMotionProperties@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Motion/hknpMotionPropertiesLibrary.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
struct hkSignal;
struct hkSlot;
class hknpMotionProperties;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpMotionProperties
{
public:
	struct FreeListArrayOperations;
	enum FlagsEnum {};
	struct FreeListArrayOperations
	{
	};
	unsigned int m_isExclusive;
	hkFlags<hknpMotionProperties::FlagsEnum,unsigned int> m_flags;
	float m_gravityFactor;
	float m_timeFactor;
	float m_maxLinearSpeed;
	float m_maxAngularSpeed;
	float m_linearDamping;
	float m_angularDamping;
	float m_solverStabilizationSpeedReduction;
	float m_solverStabilizationSpeedThreshold;
	float m_maxDistSqrd;
	float m_maxRotSqrd;
	float m_invBlockSize;
	short m_pathingUpperThreshold;
	short m_pathingLowerThreshold;
	bool m_numDeactivationFrequencyPasses;
	unsigned char m_deactivationVelocityScaleSquare;
	unsigned char m_minimumPathingVelocityScaleSquare;
	unsigned char m_spikingVelocityScaleThresholdSquared;
	unsigned char m_minimumSpikingVelocityScaleSquared;
};
template<> struct hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations>
{
	hkArray<hkFreeListArrayElement<hknpMotionProperties>,hkContainerHeapAllocator> m_elements;
	int m_firstFree;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
struct hkSignal
{
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
template<> struct hkSignal1<hknpMotionPropertiesId> : public hkSignal
{
};
class hknpMotionPropertiesLibrary : public hkReferencedObject
{
public:
	struct MotionPropertiesAddedSignal;
	struct MotionPropertiesModifiedSignal;
	struct MotionPropertiesRemovedSignal;
	struct MotionPropertiesAddedSignal : public hkSignal1<hknpMotionPropertiesId>
	{
	};
	struct MotionPropertiesModifiedSignal : public hkSignal1<hknpMotionPropertiesId>
	{
	};
	struct MotionPropertiesRemovedSignal : public hkSignal1<hknpMotionPropertiesId>
	{
	};
	void updateEntry(hknpMotionPropertiesId id, hknpMotionProperties const & motionProperties);
	hknpMotionPropertiesLibrary::MotionPropertiesAddedSignal m_entryAddedSignal;
	hknpMotionPropertiesLibrary::MotionPropertiesModifiedSignal m_entryModifiedSignal;
	hknpMotionPropertiesLibrary::MotionPropertiesRemovedSignal m_entryRemovedSignal;
	hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations> m_entries;
};
struct hknpMotionPropertiesIdBaseDiscriminant
{
};
template<> struct hkFreeListArrayElement<hknpMotionProperties>
{
    hknpMotionProperties m_value;
};
typedef void (*hkSlotFn)(hkSlot*, unsigned int);
void hknpMotionPropertiesLibrary::updateEntry(hknpMotionPropertiesId id, hknpMotionProperties const & motionProperties)
{
    hknpMotionProperties const* dst = &m_entries.m_elements[(int)id.value()].m_value;
    for (int i = 0; i < 16; i++)
    {
        if (((const int*)dst)[i] - ((const unsigned int*)&motionProperties)[i])
        {
            hkVector4f* d4 = (hkVector4f*)dst;
            const hkVector4f* s4;
            s4 = (const hkVector4f*)&motionProperties;
            d4[0] = s4[0];
            d4[1] = s4[1];
            d4[2] = s4[2];
            d4[0x3] = s4[3];
            hkSignal& sig = m_entryModifiedSignal;
            unsigned __int64* prev = &sig.m_slots.m_ptrAndInt;
            sig.m_slots.m_ptrAndInt &= ~2ULL;
            sig.m_slots.m_ptrAndInt |= 1;
            hkSlot* slot = (hkSlot*)(sig.m_slots.m_ptrAndInt & ~3ULL);
            while (slot)
            {
                hkSlot* next = (hkSlot*)(slot->m_next.m_ptrAndInt & ~3ULL);
                if ((*(unsigned char*)&slot->m_next.m_ptrAndInt & 3) != 0)
                {
                    delete slot;
                    *prev = ((unsigned int)*prev & 3) | (unsigned __int64)next;
                }
                else
                {
                    (*(hkSlotFn**)slot)[2](slot, id.value());
                    if ((*(unsigned char*)&slot->m_next.m_ptrAndInt & 3) != 0)
                    {
                        delete slot;
                        *prev = ((unsigned int)*prev & 3) | (unsigned __int64)next;
                    }
                    else
                    {
                        prev = &slot->m_next.m_ptrAndInt;
                    }
                }
                slot = next;
            }
            sig.m_slots.m_ptrAndInt &= ~3ULL;
            return;
        }
    }
}
}   // namespace ns_hknpMotionPropertiesLibrary_updateEntry
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416e77a0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_unsigned_int {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

typedef uint32_t Elem;

Elem* hkAllocateStack_unsigned_int(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_unsigned_int

// @f4 0x1416e77f0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_unsigned_int {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<uint32_t>(uint32_t* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(uint32_t)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_unsigned_int

// @f4 0x1416e7ac0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_unsigned_int_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}


// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<uint32_t>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<uint32_t>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_unsigned_int_ctor

// @f4 0x1416e7b90  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpMotionProperties {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_hkFreeListArrayElement(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hknpMotionProperties

// @f4 0x1416e7c10
namespace ns_hkBitFieldStorage_hkLocalArray_unsigned_int_dtor {
struct hkLifoAllocator
{
    char pad[0x10];
    int slabSize;               // 0x10
    int pad14;
    char* current;              // 0x18
    char* end;                  // 0x20
    char* firstNonLifoEnd;      // 0x28
};

class hkMemoryAllocator
{
public:
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* block, int bytes);
    virtual void* bufAlloc(int& bytes);
    virtual void* bufRealloc(void* block, int oldBytes, int& newBytes);
    virtual void bufFree(void* block, int bytes);
};

struct Element
{
    char bytes[4];
};

struct hkLocalArray
{
    Element* data;            // 0x00
    int size;                           // 0x08
    int capacityAndFlags;               // 0x0c
    Element* localMemory;     // 0x10
    int localCapacity;                  // 0x18

    void hkBitFieldStorage_hkLocalArray_unsigned_int_dtor();
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

void hkLifoAllocator_slowBlockFree(hkLifoAllocator* allocator, void* block, int size);

void hkLocalArray::hkBitFieldStorage_hkLocalArray_unsigned_int_dtor()
{
    Element* local = localMemory;
    if (local == data)
        size = 0;
    int bytes = (localCapacity * (int)sizeof(Element) + 127) & 0xffffff80;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (bytes + 15) & 0xfffffff0;
    if (bytes > allocator->slabSize || (char*)local + aligned != allocator->current || allocator->firstNonLifoEnd == (char*)local)
        hkLifoAllocator_slowBlockFree(allocator, local, aligned);
    else
        allocator->current = (char*)local;
    int flags = capacityAndFlags;
    size = 0;
    if (flags >= 0) {
        hkMemoryAllocator& container = hkContainerHeapAllocator_s_alloc;
        container.bufFree(data, (flags & 0x3fffffff) * (int)sizeof(Element));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkBitFieldStorage_hkLocalArray_unsigned_int_dtor

// @f4 0x1416e7cd0  Havok/common/base/container/freelistarray/hkfreelistarray.inl:24
namespace ns_hkFreeListArray_dtor_hknpMotionProperties {
// The memory manager singleton used to free the block.  src: reasoned name
struct MemoryManager {
    void** vtable;   // +0x00
};

// The dynamically allocated block.  src: reasoned name
struct BlockArray {
    void* data;        // +0x00
    uint32_t size;     // +0x08
    uint32_t capacity; // +0x0c
};

extern "C" MemoryManager hkContainerHeapAllocator_s_alloc;

// Frees the block's storage and resets the array.  src: reasoned name
void hkFreeListArray_dtor_hknpMotionProperties(BlockArray* self)
{
    uint32_t& count = self->size;
    count = 0;

    uint32_t bytes = self->capacity & 0x3fffffff;
    if ((int32_t)self->capacity >= 0) {
        MemoryManager* manager = &hkContainerHeapAllocator_s_alloc;
        ((void (*)(MemoryManager*, void*, uint32_t))manager->vtable[4])(
            manager, self->data, bytes * 64);
    }

    self->data = NULL;
    self->capacity = 0x80000000;
}
}   // namespace ns_hkFreeListArray_dtor_hknpMotionProperties

// @f4 0x1416e7d30  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_unsigned_int_dtor {
// The process-wide thread store holds the small-block cache used when releasing
// short-lived array blocks.  src: modding community (hkThreadMemory layout)
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
}

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadStore {
    char reserved0[0x10];
    int32_t maxBlockBytes;      // +0x10
    char reserved14[4];
    void* stackTop;             // +0x18
    char reserved20[8];
    void* stackBase;            // +0x28
};

// Releases a block back into the thread-local small-block cache.
void hkLifoAllocator_slowBlockFree(ThreadStore* store, void* block, int32_t bytes);

// The heap allocator exposes a function table; slot 5 frees a buffer.
struct AllocatorVTable {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    void (*FreeBuffer)(void* allocator, void* buffer, uint32_t byteCount);
};

struct Allocator {
    AllocatorVTable* vtable;
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A small array whose block may be recycled through the thread store.
struct CachedArray {
    void* data;          // +0x00
    uint32_t count;      // +0x08
    uint32_t capacity;   // +0x0c
    void* block;         // +0x10
    int32_t blockUnits;  // +0x18
};

// Clears the array and releases both of its blocks.  src: reasoned name (layout, allocator and TLS cache use)
void releaseCachedArray(CachedArray* self)
{
    void* block = self->block;
    if (block == self->data)
        self->count = 0;

    int32_t bytes = (self->blockUnits * 4 + 0x7f) & ~0x7f;
    ThreadStore* store = static_cast<ThreadStore*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t aligned = (bytes + 0xf) & ~0xf;

    if (bytes <= store->maxBlockBytes &&
        static_cast<char*>(block) + aligned == store->stackTop &&
        store->stackBase != block) {
        store->stackTop = block;
    } else {
        hkLifoAllocator_slowBlockFree(store, block, aligned);
    }

    uint32_t cap = self->capacity;
    self->count = 0;
    if (static_cast<int32_t>(cap) >= 0) {
        hkContainerHeapAllocator_s_alloc.vtable->FreeBuffer(&hkContainerHeapAllocator_s_alloc, self->data, (cap & 0x3fffffffu) * 4u);
    }
    self->data = nullptr;
    self->capacity = 0x80000000u;
}
}   // namespace ns_hkLocalArray_unsigned_int_dtor

// @f4 0x1416e7e30
namespace ns_hknpMotionPropertiesLibrary_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct hkSignal {
    uint64_t m_slots;
};

extern "C" void hkSignal_destroy(hkSignal* subObject);

struct hknpMotionPropertiesLibrary {
    const void* const* vtable;
    uint64_t unk08;
    hkSignal m_entryAddedSignal;
    hkSignal m_entryModifiedSignal;
    hkSignal m_entryRemovedSignal;
    void* m_entries_m_elements_m_data;
    uint32_t m_entries_m_elements_m_size;
    int32_t m_entries_m_elements_m_capacityAndFlags;
};

void hknpMotionPropertiesLibrary_dtor(hknpMotionPropertiesLibrary* buffer)
{
    uint32_t* unk30Slot = &buffer->m_entries_m_elements_m_size;
    *unk30Slot = 0;
    int32_t count = buffer->m_entries_m_elements_m_capacityAndFlags;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 64;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_entries_m_elements_m_data, bytes);
    }
    buffer->m_entries_m_elements_m_data = 0;
    buffer->m_entries_m_elements_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    hkSignal_destroy(&buffer->m_entryRemovedSignal);
    hkSignal_destroy(&buffer->m_entryModifiedSignal);
    hkSignal_destroy(&buffer->m_entryAddedSignal);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hknpMotionPropertiesLibrary_dtor

// @f4 0x1416e7eb0  Havok/physics/physics/dynamics/motion/hknpMotionPropertiesLibrary.h:34
namespace ns_hknpMotionPropertiesLibrary_operator_delete {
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
void hknpMotionPropertiesLibrary_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpMotionPropertiesLibrary_operator_delete

// @f4 0x1416e7f70
namespace ns_hknpMotionPropertiesLibrary_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpMotionPropertiesLibrary_dtor(void* self);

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
    hknpMotionPropertiesLibrary_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpMotionPropertiesLibrary_scalar_deleting_dtor

// @f4 0x1416e7fe0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hknpMotionProperties {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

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
    void hkArrayBase_clearAndDeallocate_hknpMotionProperties(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_hknpMotionProperties(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpMotionProperties

// @f4 0x1416e8040  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal1_hknpMotionPropertiesId_fire {
struct Arg { uint16_t v; };

struct SignalSlot {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot() {}
    virtual void pad1() = 0;
    virtual void Call(Arg arg) = 0;
};

struct Signal {
    uintptr_t slots;

    void Fire(Arg arg);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x1416e8040
void Signal::Fire(Arg p0) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot* cur = reinterpret_cast<SignalSlot*>(slots & ~3ull);
    while (cur) {
        SignalSlot* next = reinterpret_cast<SignalSlot*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(p0);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace ns_hkSignal1_hknpMotionPropertiesId_fire

// @f4 0x1416e8130  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_hkFreeListArrayElement_hknpMotionProperties_reserveExactly {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_hkFreeListArrayElement_hknpMotionProperties_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        hkArrayUtil_reserve(res, alloc, self, n, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkFreeListArrayElement_hknpMotionProperties_reserveExactly

// @f4 0x1416e8180  Havok/common/base/container/freelistarray/hkfreelistarray.inl:121
namespace ns_hkFreeListArray_allocate_hknpMotionProperties {



class __declspec(align(16)) hknpMotionProperties
{
public:
    struct FreeListArrayOperations;

    unsigned int m_isExclusive;                         // 00
    unsigned int m_flags;                               // 04
    float m_gravityFactor;                              // 08
    float m_timeFactor;                                 // 0C
    float m_maxLinearSpeed;                             // 10
    float m_maxAngularSpeed;                            // 14
    float m_linearDamping;                              // 18
    float m_angularDamping;                             // 1C
    float m_solverStabilizationSpeedThreshold;          // 20
    float m_solverStabilizationSpeedReduction;          // 24
    float m_maxDistSqrd;                                // 28
    float m_maxRotSqrd;                                 // 2C
    float m_invBlockSize;                               // 30
    short m_pathingUpperThreshold;                      // 34
    short m_pathingLowerThreshold;                      // 36
    unsigned char m_numDeactivationFrequencyPasses;     // 38
    unsigned char m_deactivationVelocityScaleSquare;    // 39
    unsigned char m_minimumPathingVelocityScaleSquare;  // 3A
    unsigned char m_spikingVelocityScaleThresholdSquared;   // 3B
    unsigned char m_minimumSpikingVelocityScaleSquared; // 3C
};

struct hknpMotionProperties::FreeListArrayOperations
{
};

template <class T>
struct hkFreeListArrayElement
{
    T m_value;
};


template <class T, class Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Id, int GROWTH, class Operations>
struct hkFreeListArray
{
    hkArray<hkFreeListArrayElement<T>, hkContainerHeapAllocator> m_elements;   // 00
    int m_firstFree;                                                            // 10

    void grow(int growth);
    Id allocate(const T& valueToCopy);
};

// src: PC_PDB_2019 0x1416e8180
template <>
hknpMotionPropertiesId hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::allocate(const hknpMotionProperties& valueToCopy)
{
    if (m_firstFree < 0)
        grow(8);
    int index = m_firstFree;
    hkFreeListArrayElement<hknpMotionProperties>* element = &m_elements.m_data[static_cast<unsigned short>(index)];
    m_firstFree = *reinterpret_cast<int*>(element);
    new (&element->m_value) hknpMotionProperties(valueToCopy);
    return hknpMotionPropertiesId(index);
}
}   // namespace ns_hkFreeListArray_allocate_hknpMotionProperties

// @f4 0x1416e8200  Havok/common/base/container/bitfield/hkBitField.inl:76
namespace ns_hkBitFieldBase_hkBitFieldStorage_hkLocalArray_unsigned_int_assignAll {
// src: reasoned layout: a counted array of 32-bit values
struct Array {
    unsigned int* data;  // 00
    int count;           // 08
};

// src: reasoned; fills every element with the negated value. Name unknown.
void hkBitFieldBase_hkBitFieldStorage_hkLocalArray_unsigned_int_assignAll(Array* array, unsigned int bitVal)
{
    unsigned int* p = array->data;
    for (int i = array->count - 1; i >= 0; --i) {
        *p++ = 0u - bitVal;
    }
}
}   // namespace ns_hkBitFieldBase_hkBitFieldStorage_hkLocalArray_unsigned_int_assignAll

// @f4 0x1416e8260  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpMotionProperties {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hkFreeListArrayElement(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpMotionProperties

// @f4 0x1416e8370  Havok/physics/physics/dynamics/world/hknpWorld.inl:19
struct Object;

struct Member330_Object
{
	char data[0x360];
};

struct Member690_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x330];
	Member330_Object k330;
	Member690_Object k690;
};

void hknpThreadSafetyCheck_acquireReadAccess(void*);
void hknpThreadSafetyCheck_releaseReadAccess(void*);

void* hknpWorld_getSolverInfo(Object* apThis)
{
	hknpThreadSafetyCheck_acquireReadAccess(&apThis->k690);
	hknpThreadSafetyCheck_releaseReadAccess(&apThis->k690);
	return &apThis->k330;
}

// @f4 0x1416e84d0  Havok/common/base/container/array/hkarray.inl:236
namespace ns_hkArrayBase_hknpMotionProperties_indexOf {
struct hknpMotionProperties
{
    uint32_t words[16];
};

struct BlockArray
{
    hknpMotionProperties* data;
    int count;

    int hkArrayBase_hknpMotionProperties_indexOf(const hknpMotionProperties* key, int start, int end) const;
};

int BlockArray::hkArrayBase_hknpMotionProperties_indexOf(const hknpMotionProperties* t, int startIdx, int endIdx) const
{
    if (endIdx < 0)
        endIdx = count;
    for (int i = startIdx; i < endIdx; ++i)
    {
        bool equal = true;
        for (int w = 0; w < 16; ++w)
        {
            if (data[i].words[w] - t->words[w] != 0)
            {
                equal = false;
                break;
            }
        }
        if (equal)
            return i;
    }
    return -1;
}
}   // namespace ns_hkArrayBase_hknpMotionProperties_indexOf

// @f4 0x1416e8690  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_reserveExactly_hknpMotionProperties {
// A Havok array header: data, element count, then capacity with flag bits.
// src: reasoned name (hkArray layout)
struct GrowArray {
    void* data;       // +0x00
    int32_t size;     // +0x08
    int32_t capacity; // +0x0c
};

// The heap allocator object the engine grows arrays with.  src: RTTI (hkMemoryAllocator)
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

// Grows an array to hold the requested number of 0x40-byte elements.
extern "C" void* hkArrayUtil_reserve(void* result, void* allocator, void* array, int32_t count, int32_t elementSize);

// Reports whether the array can hold count elements, growing it through the
// engine's array helper when it cannot.  src: reasoned name
void* EnsureCapacity(GrowArray* array, uint32_t* result, int32_t size)
{
    if ((array->capacity & 0x3fffffff) < size) {
        hkArrayUtil_reserve(result, hkContainerHeapAllocator_s_alloc, array, size, 0x40);
        return result;
    }

    *result = 0;
    return result;
}
}   // namespace ns_hkArray_reserveExactly_hknpMotionProperties

// @f4 0x1416e8700  Havok/physics/physics/dynamics/motion/hknpMotionProperties.inl:35
namespace ns_hknpMotionProperties_FreeListArrayOperations_setEmpty {
struct hknpMotionProperties {
    uint32_t m_isExclusive;             // 0x00
    char pad04[0x34];
    uint8_t m_numDeactivationFrequencyPasses;                // 0x38

    void hknpMotionProperties_FreeListArrayOperations_setEmpty(uint32_t newValue);
};

extern float real_411cf5c3;
extern float real_3f800000;
void hknpMotionProperties_setPreset(hknpMotionProperties* obj, int mode, float a, float b) throw();

void hknpMotionProperties::hknpMotionProperties_FreeListArrayOperations_setEmpty(uint32_t next)
{
//@@BODY
    if (this) {
        float b = real_3f800000;
        float a = real_411cf5c3;
        m_isExclusive = 0;
        hknpMotionProperties_setPreset(this, hknpMotionPropertiesId::PRESET_DYNAMIC, a, b);
    }
    m_numDeactivationFrequencyPasses = 0xff;
    m_isExclusive = next;
}
}   // namespace ns_hknpMotionProperties_FreeListArrayOperations_setEmpty
