// Functions of Havok/behavior/physicsbridge/hkbnpPhysicsInterface in the original source (src: PDB 1.10.155).
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include "shared/hkaRaycastInterface.h"
#include "shared/hkbnpRefCountedId.h"
#include "shared/hkpSolverResults.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "hkbContext.h"
#include "shared/hkSlot.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSignal.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hknpSimulation.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hkThreadPool.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkCriticalSection.h"
#include "types/hkbPhysicsInterface.h"
#include "types/hkStreamReader.h"
#include "types/hkLocalFrame.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpBodyQualityIdBaseDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"
#include "types/hkMultiThreadCheck.h"
#include "types/hkClass.h"
#include "types/hkbCharacterController.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/hkpConstraintData.h"
#include "types/hkpConstraintAtom.h"
#include "types/hknpConstraint.h"
#include "types/hkCommand.h"
#include "types/hknpWorldSignals.h"
#include "types/hknpSpaceSplitter.h"
#include "types/hknpCollisionCacheManager.h"
#include "types/hknpCollisionDispatcher.h"
#include "types/hknpCollisionQueryDispatcherBase.h"
#include "types/hknpContactConstraintSolver.h"
#include "types/hknpConstraintAtomSolver.h"
#include "types/hknpDeactivationManager.h"
#include "types/hkPrimaryCommandDispatcher.h"
#include "types/hkSecondaryCommandDispatcher.h"
#include "types/hknpMaterialLibrary.h"
#include "types/hknpMotionPropertiesLibrary.h"
#include "types/hknpShapeTagCodec.h"
#include "types/hknpNullShapeTagCodec.h"
#include "types/hknpEventDispatcher.h"
#include "types/hknpInternalCommandProcessor.h"
#include "types/hknpPostCollideTask.h"
#include "types/hknpPostSolveTask.h"
#include "types/hknpSimulationContext.h"
#include "types/hknpActionManager.h"
#include "types/hkSimplePropertyValue.h"

// @f4 0x1418d42c0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:177
namespace ns_hkbnpPhysicsInterface_ctor_hknpWorldCinfo {
class hkTaskQueue : public hkReferencedObject {};
struct hkMultiThreadCheck {
  unsigned m_threadId;
  int m_stackTraceId;
  unsigned short m_markCount, m_markBitStack;
  hkMultiThreadCheck() : m_threadId(-15), m_markCount(0x8000) {}
};
class hknpCollisionFilter : public hkReferencedObject {
protected:
  unsigned char m_type;
};
namespace hknpGroupCollisionFilterTypes {
template <int, int, int, int> struct Config {};
} // namespace hknpGroupCollisionFilterTypes
template <class Config>
class hknpGroupCollisionFilterBase : public hknpCollisionFilter {
  __declspec(align(16)) int m_nextFreeSystemGroup;
  unsigned m_collisionLookupTable[32];

public:
  hknpGroupCollisionFilterBase();
};
class hknpGroupCollisionFilter
    : public hknpGroupCollisionFilterBase<
          hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16>> {
public:
  hknpGroupCollisionFilter() { m_type = 2; }
};
struct hknpWorldCinfo {
  char m_worldConfiguration[168];
  hkRefPtr<hknpCollisionFilter> m_collisionFilter;
};
class hknpWorld : public hkReferencedObject {
  char m_worldState[0x6d0 - sizeof(hkReferencedObject)];

public:
  hknpWorld(const hknpWorldCinfo &);
};
class __multiple_inheritance hkbnpPhysicsInterface;
class hkbnpPhysicsInterface : public hkbPhysicsInterface {
  hkRefPtr<hknpWorld> m_world;
  hkRefPtr<hkTaskQueue> m_taskQueue;
  hkRefPtr<hkThreadPool> m_threadPool;
  hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
  hkMultiThreadCheck m_multiThreadCheck;
  hkCriticalSection *m_criticalSection;
  hkArray<void *> m_newRbHandles, m_newConstraintHandles, m_referencedRbHandles,
      m_referencedConstraintHandles;
  hkArray<hkRefPtr<const hkReferencedObject>> m_referencedBodiesLocalFrames;

protected:
  void init(hknpWorld *, hkTaskQueue *, hkThreadPool *,
            hkBlockStreamAllocator *);

public:
  hkbnpPhysicsInterface(hknpWorldCinfo &, hkTaskQueue *, hkThreadPool *,
                        hkBlockStreamAllocator *);
};
// src: PC_PDB_2019 0x1418d42c0
hkbnpPhysicsInterface::hkbnpPhysicsInterface(
    hknpWorldCinfo &cinfo, hkTaskQueue *taskQueue, hkThreadPool *threadPool,
    hkBlockStreamAllocator *stepLocalStreamAllocator) {
  hkRefPtr<hknpGroupCollisionFilter> filter;
  filter.setAndDontIncrementRefCount(new hknpGroupCollisionFilter);
  if (!cinfo.m_collisionFilter)
    cinfo.m_collisionFilter = filter.val();
  hknpWorld *world = new hknpWorld(cinfo);
  init(world, taskQueue, threadPool, stepLocalStreamAllocator);
  world->removeReference();
}
}   // namespace ns_hkbnpPhysicsInterface_ctor_hknpWorldCinfo

// @f4 0x1418d4510  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:269
namespace ns_hkbnpPhysicsInterface_dtor {
extern "C" {
    __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    extern char hkContainerHeapAllocator_s_alloc[];
}


class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    static __forceinline hkMemoryRouter& getInstance() {
        return *reinterpret_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkCriticalSection {
public:
    uint8_t m_section[0x28];

    __forceinline ~hkCriticalSection() {
        DeleteCriticalSection(m_section);
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkCriticalSection)));
    }
};




