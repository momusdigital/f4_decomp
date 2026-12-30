// Functions of Havok/physics/physics/dynamics/world/hknpWorldCinfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "shared/Pointer.h"
#include "shared/SharedObject.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hknpMaterialLibrary.h"
#include "types/hknpMotionPropertiesLibrary.h"
#include "types/hknpBroadPhaseConfig.h"
#include "types/hknpShapeTagCodec.h"
#include "types/hknpConstraint.h"

// @f4 0x1416a3c70  Havok/physics/physics/dynamics/world/hknpWorldCinfo.cpp:20
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpWorldCinfo_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    HK_FORCE_INLINE hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    T* m_pntr;
};

// hkVector4f zero constant (g_vectorfConstants[HK_QUADREAL_0])  // src: reasoned (four zeros)
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;

// Havok's string and memory helpers.  src: modding community (Buffout 4 PDB)
namespace hkString {
    // Fills size bytes, 16 at a time, with one 16-byte value.  src: reasoned
    template <int size>
    HK_FORCE_INLINE void memSet16(void* dst, const void* value)
    {
        const __m128 v = _mm_load_ps(static_cast<const float*>(value));
        __m128* d = static_cast<__m128*>(dst);
        for (int i = size / 16 - 1; i >= 0; i--) {
            _mm_store_ps((float*)(d++), v);
        }
    }
}


class hknpBodyQualityLibrary : public hkReferencedObject {
};
class hknpCollisionFilter : public hkReferencedObject {
};
// The contact solvers.  src: PC_PDB_2019 (struct name)
struct hknpContactSolverType {
    // src: reasoned
    enum Enum { DEFAULT = 0 };
};

// The settings a physics world is made from.  src: PC_PDB_2019 (class name, field names and types of 0x1416a3c70)
class hknpWorldCinfo {
public:
    // src: modding community (Havok headers)
    enum SimulationType { SIMULATION_TYPE_SINGLE_THREADED = 0, SIMULATION_TYPE_MULTI_THREADED = 1 };
    // src: modding community (Havok headers)
    enum LeavingBroadPhaseBehavior {
        ON_LEAVING_BROAD_PHASE_DO_NOTHING = 0,
        ON_LEAVING_BROAD_PHASE_REMOVE_BODY = 1,
        ON_LEAVING_BROAD_PHASE_FREEZE_BODY = 2
    };
    // Preset solver iteration and stiffness settings.  src: modding community (Havok headers)
    enum SolverType {
        SOLVER_TYPE_INVALID = 0,
        SOLVER_TYPE_2ITERS_SOFT = 1,
        SOLVER_TYPE_2ITERS_MEDIUM = 2,
        SOLVER_TYPE_2ITERS_HARD = 3,
        SOLVER_TYPE_4ITERS_SOFT = 4,
        SOLVER_TYPE_4ITERS_MEDIUM = 5,
        SOLVER_TYPE_4ITERS_HARD = 6,
        SOLVER_TYPE_8ITERS_SOFT = 7,
        SOLVER_TYPE_8ITERS_MEDIUM = 8,
        SOLVER_TYPE_8ITERS_HARD = 9
    };

    hknpWorldCinfo();

    // src: PC_PDB_2019 (bound name)
    void setSolverType(SolverType type);
    // src: PC_PDB_2019 (bound name)
    void setBroadPhaseSize(float side);

