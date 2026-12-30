#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "types/hknpIdxRange.h"

// src: Havok 2014.1.0 SDK (hkBlockStreamBaseBlock.h), PC_PDB_2019
struct hkBlockStreamBase::Block
{
    unsigned int m_numElementsAndBytesUsed;
    int m_blockIndexInStream;
    hkBlockStreamBase::Block* m_next;
    hkBlockStreamAllocator* m_allocator;
    hkBlockStreamBase::Stream* m_blockStream;
    unsigned char m_data[4064];

    __forceinline const void* end() const { return this + 1; }
};

namespace hkBlockStreamBase
{
    // src: Havok 2014.1.0 SDK (hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50)
    class Reader
    {
    public:
        __forceinline Reader() {}
        __forceinline ~Reader() {}

        void setToRange(const Range* range);

        // Local-store transfers; nothing to do on this platform.
        void initSpu(int dmaGroup, int numActiveBlocks, const char* what) {}
        void exitSpu() {}

        template <typename T>
        __forceinline T* spuToPpu(T* t) const { return t; }

        __forceinline int getBlockBytesLeft() const
        {
            return int(((const char*)m_currentBlock->end()) - (m_currentByteLocation));
        }

    protected:
        __forceinline const void* advanceAndAccessNext(int thisElemSize)
        {
            m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
            if (m_numElementsToReadInThisBlock > 0)
            {
                const char* nextLocation = hkAddByteOffsetConst(m_currentByteLocation, thisElemSize);
                m_currentByteLocation = nextLocation;
                return nextLocation;
            }
            else
            {
                const void* data = advanceToNewBlock();
                return data;
            }
        }

        __forceinline const void* access() { return m_currentByteLocation; }

        const void* advanceToNewBlock();

        const Block* m_currentBlock;
        const char* m_currentByteLocation;
        int m_numElementsToReadInOtherBlocks;
        int m_numElementsToReadInThisBlock;
    };

    // src: Havok 2014.1.0 SDK (hkBlockStreamBaseIterators.h, Modifier)
    class Modifier : public Reader
    {
    public:
        __forceinline Modifier() {}

        __forceinline void setToRange(const Range* range) { Reader::setToRange(range); }

    protected:
        __forceinline void* batchAdvanceAndAccessNext(unsigned int count, int thisElemSize)
        {
            const char* nextLocation = hkAddByteOffsetConst(m_currentByteLocation, count * thisElemSize);
            m_currentByteLocation = nextLocation;
            m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - count;
            if (m_numElementsToReadInThisBlock > 0)
            {
                return const_cast<void*>((const void*)nextLocation);
            }
            else
            {
                const void* data = advanceToNewBlock();
                return const_cast<void*>(data);
            }
        }

        __forceinline void* access() { return const_cast<void*>(Reader::access()); }

        void* advanceToNewBlock();

        hkThreadLocalBlockStreamAllocator* m_allocator;
    };
}

// src: Havok 2014.1.0 SDK (hkBlockStream.h:103-200)
template <>
class hkBlockStream<unsigned char>
{
public:
    class Reader : public hkBlockStreamBase::Reader
    {
    public:
        __forceinline const unsigned char* advanceAndAccessNext(int thisElemSize)
        {
            return (const unsigned char*)hkBlockStreamBase::Reader::advanceAndAccessNext(thisElemSize);
        }

        template <typename T>
        __forceinline const T* advanceAndAccessNext(int thisElemSize)
        {
            return (const T*)hkBlockStreamBase::Reader::advanceAndAccessNext(thisElemSize);
        }

        template <typename T>
        __forceinline const T* advanceAndAccessNext()
        {
            return (const T*)hkBlockStreamBase::Reader::advanceAndAccessNext(sizeof(T));
        }

        template <typename T>
        __forceinline const T* access() { return (const T*)hkBlockStreamBase::Reader::access(); }
    };

    class Modifier : public hkBlockStreamBase::Modifier
    {
    public:
        __forceinline unsigned char* access() { return (unsigned char*)hkBlockStreamBase::Modifier::access(); }

        template <typename T>
        __forceinline T* batchAdvanceAndAccessNext(unsigned int count, int thisElemSize)
        {
            return (T*)hkBlockStreamBase::Modifier::batchAdvanceAndAccessNext(count, thisElemSize);
        }
    };
};

// src: PC_PDB_2019
class hknpCsUint8Reader : public hkBlockStream<unsigned char>::Reader {};

// src: PDB 1.10.155
struct hknpSolverStep
{
    enum Flags { FIRST_ITERATION = 1, LAST_ITERATION = 2 };

    __forceinline hkBool32 isFirstIteration() const { return m_flags & FIRST_ITERATION; }
    __forceinline hkBool32 isLastIteration() const { return m_flags & LAST_ITERATION; }

    hkPadSpu<int> m_currentStep;
    hkSimdFloat32 m_intregratePositionFactor;
    hkPadSpu<int> m_flags;
};

// src: PDB 1.10.155
class hknpSolverVelocity
{
public:
    __forceinline hkVector4f* linearVelocity() { return reinterpret_cast<hkVector4f*>(m_linearVelocity); }
    __forceinline const hkVector4f* linearVelocity() const { return reinterpret_cast<const hkVector4f*>(m_linearVelocity); }
    __forceinline void getAngularVelocity(hkVector4f& angularVelocity) const
    {
        angularVelocity.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
        angularVelocity.zeroComponent<3>();
    }
    __forceinline void getInvInertias(hkVector4f& inertias) const
    {
        hkHalf8Util::unpackSecond(*vector1(), inertias);
    }
    __forceinline void setVelocity(const hkVector4f& linVel, const hkVector4f& angVel)
    {
        hkVector4f angPerm;
        angPerm.setPermutation<hkVectorPermutation::YZXX>(angVel);
        vector0()->setXYZ_W(linVel, angPerm);
        angPerm.store<2>(m_angularVelocity + 1);
    }

private:
    __forceinline hkVector4f* vector0() { return reinterpret_cast<hkVector4f*>(this); }
    __forceinline const hkVector4f* vector0() const { return reinterpret_cast<const hkVector4f*>(this); }
    __forceinline hkVector4f* vector1() { return reinterpret_cast<hkVector4f*>(this) + 1; }
    __forceinline const hkVector4f* vector1() const { return reinterpret_cast<const hkVector4f*>(this) + 1; }

    float m_linearVelocity[3];
    float m_angularVelocity[3];
    hkHalf m_invInertiaTensor[3];
    hkHalf m_invMassIntertia;
};


// src: PDB 1.10.155
struct hknpStreamContactJacobian
{
    hkUint8 m_type;
    hkUint8 m_flags;
    hkUint8 m_numPoints;
    hkUint8 m_frictionType;
    hkUint8 m_modTypes;
    hkUint8 m_manifoldType;
    hkUint8 m_clipImpulseFraction;
    hkUint8 m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

// src: PDB 1.10.155
class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    __forceinline const hkSimdFloat32 getRhsSr() const { return m_linear0.getComponent<3>(); }
    __forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
    __forceinline hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }
};

// src: PDB 1.10.155
class hkp2AngJacobian
{
public:
    hkVector4f m_angular[2];

    __forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
    __forceinline const hkSimdFloat32 getRhsSr() const { return m_angular[1].getComponent<3>(); }
};

// src: PDB 1.10.155
namespace hknpStreamContactSolverTypes
{
// src: PDB 1.10.155
struct JacModHdr
{
    unsigned int m_bodyFlags;
    hkUint8 m_modTypes;
    hkUint8 m_pad1[11];
};

// src: PDB 1.10.155
struct JacModSurfaceVel
{
    hkVector4f m_deltaRhs;
};

// src: PDB 1.10.155
struct JacModInertiaFactor
{
    hkHalf m_inertiaFactorA[4];
    hkHalf m_inertiaFactorB[4];
};
}