template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjectArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjectArray() {
        T* p = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            p[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkSignal {
public:
    void unsubscribeAll(void* object);
    uint8_t m_slots[0x18];
};

class hknpWorld : public hkReferencedObject {
public:
    uint8_t m_state[0x4c0];
    hkSignal m_sig4d0;
    hkSignal m_sig4e8;
    uint8_t m_mid[0x58];
    hkSignal m_sig558;
};

class hkTaskQueue : public hkReferencedObject {};

class hkaRaycastInterface {
public:
    virtual ~hkaRaycastInterface() {}
};

class hkbSpatialQueryInterface : public hkaRaycastInterface {
public:
    virtual ~hkbSpatialQueryInterface() {}
};

class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {
public:
    virtual ~hkbPhysicsInterface() {}
};

// src: PC_PDB_2019 0x1418d4510
class hkbnpPhysicsInterface : public hkbPhysicsInterface {
public:
    virtual ~hkbnpPhysicsInterface();

protected:
    void cleanUpHandles();

    hkRefPtr<hknpWorld> m_world;
    hkRefPtr<hkTaskQueue> m_taskQueue;
    hkRefPtr<hkThreadPool> m_threadPool;
    hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
    uint8_t m_multiThreadCheck[0x10];
    hkCriticalSection* m_criticalSection;
    hkPodArray<void*> m_newRbHandles;
    hkPodArray<void*> m_newConstraintHandles;
    hkPodArray<void*> m_referencedRbHandles;
    hkPodArray<void*> m_referencedConstraintHandles;
    hkObjectArray<hkRefPtr<hkReferencedObject> > m_referencedBodiesLocalFrames;
};

// src: PC_PDB_2019 0x1418d4510
hkbnpPhysicsInterface::~hkbnpPhysicsInterface() {
    if (m_world.val()) {
        m_world->m_sig4e8.unsubscribeAll(this);
        m_world->m_sig558.unsubscribeAll(this);
        m_world->m_sig4d0.unsubscribeAll(this);
        delete m_criticalSection;
    }
    cleanUpHandles();
}
}   // namespace ns_hkbnpPhysicsInterface_dtor

// @f4 0x1418d4b60  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:349
namespace ns_hkbnpPhysicsInterface_onBodyCreatedSignal {
class hkTaskQueue;
class hknpMotionManager;
class hknpWorld;



// src: PDB 1.10.155 (base, the constructors with their parameter names, the destructor, getStreamWriter, members at their offsets, size 0x20)
class hkOArchive : public hkReferencedObject
{
public:
    hkOArchive(hkArray<char>& arr, hkBool bs);
    hkOArchive(void* mem, int memSize, hkBool bs);
    hkOArchive(const char* filename, hkBool bs);
    hkOArchive(hkStreamWriter* sw, hkBool bs);
    virtual ~hkOArchive();
    hkStreamWriter* getStreamWriter();

private:
    hkRefPtr<hkStreamWriter> m_writer;
    hkBool m_byteSwap;
};

// src: PDB 1.10.155 (base, the constructors with their parameter names, the destructor, getStreamReader, members at their offsets, size 0x20)
class hkIArchive : public hkReferencedObject
{
public:
    hkIArchive(const void* mem, int memSize, hkBool byteswap);
    hkIArchive(const char* filename, hkBool bs);
    hkIArchive(hkStreamReader* sb, hkBool bs);
    virtual ~hkIArchive();
    hkStreamReader* getStreamReader();

private:
    hkRefPtr<hkStreamReader> m_streamReader;
    hkBool m_byteSwap;
};

namespace hkSerializeUtil
{
    // src: PDB 1.10.155 (the enumerators and their values)
    enum SaveOptionBits
    {
        SAVE_DEFAULT = 0,
        SAVE_TEXT_FORMAT = 1,
        SAVE_SERIALIZE_IGNORED_MEMBERS = 2,
        SAVE_WRITE_ATTRIBUTES = 4,
        SAVE_CONCISE = 8
    };

    // src: PDB 1.10.155 (the constructors, the flag storage at offset 0, size 0x4; the flags base is written as the flags member)
    struct SaveOptions
    {
        SaveOptions(SaveOptionBits b) : m_flags(static_cast<int>(b)) {}
        SaveOptions& useText(unsigned int);
        SaveOptions& useBinary(unsigned int);
        SaveOptions& useConcise(unsigned int);
        hkFlags<SaveOptionBits, int> m_flags;
    };

    struct ErrorDetails;

    hkResult save(const void* object, const hkClass& klass, hkStreamWriter* writer, SaveOptions options = SaveOptions(SAVE_DEFAULT));
    template <class TLoadedObject>
    TLoadedObject* loadObject(hkStreamReader* reader, ErrorDetails* errorOut);
}

extern "C" const hkClass hkLocalFrameClass; // the hkLocalFrame class






// src: PDB 1.10.155 (accessWords, set, getSize, members at their offsets, size 0x18; the storage members are written flat)
class hkBitField
{
public:
    unsigned int* accessWords() { return m_words.begin(); }
    void set(int bit) { accessWords()[bit >> 5] |= 1u << (bit & 31); }
    int getSize() const { return m_numBits; }

private:
    hkArray<unsigned int> m_words;
    int m_numBits;
    int unknown014;
};

// src: PDB 1.10.155 (the nested struct and its members, setProperty with its parameter names and body, members at their offsets, size 0xc8)
class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* source);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        int m_propertySize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    struct ScheduledBodyChange;

    template <class TStoredProperty>
    void setProperty(hknpBodyId bodyId, unsigned short key, const TStoredProperty& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer) {
            buffer = PropertyBuffer::construct(sizeof(TStoredProperty), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        } else if (bodyId.value() >= static_cast<unsigned int>(buffer->m_occupancy.getSize())) {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(TStoredProperty), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(static_cast<int>(bodyId.value()));
        reinterpret_cast<TStoredProperty*>(buffer->m_properties)[bodyId.value()] = value;
    }

private:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    uint8_t unknown021[3];
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16> m_previousAabbs;
    hkArray<hkStringPtr> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short> > m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    uint8_t unknown064[4];
    hkArray<hknpBodyId> m_activeBodyIds;
    hkArray<unsigned char> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<unsigned int> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId> m_bodiesToAddAsActive;
    hkArray<hknpBodyId> m_bodiesToAddAsInactive;
};

// src: PDB 1.10.155 (base, m_bodyManager at its offset, size 0x6d0; the remaining members are not written)
class hknpWorld : public hkReferencedObject
{
public:
    hknpBodyManager m_bodyManager;

private:
    uint8_t unknown0d8[0x6d0 - 0xd8];
};

// src: PDB 1.10.155 (members at their offsets, m_localFrame, size 0x60)
struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    unsigned int m_collisionFilterInfo;
    hknpCollisionFlags m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned __int64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkFlags<enum hknpBody::SpuFlagsEnum, unsigned char> m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};


// src: PDB 1.10.155 (onBodyCreatedSignal, members at their offsets, size 0xa0; the base class members before offset 0x18 are not written)
class hkbnpPhysicsInterface
{
public:
    void onBodyCreatedSignal(hknpWorld* world, const hknpBodyCinfo* cinfo, hknpBodyId bodyId);

private:
    uint8_t unknown000[0x18];
    hkRefPtr<hknpWorld> m_world;
    hkRefPtr<hkTaskQueue> m_taskQueue;
    hkRefPtr<hkThreadPool> m_threadPool;
    hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
    hkMultiThreadCheck m_multiThreadCheck;
    hkCriticalSection* m_criticalSection;
    hkArray<hkbnpRefCountedId<hknpBodyId>*> m_newRbHandles;
    hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> >*> m_newConstraintHandles;
    hkArray<hkbnpRefCountedId<hknpBodyId>*> m_referencedRbHandles;
    hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> >*> m_referencedConstraintHandles;
    hkArray<hkRefPtr<const hkReferencedObject> > m_referencedBodiesLocalFrames;
};