    int m_bodyBufferCapacity;                                               // +00
    hknpBody* m_userBodyBuffer;                                             // +08
    int m_motionBufferCapacity;                                             // +10
    hknpMotion* m_userMotionBuffer;                                         // +18
    int m_constraintBufferCapacity;                                         // +20
    hknpConstraint* m_userConstraintBuffer;                                 // +28
    hkBlockStreamAllocator* m_persistentStreamAllocator;                    // +30
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;                        // +38
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;        // +40
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;                      // +48
    hkEnum<SimulationType, unsigned char> m_simulationType;                 // +50
    int m_numSplitterCells;                                                 // +54
    hkVector4f m_gravity;                                                   // +60
    hkBool m_enableContactCaching;                                          // +70
    hkBool m_mergeEventsBeforeDispatch;                                     // +71
    hkEnum<LeavingBroadPhaseBehavior, unsigned char> m_leavingBroadPhaseBehavior;  // +72
    hkAabb m_broadPhaseAabb;                                                // +80
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;                      // +A0
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;                        // +A8
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;                            // +B0
    float m_collisionTolerance;                                             // +B8
    float m_relativeCollisionAccuracy;                                      // +BC
    hkBool m_enableWeldingForDefaultObjects;                                // +C0
    hkBool m_enableWeldingForCriticalObjects;                               // +C1
    float m_solverTau;                                                      // +C4
    float m_solverDamp;                                                     // +C8
    int m_solverIterations;                                                 // +CC
    int m_solverMicrosteps;                                                 // +D0
    float m_defaultSolverTimestep;                                          // +D4
    float m_maxApproachSpeedForHighQualitySolver;                           // +D8
    hkBool m_enableDeactivation;                                            // +DC
    hkBool m_deleteCachesOnDeactivation;                                    // +DD
    int m_largeIslandSize;                                                  // +E0
    hkBool m_enableSolverDynamicScheduling;                                 // +E4
    hknpContactSolverType::Enum m_contactSolverType;                        // +E8
    float m_unitScale;                                                      // +EC
    hkBool m_applyUnitScaleToStaticConstants;                               // +F0
};

// Clears the whole object, then sets the default world settings.
// src: PC_PDB_2019 0x1416a3c70
hknpWorldCinfo::hknpWorldCinfo()
{
    hkString::memSet16<sizeof(hknpWorldCinfo)>(this, &g_vectorfConstants_2_m128_f32_0);

    m_simulationType = SIMULATION_TYPE_MULTI_THREADED;
    m_numSplitterCells = 16;
    m_solverMicrosteps = 1;
    m_defaultSolverTimestep = 1.0f / 30.0f;
    m_unitScale = 1.0f;
    m_applyUnitScaleToStaticConstants = true;
    m_relativeCollisionAccuracy = 0.005f;
    m_bodyBufferCapacity = 4096;
    m_userBodyBuffer = 0;
    m_motionBufferCapacity = 4096;
    m_userMotionBuffer = 0;
    m_constraintBufferCapacity = 512;
    m_userConstraintBuffer = 0;
    m_materialLibrary = 0;
    m_motionPropertiesLibrary = 0;
    m_qualityLibrary = 0;
    m_enableContactCaching = true;
    m_enableWeldingForDefaultObjects = false;
    m_enableWeldingForCriticalObjects = false;
    m_enableSolverDynamicScheduling = false;
    m_contactSolverType = hknpContactSolverType::DEFAULT;
    m_collisionFilter = 0;
    m_shapeTagCodec = 0;
    m_persistentStreamAllocator = 0;
    m_largeIslandSize = 100;
    m_mergeEventsBeforeDispatch = true;
    m_maxApproachSpeedForHighQualitySolver = 1.0f;
    m_enableDeactivation = true;
    m_deleteCachesOnDeactivation = false;
    m_broadPhaseConfig = 0;
    m_leavingBroadPhaseBehavior = ON_LEAVING_BROAD_PHASE_FREEZE_BODY;
    m_collisionTolerance = 0.05f;
    m_gravity.set(0.0f, -9.81f, 0.0f);
    setSolverType(SOLVER_TYPE_4ITERS_MEDIUM);
    setBroadPhaseSize(2000.0f);
}
}   // namespace ns_hknpWorldCinfo_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1416a3f50  Havok/physics/physics/dynamics/world/hknpWorldCinfo.cpp:98
struct PhysicsResource;

struct ResourceReference
{
    PhysicsResource* object;
    ResourceReference() : object(0) {}
};

struct BufferConfiguration
{
    uint32_t capacity;
    void* storage;
};

