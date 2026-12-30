// Functions of Havok/physics/physics/dynamics/world/commands/hknpInternalCommands in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hkSecondaryCommandDispatcher.h"

// @f4 0x141772a50  Havok/physics/physics/dynamics/world/commands/hknpInternalCommands.cpp:24
// hknpInternalCommandProcessor::exec: carries out the physics commands that target one body
// (change motion properties, apply a contact impulse event, handle a time-of-impact event, add a contact constraint).



class hkBlockStreamBase
{
public:
    struct Block;
    class Stream;

    class Writer
    {
    public:
        __forceinline Writer() : m_blockStream(0) {}

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);
        void finalize();

        __forceinline void* reserve(int numBytes)
        {
            if (m_currentByteLocation + numBytes <= BLOCK_DATA_SIZE)
            {
                return reinterpret_cast<hkUint8*>(m_currentBlock) + BLOCK_HEADER_SIZE + m_currentByteLocation;
            }
            return allocateAndAccessNewBlock();
        }

        __forceinline void advance(int numBytes)
        {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

    protected:
        void* allocateAndAccessNewBlock();

    public:
        enum { BLOCK_HEADER_SIZE = 0x20, BLOCK_DATA_SIZE = 0xfe0 };

        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        hkBool m_finalized;
    };
};

struct hknpShapeKey
{
    __forceinline hknpShapeKey() {}
    __forceinline hknpShapeKey(unsigned int value) : m_value(value) {}
    unsigned int m_value;
};

struct hknpBodyId
{
    __forceinline bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    __forceinline int value() const { return (int)m_serialAndIndex; }

    unsigned int m_serialAndIndex;
};

struct hknpMotionId
{
    __forceinline int value() const { return (int)m_serialAndIndex; }

    unsigned int m_serialAndIndex;
};

class hknpBody
{
public:
    __forceinline bool isAddedToWorld() const { return m_indexIntoActiveListOrDeactivatedIslandId + 1 != 0; }

    hkUint8 m_pad0[0x40];
    hkFlags<unsigned int, unsigned int> m_flags;
    hkUint8 m_pad44[0x20];
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkUint16 m_qualityId;
    hkUint8 m_pad72[0x1e];
};

class hknpMotion
{
public:
    hkUint8 m_pad0[0x28];
    hknpBodyId m_firstAttachedBodyId;
    unsigned int m_solverIndex;
    hkUint8 m_pad30[0xe];
    hkUint8 m_motionPropertiesId;
    hkUint8 m_pad3f[0x41];
};

class hknpBodyManager
{
public:
    hkUint8 m_pad0[0x10];
    hknpBody* m_bodies;
    hkUint8 m_pad18[0x60];
    hkUint8* m_bodyMotionPropertiesIds;
};

class hknpMotionManager
{
public:
    void addActiveMotion(hknpMotion& motion, hknpMotionId id);
    void removeActiveMotion(hknpMotion& motion, hknpMotionId id);
    __forceinline void setMotionProperties(hknpMotionId motionId, hknpMotion& motion, hkUint8 motionPropertiesId)
    {
        if (motionPropertiesId != motion.m_motionPropertiesId)
        {
            if (motion.m_solverIndex != 0 && motion.m_solverIndex != 0x7fffffff)
            {
                removeActiveMotion(motion, motionId);
                motion.m_motionPropertiesId = motionPropertiesId;
                addActiveMotion(motion, motionId);
            }
            else
            {
                motion.m_motionPropertiesId = motionPropertiesId;
            }
            const hknpBodyId firstId = motion.m_firstAttachedBodyId;
            hknpBodyManager* bodyManager = m_bodyManager;
            hknpBodyId id = firstId;
            do
            {
                hknpBody& attached = bodyManager->m_bodies[id.value()];
                if (attached.m_flags.anyIsSet(8))
                {
                    bodyManager->m_bodyMotionPropertiesIds[id.value()] = motionPropertiesId;
                }
                attached.m_flags.orWith(0x1000);
                id = attached.m_nextAttachedBodyId;
            } while (id.m_serialAndIndex != firstId.m_serialAndIndex);
        }
    }