// src: PC_PDB_2019 0x1418d4b60
void hkbnpPhysicsInterface::onBodyCreatedSignal(hknpWorld* world, const hknpBodyCinfo* cinfo, hknpBodyId bodyId)
{
    if (cinfo->m_localFrame.val()) {
        hkArray<char> buffer;
        hkSerializeUtil::save(cinfo->m_localFrame.val(), hkLocalFrameClass, hkOArchive(buffer, false).getStreamWriter());

        hkLocalFrame* localFrame = hkSerializeUtil::loadObject<hkLocalFrame>(
            hkIArchive(buffer.begin(), buffer.getSize(), false).getStreamReader(), 0);

        world->m_bodyManager.setProperty(bodyId, static_cast<unsigned short>(0x1404), localFrame);
        m_referencedBodiesLocalFrames.pushBack(localFrame);
        localFrame->removeReference();
    }
}
}   // namespace ns_hkbnpPhysicsInterface_onBodyCreatedSignal

// @f4 0x1418d4e70  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:442
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkbnpPhysicsInterface_createCharacterController {
// src: PC_PDB_2019 0x1418d4e70
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

extern const hkVector4f g_vectorfConstants_32_m128_f32_0;
extern const float real_bf800000, real_3fc00000;
extern const hkClass hknpCharacterProxyCinfoClass,hknpCharacterRigidBodyCinfoClass;
class hkVtableClassRegistry;
class hkBuiltinTypeRegistry;
extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;
class hkBuiltinTypeRegistry : public hkReferencedObject {
    virtual void getClassNameRegistry();
    virtual void getTypeInfoRegistry();
public:
    virtual hkVtableClassRegistry* getVtableClassRegistry();
};
class hkVtableClassRegistry : public hkReferencedObject {
    virtual void registerVtable();
    virtual void registerList();
public:
    virtual const hkClass* getClassFromVirtualInstance(const void*) const;
};
struct hkCompressedMassProperties {
    hkPackedVector3 m_centerOfMass,m_inertia;
    hkPackedUnitVector<4> m_majorAxisSpace;
    float m_mass,m_volume;
    void pack(const hkDiagonalizedMassProperties&);
};
class hknpShapeMassProperties : public hkReferencedObject {
public:
    hkCompressedMassProperties m_compressedMassProperties;
};
class hkRefCountedProperties {
    struct Entry {
        hkRefPtr<hkReferencedObject> m_object;
        hkUint16 m_key,m_flags;
    };
    hkArray<Entry> m_entries;
protected:
    enum ReferenceCountHandling { INCREMENT=0 };
    void addPropertyInternal(hkUint16,hkReferencedObject*,ReferenceCountHandling);
public:
    hkRefCountedProperties();
    hkReferencedObject* accessProperty(hkUint16) const;
    __forceinline void addProperty(hkUint16 key,hkReferencedObject* obj) {
        addPropertyInternal(key,obj,INCREMENT);
    }
    __forceinline void* operator new(hk_size_t n) { return hkMemoryRouter::getInstance().heap().blockAlloc(int(n)); }
    __forceinline void operator delete(void* p,hk_size_t n) { if(p) hkMemoryRouter::getInstance().heap().blockFree(p,int(n)); }
};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits,m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    struct MassConfig {
        int m_quality;
        float m_inertiaFactor,m_massOrNegativeDensity;
    };
    struct Methods {
        void* slots[27];
        void (*buildMassProperties)(const hknpShape*,const MassConfig&,hkDiagonalizedMassProperties&);
    };
    __forceinline void setMassProperties(const MassConfig& config) {
        hkDiagonalizedMassProperties diagonal;
        (*reinterpret_cast<const Methods* const*>(this))->buildMassProperties(this,config,diagonal);
        const hkUint16 key=0xf100;
        hkReferencedObject* old;
        hknpShapeMassProperties* props;
        if (!m_properties) {
            old=0;
            props=new hknpShapeMassProperties;
        } else {
            old=m_properties->accessProperty(key);
            props=old ? static_cast<hknpShapeMassProperties*>(old) : new hknpShapeMassProperties;
        }
        props->m_compressedMassProperties.pack(diagonal);
        if (!m_properties) m_properties=new hkRefCountedProperties;
        m_properties->addProperty(key,props);
        if (!old) props->removeReference();
    }
};
class hknpCapsuleShape : public hknpShape {
    char convexStorage[32];
    hkVector4f m_a,m_b;
public:
    static hknpCapsuleShape* createCapsuleShape(const hkVector4f&,const hkVector4f&,float);
};
struct hkbShapeSetup {
    float m_capsuleHeight,m_capsuleRadius;
    hkStringPtr m_fileName;
    char m_type;
};
struct hkbRigidBodySetup {
    unsigned m_collisionFilterInfo;
    char m_type;
    hkbShapeSetup m_shapeSetup;
};
struct hkbCharacterControllerSetup {
    hkbRigidBodySetup m_rigidBodySetup;
    hkRefPtr<hkReferencedObject> m_controllerCinfo;
};
struct hkbCharacterControllerInstanceSetup {
    const hkbContext* m_context;
    const hkQsTransformf& m_initialTransform;
    const hkVector4f& m_worldUp;
};
class hknpWorld;
struct hknpCharacterProxyCinfo : hkReferencedObject {
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkVector4f m_velocity;
    float m_dynamicFriction,m_staticFriction,m_keepContactTolerance;
    hkVector4f m_up;
    const hknpShape* m_shape;
    hkUint64 m_userData;
    hknpWorld* m_world;
    unsigned m_collisionFilterInfo;
    float m_keepDistance,m_contactAngleSensitivity;
    unsigned m_userPlanes;
    float m_maxCharacterSpeedForSolver,m_characterStrength,m_characterMass,m_maxSlope,m_penetrationRecoverySpeed;
    int m_maxCastIterations;
    hkBool m_refreshManifoldInCheckSupport,m_presenceInWorld;
    hknpCharacterProxyCinfo(const hknpCharacterProxyCinfo&);
};
struct hknpCharacterRigidBodyCinfo : hkReferencedObject {
    unsigned m_collisionFilterInfo;
    const hknpShape* m_shape;
    hknpWorld* m_world;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    float m_mass,m_dynamicFriction,m_staticFriction,m_weldingTolerance;
    unsigned m_reservedBodyId;
    unsigned char m_additionMode,m_additionFlags;
    hkVector4f m_up;
    float m_maxSlope,m_maxForce,m_maxSpeedForSimplexSolver,m_supportDistance,m_hardSupportDistance;
};
class hkbnpPhysicsInterface;
struct hknpCharacterSurfaceInfo {
    hkBool m_isSurfaceDynamic;
    hkUint8 m_supportedState;
    float m_surfaceDistanceExcess;
    hkVector4f m_surfaceNormal,m_surfaceVelocity;
};
class hkbnpCharacterController : public hkbCharacterController {
    const hkbnpPhysicsInterface& m_physicsInterface;
    hknpCharacterSurfaceInfo m_groundInfo;
protected:
    hkbnpCharacterController(const hkbnpPhysicsInterface&);
};
class hknpCharacterProxy;
class hknpCharacterRigidBody;
class hkbnpCharacterProxyController : public hkbnpCharacterController {
    hknpCharacterProxy* m_characterProxy;
public:
    hkbnpCharacterProxyController(const hkbnpPhysicsInterface&,hknpCharacterProxyCinfo&);
};
class hkbnpCharacterRigidBodyController : public hkbnpCharacterController {
    hknpCharacterRigidBody* m_characterRigidBody;
public:
    hkbnpCharacterRigidBodyController(const hkbnpPhysicsInterface&,hknpCharacterRigidBodyCinfo&);
};
class hkbnpPhysicsInterface : public hkReferencedObject {
    void* spatialQuery;
    hkRefPtr<hknpWorld> m_world;
    char remainder[128];
public:
    virtual hkbCharacterController* createCharacterController(const hkbCharacterControllerSetup&,const hkbCharacterControllerInstanceSetup&) const;
};
static_assert(sizeof(hkbnpPhysicsInterface)==160 && sizeof(hkbCharacterControllerSetup)==40,"interface");
static_assert(sizeof(hknpCharacterProxyCinfo)==176 && sizeof(hknpCharacterRigidBodyCinfo)==160,"cinfo");
static_assert(sizeof(hkbnpCharacterProxyController)==96 && sizeof(hkbnpCharacterRigidBodyController)==96,"controllers");
static_assert(sizeof(hknpShapeMassProperties)==48 && sizeof(hkRefCountedProperties)==16,"mass");