struct PhysicsConfiguration
{
    BufferConfiguration bodyBuffer;
    BufferConfiguration motionBuffer;
    BufferConfiguration constraintBuffer;
    void* bufferAllocator;
    ResourceReference collisionFilter;
    ResourceReference collisionDispatcher;
    ResourceReference simulationAllocator;
    bool useSleeping;
    uint32_t cellCount;
    __m128 gravity;
    bool enableContactCache;
    bool enableIslandSimulation;
    uint8_t simulationMode;
    __m128 broadPhaseMinimum;
    __m128 broadPhaseMaximum;
    ResourceReference broadPhase;
    ResourceReference shapeManager;
    ResourceReference materialLibrary;

    PhysicsConfiguration* hknpWorldCinfo_ctor_2(const PhysicsConfiguration& source);
};

void hknpWorldCinfo_ctor(PhysicsConfiguration* configuration);
void hknpWorldCinfo_operator_assign(PhysicsConfiguration* configuration, const PhysicsConfiguration& source);

PhysicsConfiguration* PhysicsConfiguration::hknpWorldCinfo_ctor_2(const PhysicsConfiguration& source)
{
    collisionFilter = ResourceReference();
    collisionDispatcher = ResourceReference();
    simulationAllocator = ResourceReference();
    broadPhase = ResourceReference();
    shapeManager = ResourceReference();
    materialLibrary = ResourceReference();
    hknpWorldCinfo_ctor(this);
    hknpWorldCinfo_operator_assign(this, source);
    return this;
}

// @f4 0x1416a3fb0  Havok/physics/physics/dynamics/world/hknpWorldCinfo.cpp:74
void* hknpWorldCinfo_ctor_hkFinishLoadedObjectFlag(void* value)
{
    return value;
}

// @f4 0x1416a3fc0  Havok/physics/physics/dynamics/world/hknpWorldCinfo.cpp:79
struct Ref_hknpWorldCinfo_dtor {
 virtual void Delete(unsigned); virtual void slot1(); virtual void slot2(); virtual void Release();
 union { long refs; struct { unsigned short count, flags; }; };
 void Drop() { if(flags) { long old,next; do { old=refs; next=(old&0xffff0000)|((old-1)&0xffff); } while(_InterlockedCompareExchange(&refs,next,old)!=old); if((unsigned short)next==0) Release(); } }
};
inline void Reset(Ref_hknpWorldCinfo_dtor*& ptr) { if(ptr)ptr->Drop();ptr=0; }
struct Object_hknpWorldCinfo_dtor { char first[0x38]; Ref_hknpWorldCinfo_dtor* p38; Ref_hknpWorldCinfo_dtor* p40; Ref_hknpWorldCinfo_dtor* p48; char middle[0x50]; Ref_hknpWorldCinfo_dtor* pa0; Ref_hknpWorldCinfo_dtor* pa8; Ref_hknpWorldCinfo_dtor* pb0; void hknpWorldCinfo_dtor(); };
void Object_hknpWorldCinfo_dtor::hknpWorldCinfo_dtor() { Reset(pb0);Reset(pa8);Reset(pa0);Reset(p48);Reset(p40);Reset(p38); }

// @f4 0x1416a4190  Havok/physics/physics/dynamics/world/hknpWorldCinfo.cpp:84
namespace ns_hknpWorldCinfo_operator_assign {
// src: PC_PDB_2019 0x1416a4190

class hknpBodyQualityLibrary : public hkReferencedObject {};
class hknpCollisionFilter : public hkReferencedObject {};

class hknpWorldCinfo {
public:
  void operator=(const hknpWorldCinfo& other);

  char pad00[0x38];
  hkRefPtr<hknpMaterialLibrary> m_materialLibrary;                  // 0x38
  hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;  // 0x40
  hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;                // 0x48
  char pad50[0xa0 - 0x50];
  hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;                // 0xA0
  hkRefPtr<hknpCollisionFilter> m_collisionFilter;                  // 0xA8
  hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;                      // 0xB0
  char padb8[0x100 - 0xb8];
};

void hknpWorldCinfo::operator=(const hknpWorldCinfo& other) {
  m_materialLibrary = other.m_materialLibrary;
  m_motionPropertiesLibrary = other.m_motionPropertiesLibrary;
  m_qualityLibrary = other.m_qualityLibrary;
  m_broadPhaseConfig = other.m_broadPhaseConfig;
  m_collisionFilter = other.m_collisionFilter;
  m_shapeTagCodec = other.m_shapeTagCodec;
  hkString::memCpy16(this, &other, sizeof(hknpWorldCinfo) >> 4);
}
}   // namespace ns_hknpWorldCinfo_operator_assign

