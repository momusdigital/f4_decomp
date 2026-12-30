// Functions of Havok/animation/physicsbridge/ragdoll/controller/motor/hknpRagdollMotorController in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSignal2.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "hkAabb16.h"
#include "shared/hkSignal.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpSimulation.h"
#include "shared/hknpStepInput.h"
#include "shared/hknpThreadSafetyCheck.h"

// @f4 0x141a745f0  Havok/animation/physicsbridge/ragdoll/controller/motor/hknpRagdollMotorController.cpp:24
namespace ns_hknpRagdollMotorController_ctor {
struct hknpRagdollMotorController
{
	void** pVtable;
	char pad08[0x38];
	unsigned char m_motorsEnabled;
};
extern void* hknpRagdollMotorController_vftable[];
void hknpRagdollController_ctor(hknpRagdollMotorController* apThis);

hknpRagdollMotorController* hknpRagdollMotorController_ctor(hknpRagdollMotorController* apThis)
{
	hknpRagdollController_ctor(apThis);
	apThis->pVtable = hknpRagdollMotorController_vftable;
	apThis->m_motorsEnabled = 1;
	return apThis;
}
}   // namespace ns_hknpRagdollMotorController_ctor

// @f4 0x141a74620  Havok/animation/physicsbridge/ragdoll/controller/motor/hknpRagdollMotorController.cpp:28
namespace ns_hknpRagdollMotorController_dtor {
struct hknpRagdollMotorController
{
	void** pVtable;
	char pad08[0x10];
	unsigned int m_strength;
	char pad1c[0x24];
	unsigned char m_motorsEnabled;
};
extern void* hknpRagdollMotorController_vftable[];
void hknpRagdollMotorController_updateMotors(hknpRagdollMotorController* apThis);
void hknpRagdollController_dtor(hknpRagdollMotorController* apThis);

void hknpRagdollMotorController_dtor(hknpRagdollMotorController* apThis)
{
	apThis->m_strength = 0;
	apThis->pVtable = hknpRagdollMotorController_vftable;
	apThis->m_motorsEnabled = 1;
	hknpRagdollMotorController_updateMotors(apThis);
	hknpRagdollController_dtor(apThis);
}
}   // namespace ns_hknpRagdollMotorController_dtor

// @f4 0x141a74660  Havok/animation/physicsbridge/ragdoll/controller/motor/hknpRagdollMotorController.cpp:163
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpRagdollMotorController_driveToPose {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned, 0x7fffffff, hknpConstraintIdDiscriminant>
    ConstraintId;

class hkpConstraintData : public hkReferencedObject {
public:
  hkUlong m_userData;
  virtual int getType() const = 0;
};
struct hkpSetLocalTransformsConstraintAtom {
  hkUint16 m_type;
  hkTransformf m_transformA, m_transformB;
};
struct hkpAngMotorConstraintAtom {
  hkUint16 m_type;
  hkBool m_isEnabled;
  hkUint8 m_motorAxis;
  hkInt16 m_initializedOffset, m_previousTargetAngleOffset,
      m_correspondingAngLimitSolverResultOffset;
  float m_targetAngle;
};
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
  struct Atoms {
    hkpSetLocalTransformsConstraintAtom m_transforms;
    char m_setupStabilization[16];
    hkpAngMotorConstraintAtom m_angMotor;
  } m_atoms;
};
class hkpRagdollConstraintData : public hkpConstraintData {
public:
  struct Atoms {
    hkpSetLocalTransformsConstraintAtom m_transforms;
    char m_setupStabilization[16];
    struct MotorAtom {
      hkUint16 m_type;
      hkBool m_isEnabled;
    } m_ragdollMotors;
  } m_atoms;
  void setTargetRelativeOrientationOfBodies(const hkRotationf &);
};
struct hknpConstraint {
  unsigned m_bodyIdA, m_bodyIdB;
  hkpConstraintData *m_data;
  char m_constraintInfo[40];
};
class hknpWorld {
public:
  char m_managers[0x120];
  struct {
    hknpWorld *m_world;
    hknpConstraint *m_constraintBuffer;
  } m_constraintManager;
};
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
class hknpPhysicsSystemData;
class hknpRagdoll : public hkReferencedObject {
public:
  hknpPhysicsSystemData* m_data;
  hknpWorld *m_world;
  hkArray<unsigned> m_bodyIds;
  hkArray<ConstraintId> m_constraintIds;
  const hkaSkeleton *m_skeleton;
  hkArray<int> m_boneToBodyMap;
  ConstraintId getConstraintId(int bone) const {
    int index = m_boneToBodyMap[bone] - 1;
    return index < 0 ? ConstraintId(ConstraintId::InvalidValue)
                     : m_constraintIds[index];
  }
};
class hknpRagdollController : public hkReferencedObject {
public:
  hknpRagdoll *m_ragdoll;
  float m_strength;
  hkArray<hkQsTransformf> m_desiredPose;
  hkArray<float> m_boneStrengths;
};
class hknpRagdollMotorController : public hknpRagdollController {
public:
  virtual void driveToPose();

protected:
  int updateMotors();
};