template<class Controller,class Info>
static __forceinline hkbCharacterController* buildController(const hkbnpPhysicsInterface& owner, Info& info, hknpWorld* world,
    const hkbCharacterControllerSetup& setup,const hkbCharacterControllerInstanceSetup& instanceSetup)
{
    info.m_orientation.m_vec=g_vectorfConstants_32_m128_f32_0;
    info.m_position=instanceSetup.m_initialTransform.m_translation;
    info.m_up=instanceSetup.m_worldUp;
    info.m_collisionFilterInfo=setup.m_rigidBodySetup.m_collisionFilterInfo;
    info.m_world=world;
    hkRefPtr<const hknpShape> shape=info.m_shape;
    const hkbShapeSetup& desc=setup.m_rigidBodySetup.m_shapeSetup;
    if (!shape && desc.m_type==0) {
        hkSimdFloat32 height,radius;
        height.setFromFloat(desc.m_capsuleHeight);
        radius.setFromFloat(desc.m_capsuleRadius);
        hkVector4f vertexA=instanceSetup.m_worldUp;
        vertexA.mul(height-radius);
        hkVector4f vertexB=instanceSetup.m_worldUp;
        vertexB.mul(radius);
        hknpCapsuleShape* capsule=hknpCapsuleShape::createCapsuleShape(vertexA,vertexB,desc.m_capsuleRadius);
        hknpShape::MassConfig config;
        config.m_massOrNegativeDensity=real_bf800000;
        config.m_inertiaFactor=real_3fc00000;
        config.m_quality=0;
        capsule->setMassProperties(config);
        shape.setAndDontIncrementRefCount(capsule);
    }
    info.m_shape=shape.val();
    return new Controller(owner,info);
}

hkbCharacterController* hkbnpPhysicsInterface::createCharacterController(
    const hkbCharacterControllerSetup& setup,const hkbCharacterControllerInstanceSetup& instanceSetup) const
{
    if (!m_world) return 0;
    const hkReferencedObject* original=setup.m_controllerCinfo.val();
    const hkClass* type=hkSingleton_hkBuiltinTypeRegistry_s_instance->getVtableClassRegistry()->getClassFromVirtualInstance(original);
    if (hknpCharacterProxyCinfoClass.equals(type)) {
        hknpCharacterProxyCinfo characterProxyInfo(*static_cast<const hknpCharacterProxyCinfo*>(original));
        return buildController<hkbnpCharacterProxyController>(*this,characterProxyInfo,m_world.val(),setup,instanceSetup);
    }
    if (hknpCharacterRigidBodyCinfoClass.equals(type)) {
        hknpCharacterRigidBodyCinfo characterRigidBodyInfo(*static_cast<const hknpCharacterRigidBodyCinfo*>(original));
        return buildController<hkbnpCharacterRigidBodyController>(*this,characterRigidBodyInfo,m_world.val(),setup,instanceSetup);
    }
    return 0;
}
}   // namespace ns_hkbnpPhysicsInterface_createCharacterController
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418d5830  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:659
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkbnpPhysicsInterface_getNearbyRigidBodies {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  TimerCommand *m_end;
  char *m_capacity;
  TimerCommand *m_capacityMinus16;
  void timer(const char *name) {
    TimerCommand *entry = m_end;
    if (entry < m_capacityMinus16) {
      entry->name = name;
      entry->ticks = static_cast<unsigned>(__rdtsc());
      m_end = entry + 1;
    }
  }
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
};