// Size in bytes of the friction block of each friction type.
extern "C" const int StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];

// src: PC_PDB_2019
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
unsigned char m_solverId;
};

// src: PC_PDB_2019
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
hkBlockStreamBase::Range m_tempsRange;
};

// src: PC_PDB_2019
class hknpCsContactJacWriter
{
public:
struct SolveStateInfo
{
    int totalBytes;
    int maxNumPoints;
};
};

// src: PC_PDB_2019
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};

// src: Havok 2014.1.0 SDK (hkCommand.h), PC_PDB_2019
class hkCommand
{
public:
enum PrimaryType
{
    TYPE_DEBUG_DISPLAY = 0,
    TYPE_PHYSICS_API,
    TYPE_PHYSICS_INTERNAL,
    TYPE_PHYSICS_EVENTS,
    TYPE_DESTRUCTION_API,
    TYPE_DESTRUCTION_INTERNAL,
    TYPE_DESTRUCTION_EVENTS,
    TYPE_MAX
};

__forceinline hkCommand(PrimaryType type, hkUint16 subType, int sizeInBytes)
{
    m_sizePaddedTo16 = hkUint16(HK_NEXT_MULTIPLE_OF(16, sizeInBytes));
    m_filterBits = 0;
    m_primaryType = type;
    m_secondaryType = subType;
}

hkUint16 m_sizePaddedTo16;
hkUint8 m_filterBits;
hkEnum<PrimaryType, hkUint8> m_primaryType;
hkUint16 m_secondaryType;
};

// src: PC_PDB_2019
struct hknpEventType
{
enum Enum
{
    TRIGGER = 0,
    MANIFOLD_STATUS,
    MANIFOLD_PROCESSED,
    CONTACT_IMPULSE,
    CONTACT_IMPULSE_CLIPPED,
    BINARY_BODY_DEBUG_EVENT
};
};

// src: PC_PDB_2019
struct hknpEvent : public hkCommand
{
__forceinline hknpEvent(hknpEventType::Enum subType, int sizeInBytes) : hkCommand(TYPE_PHYSICS_EVENTS, hkUint16(subType), sizeInBytes) {}
};

// src: PC_PDB_2019
struct hknpBinaryBodyEvent : public hknpEvent
{
__forceinline hknpBinaryBodyEvent(hknpEventType::Enum subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB) : hknpEvent(subType, sizeInBytes)
{
    m_bodyIds[0] = idA;
    m_bodyIds[1] = idB;
}

hknpBodyId m_bodyIds[2];
};

struct hknpContactJacobian;

// src: PC_PDB_2019 (hknpModifier: the shared class ends after its fifth virtual function; these are its next ones and its own types)
class hknpSolverModifier : public hknpModifier
{
public:
enum FunctionType
{
    FUNCTION_MANIFOLD_CREATED_OR_DESTROYED = 0,
    FUNCTION_MANIFOLD_PROCESS,
    FUNCTION_POST_CONTACT_JACOBIAN_SETUP,
    FUNCTION_POST_CONTACT_JACOBIAN_REUSED,
    FUNCTION_POST_CONTACT_SOLVE,
    FUNCTION_POST_CONTACT_IMPULSE_CLIPPED,
    FUNCTION_POST_CONSTRAINT_EXPORT,
    FUNCTION_POST_COMPOSITE_QUERY_AABB,
    FUNCTION_MODIFY_MOTION_GRAVITY,
    FUNCTION_CACHE_DEACTIVATED_OR_REACTIVATED,
    FUNCTION_MAX
};

struct ContactSolverCallbackInput
{
    const hknpContactJacobian* m_contactJacobian;
    const hknpContactJacobian* m_contactJacobianInMainMemory;
    hknpManifoldCollisionCache* m_collisionCache;
    int m_manifoldIndex;
    unsigned int m_wasImpulseClipped;
};

virtual void postContactJacobianSetup(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, const hknpManifoldCollisionCache* cache, const hknpManifold* manifold, hknpContactJacobian* mxJac, int indexOfManifoldInJacobian);
virtual void postContactJacobianReused(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache, hknpStreamContactJacobian* jac);
virtual void postContactSolve(const hknpSimulationThreadContext& tl, const ContactSolverCallbackInput& input, const hkVector4f& contactImpulses, float frictionFactor);
virtual void postContactImpulseClipped(const hknpSimulationThreadContext& tl, const ContactSolverCallbackInput& input, const float& sumContactImpulseUnclipped, const float& sumContactImpulseClipped);
};

// src: PC_PDB_2019
struct hknpContactSolverEvent : public hknpBinaryBodyEvent
{
__forceinline hknpContactSolverEvent(hknpEventType::Enum subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB) :
    hknpBinaryBodyEvent(subType, sizeInBytes, idA, idB), m_contactJacobian(0), m_manifoldIndex(0), m_contactSolverType(hknpContactSolverType::NUM_TYPES) {}

__forceinline void initialize(const hknpSolverModifier::ContactSolverCallbackInput& input)
{
    m_contactJacobian = input.m_contactJacobian;
    m_manifoldIndex = hkUint8(input.m_manifoldIndex);
}

const hknpContactJacobian* m_contactJacobian;
hkUint8 m_manifoldIndex;
hkEnum<hknpContactSolverType::Enum, hkUint8> m_contactSolverType;
};

// src: PC_PDB_2019
struct hknpMotionWeldTOICommand : public hknpContactSolverEvent
{
inline hknpMotionWeldTOICommand(hknpBodyId idA, hknpBodyId idB) :
    hknpContactSolverEvent(hknpEventType::CONTACT_IMPULSE, sizeof(hknpMotionWeldTOICommand), idA, idB)
{
    m_primaryType = TYPE_PHYSICS_INTERNAL;
}
};

// src: PC_PDB_2019
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
virtual void exec(const hkCommand& command) = 0;
virtual void print(const hkCommand& command, hkOstream& stream) const;
};

// src: PC_PDB_2019 (the writer's stream member follows the base and is not used here)
class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
virtual void exec(const hkCommand& command);
};

namespace StreamContactSolver
{
using namespace hknpStreamContactSolverTypes;

// src: PDB 1.10.155
enum JacHeaderType { JH_DYNAMIC_STATIC = 1, JH_NOT_CONTIG = 2, JH_PAIR = 4, JH_PURE = 8, JH_NOT_BRANCHING = 16 };
enum JacHeaderFlags { JH_NO_FLAGS = 0, JH_IS_LINK_FLIPPED = 1, JH_CONVERGE = 2, JH_ENABLE_STICKY = 4 };
enum FrictionType { JH_NO_FRICTION = 0, JH_FRICTION_3D = 3, JH_FRICTION_3D_ITER = 4 };
enum ModifierType
{
    MODIFIER_NONE = 0,
    MODIFIER_MASSCHANGER = 1,
    MODIFIER_SURFACEVEL = 2,
    MODIFIER_FUNC_BEGIN = 4,
    MODIFIER_FUNC_POSTSOLVE = 4,
    MODIFIER_FUNC_CLIPPED = 8,
    MODIFIER_FUNC_TOI = 16,
    MODIFIER_MFOLD_DATA = 0x1c
};

// src: PDB 1.10.155
struct Stats
{
    int iter;
    unsigned int id;
    unsigned int solveJacCallCount;
    unsigned int manifoldCount;
    unsigned int contactPointCount;
    unsigned int contactPairPointCount;
    unsigned int solveSingleNoEarlyOutCount;
    unsigned int contiguousManifoldCount;
    unsigned int staticManifoldCount;
    unsigned int staticContactPointCount;
};

// src: PDB 1.10.155
struct JacAngular
{
    hkVector4f m_angular[2];

