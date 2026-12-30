#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkPrimaryCommandDispatcher.h"
#include "types/hkSecondaryCommandDispatcher.h"
#include "types/hknpActionManager.h"

template <class PTYPE, class ITYPE = unsigned int, ITYPE MASK = 3>
class hkPtrAndInt
{
public:
    hkPtrAndInt() : m_ptrAndInt(0) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<hkUlong>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<hkUlong>(e) | getInt(); }
    __forceinline void setInt(ITYPE p) { m_ptrAndInt = reinterpret_cast<hkUlong>(getPtr()) | static_cast<hkUlong>(p); }

private:
    hkUlong m_ptrAndInt;
};

struct hkSlot
{
    virtual ~hkSlot() {}
    virtual unsigned int matchMethod(const void* methodData, int methodLength) const = 0;

    __forceinline hkBool32 hasNoSubscription() const { return m_next.getInt(); }
    __forceinline hkSlot* getNext() const { return m_next.getPtr(); }

    hkPtrAndInt<hkSlot> m_next;
    void* m_object;
};

struct hkSignal
{
    __forceinline hkSlot* getSlots() const { return m_slots.getPtr(); }
    hkPtrAndInt<hkSlot> m_slots;
};

template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual void call(P0 p0, P1 p1) = 0;
    };

    __forceinline void fire(P0 p0, P1 p1)
    {
        _fire(p0, p1);
    }

    __forceinline void _fire(P0 p0, P1 p1)
    {
        m_slots.setInt(1);
        hkPtrAndInt<hkSlot>* prev = &m_slots;
        for (hkSlot* slot = getSlots(); slot;)
        {
            hkSlot* next = slot->getNext();
            if (slot->hasNoSubscription())
            {
                delete slot;
                prev->setPtr(next);
            }
            else
            {
                static_cast<Slot*>(slot)->call(p0, p1);
                if (slot->hasNoSubscription())
                {
                    delete slot;
                    prev->setPtr(next);
                }
                else
                {
                    prev = &slot->m_next;
                }
            }
            slot = next;
        }
        m_slots.setInt(0);
    }
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpActivationBehavior
{
    enum Enum
    {
        kActivationNone = 0
    };
};

class hknpShape;
class hknpWorld;
class hknpMotionManager;
class hknpModifierManager;
class hknpSimulation;
class hknpSpaceSplitter;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpContactConstraintSolver;
class hknpConstraintAtomSolver;
struct hknpSolverVelocity;
struct hknpSolverSumVelocity;
class hknpDeactivationManager;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpShapeTagCodec;
class hknpNullShapeTagCodec;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpSimulationContext;

class hknpBody
{
public:
    __forceinline const hkTransformf& getTransform() const { return m_transform; }

    __forceinline void setTransform(const hkTransformf& transform)
    {
        // Q14: bind m_transform column references before setXYZ_W so cl schedules all four unpacks in parallel.
        const hkVector4f& m0 = m_transform.getColumn<0>();
        const hkVector4f& m1 = m_transform.getColumn<1>();
        const hkVector4f& m2 = m_transform.getColumn<2>();
        const hkVector4f& m3 = m_transform.getColumn<3>();
        hkVector4f c0;
        c0.setXYZ_W(transform.getColumn<0>(), m0);
        hkVector4f c1;
        c1.setXYZ_W(transform.getColumn<1>(), m1);
        hkVector4f c2;
        c2.setXYZ_W(transform.getColumn<2>(), m2);
        hkVector4f c3;
        c3.setXYZ_W(transform.getColumn<3>(), m3);
        m_transform.getRotation().setCols(c0, c1, c2);
        m_transform.setTranslation(c3);
    }

    hkTransformf m_transform;         // 0x00
    hkUint32 m_flags;                 // 0x40
    hkUint32 m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;         // 0x48
    hkAabb16 m_aabb;                  // 0x50
    hknpBodyId m_id;                  // 0x60
    hknpBodyId m_nextAttachedBodyId;  // 0x64
    hkUint32 m_motionId;              // 0x68
    hkUint32 m_motionPropertiesId;    // 0x6c
    hkUint16 m_materialId;            // 0x70
    hkUint8 m_qualityId;              // 0x72
    hkUint8 m_spuFlags;               // 0x73
    hkUint32 m_bodyField74;           // 0x74
    hkUint32 m_bodyField78;           // 0x78
    hkUint16 m_bodyField7C;           // 0x7c
    hkUint8 m_bodyField7E;            // 0x7e
    hkUint8 m_bodyField7F;            // 0x7f
    hkUint64 m_bodyField80;           // 0x80
    hkUint64 m_userData;              // 0x88
};