class hknpCollisionFilter;
struct hknpQueryFilterData {
  hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(
            hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()),
        m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
struct hknpCollisionResult {
  struct BodyInfo {
    hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal = m_position;
    m_hitResult = 0;
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  virtual void reset() = 0;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
  }
};
class hknpSphereShape : public hkReferencedObject {
public:
  static hknpSphereShape *createSphereShape(const hkVector4f &, float);
};
struct hknpClosestPointsQuery : hknpCollisionQuery {
  hknpSphereShape *m_shape;
  float m_maxDistance;
  hknpBody* m_body;
  hknpClosestPointsQuery() : m_shape(0), m_maxDistance(0), m_body(0) {}
};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
struct ReadAccess {
  hknpThreadSafetyCheck &check;
  ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
  ~ReadAccess() { check.releaseReadAccess(); }
};
struct hknpModifierManager {
  char m_modifiers[1512];
  hknpCollisionFilter *m_collisionFilter;
};
struct hknpBodyId {
  unsigned m_value;
};
struct hknpBody {
  char transformAndFlags[96];
  hknpBodyId m_id;
  char motionState[12];
  unsigned short m_materialId;
  char m_properties[30];
};
struct hknpMaterialLibrary {
  char m_header[40];
  hknpMaterial *m_entries;
};
class hknpWorld {
public:
  char m_header[32];
  hknpBody *m_bodies;
  char m_managers[296];
  hknpModifierManager *m_modifierManager;
  char m_simulation[1136];
  hknpMaterialLibrary *m_materialLibrary;
  char m_threadState[192];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  hknpCollisionFilter *getCollisionFilter() const {
    ReadAccess lock(m_threadSafetyCheck);
    hknpCollisionFilter *filter = m_modifierManager->m_collisionFilter;
    return filter;
  }
  const hknpBody &getBody(const hknpBodyId bodyId) const {
    ReadAccess lock(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[(int)bodyId.m_value];
    return body;
  }
  const hknpMaterialLibrary &getMaterialLibrary() const {
    ReadAccess lock(m_threadSafetyCheck);
    const hknpMaterialLibrary *lib = m_materialLibrary;
    return *lib;
  }
  void getClosestPoints(const hknpClosestPointsQuery &, const hkTransformf &,
                        hknpCollisionQueryCollector *) const;
};
class hkbSpatialQueryInterface {
public:
  virtual void getNearbyRigidBodies(const hkVector4f &, float, unsigned,
                                    hkArray<hkReferencedObject *> &) const = 0;
};
class hkbnpPhysicsInterface : public hkReferencedObject,
                              public hkbSpatialQueryInterface {
public:
  hkRefPtr<hknpWorld> m_world;
  hkbnpRefCountedId<hknpBodyId> *createHandle(hknpBodyId) const;
  virtual void getNearbyRigidBodies(const hkVector4f &, float, unsigned,
                                    hkArray<hkReferencedObject *> &) const;
};
// src: PC_PDB_2019 0x1418d5830
void hkbnpPhysicsInterface::getNearbyRigidBodies(
    const hkVector4f &sensorPosWS, float maxDistance,
    unsigned collisionFilterInfo, hkArray<hkReferencedObject *> &rbsOut) const {
  rbsOut.clear();
  if (!m_world.val())
    return;
  hkMonitorStream::getInstance().timer("Ttget nearby bodies");
  hknpAllHitsCollector collector;
  collector.reset();
  hkTransformf sphereTransform;
  hknpClosestPointsQuery query;
  sphereTransform.setIdentity();
  sphereTransform.setTranslation(sensorPosWS);
  query.m_shape =
      hknpSphereShape::createSphereShape(hkVector4f::getZero(), 0.001f);
  query.m_filter = m_world->getCollisionFilter();
  query.m_filterData.m_collisionFilterInfo = collisionFilterInfo;
  query.m_maxDistance = maxDistance - 0.001f;
  m_world->getClosestPoints(query, sphereTransform, &collector);
  delete query.m_shape;
  const int count = collector.m_hits.getSize();
  const hknpCollisionResult *hits = collector.m_hits.begin();
  for (int i = 0; i < count; ++i) {
    const hknpCollisionResult &hit = hits[i];
    hknpBodyId bodyId = {hit.m_hitBodyInfo.m_bodyId.value()};
    const hknpBody &body = m_world->getBody(bodyId);
    if (!m_world->getMaterialLibrary()
             .m_entries[body.m_materialId]
             .m_triggerType)
      rbsOut.pushBack(createHandle(body.m_id));
  }
  hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_hkbnpPhysicsInterface_getNearbyRigidBodies
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1418d5bb0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:717
namespace ns_hkbnpPhysicsInterface_isRigidBodyInWorld {

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

namespace hknpModifier
{
    struct ConstraintSolverCallbackInput
    {
        hknpConstraintId m_constraintId;   // 0x00
        uint16_t m_immediateId;    // 0x04
    };
}



struct hknpThreadSafetyCheck
{
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void acquireReadAccess();
    void releaseReadAccess();

    template <int MODE>
    struct Accessor {
        hknpThreadSafetyCheck& m_owner;
        explicit Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
        ~Accessor() { m_owner.releaseReadAccess(); }
    };
};



class hkBlockStreamBase
{
public:
    class Block;
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
};

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {};


struct hknpWorld;

struct hknpConstraintManager
{
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    bool m_constraintBufferIsUserOwned;
    unsigned int m_firstDestroyedConstraintId;
    unsigned int m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    unsigned int m_peakConstraintId;
};

class hknpBody;
class hknpBodyManager;
class hknpMotionManager;

class hknpBody
{
public:
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(3); }
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned long long m_userData;
};


class hknpBodyManager
{
public:
    class PropertyBuffer;
    struct ScheduledBodyChange;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {};

class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};

class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpBodyQualityLibrary;
namespace hknpContactSolverType { enum Enum { DEFAULT_SOLVER }; }

struct hknpWorld : public hkReferencedObject
{
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned long long m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline hkBool32 isBodyAdded(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return isBodyValid(bodyId) && (m_bodyManager.m_bodies[bodyId.value()].m_broadPhaseId + 1) != 0;
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_motionManager.m_motions[static_cast<int>(motionId.m_value)];
    }
};

namespace hkbRigidBodySetup {
    enum Type { INVALID = -1, KEYFRAMED = 0, DYNAMIC = 1, FIXED = 2 };
}



class hkbnpPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual hkBool isRigidBodyInWorld(hkReferencedObject* handle) const;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const { return !m_world || m_world->isBodyValid(bodyId); }
    hkRefPtr<hknpWorld> m_world;
};

// src: PC_PDB_2019 0x1418d5bb0
hkBool hkbnpPhysicsInterface::isRigidBodyInWorld(hkReferencedObject* handle) const
{
    hknpWorld* world = m_world;
    hknpBodyId bodyId = static_cast<hkbnpRefCountedId<hknpBodyId>*>(handle)->m_id;
    if (world && bodyId.isValid() && world->isBodyAdded(bodyId))
        return true;
    return false;
}
}   // namespace ns_hkbnpPhysicsInterface_isRigidBodyInWorld

// @f4 0x1418d61e0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:861
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbnpPhysicsInterface_getRigidBodyTransformImpl {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpMotionIdDiscriminant;

class hknpBody {
public:
    enum Flag {
        IS_STATIC = 1,
        IS_DYNAMIC = 2
    };

    hkTransformf m_transform;
    hkUint32 m_flags;
    unsigned char m_stateBeforeMotionId[0x24];
    hknpMotionId m_motionId;
    unsigned char m_remainingState[0x24];
};

class hknpBodyManager {
public:
    unsigned char m_bodySlots[0x10];
    hkArray<hknpBody> m_bodies;
    unsigned char m_remainingState[0xa8];
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

private:
    unsigned char m_state[0x40];
};

class hknpWorld : public hkReferencedObject {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return bodyId.value() < static_cast<hkUint32>(m_bodyManager.m_bodies.getCapacity()) &&
            (m_bodyManager.m_bodies[bodyId.value()].m_flags & (hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC));
    }

    const hknpBody& getBody(const hknpBodyId& bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    const hkTransformf& getBodyTransform(const hknpBodyId& bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return getBody(bodyId).m_transform;
    }

private:
    hknpBodyManager m_bodyManager;
    unsigned char m_stateBeforeThreadSafetyCheck[0x5b8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};



class hkbnpPhysicsInterface : public hkbPhysicsInterface {
protected:
    virtual void getRigidBodyTransformImpl(hkReferencedObject* rigidBody, hkQsTransformf& transform) const;

private:
    hkRefPtr<hknpWorld> m_world;
};

// src: PC_PDB_2019 0x1418d61e0
void hkbnpPhysicsInterface::getRigidBodyTransformImpl(hkReferencedObject* handle, hkQsTransformf& transformOut) const
{
    transformOut.setIdentity();
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRefCountedId<hknpBodyId>*>(handle)->m_id;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
            transformOut.setFromTransformNoScale(m_world->getBodyTransform(bodyId));
    }
}
}   // namespace ns_hkbnpPhysicsInterface_getRigidBodyTransformImpl
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418d6e60  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:1160
namespace ns_hkbnpPhysicsInterface_disableRigidBodyCollisionImpl {
struct ReadAccess {
  hknpThreadSafetyCheck &check;
  ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
  ~ReadAccess() { check.releaseReadAccess(); }
};
class hknpWorld {
public:
  char m_worldHeader[32];
  hkArray<hknpBody> m_bodies;
  char m_simulationState[0x660];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  enum RebuildCachesMode { RebuildCaches = 0 };
  void setBodyCollisionFilterInfo(hknpBodyId, unsigned, RebuildCachesMode);
  __forceinline const hknpBody &getBody(hknpBodyId id) {
    ReadAccess lock(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[int(id.value())];
    return body;
  }
};
class hkbnpPhysicsInterface : public hkReferencedObject {
  void *m_spatialQueries;
  hkRefPtr<hknpWorld> m_world;

protected:
  virtual void disableRigidBodyCollisionImpl(hkReferencedObject *,
                                             hkReferencedObject *, int) const;
};
extern int hkError_messageWarning(int, const char *, const char *, int);

static __forceinline int layerFromInfo(unsigned info) { return info & 31; }
static __forceinline int groupFromInfo(unsigned info) {
  return (info >> 15) & 65535;
}
static __forceinline int subSystemFromInfo(unsigned info) {
  return (info >> 5) & 31;
}
static __forceinline int excludedSubSystemFromInfo(unsigned info) {
  return (info >> 10) & 31;
}
static __forceinline unsigned calcFilterInfo(int layer, int systemGroup,
                                             int subSystemId,
                                             int dontCollideWith) {
  return (((systemGroup << 5 | dontCollideWith) << 5 | subSystemId) << 5) |
         layer;
}

// src: PC_PDB_2019 0x1418d6e60
void hkbnpPhysicsInterface::disableRigidBodyCollisionImpl(
    hkReferencedObject *attachee, hkReferencedObject *attacher,
    int attacheeLayer) const {
  if (!m_world)
    return;
  hknpBodyId id = static_cast<hkbnpRefCountedId<hknpBodyId> *>(attachee)->m_id;
  if (!id.isValid()) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Stored rigid body is no longer valid.";
    hkError_messageWarning(0x22440081, assertBuf, "hkbnpPhysicsInterface.cpp", 1171);
    return;
  }
  const hknpBody &body = m_world->getBody(id);
  const hknpBody *other = 0;
  if (attacher) {
    hknpBodyId otherId =
        static_cast<hkbnpRefCountedId<hknpBodyId> *>(attacher)->m_id;
    if (!otherId.isValid()) {
      char assertBuf[512];
      hkErrStream ostr(assertBuf, sizeof(assertBuf));
      ostr << "Stored rigid body is no longer valid.";
      hkError_messageWarning(0x22440081, assertBuf, "hkbnpPhysicsInterface.cpp", 1183);
      return;
    }
    other = &m_world->getBody(otherId);
  }
  unsigned filterInfo = body.m_collisionFilterInfo;
  hknpBodyId updatedId;
  if (attacheeLayer == -1) {
    if (!other)
      return;
    updatedId = body.m_id;
    unsigned attacherInfo = other->m_collisionFilterInfo;
    filterInfo = calcFilterInfo(
        layerFromInfo(filterInfo), groupFromInfo(attacherInfo),
        subSystemFromInfo(attacherInfo), subSystemFromInfo(attacherInfo));
  } else {
    updatedId = body.m_id;
    filterInfo = calcFilterInfo(attacheeLayer, groupFromInfo(filterInfo),
                                subSystemFromInfo(filterInfo),
                                excludedSubSystemFromInfo(filterInfo));
  }
  m_world->setBodyCollisionFilterInfo(updatedId, filterInfo,
                                      hknpWorld::RebuildCaches);
}
}   // namespace ns_hkbnpPhysicsInterface_disableRigidBodyCollisionImpl

// @f4 0x1418d7060  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:1226
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkbnpPhysicsInterface_getRigidBodyPropertyImpl {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
struct hknpBody {
  char transform[64];
  unsigned m_flags;
  char bodyState[36];
  hknpMotionId m_motionId;
  char motionState[36];
};
struct hkSimplePropertyValue {
  hkUint64 m_data;
  hkSimplePropertyValue() {}
  hkSimplePropertyValue(hkUint64 value) : m_data(value) {}
  void setReal(float value) {
    m_data = *reinterpret_cast<const unsigned *>(&value);
  }
};
class hknpBodyManager {
public:
  struct PropertyBuffer {
    int m_bufferSize, m_propertySize;
    unsigned *bits;
    char occupancyState[8];
    unsigned m_numBits;
    hkUint64 *m_properties;
  };
};
extern void *hkMapBase_getWithDefault_ushort(void *, unsigned short, void *);
struct ReadAccess {
  hknpThreadSafetyCheck &owner;
  ReadAccess(hknpThreadSafetyCheck &c) : owner(c) { owner.acquireReadAccess(); }
  ~ReadAccess() { owner.releaseReadAccess(); }
};
class hknpWorld {
public:
  char worldHeader[32];
  hkArray<hknpBody> m_bodies;
  char bodyManager[40];
  char m_propertyMap[136];
  hkArray<hknpMotion> m_motions;
  char motionAllocation[20];
  unsigned m_peakMotionIndex;
  char simulationState[1416];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  __forceinline hkBool32 valid(hknpBodyId id) {
    ReadAccess lock(m_threadSafetyCheck);
    hkBool32 result = id.value() < unsigned(m_bodies.getCapacity()) &&
                      (m_bodies[int(id.value())].m_flags & 3) != 0;

    return result;
  }
  __forceinline const hknpBody &getBody(hknpBodyId id) {
    ReadAccess lock(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[int(id.value())];

    return body;
  }
  __forceinline const hknpMotion &getMotion(hknpMotionId id) {
    ReadAccess lock(m_threadSafetyCheck);
    const hknpMotion &motion = m_motions[int(id.value())];

    return motion;
  }
  template <class T>
  __forceinline const T *getProperty(hknpBodyId id, unsigned short key) {
    ReadAccess lock(m_threadSafetyCheck);
    hknpBodyManager::PropertyBuffer *p =
        static_cast<hknpBodyManager::PropertyBuffer *>(
            hkMapBase_getWithDefault_ushort(m_propertyMap, key, 0));
    const T *result;
    if (p && p->m_numBits > id.value() &&
        ((p->bits[int(id.value()) >> 5] >> (id.value() & 31)) & 1))
      result = reinterpret_cast<const T *>(p->m_properties) + id.value();
    else
      result = 0;

    return result;
  }
};
class hkbnpPhysicsInterface : public hkReferencedObject {
  void *m_spatialQueries;
  hknpWorld *m_world;

protected:
  virtual hkSimplePropertyValue getRigidBodyPropertyImpl(hkReferencedObject *,
                                                         unsigned short) const;
};
// src: PC_PDB_2019 0x1418d7060
hkSimplePropertyValue
hkbnpPhysicsInterface::getRigidBodyPropertyImpl(hkReferencedObject *handle,
                                                unsigned short key) const {
  if (!m_world)
    return hkSimplePropertyValue(0);
  hknpBodyId id = static_cast<hkbnpRefCountedId<hknpBodyId> *>(handle)->m_id;
  if (id.value() == 0x7fffffff || !m_world->valid(id))
    return hkSimplePropertyValue(0);
  if (key == 0x1403) {
    hknpMotionId motionId = m_world->getBody(id).m_motionId;
    if (motionId.value() <= m_world->m_peakMotionIndex &&
        m_world->m_motions[int(motionId.value())].m_spaceSplitterWeight) {
      hkVector4f inertia;
      inertia.load<4>(m_world->getMotion(motionId).m_inverseInertia);
      hkSimdFloat32 mass;
      mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(
          inertia.getComponent<3>());
      hkSimplePropertyValue result;
      result.setReal(mass.getReal());
      return result;
    }
  } else if (key == 0x1404) {
    const hkUint64 *value = m_world->getProperty<hkUint64>(id, key);
    return hkSimplePropertyValue(value ? *value : 0);
  }
  const hkSimplePropertyValue *value =
      m_world->getProperty<hkSimplePropertyValue>(id, key);
  return (!value ? hkSimplePropertyValue(0)
                 : hkSimplePropertyValue(value->m_data));
}
}   // namespace ns_hkbnpPhysicsInterface_getRigidBodyPropertyImpl
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1418d7300  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:1265
namespace ns_hkbnpPhysicsInterface_setRigidBodyPropertyImpl {

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpWriteAccessScope {
    __forceinline hknpWriteAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
    __forceinline ~hknpWriteAccessScope() { m_check->releaseWriteAccess(); }
    hknpThreadSafetyCheck* m_check;
};


class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    template <typename T>
    void setProperty(hknpBodyId bodyId, hkUint16 key, const T& value);

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    template <typename T>
    __forceinline void setBodyProperty(hknpBodyId bodyId, hkUint16 key, const T& value)
    {
        hknpWriteAccessScope scope(&m_threadSafetyCheck);
        m_bodyManager.setProperty<T>(bodyId, key, value);
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void setRigidBodyPropertyImpl(hkReferencedObject* handle, hkUint16 key, hkSimplePropertyValue value) const;

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d7300
void hkbnpPhysicsInterface::setRigidBodyPropertyImpl(hkReferencedObject* handle, hkUint16 key, hkSimplePropertyValue value) const
{
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
            m_world->setBodyProperty(bodyId, key, value);
    }
}
}   // namespace ns_hkbnpPhysicsInterface_setRigidBodyPropertyImpl

// @f4 0x1418d7bb0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:209
namespace ns_hkbnpPhysicsInterface_init {
class hkTaskQueue : public hkReferencedObject {};
class hkFixedBlockStreamAllocator : public hkBlockStreamAllocator {
  char m_blockStorage[96];

public:
  hkFixedBlockStreamAllocator(int);
};
class hkCriticalSection {
  void *m_section[5];

public:
  hkCriticalSection(int);
  void *operator new(hk_size_t n) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
  }
  void operator delete(void *p, hk_size_t n) {
    hkMemoryRouter::getInstance().heap().blockFree(p, int(n));
  }
};
class hknpWorld;
struct hknpBodyCinfo;
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant>
    hknpConstraintId;
template <class A, class B> struct hkSignal2 {
  struct Slot;
  Slot *m_slots;
  template <class C, class Method> Slot *subscribe(C *, Method, const char *);
};
template <class A, class B, class D> struct hkSignal3 {
  struct Slot;
  Slot *m_slots;
  template <class C, class Method> Slot *subscribe(C *, Method, const char *);
};
struct hknpWorldSignals {
  void *m_worldSignals[4];
  hkSignal3<hknpWorld *, const hknpBodyCinfo *, hknpBodyId> m_bodyCreated;
  void *m_bodySignals[2];
  hkSignal2<hknpWorld *, hknpBodyId> m_bodyDestroyed;
  void *m_motionAndConstraintSignals[13];
  hkSignal2<hknpWorld *, hknpConstraintId> m_constraintDestroyed;
};
class hknpWorld : public hkReferencedObject {
  char m_worldState[1184];

public:
  hknpWorldSignals m_signals;
};
class __multiple_inheritance hkbnpPhysicsInterface;
class hkbnpPhysicsInterface : public hkbPhysicsInterface {
  hkRefPtr<hknpWorld> m_world;
  hkRefPtr<hkTaskQueue> m_taskQueue;
  hkRefPtr<hkThreadPool> m_threadPool;
  hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
  char m_multiThreadCheck[16];
  hkCriticalSection *m_criticalSection;

protected:
  void init(hknpWorld *, hkTaskQueue *, hkThreadPool *,
            hkBlockStreamAllocator *);

public:
  void onBodyDestroyedSignal(hknpWorld *, hknpBodyId);
  void onConstraintDestroyedSignal(hknpWorld *, hknpConstraintId);
  void onBodyCreatedSignal(hknpWorld *, const hknpBodyCinfo *, hknpBodyId);
};
// src: PC_PDB_2019 0x1418d7bb0
void hkbnpPhysicsInterface::init(
    hknpWorld *world, hkTaskQueue *taskQueue, hkThreadPool *threadPool,
    hkBlockStreamAllocator *stepLocalStreamAllocator) {
  m_world = world;
  m_taskQueue = taskQueue;
  m_threadPool = threadPool;
  m_criticalSection = 0;
  if (m_world) {
    m_criticalSection = new hkCriticalSection(0);
    if (!stepLocalStreamAllocator)
      m_stepLocalAllocator.setAndDontIncrementRefCount(
          new hkFixedBlockStreamAllocator(2 * 1024 * 1024));
    else
      m_stepLocalAllocator = stepLocalStreamAllocator;
    m_world->m_signals.m_bodyDestroyed.subscribe(
        this, &hkbnpPhysicsInterface::onBodyDestroyedSignal, "hkbnpPhysicsInterface");
    m_world->m_signals.m_constraintDestroyed.subscribe(
        this, &hkbnpPhysicsInterface::onConstraintDestroyedSignal, "hkbnpPhysicsInterface");
    m_world->m_signals.m_bodyCreated.subscribe(
        this, &hkbnpPhysicsInterface::onBodyCreatedSignal,
        "hkbnpPhysicsInterface");
  }
}
}   // namespace ns_hkbnpPhysicsInterface_init

// @f4 0x1418d8610  Havok/physics/physics/dynamics/world/hknpWorld.inl:441
namespace ns_hknpWorld_getBodyProperty_hkLocalFrame {
class hkLocalFrame;

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }

    hkUint32 m_serialAndIndex;
};


struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpBitField {
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacity;
    hkUint32 m_numBits;
};

class hknpBodyManager {
public:
    struct PropertyBuffer {
        int m_propertySize;
        int m_propertyCapacity;
        hknpBitField m_occupancy;    // 0x08
        void* m_properties;          // 0x20
    };

    template <typename T>
    __forceinline T* getProperty(hknpBodyId bodyId, hkUint16 key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && buffer->m_occupancy.m_numBits > bodyId.value() && buffer->m_occupancy.get(bodyId.value()))
            return &static_cast<T*>(buffer->m_properties)[bodyId.value()];
        return 0;
    }

    hkUint8 m_bodies[0x48];   // the body, motion and id arrays before the property map
    hkMapBase<hkUint16, PropertyBuffer*, hkMapOperations<hkUint16> > m_propertyMap;   // 0x48 (world + 0x58)
};

class hknpWorld : public hkReferencedObject {
public:
    template <typename T>
    T* getBodyProperty(hknpBodyId bodyId, hkUint16 key) const;

    hknpBodyManager m_bodyManager;                     // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1418d8610
template <>
hkLocalFrame** hknpWorld::getBodyProperty<hkLocalFrame*>(hknpBodyId bodyId, hkUint16 key) const
{
    hknpReadAccessScope scope(&m_threadSafetyCheck);
    return m_bodyManager.getProperty<hkLocalFrame*>(bodyId, key);
}
}   // namespace ns_hknpWorld_getBodyProperty_hkLocalFrame