// src: PC_PDB_2019 0x141a74660
void hknpRagdollMotorController::driveToPose() {
  int numBones = m_ragdoll->m_skeleton->m_bones.getSize();
  if (updateMotors() > 0) {
    for (int i = 0; i < numBones; ++i) {
      ConstraintId id = m_ragdoll->getConstraintId(i);
      if (!id.isValid())
        continue;
      const hkQsTransformf &pose = m_desiredPose[i];
      hkpConstraintData *data =
          m_ragdoll->m_world->m_constraintManager.m_constraintBuffer[id.value()]
              .m_data;
      switch (data->getType()) {
      case 7: {
        hkpRagdollConstraintData *ragdoll =
            static_cast<hkpRagdollConstraintData *>(data);
        if (ragdoll->m_atoms.m_ragdollMotors.m_isEnabled) {
          hkRotationf desired;
          desired.set(pose.getRotation());
          ragdoll->setTargetRelativeOrientationOfBodies(desired);
        }
        break;
      }
      case 2: {
        hkpLimitedHingeConstraintData *hinge =
            static_cast<hkpLimitedHingeConstraintData *>(data);
        if (hinge->m_atoms.m_angMotor.m_isEnabled) {
          hkQuaternionf currRotBoneA, currRotBoneB;
          currRotBoneA.set(
              hinge->m_atoms.m_transforms.m_transformA.getRotation());
          currRotBoneB.set(
              hinge->m_atoms.m_transforms.m_transformB.getRotation());
          hkQuaternionf rotated, rotDiff;
          rotated.setMul(pose.getRotation(), currRotBoneA);
          rotDiff.setInverseMul(currRotBoneB, rotated);
          hkVector4f desiredRotAxis;
          desiredRotAxis.set(1, 0, 0, 0);
          hkQuaternionf rest;
          hkSimdFloat32 desiredAngle;
          rotDiff.decomposeRestAxis(desiredRotAxis, rest, desiredAngle);
          hinge->m_atoms.m_angMotor.m_targetAngle = desiredAngle.getReal();
        }
        break;
      }
      }
    }
  }
}
}   // namespace ns_hknpRagdollMotorController_driveToPose
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a748f0  Havok/animation/physicsbridge/ragdoll/controller/motor/hknpRagdollMotorController.cpp:37
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpRagdollMotorController_updateMotors {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?updateMotors@hknpRagdollMotorController@@IEAAHXZ
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuAnimation/PhysicsBridge/hkaPhysicsBridge.h -Gd -TP
// source: Havok/Animation/PhysicsBridge/Ragdoll/Controller/Motor/hknpRagdollMotorController.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
class hkCriticalSection;
class hkIntSpaceUtil;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
struct hkSlot;
class hkaBone;
class hkaSkeleton;
class hknpActionManager;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyManager;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpContactConstraintSolver;
class hknpDeactivationManager;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpMaterialLibrary;
struct hknpMotionCinfo;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPhysicsSystem;
class hknpPhysicsSystemData;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpRagdoll;
class hknpRagdollController;
class hknpRagdollMotorController;
class hknpShapeManager;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSolverData;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkp2dAngConstraintAtom;
struct hkpAngFrictionConstraintAtom;
struct hkpAngLimitConstraintAtom;
struct hkpAngMotorConstraintAtom;
struct hkpBallSocketConstraintAtom;
struct hkpConeLimitConstraintAtom;
struct hkpConstraintAtom;
class hkpConstraintData;
class hkpConstraintMotor;
struct hkpConstraintRuntime;
class hkpLimitedHingeConstraintData;
class hkpRagdollConstraintData;
struct hkpRagdollMotorConstraintAtom;
struct hkpSetLocalTransformsConstraintAtom;
struct hkpSetupStabilizationAtom;
struct hkpTwistLimitConstraintAtom;
class hknpRagdollController : public hkReferencedObject
{
public:
	hknpRagdoll* m_ragdoll;
	float m_strength;
	hkArray<hkQsTransformf,hkContainerHeapAllocator> m_desiredPose;
	hkArray<float,hkContainerHeapAllocator> m_boneStrengths;
};
class hknpRagdollMotorController : public hknpRagdollController
{
public:
protected:
	int updateMotors();
public:
	bool m_motorsEnabled;
};
class hknpPhysicsSystem : public hkReferencedObject
{
public:
	hkRefPtr<hknpPhysicsSystemData const > m_data;
	hkRefPtr<hknpWorld> m_world;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodyIds;
	hkArray<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,hkContainerHeapAllocator> m_constraintIds;
};
class hknpRagdoll : public hknpPhysicsSystem
{
public:
	hkRefPtr<hkaSkeleton const > m_skeleton;
	hkArray<int,hkContainerHeapAllocator> m_boneToBodyMap;
	inline hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> getConstraintIdFromBoneIndex(int boneIndex) const
	{
		int constraintIndex = m_boneToBodyMap[boneIndex] - 1;
		return (constraintIndex < 0) ? hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>::invalid() : m_constraintIds[constraintIndex];
	}
};
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
	hkArray<hknpMaterial,hkContainerHeapAllocator> m_materials;
	hkArray<hknpMotionProperties,hkContainerHeapAllocator> m_motionProperties;
	hkArray<hknpMotionCinfo,hkContainerHeapAllocator> m_motionCinfos;
	hkArray<hknpBodyCinfo,hkContainerHeapAllocator> m_bodyCinfos;
	hkArray<hknpConstraintCinfo,hkContainerHeapAllocator> m_constraintCinfos;
	hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator> m_referencedObjects;
	hkStringPtr m_name;
};
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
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
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
class hknpMotionManager
{
public:
	struct CellData;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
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
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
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
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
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
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
class hkaSkeleton : public hkReferencedObject
{
public:
	struct LocalFrameOnBone;
	struct Partition;
	hkStringPtr m_name;
	hkArray<short,hkContainerHeapAllocator> m_parentIndices;
	hkArray<hkaBone,hkContainerHeapAllocator> m_bones;
	hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;
	hkArray<float,hkContainerHeapAllocator> m_referenceFloats;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;
	hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;
	hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;
};
struct hkpConstraintAtom
{
	enum AtomType {};
	enum SolvingMethod {};
	hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;
};
struct hkpAngFrictionConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_isEnabled;
	unsigned char m_firstFrictionAxis;
	unsigned char m_numFrictionAxes;
	float m_maxFrictionTorque;
	unsigned char m_padding[4];
};
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom
{
	hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char> m_solvingMethod;
	unsigned char m_bodiesToNotify;
	hkUFloat8 m_velocityStabilizationFactor;
	hkBool m_enableLinearImpulseLimit;
	float m_breachImpulse;
	float m_inertiaStabilizationFactor;
};
struct hkpConeLimitConstraintAtom : public hkpConstraintAtom
{
	enum MeasurementMode {};
	unsigned char m_isEnabled;
	unsigned char m_twistAxisInA;
	unsigned char m_refAxisInB;
	hkEnum<hkpConeLimitConstraintAtom::MeasurementMode,unsigned char> m_angleMeasurementMode;
	unsigned char m_memOffsetToAngleOffset;
	float m_minAngle;
	float m_maxAngle;
	float m_angularLimitsTauFactor;
	unsigned char m_padding[12];
};
class hkpConstraintData : public hkReferencedObject
{
public:
	virtual int getType() const = 0;
	unsigned __int64 m_userData;
};
struct hkpRagdollMotorConstraintAtom : public hkpConstraintAtom
{
	hkBool m_isEnabled;
	short m_initializedOffset;
	short m_previousTargetAnglesOffset;
	hkMatrix3f m_target_bRca;
	hkpConstraintMotor* m_motors[3];
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
	hkTransformf m_transformA;
	hkTransformf m_transformB;
};
struct hkpSetupStabilizationAtom : public hkpConstraintAtom
{
	hkBool m_enabled;
	unsigned char m_padding[1];
	float m_maxLinImpulse;
	float m_maxAngImpulse;
	float m_maxAngle;
};
struct hkpTwistLimitConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_isEnabled;
	unsigned char m_twistAxis;
	unsigned char m_refAxis;
	float m_minAngle;
	float m_maxAngle;
	float m_angularLimitsTauFactor;
	unsigned char m_padding[12];
};
class hkpRagdollConstraintData : public hkpConstraintData
{
public:
	struct Atoms;
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
		hkpSetupStabilizationAtom m_setupStabilization;
		hkpRagdollMotorConstraintAtom m_ragdollMotors;
		hkpAngFrictionConstraintAtom m_angFriction;
		hkpTwistLimitConstraintAtom m_twistLimit;
		hkpConeLimitConstraintAtom m_coneLimit;
		hkpConeLimitConstraintAtom m_planesLimit;
		hkpBallSocketConstraintAtom m_ballSocket;
	};
	void setMotorsEnabled(hkpConstraintRuntime * runtimeIn, hkBool areEnabled);
	void setTargetRelativeOrientationOfBodies(hkRotationf const & target_bRa);
	hkpRagdollConstraintData::Atoms m_atoms;
};
class hkpConstraintMotor : public hkReferencedObject
{
public:
	enum MotorType {};
	hkEnum<hkpConstraintMotor::MotorType,signed char> m_type;
};
struct hkp2dAngConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_freeRotationAxis;
	unsigned char m_padding[12];
};
struct hkpAngLimitConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_isEnabled;
	unsigned char m_limitAxis;
	float m_minAngle;
	float m_maxAngle;
	float m_angularLimitsTauFactor;
};
struct hkpAngMotorConstraintAtom : public hkpConstraintAtom
{
	hkBool m_isEnabled;
	unsigned char m_motorAxis;
	short m_initializedOffset;
	short m_previousTargetAngleOffset;
	short m_correspondingAngLimitSolverResultOffset;
	float m_targetAngle;
	hkpConstraintMotor* m_motor;
	unsigned char m_padding[12];
};
class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
	struct Atoms;
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
		hkpSetupStabilizationAtom m_setupStabilization;
		hkpAngMotorConstraintAtom m_angMotor;
		hkpAngFrictionConstraintAtom m_angFriction;
		hkpAngLimitConstraintAtom m_angLimit;
		hkp2dAngConstraintAtom m_2dAng;
		hkpBallSocketConstraintAtom m_ballSocket;
	};
	void setMotorEnabled(hkpConstraintRuntime * runtimeIn, hkBool isEnabled);
	hkpLimitedHingeConstraintData::Atoms m_atoms;
};
struct hknpImmediateConstraintIdDiscriminant
{
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	unsigned char m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
typedef hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> hknpConstraintId;
int hknpRagdollMotorController::updateMotors()
{
    if (m_strength <= 0.0f && !m_motorsEnabled)
    {
        return 0;
    }
    int numEnabled = 0;
    int numBones = m_ragdoll->m_skeleton->m_bones.getSize();
    for (int i = 0; i < numBones; i++)
    {
        hknpConstraintId constraintId = m_ragdoll->getConstraintIdFromBoneIndex(i);
        if (constraintId.isValid())
        {
            hknpConstraint& constraint = m_ragdoll->m_world->m_constraintManager.m_constraintBuffer[constraintId.value()];
            hkpConstraintData* data = constraint.m_data;
            if (data)
            {
                switch (data->getType())
                {
                case 2:
                {
                    hkpLimitedHingeConstraintData* hinge = static_cast<hkpLimitedHingeConstraintData*>(data);
                    if (hinge->m_atoms.m_angMotor.m_motor)
                    {
                        if (m_strength <= 0.0f || m_boneStrengths[i] <= 0.0f)
                        {
                            if (hinge->m_atoms.m_angMotor.m_isEnabled)
                            {
                                hinge->setMotorEnabled(constraint.m_runtime, false);
                            }
                        }
                        else
                        {
                            hinge->setMotorEnabled(constraint.m_runtime, true);
                            hinge->m_atoms.m_angMotor.m_targetAngle = 0.0f;
                            numEnabled++;
                        }
                    }
                    break;
                }
                case 7:
                {
                    hkpRagdollConstraintData* ragdoll = static_cast<hkpRagdollConstraintData*>(data);
                    if (m_strength <= 0.0f || m_boneStrengths[i] <= 0.0f)
                    {
                        if (ragdoll->m_atoms.m_ragdollMotors.m_isEnabled)
                        {
                            ragdoll->setMotorsEnabled(constraint.m_runtime, false);
                        }
                    }
                    else
                    {
                        ragdoll->setMotorsEnabled(constraint.m_runtime, true);
                        ragdoll->setTargetRelativeOrientationOfBodies(hkRotationf::getIdentity());
                        numEnabled++;
                    }
                    break;
                }
                }
            }
        }
    }
    m_motorsEnabled = !(m_strength <= 0.0f);
    return numEnabled;
}
}   // namespace ns_hknpRagdollMotorController_updateMotors
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a74ab0  Havok/animation/physicsbridge/ragdoll/controller/motor/hknpRagdollMotorController.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpRagdollMotorController_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a74b00
namespace ns_hknpRagdollMotorController_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpRagdollMotorController_dtor(void* self);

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
    hknpRagdollMotorController_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpRagdollMotorController_scalar_deleting_dtor
