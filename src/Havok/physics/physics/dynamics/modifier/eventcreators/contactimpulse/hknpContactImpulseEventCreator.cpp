// Functions of Havok/physics/physics/dynamics/modifier/eventcreators/contactimpulse/hknpContactImpulseEventCreator in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstddef>
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdBaseDiscriminant.h"

// @f4 0x14177e5f0  Havok/physics/physics/dynamics/modifier/eventcreators/contactimpulse/hknpContactImpulseEventCreator.cpp:115
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpContactImpulseEventCreator_manifoldDestroyedCallback {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x14177e5f0 (symbol map: hknpContactImpulseEventCreator::manifoldDestroyedCallback; the command
//      writer at hknpSimulationThreadContext+0x3a0 is an hkBlockStreamCommandWriter, whose exec(const hkCommand&) is
//      vtable slot 0x20; the event is a 0x40-byte hkCommand of primary type 3 (physics events), sub type 3, laid out
//      as in the sibling postContactSolve 0x14177e690)

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;


class LocalHkCommand
{
public:
    LocalHkCommand(hkUint8 primaryType, hkUint16 secondaryType, int sizeInBytes)
    {
        m_sizePaddedTo16 = hkUint16(sizeInBytes);
        m_filterBits = 0;
        m_primaryType = primaryType;
        m_secondaryType = secondaryType;
    }

    hkUint16 m_sizePaddedTo16;   // 00
    hkUint8 m_filterBits;        // 02
    hkUint8 m_primaryType;       // 03
    hkUint16 m_secondaryType;    // 04
};

struct hknpBinaryBodyEvent : public LocalHkCommand
{
    hknpBinaryBodyEvent(hkUint16 type, int sizeInBytes, hknpBodyId idA, hknpBodyId idB)
        : LocalHkCommand(3, type, sizeInBytes)
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }

    hknpBodyId m_bodyIds[2];   // 08
};

struct hknpManifoldCollisionCache;

struct hknpContactImpulseEvent : public hknpBinaryBodyEvent
{
    enum Status
    {
        STATUS_NONE = 0,
        STATUS_STARTED = 1,
        STATUS_FINISHED = 2,
        STATUS_CONTINUED = 3
    };

    hknpContactImpulseEvent(hknpBodyId idA, hknpBodyId idB)
        : hknpBinaryBodyEvent(3, sizeof(hknpContactImpulseEvent), idA, idB)
    {
    }

    hknpManifoldCollisionCache* m_manifoldCache;   // 10
    hkUint8 m_manifoldIndex;                       // 18
    hkUint8 m_solverStep;                          // 19
    hkUint8 unk1a[6];                              // 1a
    hkUint8 m_status;                              // 20
    hkUint8 unk21[3];                              // 21
    hkReal m_frictionImpulse;                      // 24
    hkUint8 unk28[8];                              // 28
    hkVector4 m_contactImpulses;                   // 30
};

class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    virtual void exec(const LocalHkCommand& command);   // 20
};

class hknpSimulationThreadContext
{
public:
    uint8_t unk000[0x40];
    int m_solverStep;                                // 40
    uint8_t unk044[0x3a0 - 0x44];
    hkBlockStreamCommandWriter* m_commandWriter;     // 3a0
};




struct hknpManifoldCollisionCache
{
    enum ImpulseEventFlags
    {
        IMPULSE_EVENT_ENABLED = 1 << 0,
        IMPULSE_EVENT_STARTED = 1 << 1,
        IMPULSE_EVENT_REPORT_FINISHED = 1 << 2
    };

    uint8_t unk00[0x23];
    hkUint8 m_impulseEventFlags;   // 23
};


// src: RTTI
class hknpContactImpulseEventCreator
{
public:
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext& tl,
                                           const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA,
                                           const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* __restrict cache,
                                           hknpCollisionCacheDestructReason::Enum reason);
};