    __forceinline hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
    __forceinline hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
};

// src: PDB 1.10.155
struct Jac3dFriction
{
    hkp1Lin2AngJacobian m_jacDir0;
    hkp1Lin2AngJacobian m_jacDir1;
    hkp2AngJacobian m_jacAng;
    float m_invJac01;
    float m_maxImpulse;
    float m_contactRadius;
    float m_iterativeFriction;
};

// Sizes and offsets of the parts of a contact Jacobian.
// src: PC_PDB_2019 (StreamContactSolver::byteOffset, 0x1416c7540)
template <class Pointee, class Source>
__forceinline Pointee* byteOffset(Source* src, int sizeBytes)
{
    return reinterpret_cast<Pointee*>(hkUlong(src) + sizeBytes);
}

// src: PC_PDB_2019 (StreamContactSolver::sizeoOfUpToJacAng, 0x1416d62d0)
__forceinline int sizeoOfUpToJacAng(int index)
{
    return static_cast<int>(sizeof(hknpStreamContactJacobian) + index * sizeof(JacAngular));
}

// src: PC_PDB_2019 (StreamContactSolver::sizeoOfUpToFriction, 0x1416d6290)
__forceinline int sizeoOfUpToFriction(int numContactPoints)
{
    return sizeoOfUpToJacAng(numContactPoints);
}

// src: PC_PDB_2019 (StreamContactSolver::sizeoOfUpToFriction, 0x1416d6290)
__forceinline int sizeoOfUpToFriction(const hknpStreamContactJacobian* jh)
{
    return sizeoOfUpToFriction(jh->m_numPoints);
}

// src: PC_PDB_2019 (StreamContactSolver::sizeoOfJacFriction, 0x1416d6210)
__forceinline int sizeoOfJacFriction(int frictionType)
{
    return StreamContactSolver_sizeoOfJacFriction_frictionDataSize[frictionType];
}

// src: PC_PDB_2019 (StreamContactSolver::sizeoOfUpToModHdr, 0x1416d6310)
__forceinline int sizeoOfUpToModHdr(int numContactPoints, hkUint8 frictionType)
{
    return sizeoOfUpToFriction(numContactPoints) + sizeoOfJacFriction(frictionType);
}

// src: PC_PDB_2019 (StreamContactSolver::sizeoOfUpToModHdr, 0x1416d6310)
__forceinline int sizeoOfUpToModHdr(const hknpStreamContactJacobian* jh)
{
    return sizeoOfUpToModHdr(jh->m_numPoints, jh->m_frictionType);
}

// src: PC_PDB_2019 (StreamContactSolver::sizeoOfUpToSurfaceVel, 0x1416d6350)
__forceinline int sizeoOfUpToSurfaceVel(const JacModHdr* jmh)
{
    return jmh->m_modTypes ? sizeof(JacModHdr) : 0;
}

// src: PC_PDB_2019 (StreamContactSolver::sizeoOfUpToInertiaFactor, 0x1416d62b0)
__forceinline int sizeoOfUpToInertiaFactor(const JacModHdr* jmh)
{
    return sizeoOfUpToSurfaceVel(jmh) + ((jmh->m_modTypes & MODIFIER_SURFACEVEL) ? sizeof(JacModSurfaceVel) : 0);
}

// src: PC_PDB_2019 (StreamContactSolver::sizeoOfJacModData, 0x1416d6220)
__forceinline int sizeoOfJacModData(hkUint8 modTypes, int numContactPoints)
{
    if (modTypes)
    {
        return static_cast<int>(sizeof(JacModHdr)
            + ((modTypes & MODIFIER_SURFACEVEL) ? sizeof(JacModSurfaceVel) : 0)
            + ((modTypes & MODIFIER_MASSCHANGER) ? sizeof(JacModInertiaFactor) : 0)
            + ((modTypes & MODIFIER_MFOLD_DATA) ? 16 : 0));
    }
    return 0;
}

// src: PC_PDB_2019 (StreamContactSolver::sizeoOfJacModData, 0x1416d6220)
__forceinline int sizeoOfJacModData(const hknpStreamContactJacobian* jh)
{
    return sizeoOfJacModData(jh->m_modTypes, jh->m_numPoints);
}

// src: PC_PDB_2019 (StreamContactSolver::sizeOf, 0x1416d6130)
__forceinline int sizeOf(int numContactPoints, hkUint8 frictionType, hkUint8 modTypes)
{
    return sizeoOfUpToModHdr(numContactPoints, frictionType) + sizeoOfJacModData(modTypes, numContactPoints);
}

// src: PC_PDB_2019 (StreamContactSolver::sizeOf, 0x1416d6130)
__forceinline int sizeOf(const hknpStreamContactJacobian* jh)
{
    return sizeOf(jh->m_numPoints, jh->m_frictionType, jh->m_modTypes);
}

// src: PC_PDB_2019 (StreamContactSolver::getJacAng, 0x1416d4f60)
__forceinline JacAngular* getJacAng(const hknpStreamContactJacobian* jh, int index)
{
    return byteOffset<JacAngular>(jh, sizeoOfUpToJacAng(index));
}

// src: PC_PDB_2019 (StreamContactSolver::getJacFriction, 0x1416d5020)
__forceinline Jac3dFriction* getJacFriction(const hknpStreamContactJacobian* jh)
{
    return byteOffset<Jac3dFriction>(jh, sizeoOfUpToFriction(jh));
}

// src: PC_PDB_2019 (hknpStreamContactJacobianUtil::getJacModHdr, 0x1416b2a20)
__forceinline JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jh)
{
    return byteOffset<JacModHdr>(jh, sizeoOfUpToModHdr(jh));
}

// src: PC_PDB_2019 (hknpStreamContactJacobianUtil::getJacModSurfaceVel, 0x1416b2a50)
__forceinline JacModSurfaceVel* getJacModSurfaceVel(const JacModHdr* jmh)
{
    return byteOffset<JacModSurfaceVel>(jmh, sizeoOfUpToSurfaceVel(jmh));
}

// src: PC_PDB_2019 (hknpStreamContactJacobianUtil::getJacModInertiaFactor, 0x1416b2a70)
__forceinline JacModInertiaFactor* getJacModInertiaFactor(const JacModHdr* jmh)
{
    return byteOffset<JacModInertiaFactor>(jmh, sizeoOfUpToInertiaFactor(jmh));
}

// src: PC_PDB_2019 (StreamContactSolver::el, 0x1416c8ae0)
template <int COMPONENT>
__forceinline hkSimdFloat32 el(const hkVector4f& v)
{
    return v.getComponent<COMPONENT>();
}

// src: PC_PDB_2019 (StreamContactSolver::el0, 0x1416d48e0)
__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return el<0>(v); }
// src: PC_PDB_2019 (StreamContactSolver::el1, 0x1416d48f0)
__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return el<1>(v); }
// src: PC_PDB_2019 (StreamContactSolver::el2, 0x1416d4900)
__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return el<2>(v); }

// The state of one contact between two solver iterations: the friction fraction and one impulse for each point.
// src: PDB 1.10.155
struct SolveStateHdr;
__forceinline int sizeOfSolveState(int numContactPoints);

// src: PDB 1.10.155
struct SolveStateHdr
{
    float frictionFraction;
    float firstNormalImpulse;

    __forceinline float* getNormalImpulsesAddress() { return &firstNormalImpulse; }
    __forceinline const float* getNormalImpulsesAddress() const { return &firstNormalImpulse; }
    __forceinline float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    __forceinline void init(int numPoints)
    {
        hkString::memSet4(this, 0, sizeOfSolveState(numPoints) / static_cast<int>(sizeof(hkUint32)));
    }