// @f4 0x1416a44e0  Havok/physics/physics/dynamics/world/hknpWorldCinfo.cpp:104
struct hknpWorldCinfo {
    __m128 kPad00[8];
    __m128 kBroadPhaseMin;
    __m128 kBroadPhaseMax;

    void setBroadPhaseSize(float afSide);
};

// src: PC_PDB_2019 0x1416a44e0
void hknpWorldCinfo::setBroadPhaseSize(float afSide)
{
    float fHalf = afSide * 0.5f;
    float fNegHalf = -fHalf;
    kBroadPhaseMin = _mm_setr_ps(fNegHalf, fNegHalf, fNegHalf, 0.0f);
    kBroadPhaseMax = _mm_setr_ps(fHalf, fHalf, fHalf, 0.0f);
}

// @f4 0x1416a4540  Havok/physics/physics/dynamics/world/hknpWorldCinfo.cpp:111
struct QualitySettings
{
    uint8_t unk00[0xc4];
    float unkC4;
    float unkC8;
    int32_t unkCC;
};

void hknpWorldCinfo_setSolverType(QualitySettings* settings, int level)
{
    switch (level - 1)
    {
    case 0:
        settings->unkC4 = 0.3f;
        settings->unkC8 = 0.9f;
        settings->unkCC = 2;
        return;
    case 1:
        settings->unkC4 = 0.6f;
        settings->unkC8 = 1.0f;
        settings->unkCC = 2;
        return;
    case 2:
        settings->unkCC = 2;
        settings->unkC4 = 0.9f;
        settings->unkC8 = 1.1f;
        return;
    case 3:
        settings->unkC4 = 0.3f;
        settings->unkC8 = 0.9f;
        settings->unkCC = 4;
        return;
    case 4:
        settings->unkC4 = 0.6f;
        settings->unkC8 = 1.0f;
        settings->unkCC = 4;
        return;
    case 5:
        settings->unkCC = 4;
        settings->unkC4 = 0.9f;
        settings->unkC8 = 1.1f;
        return;
    case 6:
        settings->unkC4 = 0.3f;
        settings->unkC8 = 0.9f;
        settings->unkCC = 8;
        return;
    case 7:
        settings->unkC4 = 0.6f;
        settings->unkC8 = 1.0f;
        settings->unkCC = 8;
        return;
    case 8:
        settings->unkCC = 8;
        settings->unkC4 = 0.9f;
        settings->unkC8 = 1.1f;
        return;
    }
}

// @f4 0x1416a4680  Havok/common/base/types/hkrefptr.inl:15
void* hkRefPtr_hknpBodyQualityLibrary_ctor(void* value)
{
    return value;
}

// @f4 0x1416a4690  Havok/common/base/types/hkrefptr.inl:15
void* hkRefPtr_hknpBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(void* value)
{
    return value;
}

