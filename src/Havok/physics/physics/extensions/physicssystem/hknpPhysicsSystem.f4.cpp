// Functions of Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "havok_base.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hkAabb16.h"
#include "types/hknpConstraint.h"
#include "types/hkbEventPayload.h"
#include "types/hkLocalFrame.h"
#include "types/hkpConstraintData.h"
#include "types/hknpConstraintCinfo.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpBodyQualityIdBaseDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"
#include "types/hknpMaterialLibrary.h"
#include "types/hknpMotionPropertiesLibrary.h"
#include "types/hkDataClassImpl.h"
#include "types/hkDataClass_MemberInfo.h"
#include "types/hknpSurfaceVelocity.h"
#include "types/hknpMotionPropertiesIdBaseDiscriminant.h"

// @f4 0x1414db6a0  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:66
namespace ns_hknpPhysicsSystemData_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x1414db6a0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};


class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    hknpPhysicsSystemData(hkFinishLoadedObjectFlag);

    uint8_t m_materials[0x10];   // 10 hkArray<hknpMaterial,hkContainerHeapAllocator>
    uint8_t m_motionProperties[0x10];   // 20 hkArray<hknpMotionProperties,hkContainerHeapAllocator>
    uint8_t m_motionCinfos[0x10];   // 30 hkArray<hknpMotionCinfo,hkContainerHeapAllocator>
    uint8_t m_bodyCinfos[0x10];   // 40 hkArray<hknpBodyCinfo,hkContainerHeapAllocator>
    uint8_t m_constraintCinfos[0x10];   // 50 hkArray<hknpConstraintCinfo,hkContainerHeapAllocator>
    uint8_t m_referencedObjects[0x10];   // 60 hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator>
    hkStringPtr m_name;   // 70
};

hknpPhysicsSystemData::hknpPhysicsSystemData(hkFinishLoadedObjectFlag f)
    : m_name(f)
{
}
}   // namespace ns_hknpPhysicsSystemData_ctor_hkFinishLoadedObjectFlag

// @f4 0x1414db6d0  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:71
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpPhysicsSystemData_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;


// An array whose first block comes from the thread's stack allocator.  src: modding community (Havok headers)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    HK_FORCE_INLINE hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    HK_FORCE_INLINE ~hkLocalArray() { hkDeallocateStack<T>(m_localMemory, m_initialCapacity); }
    T* m_localMemory;
    int m_initialCapacity;
};


namespace hknpBodyFlags {
enum SpuFlagsEnum { FORCE_NARROW_PHASE_PPU = 1 };
}

// The settings a body is made from.  src: PC_PDB_2019 (class name and field names)
class hknpBodyCinfo {
public:
    const hknpShape* m_shape;                                     // +00
    hknpBodyId m_reservedBodyId;                                  // +08
    hknpMotionId m_motionId;                                      // +0C
    hknpBodyQualityId m_qualityId;                                // +10
    hknpMaterialId m_materialId;                                  // +12
    unsigned int m_collisionFilterInfo;                           // +14
    hknpCollisionFlags m_flags;                                   // +18
    float m_collisionLookAheadDistance;                           // +1C
    hkStringPtr m_name;                                           // +20
    unsigned __int64 m_userData;                                  // +28
    hkVector4f m_position;                                        // +30
    hkQuaternionf m_orientation;                                  // +40
    hkFlags<hknpBodyFlags::SpuFlagsEnum, unsigned char> m_spuFlags;  // +50
    hkRefPtr<hkLocalFrame> m_localFrame;                          // +58
};
// The settings a motion is made from.  src: PC_PDB_2019 (class name); fields not needed here
class __declspec(align(16)) hknpMotionCinfo {
public:
    unsigned char pad00[0x70];
};
// The settings a constraint is made from.  src: PC_PDB_2019 (class name and first field)
class hknpConstraintCinfo {
public:
    hkRefPtr<hkpConstraintData> m_constraintData;    // +00
    hknpBodyId m_bodyA;                              // +08
    hknpBodyId m_bodyB;                              // +0C
    unsigned char pad10[0x8];
};

// Everything needed to put a set of bodies and constraints into a world.  src: PC_PDB_2019 (class name, field names
// and types of 0x1414db6d0)
class hknpPhysicsSystemData : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;                              // +10
    hkArray<hknpMotionProperties> m_motionProperties;               // +20
    hkArray<hknpMotionCinfo> m_motionCinfos;                        // +30
    hkArray<hknpBodyCinfo> m_bodyCinfos;                            // +40
    hkArray<hknpConstraintCinfo> m_constraintCinfos;                // +50
    hkArray<hkRefPtr<const hkReferencedObject> > m_referencedObjects;    // +60
    hkStringPtr m_name;                                             // +70
};