    template <bool WRITE_FRICTION>
    __forceinline void write(hknpManifoldCollisionCache* cache, int numPoints)
    {
        // Q14: __restrict on the pointers of this copy, of VelocityAccumulator and of modify: this function has the same bytes
        // without it, but the game's own copies of both write functions are then not equal.
        float* __restrict pimp = cache->getImpulsesApplied();
        const float* __restrict normalImpulses = getNormalImpulsesAddress();
        for (int i = 0; i < numPoints; i++)
        {
            pimp[i] = normalImpulses[i];
        }
        if (WRITE_FRICTION)
        {
            cache->m_manifoldSolverInfo.m_frictionRhsMultiplier.setReal<false>(frictionFraction);
        }
    }
};

// src: PC_PDB_2019 (StreamContactSolver::sizeOfSolveState, 0x1416d6200)
__forceinline int sizeOfSolveState(int numContactPoints)
{
    return static_cast<int>(sizeof(SolveStateHdr) + (numContactPoints - 1) * sizeof(float));
}

// Limits the impulse of a contact point.
// src: PDB 1.10.155
struct ImpulseClipper
{
    hkSimdFloat32 maxImpulseThreshold;
    hkSimdFloat32 maxImpulseToAppply;
    float sumUnclipped;
    float sumClipped;
    unsigned int wasClipped;
    bool hasModifier;
    bool enableSticky;

    template <bool CLIP>
    __forceinline void init(const hknpStreamContactJacobian* jh)
    {
        if (CLIP)
        {
            hasModifier = (jh->m_modTypes & MODIFIER_FUNC_CLIPPED) != 0;
            wasClipped = 0;
            sumClipped = 0.0f;
            sumUnclipped = 0.0f;
            hkSimdFloat32 fraction;
            maxImpulseThreshold.load<1, HK_IO_NATIVE_ALIGNED>(&jh->m_clipMaxImpulse);
            fraction.setFromUint8(jh->m_clipImpulseFraction);
            fraction.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
            maxImpulseToAppply.setMul(fraction, maxImpulseThreshold);
        }
        enableSticky = (jh->m_flags & JH_ENABLE_STICKY) != 0;
    }

    // The accumulated impulse stays positive, unless the contact is sticky.
    __forceinline void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
    {
        hkSimdFloat32 minImpulse;
        minImpulse.setZero();
        if (enableSticky)
        {
            minImpulse = -prevImpulse;
        }
        impulse.setMax(minImpulse, impulse);
    }

    // Limits the impulse and records both sums.
    __forceinline void clipAbove(hkSimdFloat32& impulse)
    {
        hkSimdFloat32 suc;
        hkSimdFloat32 sc;
        wasClipped |= impulse.isGreater(maxImpulseThreshold);
        suc.load<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
        sc.load<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
        suc.add(impulse);
        impulse.setSelect(impulse.greater(maxImpulseThreshold), maxImpulseToAppply, impulse);
        sc.add(impulse);
        suc.store<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
        sc.store<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
    }

    // Q14: clipBelow stands in both arms. One call in front of the test is the same program, but 1725 rows of the function
    // differ then. The original wording is not known; this is our reading.
    template <bool CLIP>
    __forceinline void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
    {
        if (CLIP)
        {
            clipBelow(prevImpulse, impulse);
            clipAbove(impulse);
        }
        else
        {
            clipBelow(prevImpulse, impulse);
        }
    }
};

// src: PDB 1.10.155
struct ConvergeState
{
    hkSimdFloat32 maxDv;

    __forceinline void reset() { maxDv.setZero(); }
    __forceinline void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
};

// src: PDB 1.10.155
struct PairVelocities
{
    hkVector4f m_angVelA;
    hkVector4f m_angVelB;
    hkVector4f m_linVelA;
    hkVector4f m_linVelB;
};

// Velocities and inverse masses of the two bodies while their contact is solved.
// src: PDB 1.10.155
struct VelocityAccumulator : public PairVelocities
{
    hkVector4f m_invMassA;
    hkVector4f m_invMassB;
    hknpSolverVelocity* m_velA;
    hknpSolverVelocity* m_velB;
    hkSimdFloat32 m_iterSumImpulses;

    template <bool STATIC_B>
    __forceinline void read(const hknpStreamContactJacobian* jh, hknpSolverVelocity* __restrict solverVel[])
    {
        const int flipped = jh->m_flags & JH_IS_LINK_FLIPPED;
        m_velA = &solverVel[flipped][jh->m_solverVelIdA];
        m_velB = STATIC_B ? 0 : &solverVel[1 - flipped][jh->m_solverVelIdB];
        m_velA->getAngularVelocity(m_angVelA);
        if (!STATIC_B)
        {
            m_velB->getAngularVelocity(m_angVelB);
        }
        else
        {
            m_angVelB.setZero();
        }
        m_linVelA = *m_velA->linearVelocity();
        if (!STATIC_B)
        {
            m_linVelB = *m_velB->linearVelocity();
        }
        else
        {
            m_linVelB.setZero();
        }
        m_velA->getInvInertias(m_invMassA);
        if (!STATIC_B)
        {
            m_velB->getInvInertias(m_invMassB);
        }
        else
        {
            m_invMassB.setZero();
        }
        m_iterSumImpulses.setZero();
    }

    template <bool STATIC_B>
    __forceinline void write(hknpSolverVelocity* __restrict velA, hknpSolverVelocity* __restrict velB)
    {
        velA->setVelocity(m_linVelA, m_angVelA);
        if (!STATIC_B)
        {
            velB->setVelocity(m_linVelB, m_angVelB);
        }
    }

    template <bool STATIC_B>
    __forceinline void write() { write<STATIC_B>(m_velA, m_velB); }
};

// Scales the inverse masses by the factors of a mass changer.
// src: PC_PDB_2019 (StreamContactSolver::modify, 0x1416d5df0)
__forceinline void modify(const hknpStreamContactJacobian* jh, VelocityAccumulator* __restrict accum)
{
    if (jh->m_modTypes & MODIFIER_MASSCHANGER)
    {
        const JacModHdr* jmh = getJacModHdr(jh);
        const JacModInertiaFactor* jmif = getJacModInertiaFactor(jmh);
        hkVector4f inertiaFactorA;
        inertiaFactorA.load<4>(jmif->m_inertiaFactorA);
        hkVector4f inertiaFactorB;
        inertiaFactorB.load<4>(jmif->m_inertiaFactorB);
        accum->m_invMassA.mul(inertiaFactorA);
        accum->m_invMassB.mul(inertiaFactorB);
    }
}

// Relative velocity of the two bodies at a contact point, along the contact normal.
// src: PC_PDB_2019 (StreamContactSolver::calcNormalVelDiff, 0x1416c8720)
template <bool STATIC_B>
__forceinline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj,
    const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
{
    hkVector4f a;
    {
        hkVector4f b, c;
        if (!STATIC_B)
        {
            c.setSub(linVelA, linVelB);
        }
        else
        {
            c = linVelA;
        }
        a.setMul(aj->m_angular[0], angVelA);
        if (!STATIC_B)
        {
            b.setMul(aj->m_angular[1], angVelB);
        }
        c.mul(normal);
        if (!STATIC_B)
        {
            a.add(b);
        }
        a.add(c);
    }
    hkSimdFloat32 vel = a.horizontalAdd<3>();
    return vel;
}

// src: PC_PDB_2019 (StreamContactSolver::calcNormalVelDiff, 0x1416c8720)
template <bool STATIC_B>
__forceinline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
{
    hkSimdFloat32 vel = calcNormalVelDiff<STATIC_B>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA,
        accum.m_linVelB, accum.m_angVelB);
    hkSimdFloat32 velDiff = aj->getRhs() - vel;
    return velDiff;
}