struct hknpBodyManager
{
    __forceinline hknpBody& getBody(hknpBodyId bodyId) { return m_bodies[static_cast<int>(bodyId.value())]; }
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const { return m_bodies[static_cast<int>(bodyId.value())]; }

    hknpWorld* m_world;                 // 0x00
    hknpMotionManager* m_motionManager; // 0x08
    hkArrayBase<hknpBody> m_bodies;     // 0x10
    hkUint64 m_bmField20;               // 0x20
    hkUint64 m_bmField28;               // 0x28
    hkUint64 m_bmField30;               // 0x30
    hkUint64 m_bmField38;               // 0x38
    hkUint64 m_bmField40;               // 0x40
    hkUint64 m_bmField48;               // 0x48
    hkUint64 m_bmField50;               // 0x50
    hkUint64 m_bmField58;               // 0x58
    hkUint64 m_bmField60;               // 0x60
    hkUint64 m_bmField68;               // 0x68
    hkUint64 m_bmField70;               // 0x70
    hkUint64 m_bmField78;               // 0x78
    hkUint64 m_bmField80;               // 0x80
    hkUint64 m_bmField88;               // 0x88
    hkUint64 m_bmField90;               // 0x90
    hkUint64 m_bmField98;               // 0x98
    hkUint64 m_bmFieldA0;               // 0xa0
    hkUint64 m_bmFieldA8;               // 0xa8
    hkUint64 m_bmFieldB0;               // 0xb0
    hkUint64 m_bmFieldB8;               // 0xb8
    hkUint64 m_bmFieldC0;               // 0xc0
};

struct hknpWorldSignals
{
    hkSignal m_sig00;
    hkSignal m_sig08;
    hkSignal m_sig10;
    hkSignal m_sig18;
    hkSignal m_sig20;
    hkSignal m_sig28;
    hkSignal m_sig30;
    hkSignal m_sig38;
    hkSignal m_sig40;
    hkSignal m_sig48;
    hkSignal m_sig50;
    hkSignal m_sig58;
    hkSignal m_sig60;
    hkSignal m_sig68;
    hkSignal m_sig70;
    hkSignal m_sig78;
    hkSignal m_sig80;
    hkSignal2<hknpWorld*, hknpBodyId> m_bodyChanged; // 0x88
    hkSignal m_sig90;
    hkSignal m_sig98;
    hkSignal m_sigA0;
    hkSignal m_sigA8;
    hkSignal m_sigB0;
    hkSignal m_sigB8;
    hkSignal m_sigC0;
    hkSignal m_sigC8;
    hkSignal m_sigD0;
    hkSignal m_sigD8;
    hkSignal m_sigE0;
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void acquireReadAccess();
    void releaseReadAccess();
    void releaseWriteAccess();

    struct ScopedWriteAccess
    {
        __forceinline ScopedWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
        __forceinline ~ScopedWriteAccess() { m_check.releaseWriteAccess(); }
        hknpThreadSafetyCheck& m_check;
    };

    struct ScopedReadAccess
    {
        __forceinline ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        __forceinline ~ScopedReadAccess() { m_check.releaseReadAccess(); }
        hknpThreadSafetyCheck& m_check;
    };

    hkUint64 m_ts00, m_ts08, m_ts10, m_ts18, m_ts20, m_ts28, m_ts30, m_ts38;
};

class hknpWorld : public hkReferencedObject
{
public:
    enum PivotLocation
    {
        kBodyCenter = 0
    };
    enum SimulationStage
    {
        SIMULATION_STAGE_DONE = 0
    };

    void setBodyPosition(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior);