void hknpContactImpulseEventCreator::manifoldDestroyedCallback(const hknpSimulationThreadContext& tl,
                                                               const hknpModifierSharedData& sharedData,
                                                               const hknpCdBodyBase& cdBodyA,
                                                               const hknpCdBodyBase& cdBodyB,
                                                               hknpManifoldCollisionCache* __restrict cache,
                                                               hknpCollisionCacheDestructReason::Enum reason)
{
    const int flags = hknpManifoldCollisionCache::IMPULSE_EVENT_ENABLED |
                      hknpManifoldCollisionCache::IMPULSE_EVENT_REPORT_FINISHED;
    if ((cache->m_impulseEventFlags & flags) == flags) {
        hknpContactImpulseEvent event(cdBodyA.m_body->m_id, cdBodyB.m_body->m_id);
        event.m_manifoldCache = 0;
        event.m_manifoldIndex = 0;
        event.m_solverStep = hkUint8(tl.m_solverStep);
        event.m_status = hknpContactImpulseEvent::STATUS_FINISHED;
        event.m_frictionImpulse = 0.0f;
        event.m_contactImpulses = hkVector4::getConstant<HK_QUADREAL_0>();
        tl.m_commandWriter->exec(event);
    }
}
}   // namespace ns_hknpContactImpulseEventCreator_manifoldDestroyedCallback
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14177e690  Havok/physics/physics/dynamics/modifier/eventcreators/contactimpulse/hknpContactImpulseEventCreator.cpp:24
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpContactImpulseEventCreator_postContactSolve {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hknpContactJacobian;

namespace hknpContactSolverType
{
    enum Enum { };
}

int hknpContactJacobianUtil_getNumContactPoints(hknpContactSolverType::Enum type, const hknpContactJacobian* jac);
hknpBodyId hknpContactJacobianUtil_getBodyIdA(hknpContactSolverType::Enum type, const hknpContactJacobian* jac);
hknpBodyId hknpContactJacobianUtil_getBodyIdB(hknpContactSolverType::Enum type, const hknpContactJacobian* jac);
int hknpContactJacobianUtil_getManifoldType(hknpContactSolverType::Enum type, const hknpContactJacobian* jac);

struct hkCommand
{
    hkCommand(hkUint8 primaryType, hkUint16 secondaryType, int sizeInBytes)
        : m_sizePaddedTo16(hkUint16(sizeInBytes)), m_filterBits(0), m_primaryType(primaryType),
          m_secondaryType(secondaryType)
    {
    }
    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits;
    hkUint8 m_primaryType;
    hkUint16 m_secondaryType;
};

struct hkSecondaryCommandDispatcher
{
    virtual ~hkSecondaryCommandDispatcher();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void exec(const hkCommand& command);
};

struct hknpManifoldCollisionCache
{
    char pad0[0x23];
    hkUint8 m_bodyAndMaterialFlags;
};

class hknpSimulationThreadContext
{
public:
    char pad0[0x40];
    hknpContactSolverType::Enum m_contactSolverType;
    char pad44[0x3a0 - 0x44];
    hkSecondaryCommandDispatcher* m_commandDispatcher;

    void execCommand(const hkCommand& command) const { m_commandDispatcher->exec(command); }
};

struct hknpContactJacobianInfo
{
    const hknpContactJacobian* m_contactJacobian;
    hkUint8 m_manifoldIndex;
    hkUint8 m_contactSolverType;
};

struct hknpContactImpulseEvent : public hkCommand
{
    enum Status { STATUS_STARTED = 1, STATUS_FINISHED = 2, STATUS_CONTINUED = 3, STATUS_NONE = 4 };

    hknpContactImpulseEvent(hknpBodyId idA, hknpBodyId idB)
        : hkCommand(3, 3, sizeof(hknpContactImpulseEvent))
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }
    hknpBodyId m_bodyIds[2];
    hknpContactJacobianInfo m_jacobianInfo;
    hkUint8 m_status;
    float m_frictionFactor;
    hkVector4f m_contactImpulses;
};