// The members release their names and references.  src: PC_PDB_2019 0x1414db6d0
hknpPhysicsSystemData::~hknpPhysicsSystemData()
{
}
}   // namespace ns_hknpPhysicsSystemData_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1414dc300  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:153
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpPhysicsSystemData_addWorld {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hknpBodyIdBaseDiscriminant;


class hknpShape;
class hknpBody
{
public:
    bool isValid() const { return m_flags.anyIsSet(3) != 0; }
    hkBool32 isAddedToWorld() const { return m_broadPhaseId + 1; }

    char m_transform[64];                   // 0x00 hkTransformf
    hknpCollisionFlags m_flags;             // 0x40
    unsigned int m_collisionFilterInfo;     // 0x44
    const hknpShape* m_shape;                    // 0x48
    char m_aabb[16];                        // 0x50 hkAabb16
    hknpBodyId m_id;                        // 0x60
    hknpBodyId m_nextAttachedBodyId;        // 0x64
    unsigned int m_motionId;                // 0x68
    unsigned int m_broadPhaseId;            // 0x6c
    char pad70[0x90 - 0x70];
};

class hknpBodyManager;

class hknpBodyIterator
{
public:
    hknpBodyIterator(const hknpBodyManager& manager, int index) : m_bodyManager(manager), m_bodyIndex(index) {}

    inline void next();
    bool isValid() const { return m_bodyIndex != -1; }
    hknpBodyId getBodyId() const { return hknpBodyId(m_bodyIndex); }
    inline const hknpBody& getBody() const;

    const hknpBodyManager& m_bodyManager;
    int m_bodyIndex;
};

class hknpMotionManager;
class hknpBodyManager
{
public:
    int getPeakBodyIndex() const { return m_peakBodyIndex; }

    hknpBodyIterator getBodyIterator() const
    {
        hknpBodyIterator it(*this, 0);
        it.next();
        return it;
    }

    hknpWorld* m_world;                                      // 0x00
    hknpMotionManager* m_motionManager;                              // 0x08
    hkArray<hknpBody> m_bodies;                         // 0x10
    char pad20[0x60 - 0x20];
    unsigned int m_peakBodyIndex;                       // 0x60
    char pad64[0xc8 - 0x64];
};

inline void hknpBodyIterator::next()
{
    const int peak = m_bodyManager.getPeakBodyIndex();
    while (++m_bodyIndex <= peak)
    {
        if (m_bodyManager.m_bodies[m_bodyIndex].isValid())
            return;
    }
    m_bodyIndex = -1;
}
inline const hknpBody& hknpBodyIterator::getBody() const
{
    return m_bodyManager.m_bodies[m_bodyIndex];
}


struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld : public hkReferencedObject
{
public:
    hknpBodyIterator getBodyIterator() const
    {
        ReadAccessGuard guard(m_threadSafetyCheck);
        return m_bodyManager.getBodyIterator();
    }

    hknpBodyManager m_bodyManager;                      // 0x10
    char padd8[0x690 - 0xd8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    void addWorld(const hknpWorld* world, hknpCollisionFlags flagsMask);
    void addBodies(const hknpWorld* world, const hknpBodyId* bodyIds, int numBodyIds);
};

// src: PC_PDB_2019 0x1414dc300
void hknpPhysicsSystemData::addWorld(const hknpWorld* world, hknpCollisionFlags flagsMask)
{
    hkArray<hknpBodyId>::Temp bodyIds;
    for (hknpBodyIterator it = world->getBodyIterator(); it.isValid(); it.next())
    {
        if (it.getBody().isAddedToWorld() && it.getBody().m_flags.anyIsSet(flagsMask.get()))
        {
            bodyIds.pushBack(it.getBodyId());
        }
    }
    addBodies(world, bodyIds.begin(), bodyIds.getSize());
}
}   // namespace ns_hknpPhysicsSystemData_addWorld
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414dc550  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:495
namespace ns_hknpPhysicsSystemData_removeBody {
struct hknpMotionCinfo;

struct hknpBodyCinfo {
    hknpBodyCinfo(const hknpBodyCinfo &);
    const hknpShape *m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    unsigned char m_qualityId;
    hknpMaterialId m_materialId;
    unsigned m_collisionFilterInfo;
    unsigned m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned __int64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    unsigned char m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};


class hknpPhysicsSystemData : public hkReferencedObject {
public:
    void removeBody(hknpBodyId bodyId);
    void removeMotion(hknpMotionId);
    void removeMaterial(hknpMaterialId);
    void removeConstraint(int);
    hkArray<hknpMaterial> m_materials;
    hkArray<hknpMotionProperties> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<hknpConstraintCinfo> m_constraintCinfos;
};

// src: PC_PDB_2019 0x1414dc550
void hknpPhysicsSystemData::removeBody(hknpBodyId bodyId)
{
    const int bodyIndex = bodyId.value();
    hknpBodyCinfo deletedBodyInfo(m_bodyCinfos[bodyIndex]);
    m_bodyCinfos.removeAt(bodyIndex);

    int i = m_bodyCinfos.getSize() - 1;
    for (; i >= 0; --i)
        if (m_bodyCinfos[i].m_motionId == deletedBodyInfo.m_motionId)
            break;
    if (i < 0)
        removeMotion(deletedBodyInfo.m_motionId);

    for (i = m_bodyCinfos.getSize() - 1; i >= 0; --i)
        if (m_bodyCinfos[i].m_materialId == deletedBodyInfo.m_materialId)
            break;
    if (i < 0)
        removeMaterial(deletedBodyInfo.m_materialId);

    const hknpBodyId lastBody(m_bodyCinfos.getSize());
    for (i = m_constraintCinfos.getSize() - 1; i >= 0; --i) {
        hknpConstraintCinfo &constraint = m_constraintCinfos[i];
        if (constraint.m_bodyA == bodyId || constraint.m_bodyB == bodyId)
            removeConstraint(i);
        else {
            if (constraint.m_bodyA == lastBody)
                constraint.m_bodyA = bodyId;
            if (constraint.m_bodyB == lastBody)
                constraint.m_bodyB = bodyId;
        }
    }
}
}   // namespace ns_hknpPhysicsSystemData_removeBody

// @f4 0x1414dcb30  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:219
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpPhysicsSystemData_collapse {
#define HK_DISABLE_MATH_CONSTRUCTORS 1

struct hkBitFieldValue
{
	enum Initialized
	{
		ZERO = 0,
		ONE = 1
	};

	enum Uninitialized
	{
		UNINITIALIZED
	};
};

template <class Storage>
struct hkBitFieldStorage
{
public:

	__forceinline hkBitFieldStorage()
	:	m_words(0)
	,	m_numBits(0)
	{}

	__forceinline hkBitFieldStorage(int startBit, int numBits)
	:	m_words((numBits + 31) >> 5)
	,	m_numBits(numBits)
	{
		(void)startBit;
		m_words.setSize((numBits + 31) >> 5);
	}

	__forceinline int getOffset() const { return 0; }
	__forceinline int getSize() const { return m_numBits; }

	Storage m_words;
	int m_numBits;
};

template <class Storage>
class hkBitFieldBase
{
public:

	__forceinline hkBitFieldBase() : m_storage() {}

	__forceinline hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue)
	:	m_storage(0, numBits)
	{
		assignAll(initialValue);
	}

	__forceinline void assignAll(int bitVal)
	{
		hkString::memSet4(m_storage.m_words.begin(), -bitVal, m_storage.m_words.getSize());
	}

	__forceinline int getSize() const { return m_storage.getSize(); }

	__forceinline int get(int index) const
	{
		const int wordIdx = (index >> 5) - m_storage.getOffset();
		return ((m_storage.m_words[wordIdx] >> (index & 31)) & 1);
	}

	__forceinline void set(int index)
	{
		const int wordIdx = (index >> 5) - m_storage.getOffset();
		m_storage.m_words[wordIdx] |= (1 << (index & 31));
	}

	__forceinline int bitCount() const
	{
		int count = 0;
		const hkUint32* words = m_storage.m_words.begin();
		const int numWords = m_storage.m_words.getSize();
		const int bitEnd = getSize() - 1;
		hkUint32 endMask = (~(-1 << (bitEnd & 31)) << 1) | 1;

		for (int ei = numWords - 1; ei >= 0; ei--, endMask = (hkUint32)-1)
		{
			count += hkMath::countBitsSet(words[ei] & endMask);
		}

		return count;
	}

	Storage m_storage;
};

class hkBitField : public hkBitFieldBase< hkBitFieldStorage< hkArray<hkUint32, hkContainerHeapAllocator> > >
{
public:

	typedef hkBitFieldBase< hkBitFieldStorage< hkArray<hkUint32, hkContainerHeapAllocator> > > Base;

	__forceinline hkBitField(int numBits, hkBitFieldValue::Initialized initialValue) : Base(numBits, initialValue) {}
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:

	__forceinline hkLocalArray(int capacity)
	:	m_initialCapacity(capacity)
	{
		this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	__forceinline ~hkLocalArray()
	{
		if (!wasReallocated())
		{
			hkArray<T>::clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	__forceinline hkBool wasReallocated() const
	{
		return m_localMemory != this->m_data;
	}

	T* m_localMemory;
	int m_initialCapacity;
};


typedef unsigned int hknpCollisionFlags;



class __declspec(align(16)) hknpMotionProperties
{
public:

	enum FlagsEnum
	{
	};

	unsigned int m_isExclusive;
	hkFlags<FlagsEnum, unsigned int> m_flags;
	float m_gravityFactor;
	float m_timeFactor;
	float m_maxLinearSpeed;
	float m_maxAngularSpeed;
	float m_linearDamping;
	float m_angularDamping;
	float m_solverStabilizationSpeedThreshold;
	float m_solverStabilizationSpeedReduction;
	float m_maxDistSqrd;
	float m_maxRotSqrd;
	float m_invBlockSize;
	short m_pathingUpperThreshold;
	short m_pathingLowerThreshold;
	unsigned char m_numDeactivationFrequencyPasses;
	unsigned char m_deactivationVelocityScaleSquare;
	unsigned char m_minimumPathingVelocityScaleSquare;
	unsigned char m_spikingVelocityScaleThresholdSquared;
	unsigned char m_minimumSpikingVelocityScaleSquared;
};


typedef hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant> hknpMotionId;
typedef hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant> hknpBodyQualityId;
typedef hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
typedef hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant> hknpMotionPropertiesId;

struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};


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
	unsigned char m_spuFlags;
	hkLocalFrame* m_localFrame;
};



class hknpPhysicsSystemData : public hkReferencedObject
{
public:

	virtual void checkConsistency() const;

	void collapse();

	hkArray<hknpMaterial, hkContainerHeapAllocator> m_materials;
	hkArray<hknpMotionProperties, hkContainerHeapAllocator> m_motionProperties;
	hkArray<hknpMotionCinfo, hkContainerHeapAllocator> m_motionCinfos;
	hkArray<hknpBodyCinfo, hkContainerHeapAllocator> m_bodyCinfos;
	hkArray<hknpConstraintCinfo, hkContainerHeapAllocator> m_constraintCinfos;
	hkArray<hkRefPtr<const hkReferencedObject>, hkContainerHeapAllocator> m_referencedObjects;
	hkStringPtr m_name;
};

// src: PC_PDB_2019 0x1414dcb30
void hknpPhysicsSystemData::collapse()
{
	if (m_motionCinfos.getSize() > 0)
	{
		hkBitField motionBits(m_motionCinfos.getSize(), hkBitFieldValue::ZERO);

		for (int i = 0; i < m_bodyCinfos.getSize(); ++i)
		{
			if (m_bodyCinfos[i].m_motionId.isValid())
			{
				motionBits.set(m_bodyCinfos[i].m_motionId.value());
			}
		}

		if (motionBits.getSize() - motionBits.bitCount() > 0)
		{
			hkLocalArray<int> oldToNewMap(m_motionCinfos.getSize());
			hkArray<hknpMotionCinfo, hkContainerHeapAllocator> newMotionCinfos;

			for (int i = 0; i < motionBits.getSize(); ++i)
			{
				if (!motionBits.get(i))
				{
					oldToNewMap.pushBack(-1);
				}
				else
				{
					newMotionCinfos.pushBack(m_motionCinfos[i]);
					oldToNewMap.pushBack(newMotionCinfos.getSize() - 1);
				}
			}

			m_motionCinfos = newMotionCinfos;

			for (int i = 0; i < m_bodyCinfos.getSize(); ++i)
			{
				if (m_bodyCinfos[i].m_motionId.isValid())
				{
					m_bodyCinfos[i].m_motionId = hknpMotionId(oldToNewMap[m_bodyCinfos[i].m_motionId.value()]);
				}
			}
		}
	}

	if (m_materials.getSize() > 0)
	{
		hkBitField materialBits(m_materials.getSize(), hkBitFieldValue::ZERO);

		for (int i = 0; i < m_bodyCinfos.getSize(); ++i)
		{
			if (m_bodyCinfos[i].m_materialId.isValid())
			{
				materialBits.set(m_bodyCinfos[i].m_materialId.value());
			}
		}

		if (materialBits.getSize() - materialBits.bitCount() > 0)
		{
			hkLocalArray<int> oldToNewMap(m_materials.getSize());
			hkArray<hknpMaterial, hkContainerHeapAllocator> newMaterials;

			for (int i = 0; i < materialBits.getSize(); ++i)
			{
				if (!materialBits.get(i))
				{
					oldToNewMap.pushBack(-1);
				}
				else
				{
					newMaterials.pushBack(m_materials[i]);
					oldToNewMap.pushBack(newMaterials.getSize() - 1);
				}
			}

			m_materials = newMaterials;

			for (int i = 0; i < m_bodyCinfos.getSize(); ++i)
			{
				hknpBodyCinfo& bodyCinfo = m_bodyCinfos[i];
				if (bodyCinfo.m_materialId.isValid())
				{
					bodyCinfo.m_materialId = hknpMaterialId(oldToNewMap[bodyCinfo.m_materialId.value()]);
				}
			}
		}
	}

	if (m_motionProperties.getSize() > 0)
	{
		hkBitField motionPropertiesBits(m_motionProperties.getSize(), hkBitFieldValue::ZERO);

		for (int i = 0; i < m_motionCinfos.getSize(); ++i)
		{
			if (m_motionCinfos[i].m_motionPropertiesId.isValid())
			{
				motionPropertiesBits.set(m_motionCinfos[i].m_motionPropertiesId.value());
			}
		}

		if (motionPropertiesBits.getSize() - motionPropertiesBits.bitCount() > 0)
		{
			hkLocalArray<int> oldToNewMap(m_motionProperties.getSize());
			hkArray<hknpMotionProperties, hkContainerHeapAllocator> newMotionProperties;

			for (int i = 0; i < motionPropertiesBits.getSize(); ++i)
			{
				if (!motionPropertiesBits.get(i))
				{
					oldToNewMap.pushBack(-1);
				}
				else
				{
					newMotionProperties.pushBack(m_motionProperties[i]);
					oldToNewMap.pushBack(newMotionProperties.getSize() - 1);
				}
			}

			m_motionProperties = newMotionProperties;

			for (int i = 0; i < m_motionCinfos.getSize(); ++i)
			{
				hknpMotionCinfo& motionCinfo = m_motionCinfos[i];
				if (motionCinfo.m_motionPropertiesId.isValid())
				{
					motionCinfo.m_motionPropertiesId = hknpMotionPropertiesId(oldToNewMap[motionCinfo.m_motionPropertiesId.value()]);
				}
			}
		}
	}

	if (m_referencedObjects.getSize() > 0)
	{
		for (int i = 0; i < m_bodyCinfos.getSize(); ++i)
		{
			const int index = m_referencedObjects.indexOf(m_bodyCinfos[i].m_shape);
			if (index == -1)
			{
				m_referencedObjects.pushBack(m_bodyCinfos[i].m_shape);
			}
		}
	}
}
}   // namespace ns_hknpPhysicsSystemData_collapse
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414de1f0  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:568
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpPhysicsSystem_ctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
typedef hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> hknpMotionIdBase;
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpBody {
  enum FlagsEnum { INTERNAL_FLAGS = 15, DO_NOT_CREATE = 0x4000 };
  enum SpuFlagsEnum { DEFAULT_SPU_FLAGS = 0 };
};
// The full 32-bit mask is carried unsigned through the body copy and flag test.
struct hknpCollisionFlags : hkFlags<hknpBody::FlagsEnum, unsigned> {};
struct hknpBodyCinfo {
  const hknpShape *m_shape;
  hknpBodyId m_reservedBodyId;
  hknpMotionId m_motionId;
  hknpBodyQualityId m_qualityId;
  hknpMaterialId m_materialId;
  unsigned m_collisionFilterInfo;
  hknpCollisionFlags m_flags;
  float m_collisionLookAheadDistance;
  hkStringPtr m_name;
  hkUlong m_userData;
  hkVector4f m_position;
  hkQuaternionf m_orientation;
  hkFlags<hknpBody::SpuFlagsEnum, hkUint8> m_spuFlags;
  hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo {
  hknpMotionPropertiesId m_motionPropertiesId;
  hkBool m_enableDeactivation;
  float m_inverseMass;
  float m_massFactor;
  float m_maxLinearAccelerationDistancePerStep;
  float m_maxRotationToPreventTunneling;
  hkVector4f m_inverseInertiaLocal;
  hkVector4f m_centerOfMassWorld;
  hkQuaternionf m_orientation;
  hkVector4f m_linearVelocity;
  hkVector4f m_angularVelocity;
};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
  void acquireWriteAccess();
  void releaseWriteAccess();
  void checkRead() { Accessor<0> read(*this); }
  template <int WRITE> struct Accessor {
    hknpThreadSafetyCheck &m_owner;
    explicit Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
      if (WRITE)
        m_owner.acquireWriteAccess();
      else
        m_owner.acquireReadAccess();
    }
    ~Accessor() {
      if (WRITE)
        m_owner.releaseWriteAccess();
      else
        m_owner.releaseReadAccess();
    }
  };
};
struct hknpActivationBehavior {
  enum Enum { KEEP_ACTIVATION = 1 };
};
typedef hknpThreadSafetyCheck::Accessor<1> WriteAccess;
class hknpWorld : public hkReferencedObject {
public:
  enum AdditionMode { ADD_IMMEDIATELY = 2 };
  enum AdditionFlagsEnum { DEFAULT_FLAGS = 0 };
  char m_managersAndSimulation[0x5a0];
  hkVector4f m_gravity;
  hkReferencedObject* m_defaultModifierSet;
  hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
  hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
  char m_qualityAndDispatchState[0xb8];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  hknpMotionId createMotion(const hknpMotionCinfo &);
  hknpBodyId createBody(const hknpBodyCinfo &, AdditionMode,
                        hkFlags<AdditionFlagsEnum, unsigned char>);
  void setBodyTransform(hknpBodyId, const hkTransformf &, hknpActivationBehavior::Enum);
  void destroyMotions(hknpMotionId *, int);
  hknpMaterialLibrary *accessMaterialLibrary() {
    WriteAccess write(m_threadSafetyCheck);
    m_threadSafetyCheck.checkRead();
    return m_materialLibrary;
  }
  hknpMotionPropertiesLibrary *accessMotionPropertiesLibrary() {
    WriteAccess write(m_threadSafetyCheck);
    m_threadSafetyCheck.checkRead();
    return m_motionPropertiesLibrary;
  }
};
class hknpPhysicsSystemData : public hkReferencedObject {
public:
  hkArray<hknpMaterial> m_materials;
  hkArray<hknpMotionProperties> m_motionProperties;
  hkArray<hknpMotionCinfo> m_motionCinfos;
  hkArray<hknpBodyCinfo> m_bodyCinfos;
};
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant> hknpConstraintId;
class hknpPhysicsSystem : public hkReferencedObject {
public:
  enum Flags { CREATE_CONSTRAINTS = 4 };
  hkRefPtr<const hknpPhysicsSystemData> m_data;
  hkRefPtr<hknpWorld> m_world;
  hkArray<hknpBodyId> m_bodyIds;
  hkArray<hknpConstraintId> m_constraintIds;
  hknpPhysicsSystem(const hknpPhysicsSystemData *data, hknpWorld *world,
                    const hkTransformf &transform, hknpWorld::AdditionMode mode,
                    hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> additionFlags,
                    Flags flags);

protected:
  void createConstraints(hknpWorld *, Flags);
};
// src: PC_PDB_2019 0x1414de1f0
hknpPhysicsSystem::hknpPhysicsSystem(
    const hknpPhysicsSystemData *data, hknpWorld *world, const hkTransformf &transform,
    hknpWorld::AdditionMode additionMode,
    hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> additionFlags, Flags flags)
    : m_data(data), m_world(world) {
  hkArray<hknpMaterialId, hkContainerTempAllocator> materialIdMap;
  hkArray<hknpMotionId, hkContainerTempAllocator> motionIdMap;
  int numMaterials = m_data->m_materials.getSize();
  materialIdMap.setSize(numMaterials);
  for (int i = 0; i < numMaterials; ++i) {
    const hknpMaterial &material = m_data->m_materials[i];
    materialIdMap[i] = m_world->accessMaterialLibrary()->addEntry(material);
  }
  int numMotions = m_data->m_motionCinfos.getSize();
  motionIdMap.setSize(numMotions);
  for (int i = 0; i < numMotions; ++i) {
    const hknpPhysicsSystemData *systemData = m_data.val();
    hknpMotionCinfo motionCinfo = systemData->m_motionCinfos[i];
    if (motionCinfo.m_motionPropertiesId.isValid()) {
      const hknpMotionProperties &properties =
          systemData->m_motionProperties[motionCinfo.m_motionPropertiesId.value()];
      motionCinfo.m_motionPropertiesId =
          m_world->accessMotionPropertiesLibrary()->addEntry(properties);
    } else
      motionCinfo.m_motionPropertiesId.m_value = 2;
    motionIdMap[i] = m_world->createMotion(motionCinfo);
  }
  int numBodies = m_data->m_bodyCinfos.getSize();
  m_bodyIds.setSize(numBodies);
  for (int i = 0; i < numBodies; ++i) {
    hknpBodyCinfo bodyCinfo = m_data->m_bodyCinfos[i];
    bodyCinfo.m_flags.clear(hknpBody::INTERNAL_FLAGS);
    bodyCinfo.m_materialId = materialIdMap[bodyCinfo.m_materialId.value()];
    bodyCinfo.m_motionId.m_value =
        bodyCinfo.m_motionId.isValid() ? motionIdMap[bodyCinfo.m_motionId.value()].value() : 0;
    hknpBodyId id = hknpBodyId::invalid();
    if (!bodyCinfo.m_flags.anyIsSet(hknpBody::DO_NOT_CREATE) && bodyCinfo.m_shape) {
      id = m_world->createBody(bodyCinfo, additionMode, additionFlags);
      hkTransformf bodyTransform;
      bodyTransform.setRotation(bodyCinfo.m_orientation);
      bodyTransform.setTranslation(bodyCinfo.m_position);
      bodyTransform.setMul(transform, bodyTransform);
      world->setBodyTransform(id, bodyTransform, hknpActivationBehavior::KEEP_ACTIVATION);
    } else if (bodyCinfo.m_motionId.isValid() && bodyCinfo.m_motionId.value() != 0)
      m_world->destroyMotions(&bodyCinfo.m_motionId, 1);
    m_bodyIds[i] = id;
  }
  if (flags & CREATE_CONSTRAINTS)
    createConstraints(world, flags);
}
}   // namespace ns_hknpPhysicsSystem_ctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414de800  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:741
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpPhysicsSystem_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;    // +00
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(m_data, m_size);
        m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return m_size; }
    HK_FORCE_INLINE T* begin() { return m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An array whose first block comes from the thread's stack allocator.  src: modding community (Havok headers)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    HK_FORCE_INLINE hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    HK_FORCE_INLINE ~hkLocalArray() { hkDeallocateStack<T>(m_localMemory, m_initialCapacity); }
    T* m_localMemory;
    int m_initialCapacity;
};