    __forceinline hknpBodyManager& getBodyManager()
    {
        hknpThreadSafetyCheck::ScopedReadAccess check(m_threadSafetyCheck);
        return m_bodyManager;
    }

protected:
    void updateMotionAndAttachedBodiesAfterModifyingTransform(hknpBodyId bodyId, const hkQuaternionf* rotation, PivotLocation pivotLocation, hknpActivationBehavior::Enum activationBehavior);

public:
    hknpBodyManager m_bodyManager;                                                 // 0x010
    hkUint64 m_motionManager00, m_motionManager08, m_motionManager10;              // 0x0d8
    hkUint64 m_motionManager18, m_motionManager20, m_motionManager28;              // 0x0f0
    hkUint64 m_motionManager30, m_motionManager38, m_motionManager40;              // 0x108
    hkUint64 m_constraintManager00, m_constraintManager08, m_constraintManager10;  // 0x120
    hkUint64 m_constraintManager18, m_constraintManager20, m_constraintManager28;  // 0x138
    hknpModifierManager* m_modifierManager;                                        // 0x150
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;                  // 0x158
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;                            // 0x160
    hknpSimulation* m_simulation;                                                  // 0x168
    hknpSpaceSplitter* m_spaceSplitter;                                            // 0x170
    hknpBroadPhase* m_broadPhase;                                                  // 0x178
    hkVector4f m_intSpaceUtil0, m_intSpaceUtil1, m_intSpaceUtil2;                  // 0x180
    hkVector4f m_intSpaceUtil3, m_intSpaceUtil4, m_intSpaceUtil5;                  // 0x1b0
    hkSimdFloat32 m_collisionTolerance;                                            // 0x1e0
    hknpCollisionCacheManager* m_collisionCacheManager;                            // 0x1f0
    hknpCollisionDispatcher* m_collisionDispatcher;                                // 0x1f8
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;                  // 0x200
    hkBool m_contactCachingEnabled;                                                // 0x208
    hkVector4f m_lastFrameContactData00, m_lastFrameContactData10;                 // 0x210
    hkVector4f m_lastFrameContactData20, m_lastFrameContactData30;                 // 0x230
    hkVector4f m_lastFrameContactData40, m_lastFrameContactData50;                 // 0x250
    hkVector4f m_lastFrameContactData60, m_lastFrameContactData70;                 // 0x270
    hkVector4f m_lastFrameContactData80, m_lastFrameContactData90;                 // 0x290
    hkVector4f m_lastFrameContactDataA0, m_lastFrameContactDataB0;                 // 0x2b0
    hkVector4f m_lastFrameContactDataC0, m_lastFrameContactDataD0;                 // 0x2d0
    hkVector4f m_lastFrameContactDataE0, m_lastFrameContactDataF0;                 // 0x2f0
    hkUint32 m_contactSolverType;                                                  // 0x310
    hknpContactConstraintSolver* m_contactSolver;                                  // 0x318
    hknpConstraintAtomSolver* m_constraintAtomSolver;                              // 0x320
    hknpSolverInfo m_solverInfo;                                                   // 0x330
    hkBool m_enableSolverDynamicScheduling;                                        // 0x470
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;      // 0x478
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;// 0x488
    hkBool m_deactivationEnabled;                                                  // 0x498
    hknpDeactivationManager* m_deactivationManager;                                // 0x4a0
    hkBool m_deleteCachesOnDeactivation;                                           // 0x4a8
    hknpWorldSignals m_signals;                                                    // 0x4b0
    hkPrimaryCommandDispatcher* m_commandDispatcher;                               // 0x598
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;                      // 0x5a0
    hkUint64 m_userData;                                                           // 0x5a8
    hkVector4f m_gravity;                                                          // 0x5b0
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;                             // 0x5c0
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;                               // 0x5c8
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;               // 0x5d0
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;                             // 0x5d8
    hkUint64 m_dirtyMaterials0, m_dirtyMaterials1, m_dirtyMaterials2;              // 0x5e0
    hkUint64 m_dirtyQualities0, m_dirtyQualities1, m_dirtyQualities2;              // 0x5f8
    hkUint64 m_shapeManager0, m_shapeManager1, m_shapeManager2;                    // 0x610
    hkUint64 m_shapeManager3, m_shapeManager4;                                     // 0x628
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;                                   // 0x638
    hknpNullShapeTagCodec* m_nullShapeTagCodec;                                    // 0x640
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;                               // 0x648
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;     // 0x650
    hkBool m_consistencyChecksEnabled;                                             // 0x658
    hknpPostCollideTask* m_postCollideTask;                                        // 0x660
    hknpPostSolveTask* m_postSolveTask;                                            // 0x668
    hkEnum<SimulationStage, hkUint32> m_simulationStage;                           // 0x670
    hknpSimulationContext* m_simulationContext;                                    // 0x678
    hknpActionManager* m_actionManager;                                            // 0x680
    hkUint8 m_simulationType;                                                      // 0x688
    hkBool m_mergeEventsBeforeDispatch;                                            // 0x689
    hkUint8 m_leavingBroadPhaseBehavior;                                           // 0x68a
    hknpThreadSafetyCheck m_threadSafetyCheck;                                     // 0x690
};

// src: PC_PDB_2019 0x1414b2dd0
void hknpWorld::setBodyPosition(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior)
{
    hknpThreadSafetyCheck::ScopedWriteAccess check(m_threadSafetyCheck);

    hknpBody& body = getBodyManager().getBody(bodyId);
    hkTransformf newTransform = body.getTransform();

    if (!newTransform.getTranslation().allEqual<3>(position, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
    {
        newTransform.setTranslation(position);
        body.setTransform(newTransform);
        updateMotionAndAttachedBodiesAfterModifyingTransform(bodyId, 0, kBodyCenter, activationBehavior);
        m_signals.m_bodyChanged.fire(this, bodyId);
    }
}
