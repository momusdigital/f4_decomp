// Functions of Havok/physics/physics/dynamics/modifier/eventcreators/contactimpulseclipped/hknpContactImpulseClippedEventCreator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstddef>
#include "hknpCollisionTypes.h"

// @f4 0x14177e490  Havok/physics/physics/dynamics/modifier/eventcreators/contactimpulseclipped/hknpContactImpulseClippedEventCreator.cpp:26
namespace ns_hknpContactImpulseClippedEventCreator_manifoldCreatedCallback {
class hknpSimulationThreadContext;
class hknpShape;
struct hknpContactJacobian;



// src: PC_PDB_2019
struct hknpCdBody : hknpCdBodyBase {
    const hknpShape* m_leafShape;
    const hkTransformf* m_transform;
};

// src: reasoned partial manifold cache layout and contact impulse fields
struct hknpManifoldCollisionCache {
    hkUint32 m_bodyIdA;
    hkUint32 m_bodyIdB;
    hkUint32 m_shapeKeyA;
    hkUint32 m_shapeKeyB;
    hknpContactJacobian* m_jacobian;
    hkVector4f m_separatingNormal;
    float m_linearTim;
    hkHalf m_friction;
    hkHalf m_restitution;
    hkHalf m_maxContactImpulse;
    hkUint8 m_fractionOfClippedImpulseToApply;
};

// src: PC_PDB_2019
class hknpModifier {
public:
    struct ManifoldCreatedCallbackInput {
        hknpManifoldCollisionCache* m_collisionCache;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
        hknpManifold* m_manifold;
    };

    virtual ~hknpModifier();
    virtual int getEnabledFunctions();
    virtual void manifoldCreatedCallback(
        const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
        ManifoldCreatedCallbackInput* __restrict info);
};

// src: PC_PDB_2019
class hknpContactImpulseClippedEventCreator : public hknpModifier {
public:
    virtual void manifoldCreatedCallback(
        const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
        ManifoldCreatedCallbackInput* __restrict info);
};

// src: reasoned scale for the cached clipped impulse fraction
extern const float real_437f0000;

// src: PC_PDB_2019 0x14177e490
void hknpContactImpulseClippedEventCreator::manifoldCreatedCallback(
    const hknpSimulationThreadContext&, const hknpModifierSharedData&,
    const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
    ManifoldCreatedCallbackInput* __restrict info)
{
    const hknpMaterial& materialA = *cdBodyA.m_material;
    const hknpMaterial& materialB = *cdBodyB.m_material;
    hkSimdFloat32 maxContactImpulse;
    maxContactImpulse.setMin(hkSimdFloat32::fromFloat(materialA.m_maxContactImpulse),
                             hkSimdFloat32::fromFloat(materialB.m_maxContactImpulse));
    const float scaledFraction = hkMath::min2(materialA.m_fractionOfClippedImpulseToApply,
                                              materialB.m_fractionOfClippedImpulseToApply) *
                                 real_437f0000;
    hknpManifoldCollisionCache* cache = info->m_collisionCache;
    maxContactImpulse.store<1>(&cache->m_maxContactImpulse);
    cache->m_fractionOfClippedImpulseToApply = static_cast<hkUint8>(scaledFraction);
}
}   // namespace ns_hknpContactImpulseClippedEventCreator_manifoldCreatedCallback

// @f4 0x14177e510  Havok/physics/physics/dynamics/modifier/eventcreators/contactimpulseclipped/hknpContactImpulseClippedEventCreator.cpp:52
namespace ns_hknpContactImpulseClippedEventCreator_postContactImpulseClipped {
// src: PC_PDB_2019 0x14177e510
// void hknpContactImpulseClippedEventCreator::postContactImpulseClipped(const hknpSimulationThreadContext& tl,
//     const hknpModifier::ContactSolverCallbackInput& input, const hkReal& sumContactImpulseUnclipped,
//     const hkReal& sumContactImpulseClipped)
// (Havok/Physics/Physics/Dynamics/Modifier/EventCreators/ContactImpulseClipped/hknpContactImpulseClippedEventCreator.cpp):
// posts a contact-impulse-clipped event for the contact to the thread's command writer.

typedef float hkReal;

// src: Havok (hkCommand header: padded size, filter bits, primary and secondary type)
class hkCommand
{
public:
    hkCommand(unsigned char primaryType, unsigned short secondaryType, unsigned short sizeInBytes)
    {
        m_sizePaddedTo16 = sizeInBytes;
        m_filterBits = 0;
        m_primaryType = primaryType;
        m_secondaryType = secondaryType;
    }