// @f4 0x1418d86b0  Havok/physics/physics/dynamics/world/hknpWorld.inl:441
namespace ns_hknpWorld_getBodyProperty_hkSimplePropertyValue {
class hkSimplePropertyValue {
public:
    hkUint64 m_data;
};

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }

    hkUint32 m_serialAndIndex;
};


struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpBitField {
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacity;
    hkUint32 m_numBits;
};

class hknpBodyManager {
public:
    struct PropertyBuffer {
        int m_propertySize;
        int m_propertyCapacity;
        hknpBitField m_occupancy;    // 0x08
        void* m_properties;          // 0x20
    };

    template <typename T>
    __forceinline T* getProperty(hknpBodyId bodyId, hkUint16 key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && buffer->m_occupancy.m_numBits > bodyId.value() && buffer->m_occupancy.get(bodyId.value()))
            return &static_cast<T*>(buffer->m_properties)[bodyId.value()];
        return 0;
    }

    hkUint8 m_bodies[0x48];   // the body, motion and id arrays before the property map
    hkMapBase<hkUint16, PropertyBuffer*, hkMapOperations<hkUint16> > m_propertyMap;   // 0x48 (world + 0x58)
};

class hknpWorld : public hkReferencedObject {
public:
    template <typename T>
    T* getBodyProperty(hknpBodyId bodyId, hkUint16 key) const;