// src: PC_PDB_2019 (StreamContactSolver::clipAndStoreImpulse, 0x1416c88d0)
template <bool CLIP>
__forceinline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
{
    hkSimdFloat32 prevImpulse;
    prevImpulse.load<1, HK_IO_NATIVE_ALIGNED>(prevImpulseMem);
    clipper.clip<CLIP>(prevImpulse, impulse);
    hkSimdFloat32 impulseApplied = impulse + prevImpulse;
    impulseApplied.store<1>(prevImpulseMem);
}

// src: PC_PDB_2019 (StreamContactSolver::applyImpulseBroadscast, 0x1416bf2d0)
template <bool STATIC_B>
__forceinline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear,
    const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
{
    hkVector4f impA, impB;
    impA.setMul(impulse, accum.m_invMassA);
    if (!STATIC_B)
    {
        impB.setMul(impulse, accum.m_invMassB);
    }
    hkVector4f linImpA, linImpB;
    linImpA.setBroadcast<3>(impA);
    if (!STATIC_B)
    {
        linImpB.setBroadcast<3>(impB);
    }
    accum.m_linVelA.addMul(linear, linImpA);
    if (!STATIC_B)
    {
        accum.m_linVelB.subMul(linear, linImpB);
    }
    accum.m_angVelA.addMul(angJacA, impA);
    if (!STATIC_B)
    {
        accum.m_angVelB.addMul(angJacB, impB);
    }
    accum.m_iterSumImpulses.add(impulse);
}

// src: PC_PDB_2019 (StreamContactSolver::solveNormal, 0x1416cd7d0)
template <bool STATIC_B, bool BRANCHING, bool CLIP, bool CONVERGE>
__forceinline void solveNormal(const hknpStreamContactJacobian* header, const JacAngular* aj, int pi,
    VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
{
    hkSimdFloat32 dv;
    dv = calcNormalVelDiff<STATIC_B>(header, aj, accum);
    if (CONVERGE)
    {
        converge.update(dv);
    }

    // Nothing to do while the point separates and holds no impulse.
    hkSimdFloat32 checkdv;
    checkdv.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi));
    checkdv.setMax(checkdv, dv);
    if (BRANCHING && checkdv.isLessEqualZero())
    {
        return;
    }

    hkSimdFloat32 impulse = aj->getEffMass() * dv;
    clipAndStoreImpulse<CLIP>(clipper, impulse, state->normalImpulse(pi));
    applyImpulseBroadscast<STATIC_B>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
}

// src: PC_PDB_2019 (StreamContactSolver::solveNormals, 0x1416ce060)
template <bool STATIC_B, bool CONTIG, bool BRANCHING, bool CLIP, bool CONVERGE>
__forceinline void solveNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum,
    ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
{
    const JacAngular* aj = CONTIG ? reinterpret_cast<const JacAngular*>(header + 1) : reader.access<JacAngular>();
    for (int pi = 0; pi < header->m_numPoints; pi++, aj = CONTIG ? aj + 1 : reader.advanceAndAccessNext<JacAngular>())
    {
        solveNormal<STATIC_B, BRANCHING, CLIP, CONVERGE>(header, aj, pi, accum, clipper, state, converge, stats);
    }
}

// How much an impulse at the first point of a pair changes the velocity at the second point.
// src: PC_PDB_2019 (StreamContactSolver::calcPairDependency, 0x1416bedd0)
template <bool STATIC_B>
__forceinline hkSimdFloat32 calcPairDependency(const hkVector4f& angJac0A, const hkVector4f& angJac0B,
    const hkVector4f& angJac1A, const hkVector4f& angJac1B, const hkVector4f& invMassA, const hkVector4f& invMassB)
{
    hkVector4f va;
    va.setMul(angJac0A, angJac1A);
    va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    hkVector4f vb;
    if (!STATIC_B)
    {
        vb.setMul(angJac0B, angJac1B);
        vb.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    hkSimdFloat32 dependency = va.dot<4>(invMassA);
    hkSimdFloat32 dependencyB;
    if (!STATIC_B)
    {
        dependencyB = va.dot<4>(invMassA);
    }
    if (!STATIC_B)
    {
        dependency.add(dependencyB);
    }
    return dependency;
}

// src: PC_PDB_2019 (StreamContactSolver::solvePairNormal, 0x1416ceb00)
template <bool STATIC_B, bool BRANCHING, bool CLIP, bool CONVERGE>
__forceinline void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi,
    VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
{
    hkSimdFloat32 dv0 = calcNormalVelDiff<STATIC_B>(header, aj0, accum);
    if (CONVERGE)
    {
        converge.update(dv0);
    }
    hkSimdFloat32 dv1;
    dv1 = calcNormalVelDiff<STATIC_B>(header, aj0 + 1, accum);
    if (CONVERGE)
    {
        converge.update(dv1);
    }

    hkSimdFloat32 impulse0 = aj0->getEffMass() * dv0;
    clipAndStoreImpulse<CLIP>(clipper, impulse0, state->normalImpulse(pi));
    applyImpulseBroadscast<STATIC_B>(impulse0, header->m_normal, aj0->m_angular[0], aj0->m_angular[1], accum);

    // The first impulse already changed the velocity at the second point.
    hkSimdFloat32 dependency;
    dependency = calcPairDependency<STATIC_B>(aj0->m_angular[0], aj0->m_angular[1], aj0[1].m_angular[0], aj0[1].m_angular[1],
        accum.m_invMassA, accum.m_invMassB);
    dv1.subMul(dependency, impulse0);

    hkSimdFloat32 checkdv1;
    checkdv1.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi + 1));
    checkdv1.setMax(checkdv1, dv1);
    if (BRANCHING && checkdv1.isLessEqualZero())
    {
        return;
    }

    hkSimdFloat32 impulse1 = aj0[1].getEffMass() * dv1;
    clipAndStoreImpulse<CLIP>(clipper, impulse1, state->normalImpulse(pi + 1));
    applyImpulseBroadscast<STATIC_B>(impulse1, header->m_normal, aj0[1].m_angular[0], aj0[1].m_angular[1], accum);
}

// Solves the contact points two by two.
// src: PC_PDB_2019 (StreamContactSolver::solvePairNormals, 0x1416cfde0)
template <bool STATIC_B, bool BRANCHING, bool CLIP, bool CONVERGE>
__forceinline void solvePairNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum,
    ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
{
    const JacAngular* aj0 = reinterpret_cast<const JacAngular*>(header + 1);
    for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
    {
        solvePairNormal<STATIC_B, BRANCHING, CLIP, CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
    }
}

// src: PC_PDB_2019 (StreamContactSolver::solveContactNormals, 0x1416cc780)
template <bool CONTIG, bool STATIC_B, bool PAIR, bool BRANCHING, bool CLIP, bool CONVERGE>
__forceinline void solveContactNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh, VelocityAccumulator& accum,
    ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
{
    if (PAIR)
    {
        solvePairNormals<STATIC_B, BRANCHING, CLIP, CONVERGE>(reader, jh, accum, clipper, state, converge, stats);
    }
    else
    {
        solveNormals<STATIC_B, CONTIG, BRANCHING, CLIP, CONVERGE>(reader, jh, accum, clipper, state, converge, stats);
    }
}