// When bodies wake up.  src: modding community (Havok headers)
struct hknpActivationMode {
    enum Enum {
        KEEP_DEACTIVATED = 0,
        ACTIVATE = 1
    };
};

// The physics world.  src: modding community (Buffout 4 PDB)
class hknpWorld : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    void destroyConstraints(const hknpConstraintId* ids, int numIds);
    // src: PC_PDB_2019 (bound name)
    void destroyBodies(const hknpBodyId* ids, int numIds, hknpActivationMode::Enum activationMode);
};
class hknpPhysicsSystemData : public hkReferencedObject {
};

// The bodies and constraints one system data put into a world.  src: PC_PDB_2019 (class name)
class hknpPhysicsSystem : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpPhysicsSystem();

    hkRefPtr<const hknpPhysicsSystemData> m_data;    // +10
    hkRefPtr<hknpWorld> m_world;                     // +18
    hkArray<hknpBodyId> m_bodyIds;                   // +20
    hkArray<hknpConstraintId> m_constraintIds;       // +30
};

// Takes the system's valid constraints, then its valid bodies, out of the world.  src: PC_PDB_2019 0x1414de800
hknpPhysicsSystem::~hknpPhysicsSystem()
{
    {
        hkLocalArray<hknpConstraintId> constraintIds(m_constraintIds.getSize());
        for (int i = 0; i < m_constraintIds.getSize(); i++) {
            if (m_constraintIds[i].isValid()) {
                constraintIds.pushBackUnchecked(m_constraintIds[i]);
            }
        }
        m_world->destroyConstraints(constraintIds.begin(), constraintIds.getSize());
    }
    {
        hkLocalArray<hknpBodyId> bodyIds(m_bodyIds.getSize());
        for (int i = 0; i < m_bodyIds.getSize(); i++) {
            if (m_bodyIds[i].isValid()) {
                bodyIds.pushBackUnchecked(m_bodyIds[i]);
            }
        }
        m_world->destroyBodies(bodyIds.begin(), bodyIds.getSize(), hknpActivationMode::ACTIVATE);
    }
}
}   // namespace ns_hknpPhysicsSystem_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1414deb80  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:786
namespace ns_hknpPhysicsSystem_addToWorld {
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  explicit hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    m_localMemory = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_data = m_localMemory;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
  }
  ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags;
  char properties[40];
  unsigned m_broadPhaseId;
  char bounds[32];
  hkBool32 canBeAdded() const { return ((m_flags >> 18) & 1) ^ 1; }
};
class hknpThreadSafetyCheck {
public:
  template <int Access> class Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <> class hknpThreadSafetyCheck::Accessor<0> {
    hknpThreadSafetyCheck &check;

  public:
    explicit Accessor(hknpThreadSafetyCheck &target) : check(target) {
      check.acquireReadAccess();
    }
    ~Accessor() { check.releaseReadAccess(); }
  };
class hknpWorld {
  char header[32];
  hkArray<hknpBody> m_bodies;
  char simulation[1632];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

public:
  enum AdditionMode { Immediate };
  enum AdditionFlagsEnum { Default = 0 };
  void addBodies(const hknpBodyId *, int, AdditionMode,
                 hkFlags<AdditionFlagsEnum, unsigned char>);
  __forceinline hkBool32 isBodyValid(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    hkBool32 result = id.value() != 0x7fffffff &&
                      id.value() < unsigned(m_bodies.getCapacity()) &&
                      (m_bodies[int(id.value())].m_flags & 3) != 0;
    return result;
  }
  __forceinline hkBool32 isBodyAdded(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    hkBool32 result =
        isBodyValid(id) && m_bodies[int(id.value())].m_broadPhaseId + 1u != 0;
    return result;
  }
  __forceinline const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[int(id.value())];
    return body;
  }
};
struct hknpActivationMode {
  enum Enum { Activate };
};
class hknpPhysicsSystemData;
class hknpPhysicsSystem : public hkReferencedObject {
  hknpPhysicsSystemData* m_data;
  hknpWorld *m_world;
  hkArray<hknpBodyId> m_bodyIds;

public:
  void addToWorld(hknpWorld::AdditionMode,
                  hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>,
                  hknpActivationMode::Enum);
};
// src: PC_PDB_2019 0x1414deb80
void hknpPhysicsSystem::addToWorld(
    hknpWorld::AdditionMode mode,
    hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> additionFlags,
    hknpActivationMode::Enum constraintActivationMode) {
  hkLocalArray<hknpBodyId> bodies(m_bodyIds.getSize());
  for (int i = 0; i < m_bodyIds.getSize(); ++i) {
    if (m_bodyIds[i].value() != 0x7fffffff &&
        !m_world->isBodyAdded(m_bodyIds[i]) &&
        m_world->getBody(m_bodyIds[i]).canBeAdded()) {
      bodies.pushBackUnchecked(m_bodyIds[i]);
    }
  }
  m_world->addBodies(bodies.begin(), bodies.getSize(), mode, additionFlags);
}
}   // namespace ns_hknpPhysicsSystem_addToWorld