class hknpModifier
{
public:
    struct ContactSolverCallbackInput
    {
        const hknpContactJacobian* m_contactJacobian;
        const hknpContactJacobian* m_contactJacobianInMainMemory;
        hknpManifoldCollisionCache* m_collisionCache;
        int m_manifoldIndex;
        hkUint32 m_wasImpulseClipped;
    };
    virtual ~hknpModifier() {}
};

class hknpContactImpulseEventCreator : public hknpModifier
{
public:
    virtual void postContactSolve(const hknpSimulationThreadContext& tl, const ContactSolverCallbackInput& input,
        const hkVector4f& contactImpulses, float frictionFactor);
};

// src: PC_PDB_2019 0x14177e690
void hknpContactImpulseEventCreator::postContactSolve(const hknpSimulationThreadContext& tl,
    const ContactSolverCallbackInput& input, const hkVector4f& contactImpulses, float frictionFactor)
{
    hknpManifoldCollisionCache* cache = input.m_collisionCache;
    const int numPoints = hknpContactJacobianUtil_getNumContactPoints(tl.m_contactSolverType, input.m_contactJacobian);
    hknpBodyId bodyIdA = hknpContactJacobianUtil_getBodyIdA(tl.m_contactSolverType, input.m_contactJacobian);
    hknpBodyId bodyIdB = hknpContactJacobianUtil_getBodyIdB(tl.m_contactSolverType, input.m_contactJacobian);
    if (hknpContactJacobianUtil_getManifoldType(tl.m_contactSolverType, input.m_contactJacobian) == 0)
    {
        const hkVector4f impulses = contactImpulses;
        const int isImpulseApplied = impulses.greaterZero().anyIsSet(hkVector4fComparison::Mask((1 << numPoints) - 1)) ? 1 : 0;

        if (cache)
        {
            const int wasImpulseApplied = cache->m_bodyAndMaterialFlags & 1;
            if (isImpulseApplied)
            {
                cache->m_bodyAndMaterialFlags |= 1;
            }
            else
            {
                cache->m_bodyAndMaterialFlags &= ~1;
            }

            const int status = (wasImpulseApplied << 1) | isImpulseApplied;
            if (status == 0)
            {
                return;
            }
            if (status == hknpContactImpulseEvent::STATUS_CONTINUED)
            {
                if (!(cache->m_bodyAndMaterialFlags & 2))
                {
                    return;
                }
            }
            else if (status == hknpContactImpulseEvent::STATUS_FINISHED)
            {
                if (!(cache->m_bodyAndMaterialFlags & 4))
                {
                    return;
                }
            }
            else if (status == hknpContactImpulseEvent::STATUS_STARTED)
            {
                cache->m_bodyAndMaterialFlags &= ~6;
            }

            hknpContactImpulseEvent event(bodyIdA, bodyIdB);
            event.m_status = hkUint8(status);
            event.m_contactImpulses = impulses;
            event.m_frictionFactor = frictionFactor;
            event.m_jacobianInfo.m_contactJacobian = input.m_contactJacobian;
            event.m_jacobianInfo.m_manifoldIndex = hkUint8(input.m_manifoldIndex);
            event.m_jacobianInfo.m_contactSolverType = hkUint8(tl.m_contactSolverType);
            tl.execCommand(event);
        }
        else if (isImpulseApplied)
        {
            hknpContactImpulseEvent event(bodyIdA, bodyIdB);
            event.m_status = hknpContactImpulseEvent::STATUS_NONE;
            event.m_contactImpulses = impulses;
            event.m_frictionFactor = frictionFactor;
            event.m_jacobianInfo.m_contactJacobian = input.m_contactJacobian;
            event.m_jacobianInfo.m_manifoldIndex = hkUint8(input.m_manifoldIndex);
            event.m_jacobianInfo.m_contactSolverType = hkUint8(tl.m_contactSolverType);
            tl.execCommand(event);
        }
    }
}
}   // namespace ns_hknpContactImpulseEventCreator_postContactSolve
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