// Repeats the normals until no point changes its velocity much any more.
// src: PC_PDB_2019 (StreamContactSolver::solveContactNormalsConverge, 0x1416cd1c0)
template <bool CONTIG, bool STATIC_B, bool PAIR, bool BRANCHING, bool CLIP>
__forceinline void solveContactNormalsConverge(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh,
    VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
{
    converge.reset();
    int z = 0;
    do
    {
        solveContactNormals<CONTIG, STATIC_B, PAIR, BRANCHING, CLIP, true>(reader, jh, accum, clipper, state, converge, stats);
    } while (++z < 16 && converge.maxDv >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
}

// Velocity along a linear direction that is still missing.
// src: PC_PDB_2019 (StreamContactSolver::getLinProjVel, 0x1416c8be0)
template <bool STATIC_B>
__forceinline hkSimdFloat32 getLinProjVel(const hknpSolverStep& step, const hkp1Lin2AngJacobian& jac,
    const hkVector4f& velAminusB, const hkVector4f& angVelA, const hkVector4f& angVelB, const hkSimdFloat32& rhs)
{
    hkVector4f a;
    a.setMul(jac.m_angular[0], angVelA);
    hkVector4f b; if (!STATIC_B) { b.setMul(jac.m_angular[1], angVelB); }
    hkVector4f c;
    c.setMul(jac.m_linear0, velAminusB);
    if (!STATIC_B)
    {
        a.add(b);
    }
    a.add(c);
    hkSimdFloat32 vel = a.horizontalAdd<3>();
    return rhs - vel;
}

// Angular velocity around a direction that is still missing.
// src: PC_PDB_2019 (StreamContactSolver::getAngProjVel, 0x1416c8b20)
template <bool STATIC_B>
__forceinline hkSimdFloat32 getAngProjVel(const hknpSolverStep& step, const hkp2AngJacobian& jac,
    const hkVector4f& angVelA, const hkVector4f& angVelB, const hkSimdFloat32& rhs)
{
    hkVector4f a;
    a.setMul(jac.m_angular[0], angVelA);
    hkVector4f b; if (!STATIC_B) { b.setMul(jac.m_angular[1], angVelB); }
    if (!STATIC_B)
    {
        a.add(b);
    }
    hkSimdFloat32 vel = a.horizontalAdd<3>();
    return rhs - vel;
}

// src: PC_PDB_2019 (StreamContactSolver::applyImpulse, 0x1416bf210)
template <bool STATIC_B>
__forceinline void applyImpulse(const hkSimdFloat32& impulse, const hkVector4f& linJac, const hkVector4f* angularJac,
    hkVector4f& linVelA, hkVector4f& angVelA, const hkVector4f& invMassA,
    hkVector4f& linVelB, hkVector4f& angVelB, const hkVector4f& invMassB)
{
    hkVector4f linfA, linfB, angfA, angfB;
    linfA.setMul(linJac, invMassA.getW());
    if (!STATIC_B)
    {
        linfB.setMul(linJac, invMassB.getW());
    }
    angfA.setMul(angularJac[0], invMassA);
    if (!STATIC_B)
    {
        angfB.setMul(angularJac[1], invMassB);
    }
    linVelA.addMul(linfA, impulse);
    if (!STATIC_B)
    {
        linVelB.subMul(linfB, impulse);
    }
    angVelA.addMul(angfA, impulse);
    if (!STATIC_B)
    {
        angVelB.addMul(angfB, impulse);
    }
}

// src: PC_PDB_2019 (StreamContactSolver::applyAngularImpulse, 0x1416bf1c0)
template <bool STATIC_B>
__forceinline void applyAngularImpulse(const hkSimdFloat32& impulse, const hkVector4f* angularJac,
    hkVector4f& angVelA, const hkVector4f& invMassA, hkVector4f& angVelB, const hkVector4f& invMassB)
{
    hkVector4f angfA, angfB;
    angfA.setMul(angularJac[0], invMassA);
    if (!STATIC_B)
    {
        angfB.setMul(angularJac[1], invMassB);
    }
    angVelA.addMul(angfA, impulse);
    if (!STATIC_B)
    {
        angVelB.addMul(angfB, impulse);
    }
}

// Missing velocities along both tangents and around the normal.
// src: PC_PDB_2019 (StreamContactSolver::calc3dFrictionVelDiffs, 0x1416c75a0)
template <bool STATIC_B>
__forceinline void calc3dFrictionVelDiffs(const hknpSolverStep& step, const hknpStreamContactJacobian* jh,
    const Jac3dFriction* jf, VelocityAccumulator& accum, hkSimdFloat32& dv0, hkSimdFloat32& dv1, hkSimdFloat32& dva)
{
    hkVector4f velAminusB;
    if (STATIC_B)
    {
        velAminusB = accum.m_linVelA;
    }
    else
    {
        velAminusB.setSub(accum.m_linVelA, accum.m_linVelB);
    }
    if (jh->m_modTypes & MODIFIER_SURFACEVEL)
    {
        const hkVector4f& drhs = getJacModSurfaceVel(getJacModHdr(jh))->m_deltaRhs;
        hkSimdFloat32 rhs0;
        rhs0.setAddMul(jf->m_jacDir0.getRhsSr(), el0(drhs), step.m_intregratePositionFactor);
        dv0 = getLinProjVel<STATIC_B>(step, jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs0);
        hkSimdFloat32 rhs1;
        rhs1.setAddMul(jf->m_jacDir1.getRhsSr(), el1(drhs), step.m_intregratePositionFactor);
        dv1 = getLinProjVel<STATIC_B>(step, jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs1);
        hkSimdFloat32 rhsa;
        rhsa.setAddMul(jf->m_jacAng.getRhsSr(), el2(drhs), step.m_intregratePositionFactor);
        dva = getAngProjVel<STATIC_B>(step, jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, rhsa);
    }
    else
    {
        dv0 = getLinProjVel<STATIC_B>(step, jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir0.getRhsSr());
        dv1 = getLinProjVel<STATIC_B>(step, jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir1.getRhsSr());
        dva = getAngProjVel<STATIC_B>(step, jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, jf->m_jacAng.getRhsSr());
    }
}

// Solves both tangent directions and the twist together, and shares the friction limit between sliding and twisting.
// src: PC_PDB_2019 (StreamContactSolver::solve3dFrictionOrig, 0x1416c9ab0)
template <bool STATIC_B>
__forceinline void solve3dFrictionOrig(const hknpSolverStep& step, const hknpStreamContactJacobian* jh,
    const Jac3dFriction* jf, const hkSimdFloat32& maxImpulse, VelocityAccumulator& accum, SolveStateHdr* state)
{
    hkSimdFloat32 dv0, dv1, dva;
    calc3dFrictionVelDiffs<STATIC_B>(step, jh, jf, accum, dv0, dv1, dva);
    hkSimdFloat32 angularImp = jf->m_jacAng.getEffMassSr() * dva;

    hkSimdFloat32 invJac01;
    invJac01.load<1>(&jf->m_invJac01);
    hkSimdFloat32 imp0 = jf->m_jacDir0.getUserValueSr() * dv0 + invJac01 * dv1;
    hkSimdFloat32 imp1 = jf->m_jacDir1.getUserValueSr() * dv1 + invJac01 * dv0;

    hkSimdFloat32 maxSquared = maxImpulse * maxImpulse;
    hkSimdFloat32 impSquared = imp0 * imp0 + imp1 * imp1 + angularImp * angularImp;
    if (impSquared.isGreater(maxSquared))
    {
        if (maxSquared.isEqualZero())
        {
            state->frictionFraction = 0.0f;
            return;
        }

        // The faster the contact twists, the more of the limit goes to the twist.
        hkSimdFloat32 relLinFrictionImportance;
        {
            hkSimdFloat32 frictionRadius;
            frictionRadius.load<1>(&jf->m_contactRadius);
            hkSimdFloat32 angVel = frictionRadius * dva;
            hkSimdFloat32 linVelSqr = dv0 * dv0 + dv1 * dv1;
            hkSimdFloat32 angVelSqr = angVel * angVel;
            linVelSqr.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linVelSqr, angVelSqr);
            relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            relLinFrictionImportance.setMax(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
        }

        hkSimdFloat32 linFrictionMultiplier;
        hkSimdFloat32 angFrictionMultiplier;
        {
            hkSimdFloat32 sumSqrLinFrictionImpulses = imp0 * imp0 + imp1 * imp1;
            hkSimdFloat32 invLinFrictionImpulse;
            invLinFrictionImpulse = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
            hkSimdFloat32 relAngFrictionImportance = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance;
            relAngFrictionImportance.setMax(relAngFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
            hkSimdFloat32 maxLinFriction;
            maxLinFriction.setMul(maxImpulse, relLinFrictionImportance);
            hkSimdFloat32 maxAngFriction;
            maxAngFriction.setMul(maxImpulse, relAngFrictionImportance);
            linFrictionMultiplier.setMul(maxLinFriction, invLinFrictionImpulse);
            linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linFrictionMultiplier);
            // Q14: starts as a copy, then takes the absolute value; setAbs(angularImp) into an empty local moves one load (2 rows differ).
            hkSimdFloat32 angFrictionImpulse = angularImp;
            angFrictionImpulse.setAbs(angFrictionImpulse);
            angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
            angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);
        }

        {
            imp0 = imp0 * linFrictionMultiplier;
            imp1 = imp1 * linFrictionMultiplier;
            angularImp = angularImp * angFrictionMultiplier;
        }

        if (step.isLastIteration())
        {
            hkSimdFloat32 minMultiplier, maxMultiplier, multiplier;
            minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
            minMultiplier.mul(hkSimdFloat32::getConstant<HK_QUADREAL_15>());
            maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
            multiplier.setMin(minMultiplier, maxMultiplier);
            multiplier.store<1>(&state->frictionFraction);
        }
    }
    else
    {
        state->frictionFraction = 1.0f;
    }

    hkSimdFloat32 contactRadius;
    contactRadius.load<1>(&jf->m_contactRadius);
    applyImpulse<STATIC_B>(imp0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular,
        accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
    applyImpulse<STATIC_B>(imp1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular,
        accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
    angularImp.mul(contactRadius);
    applyAngularImpulse<STATIC_B>(angularImp, jf->m_jacAng.m_angular,
        accum.m_angVelA, accum.m_invMassA, accum.m_angVelB, accum.m_invMassB);
}

// src: PC_PDB_2019 (StreamContactSolver::solve3dFriction, 0x1416c9110)
template <bool STATIC_B>
__forceinline void solve3dFriction(const hknpSolverStep& step, const hknpStreamContactJacobian* jh,
    const Jac3dFriction* jf, VelocityAccumulator& accum, SolveStateHdr* state)
{
    hkSimdFloat32 maxImpulse;
    if (jh->m_frictionType == JH_FRICTION_3D_ITER)
    {
        hkSimdFloat32 iterFrict;
        iterFrict.load<1>(&jf->m_iterativeFriction);
        maxImpulse.setMul(iterFrict, accum.m_iterSumImpulses);
    }
    else
    {
        maxImpulse.load<1>(&jf->m_maxImpulse);
    }
    solve3dFrictionOrig<STATIC_B>(step, jh, jf, maxImpulse, accum, state);
}

// src: PC_PDB_2019 (StreamContactSolver::solveContact, 0x1416ca400)
template <bool CONTIG, bool STATIC_B, bool PAIR, bool BRANCHING, bool CLIP>
__forceinline void solveContact(const hknpSolverStep& step, hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header,
    hknpSolverVelocity* sv[], ImpulseClipper& clipper, SolveStateHdr* state, Stats& stats)
{
    clipper.init<CLIP>(header);
    hknpStreamContactJacobian hdr_;
    const hknpStreamContactJacobian* jh = header;
    if (!CONTIG)
    {
        hdr_ = *header;
        reader.advanceAndAccessNext<hknpStreamContactJacobian>();
        jh = &hdr_;
    }
    VelocityAccumulator accum;
    accum.read<STATIC_B>(jh, sv);
    modify(jh, &accum);

    ConvergeState converge;
    solveContactNormals<CONTIG, STATIC_B, PAIR, BRANCHING, CLIP, false>(reader, jh, accum, clipper, state, converge, stats);
    const int frictionType = jh->m_frictionType;  // Q14: named; read in the test, 73 rows differ.
    if (frictionType != JH_NO_FRICTION)
    {
        const int offset = sizeoOfUpToFriction(header);  // Q14: named; written in the call, 73 rows differ.
        const Jac3dFriction* friction = CONTIG
            ? byteOffset<Jac3dFriction>(header, offset) : reader.access<Jac3dFriction>();
        solve3dFriction<STATIC_B>(step, jh, friction, accum, state);
        if (!CONTIG)
        {
            reader.advanceAndAccessNext<Jac3dFriction>();
        }
    }
    if (jh->m_flags & JH_CONVERGE)
    {
        solveContactNormalsConverge<CONTIG, STATIC_B, PAIR, BRANCHING, CLIP>(reader, jh, accum, clipper, state, converge, stats);
    }
    if (!CONTIG && jh->m_modTypes)
    {
        reader.advanceAndAccessNext<JacModHdr>(sizeoOfJacModData(jh));
    }
    accum.write<STATIC_B>();
    if (CONTIG)
    {
        reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeOf(jh));
    }
}

// Moves the reader past one contact without solving it.
// src: PC_PDB_2019 (StreamContactSolver::skipContact, 0x1416d6360)
__forceinline void skipContact(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, Stats& stats)
{
    const bool pathContig = (header->m_type & JH_NOT_CONTIG) == 0;
    hknpStreamContactJacobian hdr_;
    if (!pathContig)
    {
        hdr_ = *header;
        reader.advanceAndAccessNext<hknpStreamContactJacobian>();
    }
    const hknpStreamContactJacobian* jh = pathContig ? header : &hdr_;
    for (int i = 0; i < header->m_numPoints; i++)
    {
        if (!pathContig)
        {
            reader.advanceAndAccessNext<JacAngular>();
        }
    }
    if (jh->m_frictionType != JH_NO_FRICTION)
    {
        if (!pathContig)
        {
            reader.advanceAndAccessNext<Jac3dFriction>();
        }
    }
    if (!pathContig)
    {
        if (jh->m_modTypes)
        {
            reader.advanceAndAccessNext<JacModHdr>(sizeoOfJacModData(jh));
        }
    }
    else
    {
        reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeOf(jh));
    }
}

// src: PDB 1.10.155 (hknpModifierManager::isFunctionRegistered; the shared class has no members)
__forceinline unsigned int isFunctionRegistered(const hknpModifierManager* modifierManager, hknpSolverModifier::FunctionType functionType, hkFlags<void,int> filter)
{
    const hknpModifierManager::ModifierEntries& entries = modifierManager->m_modifiersPerFunction[functionType];
    return entries.m_allEnablingFlags & filter.get();
}

// src: PDB 1.10.155 (hknpSimulationThreadContext::execCommand; the shared class has no members)
__forceinline void execCommand(const hknpSimulationThreadContext& tc, const hkCommand& command)
{
    tc.m_commandWriter->exec(command);
}

// src: PC_PDB_2019 0x1416d4a70
__forceinline void firePostSolveModifiers(
    const hknpSimulationThreadContext& tc,
    const hknpStreamContactJacobian* jh,
    const hknpStreamContactJacobian* jhInMainMemory,
    const ImpulseClipper& clipper,
    const SolveStateHdr* state)
{
    if (jh->m_modTypes >= MODIFIER_FUNC_BEGIN)
    {
        const hknpStreamContactSolverTypes::JacModHdr* jmh = getJacModHdr(jh);

        hknpSolverModifier::ContactSolverCallbackInput callbackInput;
        callbackInput.m_contactJacobian = (const hknpContactJacobian*)jh;
        callbackInput.m_contactJacobianInMainMemory = (const hknpContactJacobian*)jhInMainMemory;
        callbackInput.m_collisionCache = jh->m_manifoldCache;
        callbackInput.m_manifoldIndex = 0;

        callbackInput.m_wasImpulseClipped = clipper.wasClipped;

        if ((jh->m_modTypes & MODIFIER_FUNC_CLIPPED) && clipper.wasClipped)
        {
            if (isFunctionRegistered(tc.m_modifierManager, hknpSolverModifier::FUNCTION_POST_CONTACT_IMPULSE_CLIPPED, jmh->m_bodyFlags))
            {
                const hknpModifierManager::ModifierEntries& modifiersPerFunction = tc.m_modifierManager->m_modifiersPerFunction[hknpSolverModifier::FUNCTION_POST_CONTACT_IMPULSE_CLIPPED];
                int uniqueIterator = 0;
                do
                {
                    if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.get() & jmh->m_bodyFlags)
                    {
                        hknpSolverModifier* modifier = (hknpSolverModifier*)modifiersPerFunction.m_entries[uniqueIterator].m_modifier;
                        modifier->postContactImpulseClipped(tc, callbackInput, clipper.sumUnclipped, clipper.sumClipped);
                    }
                    uniqueIterator++;
                } while (uniqueIterator < modifiersPerFunction.m_numModifiers);
            }
        }

        if ((jh->m_modTypes & MODIFIER_FUNC_TOI) && jh->m_manifoldType == hknpManifoldBase::TYPE_TOI && clipper.wasClipped)
        {
            hknpMotionWeldTOICommand event(jh->m_bodyA, jh->m_bodyB);
            event.initialize(callbackInput);
            event.m_contactSolverType = hknpContactSolverType::STREAM;
            execCommand(tc, event);
        }

        if (jh->m_modTypes & MODIFIER_FUNC_POSTSOLVE)
        {
            if (isFunctionRegistered(tc.m_modifierManager, hknpSolverModifier::FUNCTION_POST_CONTACT_SOLVE, jmh->m_bodyFlags))
            {
                hkVector4f contactImpulses;
                contactImpulses.setZero();
                switch (jh->m_numPoints)
                {
                case 0: break;
                case 1: contactImpulses.load<1, HK_IO_NATIVE_ALIGNED>(&state->firstNormalImpulse); break;
                case 2: contactImpulses.load<2, HK_IO_NATIVE_ALIGNED>(&state->firstNormalImpulse); break;
                case 3: contactImpulses.load<3, HK_IO_NATIVE_ALIGNED>(&state->firstNormalImpulse); break;
                default: contactImpulses.load<4, HK_IO_NATIVE_ALIGNED>(&state->firstNormalImpulse); break;
                }

                const hknpModifierManager::ModifierEntries& modifiersPerFunction = tc.m_modifierManager->m_modifiersPerFunction[hknpSolverModifier::FUNCTION_POST_CONTACT_SOLVE];
                int uniqueIterator = 0;
                do
                {
                    if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.get() & jmh->m_bodyFlags)
                    {
                        hknpSolverModifier* modifier = (hknpSolverModifier*)modifiersPerFunction.m_entries[uniqueIterator].m_modifier;
                        modifier->postContactSolve(tc, callbackInput, contactImpulses, state->frictionFraction);
                    }
                    uniqueIterator++;
                } while (uniqueIterator < modifiersPerFunction.m_numModifiers);
            }
        }
    }
}