// @f4 0x1414dee10  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:809
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpPhysicsSystem_removeFromWorld {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hknpActivationMode
{
    enum Enum
    {
        DONT_ACTIVATE = 0,
        ACTIVATE = 1
    };
};

class hknpWorld : public hkReferencedObject
{
public:
    void removeBodies(const hknpBodyId* bodyIds, int numBodyIds, hknpActivationMode::Enum activationMode);
};

class hknpPhysicsSystemData : public hkReferencedObject
{
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    hkLocalArray(int capacity)
        : m_localMemory(capacity ? hkAllocateStack<T>(capacity) : 0)
        , m_initialCapacity(capacity)
    {
        this->m_data = m_localMemory;
        this->m_size = 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkLocalArray()
    {
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hknpPhysicsSystem : public hkReferencedObject
{
public:
    void removeFromWorld();

    hkRefPtr<const hknpPhysicsSystemData> m_data;
    hkRefPtr<hknpWorld> m_world;
    hkArray<hknpBodyId> m_bodyIds;
    hkArray<hkUint32> m_constraintIds;
};

// src: PC_PDB_2019 0x1414dee10
void hknpPhysicsSystem::removeFromWorld()
{
    hkLocalArray<hknpBodyId> validBodyIds(m_bodyIds.getSize());
    for (int i = 0; i < m_bodyIds.getSize(); ++i)
    {
        if (m_bodyIds[i].isValid())
        {
            validBodyIds.pushBackUnchecked(m_bodyIds[i]);
        }
    }
    m_world->removeBodies(validBodyIds.begin(), validBodyIds.getSize(), hknpActivationMode::ACTIVATE);
}
}   // namespace ns_hknpPhysicsSystem_removeFromWorld
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414df0e0  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:676
namespace ns_hknpPhysicsSystem_createConstraints {

namespace hkpConstraintDataUtils {
    hkpConstraintData* cloneIfCanHaveMotors(const hkpConstraintData* data);
}


typedef hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;


class hknpConstraintCinfo {
public:
    hkRefPtr<const hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkUint8 m_flags;

    inline hknpConstraintCinfo() : m_constraintData(0), m_flags(0) {}
};

class hknpWorld {
public:
    hknpConstraintId createConstraint(const hknpConstraintCinfo& cinfo);
};

struct SystemConstraintData {
    const hkpConstraintData* m_constraintData;
    int m_bodyA;
    int m_bodyB;
    hkUint8 m_flags;
    hkUint8 m_pad11[7];
};

struct hknpPhysicsSystemData {
    hkUint8 m_pad0[0x50];
    hkArray<SystemConstraintData> m_constraints;
};

struct hknpPhysicsSystem {
    hkUint8 m_pad0[0x10];
    const hknpPhysicsSystemData* m_data;
    hkUint8 m_pad18[8];
    hkArray<hknpBodyId> m_bodyIds;
    hkArray<hknpConstraintId> m_constraintIds;

    void createConstraints(hknpWorld* world, hkUint32 flags);
};

void hknpPhysicsSystem::createConstraints(hknpWorld* world, hkUint32 flags) {
    m_constraintIds.reserve(m_data->m_constraints.getSize());
    for (int i = 0; i < m_data->m_constraints.getSize(); ++i) {
        const SystemConstraintData& c = m_data->m_constraints[i];
        hknpBodyId bodyA = m_bodyIds[c.m_bodyA];
        hknpBodyId bodyB = (c.m_bodyB != 0x7fffffff) ? m_bodyIds[c.m_bodyB] : hknpBodyId(0);
        if (bodyA.m_value != 0x7fffffff && bodyB.m_value != 0x7fffffff) {
            const hkpConstraintData* data = c.m_constraintData;
            hkpConstraintData* cloned = 0;
            if (flags & 1) {
                cloned = hkpConstraintDataUtils::cloneIfCanHaveMotors(data);
                if (cloned) {
                    data = cloned;
                }
            }
            hknpConstraintCinfo constraintCinfo;
            constraintCinfo.m_bodyA = bodyA;
            constraintCinfo.m_bodyB = bodyB;
            constraintCinfo.m_constraintData = data;
            constraintCinfo.m_flags = c.m_flags;
            if (flags & 2) {
                constraintCinfo.m_flags |= 1;
            }
            hknpConstraintId constraintId = world->createConstraint(constraintCinfo);
            m_constraintIds.pushBack(constraintId);
            if (cloned) {
                cloned->removeReference();
            }
        } else {
            m_constraintIds.pushBack(hknpConstraintId(0x7fffffff));
        }
    }
}
}   // namespace ns_hknpPhysicsSystem_createConstraints

// @f4 0x1414dfc60  Havok/common/base/container/bitfield/hkBitField.inl:31
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkBitFieldBase_ctor_int {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = static_cast<T*>(bufAlloc(n));
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    // An array of n elements.  src: modding community (Havok headers)
    HK_FORCE_INLINE explicit hkArray(int n) : m_data(0), m_size(0)
    {
        int cap = n;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        m_size = n;
        m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
    }
    // Grows the storage when needed, at least doubling it.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        m_size = n;
    }
    // Adds an element at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        m_data[m_size] = t;
        m_size++;
    }
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(m_data, m_size);
        m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return m_size; }
    HK_FORCE_INLINE T* begin() { return m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};



// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Fills of words.  src: modding community (Havok headers)
namespace hkMemUtil {
HK_FORCE_INLINE void memSet4(void* dst, const int value, int numWords)
{
    unsigned int* dst32 = static_cast<unsigned int*>(dst);
    for (int i = numWords - 1; i >= 0; i--) {
        *dst32 = value;
        dst32++;
    }
}
}
// The fill of a new bit field.  src: modding community (Havok headers)
struct hkBitFieldValue {
    enum Initialized { ZERO = 0, ONE = 1 };
};
// The words of a bit field and its bit count.  src: PC_PDB_2019 0x1414dfd40 (type, field and parameter names)
template <class ArrayType>
struct hkBitFieldStorage {
    // Room for numBits bits; the word count is worked out from the bit count.  src: reasoned (startBit is not used)
    HK_FORCE_INLINE hkBitFieldStorage(int startBit, int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits)
    {
        m_words.setSize((numBits + 31) >> 5);
    }
    HK_FORCE_INLINE int getNumWords() const { return m_words.getSize(); }
    ArrayType m_words;    // +00
    int m_numBits;        // +10
};
// A bit array over a storage.  src: modding community (Havok headers)
template <class Storage>
class hkBitFieldBase {
public:
    // numBits bits, all set to the fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue)
        : m_storage(0, numBits)
    {
        assignAll(initialValue);
    }
    // Sets every word to all zeros or all ones.  src: modding community (Havok headers)
    HK_FORCE_INLINE void assignAll(hkBitFieldValue::Initialized value)
    {
        hkMemUtil::memSet4(m_storage.m_words.begin(), -static_cast<int>(value), m_storage.getNumWords());
    }
    Storage m_storage;
};

// src: PC_PDB_2019 0x1414dfd40
template hkBitFieldStorage<hkArray<unsigned int> >::hkBitFieldStorage(int startBit, int numBits);
// src: PC_PDB_2019 0x1414dfc60
template hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int> > >::hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue);
}   // namespace ns_hkBitFieldBase_ctor_int
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1414dfd40  Havok/common/base/container/bitfield/hkBitField.h:61
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = static_cast<T*>(bufAlloc(n));
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    // An array of n elements.  src: modding community (Havok headers)
    HK_FORCE_INLINE explicit hkArray(int n) : m_data(0), m_size(0)
    {
        int cap = n;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        m_size = n;
        m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
    }
    // Grows the storage when needed, at least doubling it.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        m_size = n;
    }
    // Adds an element at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        m_data[m_size] = t;
        m_size++;
    }
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(m_data, m_size);
        m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return m_size; }
    HK_FORCE_INLINE T* begin() { return m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};



// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Fills of words.  src: modding community (Havok headers)
namespace hkMemUtil {
HK_FORCE_INLINE void memSet4(void* dst, const int value, int numWords)
{
    unsigned int* dst32 = static_cast<unsigned int*>(dst);
    for (int i = numWords - 1; i >= 0; i--) {
        *dst32 = value;
        dst32++;
    }
}
}
// The fill of a new bit field.  src: modding community (Havok headers)
struct hkBitFieldValue {
    enum Initialized { ZERO = 0, ONE = 1 };
};
// The words of a bit field and its bit count.  src: PC_PDB_2019 0x1414dfd40 (type, field and parameter names)
template <class ArrayType>
struct hkBitFieldStorage {
    // Room for numBits bits; the word count is worked out from the bit count.  src: reasoned (startBit is not used)
    HK_FORCE_INLINE hkBitFieldStorage(int startBit, int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits)
    {
        m_words.setSize((numBits + 31) >> 5);
    }
    HK_FORCE_INLINE int getNumWords() const { return m_words.getSize(); }
    ArrayType m_words;    // +00
    int m_numBits;        // +10
};
// A bit array over a storage.  src: modding community (Havok headers)
template <class Storage>
class hkBitFieldBase {
public:
    // numBits bits, all set to the fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue)
        : m_storage(0, numBits)
    {
        assignAll(initialValue);
    }
    // Sets every word to all zeros or all ones.  src: modding community (Havok headers)
    HK_FORCE_INLINE void assignAll(hkBitFieldValue::Initialized value)
    {
        hkMemUtil::memSet4(m_storage.m_words.begin(), -static_cast<int>(value), m_storage.getNumWords());
    }
    Storage m_storage;
};