    unsigned short m_sizePaddedTo16;   // 00
    unsigned char m_filterBits;        // 02
    unsigned char m_primaryType;       // 03
    unsigned short m_secondaryType;    // 04
};

// src: Havok (hkBlockStreamCommandWriter, reduced to the virtual it uses)
class hkBlockStreamCommandWriter
{
public:
    virtual ~hkBlockStreamCommandWriter();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void exec(const hkCommand& command);
};



struct hknpContactJacobian;

// src: PC_PDB_2019 (hknpContactJacobianUtil::getBodyIdA / getBodyIdB)
hknpBodyId hknpContactJacobianUtil_getBodyIdA(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jacobian);
hknpBodyId hknpContactJacobianUtil_getBodyIdB(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jacobian);

// src: PC_PDB_2019 (hknpSimulationThreadContext, fields this function uses)
class hknpSimulationThreadContext
{
public:
    char unk000[0x40];
    hknpContactSolverType::Enum m_contactSolverType;    // 040
    char unk044[0x3a0 - 0x44];
    hkBlockStreamCommandWriter* m_commandWriter;        // 3a0
};

// src: PC_PDB_2019 (hknpModifier)
class hknpModifier
{
public:
    // src: PC_PDB_2019 (hknpModifier::ContactSolverCallbackInput)
    struct ContactSolverCallbackInput
    {
        const hknpContactJacobian* m_contactJacobian;                  // 00
        const hknpContactJacobian* m_contactJacobianInMainMemory;      // 08
        void* m_collisionCache;                                        // 10
        int m_manifoldIndex;                                           // 18
        unsigned int m_wasImpulseClipped;                              // 1c
    };

    virtual ~hknpModifier();
};

// src: Havok (hknpEvent: primary command type 3)
struct hknpEvent : public hkCommand
{
    hknpEvent(unsigned short secondaryType, unsigned short sizeInBytes) : hkCommand(3, secondaryType, sizeInBytes) {}
};

// src: Havok (hknpBinaryBodyEvent)
struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBinaryBodyEvent(unsigned short secondaryType, unsigned short sizeInBytes, hknpBodyId bodyIdA, hknpBodyId bodyIdB)
        : hknpEvent(secondaryType, sizeInBytes)
    {
        m_bodyIds[0] = bodyIdA;
        m_bodyIds[1] = bodyIdB;
    }

    hknpBodyId m_bodyIds[2];   // 08
};

// src: Havok (hknpContactSolverEvent)
struct hknpContactSolverEvent : public hknpBinaryBodyEvent
{
    hknpContactSolverEvent(unsigned short secondaryType, unsigned short sizeInBytes, hknpBodyId bodyIdA, hknpBodyId bodyIdB,
                           const hknpSimulationThreadContext& tl, const hknpModifier::ContactSolverCallbackInput& input)
        : hknpBinaryBodyEvent(secondaryType, sizeInBytes, bodyIdA, bodyIdB)
    {
        m_contactJacobian = input.m_contactJacobian;
        m_manifoldIndex = (unsigned char)input.m_manifoldIndex;
        m_contactSolverType = (unsigned char)tl.m_contactSolverType;
    }

    const hknpContactJacobian* m_contactJacobian;   // 10
    unsigned char m_manifoldIndex;                  // 18
    unsigned char m_contactSolverType;              // 19
};

// src: Havok (hknpContactImpulseClippedEvent: event type 4)
struct hknpContactImpulseClippedEvent : public hknpContactSolverEvent
{
    hknpContactImpulseClippedEvent(hknpBodyId bodyIdA, hknpBodyId bodyIdB, const hknpSimulationThreadContext& tl,
                                   const hknpModifier::ContactSolverCallbackInput& input, const hkReal& sumContactImpulseUnclipped)
        : hknpContactSolverEvent(4, 0x30, bodyIdA, bodyIdB, tl, input)
    {
        m_sumContactImpulseUnclipped = sumContactImpulseUnclipped;
    }

    hkReal m_sumContactImpulseUnclipped;   // 20
};

// src: PC_PDB_2019 (hknpContactImpulseClippedEventCreator)
class hknpContactImpulseClippedEventCreator : public hknpModifier
{
public:
    virtual void postContactImpulseClipped(const hknpSimulationThreadContext& tl, const ContactSolverCallbackInput& input,
                                           const hkReal& sumContactImpulseUnclipped, const hkReal& sumContactImpulseClipped);
};

void hknpContactImpulseClippedEventCreator::postContactImpulseClipped(const hknpSimulationThreadContext& tl,
    const ContactSolverCallbackInput& input, const hkReal& sumContactImpulseUnclipped, const hkReal& sumContactImpulseClipped)
{
    hknpBodyId bodyIdA = hknpContactJacobianUtil_getBodyIdA(tl.m_contactSolverType, input.m_contactJacobian);
    hknpBodyId bodyIdB = hknpContactJacobianUtil_getBodyIdB(tl.m_contactSolverType, input.m_contactJacobian);
    hknpContactImpulseClippedEvent event(bodyIdA, bodyIdB, tl, input, sumContactImpulseUnclipped);
    tl.m_commandWriter->exec(event);
}
}   // namespace ns_hknpContactImpulseClippedEventCreator_postContactImpulseClipped