    hknpBodyManager* m_bodyManager;
    hknpMotion* m_motions;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct hknpReadAccess
{
    __forceinline hknpReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    __forceinline ~hknpReadAccess() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

struct hknpWriteAccess
{
    __forceinline hknpWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    __forceinline ~hknpWriteAccess() { m_check.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpBodyQuality
{
public:
    hkUint8 m_pad0[0x1a];
    hkHalf m_maxContactPenetration;
    hkUint8 m_pad1c[0x34];
};

class hknpBodyQualityLibrary
{
public:
    __forceinline const hknpBodyQuality& getEntry(int id) const { return m_entries[id]; }

    hkUint8 m_pad0[0x28];
    hknpBodyQuality* m_entries;
};

class hkCommand
{
public:
    __forceinline hkCommand() {}

    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits;
    hkUint8 m_primaryType;
    hkUint16 m_secondaryType;
};


class hknpWorld
{
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId id)
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return id.isValid() && (unsigned int)id.value() < (m_bodyCapacityAndFlags & 0x3fffffff) &&
            m_bodies[id.value()].m_flags.anyIsSet(3);
    }

    __forceinline hkBool32 isBodyAdded(hknpBodyId id)
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return isBodyValid(id) && m_bodies[id.value()].isAddedToWorld();
    }

    __forceinline const hknpBody& getBody(hknpBodyId id)
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    __forceinline hknpMotion& accessMotion(hknpMotionId id)
    {
        hknpWriteAccess access(m_threadSafetyCheck);
        return m_motionManager.m_motions[id.value()];
    }

    __forceinline const hknpBodyQualityLibrary* getBodyQualityLibrary()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_qualityLibrary;
    }

    __forceinline hkSecondaryCommandDispatcher* getCommandDispatcher()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_commandDispatcher;
    }

    void reintegrateBody(hknpBodyId id, float deltaFraction);

    hkUint8 m_pad0[0x20];
    hknpBody* m_bodies;
    hkUint8 m_pad28[4];
    unsigned int m_bodyCapacityAndFlags;
    hkUint8 m_pad30[0xd8 - 0x30];
    hknpMotionManager m_motionManager;
    hkUint8 m_pade8[0x5c8 - 0xe8];
    hknpBodyQualityLibrary* m_qualityLibrary;
    hkUint8 m_pad5d0[0x648 - 0x5d0];
    hkSecondaryCommandDispatcher* m_commandDispatcher;
    hkUint8 m_pad650[0x690 - 0x650];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct hknpStreamContactJacobian
{
    hkUint8 m_pad0[0x38];
    hkUint8* m_manifold;
};

struct hknpStreamContactSolverTypes
{
    struct JacModHdr;
    struct JacModMfoldData
    {
        unsigned int m_bodyKeyA;
        unsigned int m_bodyKeyB;
    };
};

struct hknpStreamContactJacobianUtil
{
    static hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jacobian);
    static hknpStreamContactSolverTypes::JacModMfoldData* getJacModMfoldData(
        const hknpStreamContactSolverTypes::JacModHdr* header);
};

struct hknpMxContactJacobian
{
    hkUint8 m_pad0[0x10];
    hknpShapeKey m_shapeKeyA;
    hknpShapeKey m_shapeKeyB;
    hkUint8 m_pad18[0x10];
    hkUint8* m_manifold;
};

struct hknpBodyCommand : public hkCommand
{
    hknpBodyId m_bodyId;
};