// src: PC_PDB_2019 0x1414dfd40
template hkBitFieldStorage<hkArray<unsigned int> >::hkBitFieldStorage(int startBit, int numBits);
// src: PC_PDB_2019 0x1414dfc60
template hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int> > >::hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue);
}   // namespace ns_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1414dfe30  Havok/common/base/container/localarray/hklocalarray.h:35
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkLocalArray_int_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = bufAlloc(n);
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;






// The allocator for short-lived containers.  src: reasoned (the allocator next to the heap one)
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
// The allocator for debug containers.  src: reasoned (the allocator next to the heap one)
extern hkMemoryAllocator hkContainerDebugAllocator_s_alloc;
template <> struct hkIsPodType<hkVector4f> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkQsTransformf> { typedef hkTypeIsPod type; };
// An array whose first block comes from the thread's stack allocator.  src: modding community (Havok headers)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    HK_FORCE_INLINE hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    T* m_localMemory;
    int m_initialCapacity;
};
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// A mass and inertia at a place.  src: modding community (Buffout 4 PDB); layout src: reasoned
class hkMassElement {
public:
    unsigned char pad00[0x50];
};

template hkLocalArray<int>::hkLocalArray(int capacity);
}   // namespace ns_hkLocalArray_int_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1414dfec0  Havok/common/base/container/localarray/hklocalarray.h:35
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkLocalArray_ctor_hknpConstraintIdDiscriminant {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = bufAlloc(n);
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;






// The allocator for short-lived containers.  src: reasoned (the allocator next to the heap one)
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
// The allocator for debug containers.  src: reasoned (the allocator next to the heap one)
extern hkMemoryAllocator hkContainerDebugAllocator_s_alloc;
template <> struct hkIsPodType<hkVector4f> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkQsTransformf> { typedef hkTypeIsPod type; };
// An array whose first block comes from the thread's stack allocator.  src: modding community (Havok headers)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    HK_FORCE_INLINE hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    T* m_localMemory;
    int m_initialCapacity;
};
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// A mass and inertia at a place.  src: modding community (Buffout 4 PDB); layout src: reasoned
class hkMassElement {
public:
    unsigned char pad00[0x50];
};

