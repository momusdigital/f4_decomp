#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkPlanarPrelude.h"
#include "shared/hknpBroadPhase.h"

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance() { return *hkMonitorStream__m_instance.getData(); }

    void addTimerCommand(const char* name)
    {
        if (m_end < m_timerLimit) {
            TimerCommand* cmd = reinterpret_cast<TimerCommand*>(m_end);
            cmd->m_command = name;
            cmd->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(cmd + 1);
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_timerLimit;
};

class hkIntSpaceUtil
{
public:
    void set(const hkAabb& aabb);

    hkVector4f m_offsetLow;
    hkVector4f m_offsetHigh;
    hkVector4f m_scale;
    hkVector4f m_inverseScale;
    hkAabb m_aabb;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess
    {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }
    private:
        hknpThreadSafetyCheck& m_check;
    };
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkUint8 pad_0010[0x2f];
    hkUint8 m_isValid;
    hkUint8 pad_0040[0x40];
};

class hknpMotionManager
{
public:
    class MotionIterator
    {
    public:
        explicit MotionIterator(const hknpMotionManager& manager);

        bool isValid() const { return m_motionIndex != INT_MAX; }
        hkUint32 getMotionId() const { return static_cast<hkUint32>(m_motionIndex); }

        // Q14: Keep the next candidate separate from the indexed load in each iterator.
        void next()
        {
            ++m_motionIndex;
            if (getMotionId() <= m_manager->m_peakMotionIndex) {
                int nextIndex;
                do {
                    if (m_manager->m_motions[m_motionIndex].m_isValid)
                        return;
                    nextIndex = m_motionIndex + 1;
                    m_motionIndex = nextIndex;
                } while (static_cast<hkUint32>(nextIndex) <= m_manager->m_peakMotionIndex);
            }
            m_motionIndex = INT_MAX;
        }

    private:
        const hknpMotionManager* m_manager;
        int m_motionIndex;
    };

    hkUint8 pad_0000[8];
    hknpMotion* m_motions;
    hkUint8 pad_0010[0x1c];
    hkUint32 m_peakMotionIndex;
    hkUint8 pad_0030[0x18];
};

struct hknpBodyId
{
    hkUint32 m_value;
};

class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint8 pad_0044[0x4c];

    bool isValid() const { return (m_flags & 3) != 0; }

    void setTransform(const hkTransformf& transform)
    {
        // Q14: Read all four W components before replacing any of the transform columns.
        const hkRotationf& oldRotation = m_transform.getRotation();
        hkVector4f axisX = transform.getColumn<0>();
        hkVector4f axisY = transform.getColumn<1>();
        hkVector4f axisZ = transform.getColumn<2>();
        hkVector4f translation = transform.getTranslation();
        axisX.setW(oldRotation.getColumn<0>());
        axisY.setW(oldRotation.getColumn<1>());
        axisZ.setW(oldRotation.getColumn<2>());
        translation.setW(m_transform.getTranslation());
        m_transform.getRotation().setCols(axisX, axisY, axisZ);
        m_transform.getTranslation() = translation;
    }
};

class hknpBodyManager
{
public:
    class BodyIterator
    {
    public:
        explicit BodyIterator(const hknpBodyManager& manager) : m_manager(&manager), m_bodyIndex(0) { next(); }

        bool isValid() const { return m_bodyIndex != -1; }
        hkUint32 getBodyId() const { return static_cast<hkUint32>(m_bodyIndex); }

        void next()
        {
            int candidate = m_bodyIndex + 1;
            m_bodyIndex = candidate;
            if (candidate <= m_manager->m_peakBodyIndex) {
                int nextIndex;
                do {
                    if (m_manager->m_bodies[m_bodyIndex].isValid())
                        return;
                    nextIndex = m_bodyIndex + 1;
                    m_bodyIndex = nextIndex;
                } while (nextIndex <= m_manager->m_peakBodyIndex);
            }
            m_bodyIndex = -1;
        }

    private:
        const hknpBodyManager* m_manager;
        int m_bodyIndex;
    };

    hkUint8 pad_0000[0x10];
    hknpBody* m_bodies;
    hkUint8 pad_0018[0x48];
    int m_peakBodyIndex;
    hkUint8 pad_0064[0x64];
};

class hkpConstraintData;

class hknpConstraint
{
public:
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    hkpConstraintData* m_data;
    hkUint8 pad_0010[0x28];
};