struct hknpContactSolverEvent : public hknpBodyCommand
{
    __forceinline const hknpMxContactJacobian& getMx() const
    {
        return static_cast<const hknpMxContactJacobian*>(m_jacobian)[m_jacobianIndex];
    }
    __forceinline const hknpStreamContactJacobian* getStream() const
    {
        return static_cast<const hknpStreamContactJacobian*>(m_jacobian);
    }
    __forceinline hknpShapeKey getShapeKeyA() const
    {
        if (m_jacobianType == 1)
        {
            return getMx().m_shapeKeyA;
        }
        return hknpStreamContactJacobianUtil::getJacModMfoldData(
            hknpStreamContactJacobianUtil::getJacModHdr(getStream()))->m_bodyKeyA;
    }
    __forceinline hknpShapeKey getShapeKeyB() const
    {
        if (m_jacobianType == 1)
        {
            return getMx().m_shapeKeyB;
        }
        return hknpStreamContactJacobianUtil::getJacModMfoldData(
            hknpStreamContactJacobianUtil::getJacModHdr(getStream()))->m_bodyKeyB;
    }
    __forceinline hkUint8* getManifold() const
    {
        if (m_jacobianType == 1)
        {
            return getMx().m_manifold;
        }
        return getStream()->m_manifold;
    }

    hkSimdFloat32 calculateToi(hknpWorld* world, const hkSimdFloat32& maxExtraPenetration) const;

    hknpBodyId m_bodyIdB;
    void* m_jacobian;
    hkUint8 m_jacobianIndex;
    hkUint8 m_jacobianType;
};

enum hknpManifoldStatus
{
    HKNP_MANIFOLD_PROCESSED = 2
};

struct hknpManifoldProcessedEvent : public hkCommand
{
    __forceinline hknpManifoldProcessedEvent(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hknpManifoldStatus status)
    {
        m_filterBits = 0;
        m_primaryType = 3;
        m_secondaryType = 0;
        m_sizePaddedTo16 = 0x20;
        m_bodyIdA = bodyIdA;
        m_bodyIdB = bodyIdB;
        m_status = status;
        m_statusFlags = 0;
    }
    __forceinline void setShapeKeys(hknpShapeKey keyA, hknpShapeKey keyB)
    {
        m_shapeKeys[0] = keyA;
        m_shapeKeys[1] = keyB;
    }

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    hkEnum<hknpManifoldStatus, hkUint8> m_status;
    hkUint8 m_statusFlags;
    hknpShapeKey m_shapeKeys[2];
};

struct hknpSetMotionPropertiesCommand : public hknpBodyCommand
{
    hkUint8 m_pad0c;
    hkUint8 m_motionPropertiesId;
};

struct hknpConstraintJacobian
{
    __forceinline int getNumPoints() const { return *reinterpret_cast<const int*>(reinterpret_cast<const hkUint8*>(this) + 0xc); }
    __forceinline hknpConstraintJacobian*& next() { return *reinterpret_cast<hknpConstraintJacobian**>(&m_data[1]); }

    hkVector4f m_data[5];
};

struct hknpAddJacobianCommand : public hknpBodyCommand
{
    hknpConstraintJacobian m_jacobian;
    hkArray<hknpConstraintJacobian>* m_jacobians;
    int m_index;
};

struct hknpSolverData
{
    hkUint8 m_pad0[0x140];
    hkUint8* m_streams;
};

class hknpSimulationThreadContext
{
public:
    hkUint8 m_pad0[0x270];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
};

class hknpJacobianWriter : public hkBlockStreamBase::Writer
{
public:
    __forceinline hknpJacobianWriter() : m_extra(0) {}

    void* m_extra;
};

class hknpInternalCommandProcessor : public hkSecondaryCommandDispatcher
{
public:
    virtual void exec(const hkCommand& command);

    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    hknpSimulationThreadContext* m_threadContext;
};