template hkLocalArray<hknpConstraintId>::hkLocalArray(int capacity);
}   // namespace ns_hkLocalArray_ctor_hknpConstraintIdDiscriminant
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1414e0330  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_int_dtor {
// Havok array with an initial buffer taken from the thread's stack allocator: on destruction the local
// buffer goes back to the stack allocator, then the heap buffer (if the array grew) is freed.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}


template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x1414e0330
template <>
hkLocalArray<int>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_int_dtor

// @f4 0x1414e03f0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_dtor_hknpConstraintIdDiscriminant {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x1414e03f0
extern unsigned int hkMemoryRouter_s_memoryRouter;


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem
{
	char m_pad[4];
};


template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	T* m_pLocal;
	int m_iLocalSize;

	~hkLocalArray()
	{
		if (m_pLocal == this->m_data)
			this->m_size = 0;

		hkLifoAllocator::free(m_pLocal, m_iLocalSize * (int)sizeof(T));
	}
};

template class hkLocalArray<Elem>;
}   // namespace ns_hkLocalArray_dtor_hknpConstraintIdDiscriminant

// @f4 0x1414e20b0  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hknpMaterial_copyFromArray {

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};


// src: PC_PDB_2019 0x1414e20b0
template <>
hkArrayBase<hknpMaterial>&
hkArrayBase<hknpMaterial>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hknpMaterial>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hknpMaterial));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hknpMaterial_copyFromArray

