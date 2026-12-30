// Functions of Havok/physics/physics/dynamics/world/hknpWorldShiftUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hkpConstraintAtom.h"

// @f4 0x1417896a0  Havok/physics/physics/dynamics/world/hknpWorldShiftUtil.cpp:194
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWorldShiftUtil_shiftBroadPhase {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream_m_instance;
extern const char str_Et[];
class hkMonitorStream {
  public:
    struct Command {
        const char *m_command;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    static hkMonitorStream &getInstance() { return *hkMonitorStream_m_instance.getData(); }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end.val());
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};

class hknpBody {
  public:
    hkTransformf m_transform;
    enum Flags { STATIC = 1, DYNAMIC = 2, KEYFRAMED = 4, ACTIVE = 8, REBUILD_COLLISION_CACHES = 0x400 };
    hkFlags<Flags, unsigned> m_flags;
    unsigned m_collisionFilterInfo;
    const class hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    unsigned short m_materialId;
    hknpBodyQualityId m_qualityId;
    hkUint8 m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkHalf m_motionToBodyRotation[4];
    hkUlong m_userData;
};

class hknpWorld;
struct hknpBodyManager {
    struct ScheduledBodyChange {
        hknpBodyId m_bodyId;
        unsigned short m_scheduledBodyFlags;
        int m_pendingAddIndex;
        void clear();
    };
    hknpWorld *m_world;
    class hknpMotionManager *m_motionManager;
    hkArray<hknpBody> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16> m_previousAabbs;
    struct PropertyBuffer;
    hkArray<hkStringPtr> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer *> m_propertyMap;
    unsigned m_numAllocatedBodies, m_numMarkedBodies;
    int m_peakBodyIndex;
    hkArray<hknpBodyId> m_activeBodyIds;
    hkArray<hkUint8> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<unsigned> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId> m_bodiesToAddAsActive, m_bodiesToAddAsInactive;
    __forceinline ScheduledBodyChange &schedule(hknpBodyId id) {
        unsigned &index = m_scheduledBodyChangeIndices[int(id.value())];
        if (index != 0x7fffffff)
            return m_scheduledBodyChanges[index];
        index = m_scheduledBodyChanges.getSize();
        ScheduledBodyChange &change = m_scheduledBodyChanges.expandOne();
        change.clear();
        change.m_bodyId = id;
        return change;
    }
};

class hkIntSpaceUtil {
  public:
    hkVector4f m_bitOffsetLow, m_bitOffsetHigh, m_bitScale, m_bitScaleInv;
    hkAabb m_aabb;
    void set(const hkAabb &);
};
class hknpBroadPhase {
  public:
    virtual void destroy();
    virtual void addBodies();
    virtual void removeBodies();
    virtual void updateBodies();
    virtual void markAllBodiesDirty(const hknpBody *, int);
};
struct hknpBodyQualityLibrary {
    char m_refAndSettings[32];
    hknpBodyQuality m_qualities[32];
};
static_assert(sizeof(hknpBodyManager) == 0xc8, "body manager layout");
static_assert(sizeof(hknpBody) == 0x90, "body stride");
struct ReadAccess {
    hknpThreadSafetyCheck &check;
    ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
    ~ReadAccess() { check.releaseReadAccess(); }
};
class hknpMotionManager {
  public:
    hknpBodyManager *m_bodyManager;
    hkArray<hknpMotion> m_motions;
    char m_allocationState[20];
    unsigned m_peakMotionIndex;
    char m_gridAndLock[24];
};
class hknpWorld : public hkReferencedObject {
  public:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_constraintAndSimulation[0x178 - 0x120];
    hknpBroadPhase *m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    char m_simulationSettings[0x330 - 0x1f0];
    hknpSolverInfo m_solverInfo;
    char m_signals[0x5d8 - 0x470];
    hknpBodyQualityLibrary *m_qualityLibrary;
    char m_worldSystems[0x690 - 0x5e0];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};
class hknpMotionUtil {
  public:
    static void calcSweptBodyAabb(hknpBody *, const hknpMotion &, const hknpBodyQuality &, const hkSimdFloat32 &,
                                  const hknpSolverInfo &, hkIntSpaceUtil &);
};

extern const __m128 hkIntSpaceUtil_s_aabb16Max;

static inline void copyBounds(hkAabb16 &dst, const hkAabb16 &src) {
    const __m128 bounds = _mm_load_ps(reinterpret_cast<const float *>(&src));
    _mm_store_si128(reinterpret_cast<__m128i *>(&dst), _mm_castps_si128(bounds));
}
static inline bool touchesBorder(const hkAabb16 &box) {
    for (int axis = 0; axis < 3; ++axis)
        if (!box.m_min[axis] || box.m_max[axis] == 0x7fff)
            return true;
    return false;
}
static inline unsigned short clampCoordinate(int value) {
    return static_cast<unsigned short>(value < 0 ? 0 : value > 0x7fff ? 0x7fff : value);
}
static inline void shiftBounds(hkAabb16 &box, const int *shift) {
    for (int i = 0; i < 3; ++i) {
        box.m_min[i] = clampCoordinate(box.m_min[i] + shift[i]);
        box.m_max[i] = clampCoordinate(box.m_max[i] + shift[i]);
    }
}
struct BodyIterator {
    const hknpBodyManager &manager;
    int index;
    BodyIterator(const hknpBodyManager &owner) : manager(owner), index(0) { next(); }
    void next() {
        while (++index <= manager.m_peakBodyIndex)
            if (manager.m_bodies[index].m_flags.get() & (hknpBody::STATIC | hknpBody::DYNAMIC))
                return;
        index = -1;
    }
};

class hknpWorldShiftUtil {
  public:
    static void shiftBroadPhase(hknpWorld *, const hkVector4f &, hkVector4f &, hkArray<hknpBodyId> *);
};
// src: PC_PDB_2019 0x1417896a0
void hknpWorldShiftUtil::shiftBroadPhase(hknpWorld *world, const hkVector4f &requestedCenter,
                                         hkVector4f &effectiveCenter,
                                         hkArray<hknpBodyId> *bodiesOutsideTheBroadPhase) {
    hkMonitorStream::getInstance().timer("TtShiftBroadPhase");
    hkIntSpaceUtil &space = world->m_intSpaceUtil;
    hkVector4f center, delta;
    space.m_aabb.getCenter(center);
    delta.setSub(center, requestedCenter);
    int intShift[3];
    for (int axis = 0; axis < 3; ++axis) {
        intShift[axis] = int(delta(axis) * space.m_bitScale(axis));
        effectiveCenter(axis) = center(axis) - float(intShift[axis]) * space.m_bitScaleInv(axis);
    }
    effectiveCenter(3) = 0;
    {
        hkAabb newBox;
        hkVector4f extent;
        space.m_aabb.getHalfExtents(extent);
        newBox.m_min.setSub(effectiveCenter, extent);
        newBox.m_max.setAdd(effectiveCenter, extent);
        space.set(newBox);
    }
    hknpBodyManager &manager = world->m_bodyManager;
    hknpBody *bodies = manager.m_bodies.begin();
    for (BodyIterator it(manager); it.index != -1; it.next()) {
        hknpBody &body = bodies[unsigned(it.index)];
        if (body.m_broadPhaseId + 1 == 0)
            continue;
        __declspec(align(16)) hkAabb16 bounds;
        copyBounds(bounds, body.m_aabb);
        if (!touchesBorder(bounds)) {
            shiftBounds(bounds, intShift);
        } else if (body.m_flags.get() & hknpBody::DYNAMIC) {
            const hknpBodyQualityLibrary *quality;
            {
                ReadAccess access(world->m_threadSafetyCheck);
                quality = world->m_qualityLibrary;
            }
            unsigned qualityId = body.m_qualityId.value();
            hknpMotionId motionId = body.m_motionId;
            const hknpMotion *motion;
            {
                ReadAccess access(world->m_threadSafetyCheck);
                motion = &world->m_motionManager.m_motions[int(motionId.value())];
            }
            hknpMotionUtil::calcSweptBodyAabb(&body, *motion, quality->m_qualities[qualityId],
                                              world->m_collisionTolerance, world->m_solverInfo, space);
            copyBounds(bounds, body.m_aabb);
        } else {
            hkAabb aabbF;
            body.m_shape->calcAabb(body.m_transform, aabbF);
            hkSimdFloat32 tolerance =
                world->m_collisionTolerance * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            aabbF.setExpandBy(aabbF, tolerance);
            hkVector4f low, high;
            low.setAdd(space.m_bitOffsetLow, aabbF.m_min);
            high.setAdd(space.m_bitOffsetHigh, aabbF.m_max);
            low.mul(space.m_bitScale);
            high.mul(space.m_bitScale);
            hkVector4f zero, limit;
            zero.setZero();
            limit.m_quad = hkIntSpaceUtil_s_aabb16Max;
            low.setMax(zero, low);
            low.setMin(limit, low);
            high.setMax(zero, high);
            high.setMin(limit, high);
            hkIntVector lo, hi, packed;
            lo.setConvertF32toS32(low);
            hi.setConvertF32toS32(high);
            packed.setConvertU32ToU16(lo, hi);
            _mm_store_si128(reinterpret_cast<__m128i *>(&body.m_aabb), packed.m_quad);
            _mm_store_si128(reinterpret_cast<__m128i *>(&bounds), packed.m_quad);
        }
        hkAabb16 &previous = manager.m_previousAabbs[int(body.m_id.value())];
        if (previous.m_max[0] > previous.m_min[0] && previous.m_max[1] > previous.m_min[1] &&
            previous.m_max[2] > previous.m_min[2]) {
            if ((body.m_flags.get() & hknpBody::STATIC) && touchesBorder(previous))
                manager.schedule(body.m_id).m_scheduledBodyFlags |= 0x20;
            shiftBounds(previous, intShift);
        }
        if (bodiesOutsideTheBroadPhase) {
            for (int i = 0; i < 3; ++i) {
                if (bounds.m_min[i] == bounds.m_max[i] && (!bounds.m_min[i] || bounds.m_min[i] == 0x7fff)) {
                    bodiesOutsideTheBroadPhase->pushBack(body.m_id);
                    break;
                }
            }
        }
        _mm_store_si128(reinterpret_cast<__m128i *>(&body.m_aabb),
                        _mm_load_si128(reinterpret_cast<const __m128i *>(&bounds)));
    }
    world->m_broadPhase->markAllBodiesDirty(manager.m_bodies.begin(), 1);
    hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_hknpWorldShiftUtil_shiftBroadPhase
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141789ce0  Havok/physics/physics/dynamics/world/hknpWorldShiftUtil.cpp:130
namespace ns_shiftConstraint {


struct __declspec(align(16)) hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
	hkVector4f m_translationA;   // 10
	hkVector4f m_translationB;   // 20
};

struct __declspec(align(16)) hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
	hkTransformf m_transformA;   // 10
	hkTransformf m_transformB;   // 50
};

// src: Havok SDK hkpConstraintData.h
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType
	{
		CONSTRAINT_TYPE_BALLANDSOCKET = 0,
		CONSTRAINT_TYPE_HINGE = 1,
		CONSTRAINT_TYPE_LIMITEDHINGE = 2,
		CONSTRAINT_TYPE_POINTTOPATH = 3,
		CONSTRAINT_TYPE_PRISMATIC = 6,
		CONSTRAINT_TYPE_RAGDOLL = 7,
		CONSTRAINT_TYPE_STIFFSPRING = 8,
		CONSTRAINT_TYPE_WHEEL = 9,
		CONSTRAINT_TYPE_GENERIC = 10,
		CONSTRAINT_TYPE_CONTACT = 11,
		CONSTRAINT_TYPE_BREAKABLE = 12,
		CONSTRAINT_TYPE_MALLEABLE = 13,
		CONSTRAINT_TYPE_POINTTOPLANE = 14,
		CONSTRAINT_TYPE_PULLEY = 15,
		CONSTRAINT_TYPE_ROTATIONAL = 16,
		CONSTRAINT_TYPE_HINGE_LIMITS = 18,
		CONSTRAINT_TYPE_RAGDOLL_LIMITS = 19,
		CONSTRAINT_TYPE_CUSTOM = 20,
		CONSTRAINT_TYPE_RACK_AND_PINION = 21,
		CONSTRAINT_TYPE_COG_WHEEL = 22,
		CONSTRAINT_TYPE_FIXED = 23,
	};

	virtual int getType() const = 0;   // 20
	virtual void getConstraintInfo();
	virtual void isValid();
	virtual void setMaximumLinearImpulse();
	virtual void setMaximumAngularImpulse();
	virtual void setBreachImpulse();
	virtual void getMaximumLinearImpulse();
	virtual void getMaximumAngularImpulse();
	virtual void getBreachImpulse();
	virtual void setBodyToNotify();
	virtual void getNotifiedBodyIndex();
	virtual void setSolvingMethod();
	virtual void setInertiaStabilizationFactor();
	virtual void getInertiaStabilizationFactor();
	virtual void getRuntimeInfo();
	virtual void getSolverResults();
	virtual void addInstance();
	virtual void buildJacobian();
	virtual void isBuildJacobianCallbackRequired();
	virtual void buildJacobianCallback();
	virtual void vfc0();

	hkUlong m_userData;   // 10
};