class hknpConstraintManager
{
public:
    class Iterator
    {
    public:
        explicit Iterator(const hknpConstraintManager& manager);

        bool isValid() const { return m_index != INT_MAX; }
        hknpConstraint& getConstraint() const { return m_constraints[m_index]; }

        void next()
        {
            hkUint32 candidate = m_index + 1;
            m_index = candidate;
            if (candidate < m_end) {
                hkUint32 nextIndex;
                do {
                    if (m_constraints[m_index].m_bodyIdA.m_value != INT_MAX)
                        return;
                    nextIndex = m_index + 1;
                    m_index = nextIndex;
                } while (nextIndex < m_end);
            }
            m_index = INT_MAX;
        }

    private:
        hknpConstraint* m_constraints;
        hkUint32 m_end;
        hkUint32 m_index;
    };

    hkUint8 pad_0000[0x50];
};

class hknpSpaceSplitter : public hkBaseObject
{
public:
    virtual void onShiftWorld(const hkVector4f& offset) = 0;
};

template<typename A, typename B>
class hkSignal2
{
public:
    void fire(A a, B b);

private:
    void* m_head;
};

class hknpWorld;

class hknpWorldSignals
{
public:
    hkUint8 pad_0000[8];
    hkSignal2<hknpWorld*, const hkVector4f&> m_worldShifted;
    hkUint8 pad_0010[0xd8];
};

class hknpWorld : public hkReferencedObject
{
public:
    void commitAddBodies();

    // src: PC_PDB_2019 0x140270cb0
    hknpBodyManager::BodyIterator getBodyIterator() const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess access(m_threadSafetyCheck);
        return hknpBodyManager::BodyIterator(m_bodyManager);
    }

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkUint8 pad_01e0[0x2d0];
    hknpWorldSignals m_signals;
    hkUint8 pad_0598[0xf8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    hkUint8 pad_0691[0x3f];
};

static_assert(sizeof(hknpWorld) == 0x6d0, "World layout");
static_assert(offsetof(hknpWorld, m_signals) == 0x4b0, "World signals");
static_assert(offsetof(hknpWorld, m_threadSafetyCheck) == 0x690, "World read access");

// shiftConstraint (src: PC_PDB_2019 0x141789ce0)
void shiftConstraint(hkpConstraintData* data, const hkVector4f& offset, const hknpBodyId& bodyA, const hknpBodyId& bodyB);

class hknpWorldShiftUtil
{
public:
    static void shiftWorld(hknpWorld* world, const hkVector4f& offset);
};

// src: PC_PDB_2019 0x141789330
void hknpWorldShiftUtil::shiftWorld(hknpWorld* world, const hkVector4f& offset)
{
    hkMonitorStream::getInstance().addTimerCommand("TtShiftWorld");
    world->commitAddBodies();

    {
        hkAabb aabb = world->m_intSpaceUtil.m_aabb;
        aabb.m_min.add(offset);
        aabb.m_max.add(offset);
        world->m_intSpaceUtil.set(aabb);
    }

    {
        hknpMotion* motions = world->m_motionManager.m_motions;
        for (hknpMotionManager::MotionIterator it(world->m_motionManager); it.isValid(); it.next()) {
            hknpMotion& motion = motions[it.getMotionId()];
            hkVector4f center;
            center.setAdd(motion.m_centerOfMassAndMassFactor, offset);
            motion.m_centerOfMassAndMassFactor.setXYZ(center);
        }
    }

    {
        hknpBody* bodies = world->m_bodyManager.m_bodies;
        for (hknpBodyManager::BodyIterator it = world->getBodyIterator(); it.isValid(); it.next()) {
            hknpBody& body = bodies[it.getBodyId()];
            hkTransformf transform = body.m_transform;
            transform.getTranslation().add(offset);
            body.setTransform(transform);
        }
    }

    {
        // A zero body ID denotes an anchor in world space.
        for (hknpConstraintManager::Iterator it(world->m_constraintManager); it.isValid(); it.next()) {
            hknpConstraint& constraint = it.getConstraint();
            if (!constraint.m_bodyIdA.m_value || !constraint.m_bodyIdB.m_value)
                shiftConstraint(constraint.m_data, offset, constraint.m_bodyIdA, constraint.m_bodyIdB);
        }
    }

    world->m_spaceSplitter->onShiftWorld(offset);
    world->m_signals.m_worldShifted.fire(world, offset);
    hkMonitorStream::getInstance().addTimerCommand("Et");
}