// @f4 0x1414e23d0  Havok/physics/physics/dynamics/world/hknpWorld.inl:247
namespace ns_hknpWorld_getBodyCinfo {
// hknpWorld::getBodyCinfo  // src: PDB 1.10.155 0x1414e23d0

struct hknpBodyCinfo;


class hknpBodyManager
{
public:
    void getBodyCinfo(hknpBodyId bodyId, hknpBodyCinfo& cinfoOut) const;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld
{
public:
    void getBodyCinfo(hknpBodyId bodyId, hknpBodyCinfo& cinfoOut) const;

private:
    uint8_t m_unknown000[0x10];
    hknpBodyManager m_bodyManager;
    uint8_t m_unknown011[0x67F];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpScopedReadAccess
{
public:
    explicit hknpScopedReadAccess(hknpThreadSafetyCheck* check) : m_check(check)
    {
        m_check->acquireReadAccess();
    }

    ~hknpScopedReadAccess()
    {
        m_check->releaseReadAccess();
    }

private:
    hknpThreadSafetyCheck* m_check;
};

void hknpWorld::getBodyCinfo(hknpBodyId bodyId, hknpBodyCinfo& bodyCinfoOut) const
{
    hknpScopedReadAccess readAccess(&m_threadSafetyCheck);
    m_bodyManager.getBodyCinfo(bodyId, bodyCinfoOut);
}
}   // namespace ns_hknpWorld_getBodyCinfo

// @f4 0x1414e2460  Havok/physics/physics/dynamics/world/hknpWorld.inl:326
namespace ns_hknpWorld_getConstraint {
// src: PC_PDB_2019 0x1414e2460




class hknpConstraintManager
{
public:
    unsigned char m_pad0[0x08];
    const hknpConstraint* m_constraints;
    unsigned char m_pad1[0x30 - 0x10];

    const hknpConstraint& getConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> id) const
    {
        return m_constraints[id.m_value];
    }
};


struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;
    hknpReadAccessGuard(const hknpThreadSafetyCheck& check)
        : m_check(const_cast<hknpThreadSafetyCheck&>(check))
    {
        m_check.acquireReadAccess();
    }
    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpWorld
{
public:
    unsigned char m_pad0[0x120];
    hknpConstraintManager m_constraintManager;
    unsigned char m_pad1[0x690 - 0x120 - sizeof(hknpConstraintManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    const hknpConstraintManager& getConstraintManager() const
    {
        hknpReadAccessGuard guard(m_threadSafetyCheck);
        return m_constraintManager;
    }

    const hknpConstraint& getConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId) const;
};

const hknpConstraint& hknpWorld::getConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId) const
{
    hknpReadAccessGuard guard(m_threadSafetyCheck);
    return getConstraintManager().getConstraint(constraintId);
}
}   // namespace ns_hknpWorld_getConstraint

// @f4 0x1414e28c0  Havok/common/base/container/array/hkarray.inl:202
namespace ns_hkArrayBase_hknpBodyCinfo_removeAt {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;







class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

namespace hkMemUtil
{
    // Copies one SIZE-byte object as 64-bit words.
    template<int SIZE, int ALIGN>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        for (int i = 0; i < SIZE; i += 8)
        {
            *reinterpret_cast<unsigned __int64*>(static_cast<char*>(dst) + i) = *reinterpret_cast<const unsigned __int64*>(static_cast<const char*>(src) + i);
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Destroys element index and moves the last element into its place.
    // src: PC_PDB_2019 0x1414e28c0
    void removeAt(int index)
    {
        hkArrayUtil::destruct(m_data + index, 1);
        m_size--;
        if (m_size != index)
        {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};













struct hknpBodyCinfo
{
    const hknpShape*       m_shape;
    hknpBodyId             m_reservedBodyId;
    hknpMotionId           m_motionId;
    hknpBodyQualityId      m_qualityId;
    hknpMaterialId         m_materialId;
    unsigned int           m_collisionFilterInfo;
    int                    m_flags;
    float                  m_collisionLookAheadDistance;
    hkStringPtr            m_name;
    unsigned __int64       m_userData;
    hkVector4f             m_position;
    hkQuaternionf          m_orientation;
    unsigned char          m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

template void hkArrayBase<hknpBodyCinfo>::removeAt(int index);
}   // namespace ns_hkArrayBase_hknpBodyCinfo_removeAt