// src: PC_PDB_2019 0x141772a50
void hknpInternalCommandProcessor::exec(const hkCommand& command)
{
    const hknpBodyCommand& bodyCommand = static_cast<const hknpBodyCommand&>(command);
    if (!m_world->isBodyValid(bodyCommand.m_bodyId))
    {
        return;
    }
    const hknpBody& body = m_world->getBody(bodyCommand.m_bodyId);

    switch (command.m_secondaryType)
    {
    case 4:
    {
        const hknpAddJacobianCommand& add = static_cast<const hknpAddJacobianCommand&>(command);
        hkBlockStreamBase::Stream* stream = reinterpret_cast<hkBlockStreamBase::Stream*>(m_solverData->m_streams + 0x300);
        hknpJacobianWriter writer;
        writer.setToEndOfStream(m_threadContext->m_tempAllocator, stream);
        if (add.m_jacobian.getNumPoints() != 0)
        {
            hknpConstraintJacobian& head = (*add.m_jacobians)[add.m_index];
            if (head.getNumPoints() == 0)
            {
                head = add.m_jacobian;
            }
            else
            {
                hknpConstraintJacobian* entry = static_cast<hknpConstraintJacobian*>(writer.reserve(sizeof(hknpConstraintJacobian)));
                *entry = add.m_jacobian;
                if (head.getNumPoints() == 0)
                {
                    head = *entry;
                }
                else
                {
                    entry->next() = head.next();
                    head.next() = entry;
                }
                writer.advance(sizeof(hknpConstraintJacobian));
            }
        }
        writer.finalize();
        break;
    }
    case 3:
    {
        if (body.isAddedToWorld())
        {
            const hknpContactSolverEvent& event = static_cast<const hknpContactSolverEvent&>(command);
            const hknpBody& bodyB = m_world->getBody(event.m_bodyIdB);
            const hknpBodyQuality& qualityA = m_world->getBodyQualityLibrary()->getEntry(body.m_qualityId);
            const hknpBodyQualityLibrary* libraryB = m_world->getBodyQualityLibrary();
            hkSimdFloat32 penA;
            penA.setFromFloat(qualityA.m_maxContactPenetration.getReal());
            hkSimdFloat32 maxExtraPenetration;
            maxExtraPenetration.setMin(penA, hkSimdFloat32(libraryB->getEntry(bodyB.m_qualityId).m_maxContactPenetration.getReal()));
            hkSimdFloat32 toi;
            toi = event.calculateToi(m_world, maxExtraPenetration);
            if (toi.isLess(hkSimdFloat32::getConstant<HK_QUADREAL_1>()))
            {
                if (!body.m_flags.anyIsSet(5))
                {
                    m_world->reintegrateBody(event.m_bodyId, toi.getReal());
                }
                if (m_world->isBodyAdded(event.m_bodyIdB))
                {
                    m_world->reintegrateBody(event.m_bodyIdB, toi.getReal());
                }
            }
        }
        break;
    }
    case 2:
    {
        if (body.isAddedToWorld())
        {
            const hknpContactSolverEvent& event = static_cast<const hknpContactSolverEvent&>(command);
            const hkSimdFloat32 toi = event.calculateToi(m_world, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
            if (toi.isLess(hkSimdFloat32::getConstant<HK_QUADREAL_1>()))
            {
                const hknpShapeKey keyA = event.getShapeKeyA();
                const hknpShapeKey keyB = event.getShapeKeyB();
                hkUint8* manifold = event.getManifold();
                hknpManifoldProcessedEvent processed(event.m_bodyId, event.m_bodyIdB, HKNP_MANIFOLD_PROCESSED);
                processed.setShapeKeys(keyA, keyB);
                m_world->getCommandDispatcher()->exec(processed);
                manifold[0x23] |= 8;
            }
        }
        break;
    }
    case 0:
    {
        if (body.isAddedToWorld() && !body.m_flags.anyIsSet(1))
        {
            const hknpMotionId motionId = body.m_motionId;
            const hknpSetMotionPropertiesCommand& setCommand = static_cast<const hknpSetMotionPropertiesCommand&>(command);
            m_world->m_motionManager.setMotionProperties(motionId, m_world->accessMotion(motionId), setCommand.m_motionPropertiesId);
        }
        break;
    }
    }
}