// @f4 0x1416a46a0  Havok/common/base/types/hkrefptr.inl:11
Pointer* hkRefPtr_hknpBroadPhaseConfig_ctor_hknpWorldCinfo(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x1416a46b0  Havok/common/base/types/hkrefptr.inl:15
void* hkRefPtr_hknpCollisionFilter_ctor_hkFinishLoadedObjectFlag(void* value)
{
    return value;
}

// @f4 0x1416a46c0  Havok/common/base/types/hkrefptr.inl:11
Pointer* hkRefPtr_hknpCollisionFilter_ctor_hknpWorldCinfo(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x1416a46d0  Havok/common/base/types/hkrefptr.inl:15
void* hkRefPtr_hknpMaterialLibrary_ctor(void* value)
{
    return value;
}

// @f4 0x1416a46e0  Havok/common/base/types/hkrefptr.inl:15
void* hkRefPtr_hknpMotionPropertiesLibrary_ctor(void* value)
{
    return value;
}

// @f4 0x1416a46f0  Havok/common/base/types/hkrefptr.inl:15
void* hkRefPtr_hknpShapeTagCodec_ctor(void* value)
{
    return value;
}

// @f4 0x1416a4700  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpBroadPhaseConfig_dtor_hknpWorldCinfo {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpBroadPhaseConfig_dtor_hknpWorldCinfo

// @f4 0x1416a4760  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpCollisionFilter_dtor_hknpWorldCinfo {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpCollisionFilter_dtor_hknpWorldCinfo

// @f4 0x1416a47e0  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hknpBodyQualityLibrary_operator_assign_hknpWorldCinfo(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x1416a4870  Havok/common/base/types/hkrefptr.inl:73
struct RefCountedObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t flags;
};

static inline void IncRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
}

static inline uint16_t DecRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    return (uint16_t)newValue;
}

struct RefPtr {
    RefCountedObject* object;
};

void hkRefPtr_hknpBroadPhaseConfig_operator_assign_hknpWorldCinfo(RefPtr* self, RefPtr* other)
{
    RefCountedObject* incoming = other->object;
    if (incoming && incoming->flags) {
        IncRef(incoming);
    }
    RefCountedObject* old = self->object;
    if (old && old->flags) {
        if (DecRef(old) == 0) {
            old->DeleteThis();
        }
    }
    self->object = other->object;
}

// @f4 0x1416a4910  Havok/common/base/types/hkrefptr.inl:109
// Assigns a_object to this counted pointer: adds a reference to the new object and drops one from the old object
// (the count is the low 16 bits of the dword at +0x08, changed atomically; only objects whose upper half is set are
// counted), destroying the old one through virtual 0x18 when its count reaches zero.

class CountedObject
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Destroy();  // 18

	union
	{
		long countAndFlags;  // 08
		struct
		{
			uint16_t count;  // 08
			uint16_t flags;  // 0A
		};
	};
};

struct CountedPointer
{
	void hkRefPtr_hknpBroadPhaseConfig_operator_assign_hknpWorldCinfo_2(CountedObject* a_object);

	CountedObject* ptr;  // 00
};

void CountedPointer::hkRefPtr_hknpBroadPhaseConfig_operator_assign_hknpWorldCinfo_2(CountedObject* a_object)
{
	if (a_object && a_object->flags) {
		long expected;
		long desired;
		do {
			expected = a_object->countAndFlags;
			desired = (((expected + 1) ^ expected) & 0xFFFF) ^ expected;
		} while (_InterlockedCompareExchange(&a_object->countAndFlags, desired, expected) != expected);
	}
	CountedObject* old = ptr;
	if (old && old->flags) {
		long expected;
		long desired;
		do {
			expected = old->countAndFlags;
			desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
		} while (_InterlockedCompareExchange(&old->countAndFlags, desired, expected) != expected);
		if ((desired & 0xFFFF) == 0)
			old->Destroy();
	}
	ptr = a_object;
}

// @f4 0x1416a49a0  Havok/common/base/types/hkrefptr.inl:73
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a

    void AddRef()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    }

    void Release()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            DeleteThis();
    }
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;

    void hkRefPtr_hknpCollisionFilter_operator_assign_hknpWorldCinfo(const PackedRefPointer& other);
};

// Copies the other pointer, taking a reference on the new object before dropping the old one.
void PackedRefPointer::hkRefPtr_hknpCollisionFilter_operator_assign_hknpWorldCinfo(const PackedRefPointer& other)
{
    PackedRefObject* newObject = other.object;
    if (newObject && newObject->ownerCount)
        newObject->AddRef();
    PackedRefObject* oldObject = object;
    if (oldObject && oldObject->ownerCount)
        oldObject->Release();
    object = other.object;
}

// @f4 0x1416a4a40  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hknpMaterialLibrary_operator_assign_hknpWorldCinfo(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x1416a4ad0  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hknpMotionPropertiesLibrary_operator_assign_hknpWorldCinfo(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