// True when a contact of this manifold type is solved in this iteration: normal ones always, the others in the last one only.
// Q14: the helper and its name are ours; with the test written in the if, 95 rows differ.
__forceinline bool isManifoldEnabled(const hknpSolverStep& step, const hknpStreamContactJacobian* jac)
{
    return jac->m_manifoldType != hknpManifoldBase::TYPE_DISABLED
        && (jac->m_manifoldType == hknpManifoldBase::TYPE_NORMAL || step.isLastIteration());
}

// Solves every contact Jacobian of the reader once and updates the solver velocities.
// src: PC_PDB_2019 0x1416d6580
__forceinline void solveContacts(const hknpSimulationThreadContext& tc, const hknpSolverStep& step, hknpCsUint8Reader& reader,
    hkBlockStream<unsigned char>::Modifier& stateModifier, hknpSolverVelocity** const sv, Stats& stats,
    const hknpIdxRange& motionEntryA, const hknpIdxRange& motionEntryB)
{
    const hknpStreamContactJacobian* jac = reader.access<hknpStreamContactJacobian>();
    SolveStateHdr* state = reinterpret_cast<SolveStateHdr*>(stateModifier.access());
    ImpulseClipper clipper;
    do
    {
        hknpManifoldCollisionCache* cache = jac->m_manifoldCache;

        // A solver state never crosses a block border.
        if (stateModifier.getBlockBytesLeft() < sizeOfSolveState(jac->m_numPoints))
        {
            state = stateModifier.batchAdvanceAndAccessNext<SolveStateHdr>(
                stateModifier.getBlockBytesLeft() / static_cast<int>(sizeof(hkUint32)), sizeof(hkUint32));
        }
        if (step.isFirstIteration())
        {
            state->init(jac->m_numPoints);
        }

        if (isManifoldEnabled(step, jac))
        {
            enum { DftPathBranching = 1 };
            switch (jac->m_type)
            {
                case 0: solveContact<true, false, false, DftPathBranching, true>(step, reader, jac, sv, clipper, state, stats); break;
                case JH_DYNAMIC_STATIC: solveContact<true, true, false, DftPathBranching, true>(step, reader, jac, sv, clipper, state, stats); break;
                case 2: __debugbreak(); break;
                case 3: __debugbreak(); break;
                case 4: __debugbreak(); break;
                case 5: __debugbreak(); break;
                case JH_PURE: solveContact<true, false, false, DftPathBranching, false>(step, reader, jac, sv, clipper, state, stats); break;
                case JH_PURE | JH_DYNAMIC_STATIC: solveContact<true, true, false, DftPathBranching, false>(step, reader, jac, sv, clipper, state, stats); break;
                case 10: __debugbreak(); break;
                case 11: __debugbreak(); break;
                case 12: __debugbreak(); break;
                case 13: __debugbreak(); break;
                default: __debugbreak(); break;
            }
        }
        else
        {
            skipContact(reader, jac, stats);
        }

        if (step.isLastIteration() && jac->m_manifoldType != hknpManifoldBase::TYPE_DISABLED)
        {
            firePostSolveModifiers(tc, jac, reader.spuToPpu(jac), clipper, state);
            if (cache)
            {
                state->write<true>(cache, jac->m_numPoints);
            }
        }

        state = stateModifier.batchAdvanceAndAccessNext<SolveStateHdr>(
            sizeOfSolveState(jac->m_numPoints) / static_cast<int>(sizeof(hkUint32)), sizeof(hkUint32));
        jac = reader.access<hknpStreamContactJacobian>();
    } while (jac);
}

// src: PC_PDB_2019 0x1416d90f0
void solveJacRanges(const hknpSimulationThreadContext& tc, const hknpSolverStepInfo& stepInfo, const hknpSolverStep& solverStep,
    const hknpCsContactJacRange* jacRange, hknpSolverVelocity* solverVelA, hknpSolverVelocity* solverVelB,
    const hknpIdxRange& motionEntryA, const hknpIdxRange& motionEntryB)
{
    Stats stats;
    hknpCsUint8Reader reader;
    reader.initSpu(0, 2, "jacobian reader");
    reader.setToRange(jacRange);
    hknpSolverVelocity* sv[2] = { solverVelA, solverVelB };
    hkBlockStream<unsigned char>::Modifier stateModifier;
    stateModifier.initSpu(1, 1, "solver state modifier");
    stateModifier.setToRange(&jacRange->m_tempsRange);
    solveContacts(tc, solverStep, reader, stateModifier, sv, stats, motionEntryA, motionEntryB);
    stateModifier.exitSpu();
    reader.exitSpu();
}
}