    hknpBodyManager m_bodyManager;                     // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1418d86b0
template <>
hkSimplePropertyValue* hknpWorld::getBodyProperty<hkSimplePropertyValue>(hknpBodyId bodyId, hkUint16 key) const
{
    hknpReadAccessScope scope(&m_threadSafetyCheck);
    return m_bodyManager.getProperty<hkSimplePropertyValue>(bodyId, key);
}
}   // namespace ns_hknpWorld_getBodyProperty_hkSimplePropertyValue

// @f4 0x1418d8750  Havok/physics/physics/dynamics/world/hknpWorld.inl:441
namespace ns_hknpWorld_getBodyProperty_hkbnpStoredMotionInfo {
namespace {
    // 12 bytes per body; contents not read here.
    struct hkbnpStoredMotionInfo {
        hkUint32 m_data[3];
    };
}



struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpBitField {
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacity;
    hkUint32 m_numBits;
};

class hknpBodyManager {
public:
    struct PropertyBuffer {
        int m_propertySize;
        int m_propertyCapacity;
        hknpBitField m_occupancy;    // 0x08
        void* m_properties;          // 0x20
    };

    template <typename T>
    __forceinline T* getProperty(hknpBodyId bodyId, hkUint16 key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && buffer->m_occupancy.m_numBits > bodyId.value() && buffer->m_occupancy.get(bodyId.value()))
            return &static_cast<T*>(buffer->m_properties)[bodyId.value()];
        return 0;
    }

    hkUint8 m_bodies[0x48];   // the body, motion and id arrays before the property map
    hkMapBase<hkUint16, PropertyBuffer*, hkMapOperations<hkUint16> > m_propertyMap;   // 0x48 (world + 0x58)
};

class hknpWorld : public hkReferencedObject {
public:
    template <typename T>
    T* getBodyProperty(hknpBodyId bodyId, hkUint16 key) const;

    hknpBodyManager m_bodyManager;                     // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1418d8750
template <>
hkbnpStoredMotionInfo* hknpWorld::getBodyProperty<hkbnpStoredMotionInfo>(hknpBodyId bodyId, hkUint16 key) const
{
    hknpReadAccessScope scope(&m_threadSafetyCheck);
    return m_bodyManager.getProperty<hkbnpStoredMotionInfo>(bodyId, key);
}
}   // namespace ns_hknpWorld_getBodyProperty_hkbnpStoredMotionInfo

// @f4 0x1418da8b0  Havok/physics/physics/dynamics/world/hknpWorld.inl:450
namespace ns_hknpWorld_clearBodyProperty {

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_pad_0000[8];
};


class hknpBodyManager
{
public:
    void clearProperty(hknpBodyId bodyId, unsigned short key);

    unsigned char m_pad_0000[16];
};

class hknpWorld
{
public:
    void clearBodyProperty(hknpBodyId bodyId, unsigned short key);

    unsigned char m_pad_0000[0x010];                        // +0x000
    hknpBodyManager m_bodyManager;                          // +0x010
    unsigned char m_pad_0020[0x690 - 0x020];                // +0x020
    hknpThreadSafetyCheck m_threadSafetyCheck;              // +0x690
};

namespace
{
class WriteAccess
{
public:
    WriteAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireWriteAccess(); }
    ~WriteAccess() { m_rCheck.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

// src: PC_PDB_2019 0x1418da8b0
void hknpWorld::clearBodyProperty(hknpBodyId bodyId, unsigned short key)
{
    WriteAccess kAccess(m_threadSafetyCheck);

    m_bodyManager.clearProperty(bodyId, key);
}
}   // namespace ns_hknpWorld_clearBodyProperty