// src: Havok SDK hkpWrappedConstraintData.h (base of the breakable and malleable wrappers)
class hkpWrappedConstraintData : public hkpConstraintData
{
public:
	virtual hkpConstraintData* getWrappedConstraintData();   // c8

	hkpConstraintData* m_constraintData;
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTranslationsConstraintAtom m_pivots;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpHingeConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTranslationsConstraintAtom m_pivots;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpRackAndPinionConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpCogWheelConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpFixedConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpBreakableConstraintData : public hkpWrappedConstraintData
{
};

class hkpMalleableConstraintData : public hkpWrappedConstraintData
{
};

// src: PC_PDB_2019 0x141789ce0
void shiftConstraint(hkpConstraintData* ctData, hkVector4fParameter offset, const hknpBodyId& bodyA, const hknpBodyId& bodyB)
{
	bool bWrapped;
	do
	{
		bWrapped = false;
		switch (ctData->getType())
		{
		case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:
		{
			hkpBallAndSocketConstraintData* data = static_cast<hkpBallAndSocketConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_pivots.m_translationA.add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_pivots.m_translationB.setAdd(data->m_atoms.m_pivots.m_translationB, offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_STIFFSPRING:
		{
			hkpStiffSpringConstraintData* data = static_cast<hkpStiffSpringConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_pivots.m_translationA.add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_pivots.m_translationB.setAdd(data->m_atoms.m_pivots.m_translationB, offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
		{
			hkpHingeConstraintData* data = static_cast<hkpHingeConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:
		{
			hkpLimitedHingeConstraintData* data = static_cast<hkpLimitedHingeConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
		{
			hkpPrismaticConstraintData* data = static_cast<hkpPrismaticConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
		{
			hkpRagdollConstraintData* data = static_cast<hkpRagdollConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_POINTTOPLANE:
		{
			hkpPointToPlaneConstraintData* data = static_cast<hkpPointToPlaneConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_RACK_AND_PINION:
		{
			hkpRackAndPinionConstraintData* data = static_cast<hkpRackAndPinionConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_COG_WHEEL:
		{
			hkpCogWheelConstraintData* data = static_cast<hkpCogWheelConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_FIXED:
		{
			hkpFixedConstraintData* data = static_cast<hkpFixedConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
		{
			hkpBreakableConstraintData* data = static_cast<hkpBreakableConstraintData*>(ctData);
			ctData = data->getWrappedConstraintData();
			bWrapped = true;
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
		{
			hkpMalleableConstraintData* data = static_cast<hkpMalleableConstraintData*>(ctData);
			ctData = data->getWrappedConstraintData();
			bWrapped = true;
			break;
		}
		default:
			break;
		}
	} while (bWrapped);
}
}   // namespace ns_shiftConstraint

// @f4 0x141789ea0  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal2_hknpWorld_hkVector4f_fire_hknpWorldShiftUtil {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hkVector4f_fire_hknpWorldShiftUtil(uint64_t* head, void* p0, void* p1)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, p0, p1);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hkVector4f_fire_hknpWorldShiftUtil

// @f4 0x141789f80  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal2_hknpWorld_hkVector4f_fire_hknpWorldShiftUtil_2 {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hkVector4f_fire_hknpWorldShiftUtil_2(uint64_t* head, void* p0, void* p1)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, p0, p1);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hkVector4f_fire_hknpWorldShiftUtil_2
