// Functions of Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <stddef.h>
#include <new>
#include "shared/SharedObject.h"
#include "shared/hkObj.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpStepInput.h"
#include "shared/HeapAllocator.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpSimulation.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkSignal2.h"
#include "hkAabb16.h"
#include "shared/hkSignal.h"
#include "types/hknpCharacterRigidBodyListener.h"
#include "types/_LIST_ENTRY.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/hkBlockStreamCommandWriter.h"
#include "types/hkCommand.h"

// @f4 0x141a71080  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1415
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128i hkMath_hkSse_intOne;
extern __declspec(align(16)) float hkMath_hkSse_cosCoeff0[4];
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __declspec(align(16)) float hkMath_hkSse_floatHalf[4];
extern __m128 hkMath_hkSse_floatOne;
extern __declspec(align(16)) float hkMath_hkSse_sinCoeff0[4];
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;

// Four-lane polynomial approximation with range reduction and quadrant select.
__m128 hkMath_quadCos_hknpCharacterRigidBody(__m128 value)
{
    __m128 magnitude = _mm_andnot_ps(hkMath_hkSse_signMask, value);
    __m128i two = _mm_add_epi32(hkMath_hkSse_intOne, hkMath_hkSse_intOne);
    __m128i count = _mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, magnitude));
    count = _mm_add_epi32(count, hkMath_hkSse_intOne);
    count = _mm_andnot_si128(hkMath_hkSse_intOne, count);
    __m128 countF = _mm_cvtepi32_ps(count);
    __m128i shifted = _mm_sub_epi32(count, two);
    __m128i quadrant = _mm_and_si128(shifted, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(shifted, four), 29);
    __m128 stepB = _mm_mul_ps(hkMath_hkSse_DP2, countF);
    __m128 stepC = _mm_mul_ps(hkMath_hkSse_DP3, countF);
    __m128 stepA = _mm_mul_ps(hkMath_hkSse_DP1, countF);
    __m128 reduced = _mm_add_ps(stepA, magnitude);
    reduced = _mm_add_ps(reduced, stepB);
    reduced = _mm_add_ps(reduced, stepC);
    __m128 select = _mm_castsi128_ps(_mm_cmpeq_epi32(quadrant, _mm_setzero_si128()));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 damping = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), square);
    __m128 evenPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_cosCoeff0), square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff1);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff2);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_sub_ps(evenPart, damping);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_floatOne);
    __m128 oddPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_sinCoeff0), square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff1);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff2);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_mul_ps(oddPart, reduced);
    oddPart = _mm_add_ps(oddPart, reduced);
    __m128 result = _mm_or_ps(_mm_and_ps(oddPart, select), _mm_andnot_ps(select, evenPart));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}

// @f4 0x141a711b0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2124
namespace ns_hkMath_cos_hknpCharacterRigidBody {
struct VectorConstant
{
    union
    {
        float f[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};

extern const VectorConstant hkMath_hkSse_signMask;  // sign mask (-0.0f)
extern const VectorConstant hkMath_hkSse_fourOverPi;  // 4 / pi
extern const VectorConstant hkMath_hkSse_DP1;  // -pi/4 extended-precision part 1
extern const VectorConstant hkMath_hkSse_DP2;  // -pi/4 extended-precision part 2
extern const VectorConstant hkMath_hkSse_DP3;  // -pi/4 extended-precision part 3
extern const VectorConstant hkMath_hkSse_floatOne;  // 1.0f
extern const VectorConstant hkMath_hkSse_floatHalf;  // 0.5f
extern const VectorConstant hkMath_hkSse_cosCoeff0;  // cosine coefficient 0
extern const VectorConstant hkMath_hkSse_cosCoeff1;  // cosine coefficient 1
extern const VectorConstant hkMath_hkSse_cosCoeff2;  // cosine coefficient 2
extern const VectorConstant hkMath_hkSse_sinCoeff0;  // sine coefficient 0
extern const VectorConstant hkMath_hkSse_sinCoeff1;  // sine coefficient 1
extern const VectorConstant hkMath_hkSse_sinCoeff2;  // sine coefficient 2
extern const __m128i hkMath_hkSse_intOne; // integer 1

// Cosine of a scalar (Cephes-style polynomial), returned in the low lane.
__m128 hkMath_cos_hknpCharacterRigidBody(float r)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, _mm_load_ss(&r));
    __m128 y = _mm_mul_ps(hkMath_hkSse_fourOverPi, x);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i j = _mm_add_epi32(_mm_cvttps_epi32(y), one);
    j = _mm_andnot_si128(one, j);
    y = _mm_cvtepi32_ps(j);
    j = _mm_sub_epi32(j, two);

    __m128i polyMask = _mm_and_si128(j, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(j, four), 29);
    polyMask = _mm_cmpeq_epi32(polyMask, _mm_setzero_si128());

    x = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(hkMath_hkSse_DP1, y), x), _mm_mul_ps(hkMath_hkSse_DP2, y)),
                   _mm_mul_ps(hkMath_hkSse_DP3, y));

    __m128 z = _mm_mul_ps(x, x);
    __m128 halfZ = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    __m128 cosPoly = _mm_mul_ps(z, hkMath_hkSse_cosCoeff0);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_cosCoeff1);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_cosCoeff2);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_sub_ps(cosPoly, halfZ);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_floatOne);

    __m128 sinPoly = _mm_mul_ps(z, hkMath_hkSse_sinCoeff0);
    sinPoly = _mm_add_ps(sinPoly, hkMath_hkSse_sinCoeff1);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_add_ps(sinPoly, hkMath_hkSse_sinCoeff2);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_mul_ps(sinPoly, x);
    sinPoly = _mm_add_ps(sinPoly, x);

    __m128 mask = _mm_castsi128_ps(polyMask);
    __m128 result = _mm_or_ps(_mm_and_ps(sinPoly, mask), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace ns_hkMath_cos_hknpCharacterRigidBody

// @f4 0x141a712f0  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:76
namespace ns_hknpCharacterRigidBodyCinfo_ctor {
// src: PC_PDB_2019 0x141a712f0

class hknpShape;
class hknpWorld;
class hknpCharacterRigidBodyCinfo : public hkReferencedObject {
public:
	virtual ~hknpCharacterRigidBodyCinfo();
	hknpCharacterRigidBodyCinfo();

	hkUint32 m_collisionFilterInfo;
	const hknpShape* m_shape;
	hknpWorld* m_world;
	void *m_pad40;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFloat32 m_mass;
	hkFloat32 m_dynamicFriction;
	hkFloat32 m_staticFriction;
	hkFloat32 m_weldingTolerance;
	hkInt32 m_reservedBodyId;
	hkUint8 m_additionMode;
	hkUint8 m_additionFlags;
	hkUint8 m_pad102[10];
	hkVector4f m_up;
	hkFloat32 m_maxSlope;
	hkFloat32 m_maxForce;
	hkFloat32 m_maxSpeedForSimplexSolver;
	hkFloat32 m_supportDistance;
	hkFloat32 m_hardSupportDistance;
	hkUint8 m_pad148[12];
};

struct MassPairSetter {
	volatile unsigned long long* pMass;
	MassPairSetter(hknpCharacterRigidBodyCinfo& self) : pMass(reinterpret_cast<volatile unsigned long long*>(&self.m_mass)) {}
	void operator()() const { *pMass = 0x42960000ULL; }
};

hknpCharacterRigidBodyCinfo::hknpCharacterRigidBodyCinfo()
{
	m_up.set(0.0f, 1.0f, 0.0f, 0.0f);
	m_staticFriction = 0.0f;
	m_collisionFilterInfo = 0;
	{
		MassPairSetter setter(*this);
		setter();
	}
	m_maxForce = 1000.0f;
	m_weldingTolerance = 0.1f;
	m_maxSlope = 1.0471976f;
	m_maxSpeedForSimplexSolver = 10.0f;
	m_position.setZero();
	hkVector4f qIdentity = hkVector4f::getConstant<HK_QUADREAL_0001>();
	m_orientation.m_vec = qIdentity;
	m_shape = 0;
	m_world = 0;
	m_supportDistance = 0.1f;
	m_hardSupportDistance = 0.0f;
	m_reservedBodyId = 0x7fffffff;
	m_additionMode = 2;
	m_additionFlags = 0;
}
}   // namespace ns_hknpCharacterRigidBodyCinfo_ctor

// @f4 0x141a71bb0  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:226
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCharacterRigidBody_onCollisionDetected {
// The game's Havok is built with HK_DISABLE_MATH_CONSTRUCTORS (no user copy constructor on hkVector4f).
#define HK_DISABLE_MATH_CONSTRUCTORS


// Holds read access to a physics world for its scope (as in the verified calcAerodynamics 0x141f957f0).
class hknpReadAccessScope
{
public:
    explicit hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadAccessScope() { rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& rCheck;
};

struct hknpContactJacobian;

// src: reasoned (the contact solver type the world holds at 0x310)
namespace hknpContactSolverType
{
enum Enum
{
    TYPE_0
};
}

namespace hknpContactJacobianUtil
{
// src: PC_PDB_2019 0x141894690
void disableContacts(hknpContactSolverType::Enum type, hknpContactJacobian* jac);
}

// src: reasoned (no map name: the number of contact points a jacobian holds)
int hknpContactJacobianUtil_getNumContactPoints(int type, hknpContactJacobian* jac);

struct hknpBodyIdBaseDiscriminant;


// One physics body (0x90 bytes); only the members used here.
struct hknpBody
{
    unsigned char m_transform[0x40];   // 0x00 hkTransformf
    hkUint32 m_flags;                  // 0x40
    unsigned char unk44[0x4c];
};

// The physics world (layout from the 2019 PC symbols; only the members used here).
class hknpWorld
{
public:
    // src: reasoned (Havok's read-checked body accessor)
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope readAccess(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    unsigned char unk000[0x20];
    hkArray<hknpBody> m_bodies;                          // 0x20 (body manager)
    unsigned char unk030[0x2e0];
    hknpContactSolverType::Enum m_contactSolverType;     // 0x310
    unsigned char unk314[0x37c];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};


// src: reasoned (only the members used here)
struct hknpManifoldCollisionCache
{
    unsigned char unk00[0x24];
    hkUint32 m_flags;             // 0x24
    hkUint8* m_contactJacobianBlock;      // 0x28
    hkUint16 m_jacobianOffset;    // 0x30
};

// src: PC_PDB_2019 (hknpEvent: an hkCommand header)
struct hknpEvent
{
    unsigned char m_header[6];
};

// src: reasoned (a two-body event: the body ids at 0x8, then the shape keys)
struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBodyId m_bodyIds[2];      // 0x08
};

// src: reasoned (only the members used here)
struct hknpManifoldProcessedEvent : public hknpBinaryBodyEvent
{
    hkUint32 m_shapeKeys[2];               // 0x10
    unsigned char unk18[8];
    hknpManifoldCollisionCache* m_manifoldCache;    // 0x20
    unsigned char unk28[8];
    int m_numContactPoints;                // 0x30

    // src: PC_PDB_2019 0x141739b30
    void getManifold(const hknpWorld& world, hkcdManifold4& manifold) const;
    hknpContactJacobian* getJacobian() const
    {
        return reinterpret_cast<hknpContactJacobian*>(m_manifoldCache->m_contactJacobianBlock + m_manifoldCache->m_jacobianOffset);
    }
};

class hknpSolverData;

// src: PC_PDB_2019 (hknpEventHandlerInput, 40 bytes)
struct hknpEventHandlerInput
{
    hknpWorld* m_world;                                       // 0x00
    hknpSolverData* m_solverData;                             // 0x08
    void* m_commandWriter;                                    // 0x10 hkBlockStream<hkCommand>::Writer*
    hknpSimulationThreadContext* m_simulationThreadContext;   // 0x18
    unsigned int m_bodiesAreReversed;                         // 0x20
};

// src: reasoned (Havok's contact point: the position, then the separating normal with the distance in w)
struct hkContactPoint
{
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

class hknpCharacterRigidBodyListener;

// src: PC_PDB_2019 (hknpCharacterRigidBody, 128 bytes)
class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    // src: reasoned names (the contact type byte: 0 for the manifold point, 1 for the added vertical point)
    enum ContactType
    {
        CONTACT_TYPE_MANIFOLD = 0,
        CONTACT_TYPE_VERTICAL = 1
    };

    // src: PC_PDB_2019 (hknpCharacterRigidBody::ContactPointInfo, 64 bytes)
    struct ContactPointInfo
    {
        // src: reasoned (the game stores the sticky factor, both shape keys as invalid and the manifold type before
        // anything else is filled in: a default constructor)
        ContactPointInfo()
            : m_stickyFactor(1.0f), m_characterShapeKey(0xFFFFFFFF), m_otherBodyShapeKey(0xFFFFFFFF),
              m_contactType(CONTACT_TYPE_MANIFOLD)
        {
        }

        hkContactPoint m_contactPoint;               // 0x00
        hknpBodyId m_otherBodyId;                    // 0x20
        float m_stickyFactor;                        // 0x24
        unsigned int m_characterShapeKey;            // 0x28
        unsigned int m_otherBodyShapeKey;            // 0x2c
        hkEnum<ContactType, unsigned char> m_contactType;   // 0x30
    };

    virtual void onCollisionDetected(const hknpEventHandlerInput& input, const hknpEvent& eventBase);

    hknpBodyId m_bodyId;                                      // 0x10
    const hknpShape* m_shape;                                 // 0x18
    hknpWorld* m_world;                                       // 0x20
    hkRefPtr<hknpCharacterRigidBodyListener> m_listener;      // 0x28
    hkVector4f m_up;                                          // 0x30
    float m_maxSlopeCosine;                                   // 0x40
    float m_maxSpeedForSimplexSolver;                         // 0x44
    float m_supportDistance;                                  // 0x48
    float m_hardSupportDistance;                              // 0x4c
    hkVector4f m_acceleration;                                // 0x50
    float m_maxForce;                                         // 0x60
    hkArray<ContactPointInfo, hkContainerHeapAllocator> m_manifold;   // 0x68
};

// src: reasoned (the listener's first own virtual, slot 4: returns zero to reject the contact)
class hknpCharacterRigidBodyListener : public hkReferencedObject
{
public:
    virtual hkBool32 onContactPointAdded(hknpCharacterRigidBody* characterRB,
                                         const hknpCharacterRigidBody::ContactPointInfo& contactInfo);
};

// src: PC_PDB_2019 0x141a71bb0
void hknpCharacterRigidBody::onCollisionDetected(const hknpEventHandlerInput& input, const hknpEvent& eventBase)
{
    const hknpManifoldProcessedEvent& event = static_cast<const hknpManifoldProcessedEvent&>(eventBase);
    const hknpManifoldCollisionCache* cache = event.m_manifoldCache;
    if (!(cache->m_jacobianOffset + cache->m_contactJacobianBlock))
        return;
    int numContacts = event.m_numContactPoints;
    if (numContacts == -1)
        numContacts = hknpContactJacobianUtil_getNumContactPoints(::hknpContactSolverType::STREAM, event.getJacobian());
    if (!numContacts)
        return;
    if (event.m_manifoldCache->m_flags & 0x200000)
        return;

    hkcdManifold4 manifold;
    event.getManifold(*input.m_world, manifold);

    float minDistance = manifold.m_distances[0];
    int minIndex = 0;
    for (int i = 1; i < manifold.m_numPoints; i++)
    {
        if (!(manifold.m_distances[i] >= minDistance))
        {
            minDistance = manifold.m_distances[i];
            minIndex = i;
        }
    }

    hkSimdFloat32 distance;
    distance.setFromFloat(minDistance);
    ContactPointInfo contactInfo;
    const hknpBodyId bodyId = event.m_bodyIds[1 - input.m_bodiesAreReversed];
    contactInfo.m_otherBodyId = bodyId;
    hkVector4f position = manifold.m_positions[minIndex];
    hkVector4f normal = manifold.m_normal;
    contactInfo.m_characterShapeKey = event.m_shapeKeys[input.m_bodiesAreReversed];
    contactInfo.m_otherBodyShapeKey = event.m_shapeKeys[1 - input.m_bodiesAreReversed];
    if (input.m_bodiesAreReversed)
    {
        position.addMul(normal, distance);
        normal.setNeg<3>(normal);
    }
    hknpWorld* world = m_world;
    contactInfo.m_contactPoint.m_position = position;
    contactInfo.m_contactPoint.m_separatingNormal.setXYZ_W(normal, distance);
    const hknpBody& body = world->getBody(bodyId);
    if (!(body.m_flags & 5))
        contactInfo.m_stickyFactor = 0.0f;

    if (m_listener && !m_listener->onContactPointAdded(this, contactInfo))
    {
        if (event.m_manifoldCache)
        {
            hknpWorld* inWorld = input.m_world;
            hknpContactJacobian* jac = event.getJacobian();
            hknpContactSolverType::Enum type;
            {
                hknpReadAccessScope readAccess(inWorld->m_threadSafetyCheck);
                type = inWorld->m_contactSolverType;
            }
            hknpContactJacobianUtil::disableContacts(type, jac);
        }
        return;
    }
    m_manifold.pushBack(contactInfo);

    const hkSimdFloat32 cosAngle = m_up.dot<3>(normal);
    if (cosAngle.getReal() > 1.192092896e-07f && !(cosAngle.getReal() >= m_maxSlopeCosine))
    {
        hkVector4f d;
        d.setAll(distance);
        d.setMin(d, hkVector4f::getConstant<HK_QUADREAL_0>());
        contactInfo.m_contactType = CONTACT_TYPE_VERTICAL;
        contactInfo.m_stickyFactor = 0.0f;
        contactInfo.m_contactPoint.m_position = position;
        hkVector4f horizontal;
        horizontal.setSubMul(normal, m_up, cosAngle);
        horizontal.normalize<3>();
        contactInfo.m_contactPoint.m_separatingNormal.setXYZ_W(horizontal, d);
        if (!m_listener || m_listener->onContactPointAdded(this, contactInfo))
            m_manifold.pushBack(contactInfo);
    }
}
}   // namespace ns_hknpCharacterRigidBody_onCollisionDetected
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a71f90  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:340
namespace ns_hknpCharacterRigidBody_setListener {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;




class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    void setListener(hknpCharacterRigidBodyListener* listener);

    uint64_t unk010;
    uint64_t m_shape;
    uint64_t m_world;
    hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
};

// src: PC_PDB_2019 0x141a71f90
void hknpCharacterRigidBody::setListener(hknpCharacterRigidBodyListener* listener)
{
    m_listener = listener;
}
}   // namespace ns_hknpCharacterRigidBody_setListener

// @f4 0x141a721c0  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:434
namespace ns_hknpCharacterRigidBody_findSupportingContacts {
struct hknpCharacterRigidBody;

struct hknpCharacterRigidBody
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

void hknpCharacterRigidBody_findSupportingContacts_ContactPointInfo(hknpCharacterRigidBody*, void*, void*, void*);

void hknpCharacterRigidBody_findSupportingContacts(hknpCharacterRigidBody* apArg1, void* stepInfo, void* contactIndicesOut)
{
    hknpCharacterRigidBody_findSupportingContacts_ContactPointInfo(apArg1, stepInfo, contactIndicesOut, &apArg1->m68);
}
}   // namespace ns_hknpCharacterRigidBody_findSupportingContacts

// @f4 0x141a721d0  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:626
namespace ns_hknpCharacterRigidBody_getGround {
struct hknpCharacterRigidBody;

struct hknpCharacterRigidBody
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

void hknpCharacterRigidBody_getGround_ContactPointInfo(hknpCharacterRigidBody*, void*, void*, void*);

void hknpCharacterRigidBody_getGround(hknpCharacterRigidBody* apArg1, void* contactIndices, void* ground)
{
    hknpCharacterRigidBody_getGround_ContactPointInfo(apArg1, contactIndices, ground, &apArg1->m68);
}
}   // namespace ns_hknpCharacterRigidBody_getGround

// @f4 0x141a721e0  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:790
// An object holding a 16-byte vector at +0x50 (its earlier fields are not known here).
struct VectorHolder
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	__m128 m_vector;  // 50

	void hknpCharacterRigidBody_setLinearAccelerationToMassModifier(const __m128& a_vector);
};

// Sets the vector.
void VectorHolder::hknpCharacterRigidBody_setLinearAccelerationToMassModifier(const __m128& a_vector)
{
	m_vector = a_vector;
}

// @f4 0x141a721f0  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:741
namespace ns_hknpCharacterRigidBody_setLinearVelocity {
class hkBlockStreamAllocator;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpActionManager;
class hknpBodyQualityLibrary;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpConstraintAtomSolver;
class hknpContactConstraintSolver;
class hknpDeactivationManager;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSpaceSplitter;

struct hknpBodyIdBaseDiscriminant;

struct hknpMotionIdBaseDiscriminant;




class hknpBodyManager
{
public:
    class hknpWorld* m_world;
    void* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    // other body manager members, not used here
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48;
    uint64_t uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
    uint64_t uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8;
    uint64_t uiUnknownB0, uiUnknownB8, uiUnknownC0;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // holds read access for one scope (name is a guess)
    struct ReadScope
    {
        hknpThreadSafetyCheck& m_check;
        ReadScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadScope() { m_check.releaseReadAccess(); }
    };
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    // inertia, cage and solver fields, not used here
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;           // local space
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;

    void _getAngularVelocity(hkVector4f& angularVelocityOut) const
    {
        angularVelocityOut._setRotatedDir(m_orientation, m_angularVelocity);
    }
};

class hknpMotionManager
{
public:
    uint64_t uiUnknown0;                    // meaning unknown
    hkArray<hknpMotion, hkContainerHeapAllocator> motionStore;     // motion storage (name is a guess)
    // other motion manager members, not used here
    uint64_t uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40;
};

class hknpWorld : public hkReferencedObject
{
public:
    void setBodyVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity);
    void activateBody(hknpBodyId bodyId);

    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadScope readScope(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::ReadScope readScope(m_threadSafetyCheck);
        return m_motionManager.motionStore[motionId.value()];
    }

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    // hknpConstraintManager m_constraintManager, not used here
    uint64_t uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    // hkIntSpaceUtil m_intSpaceUtil, not used here
    uint64_t uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8;
    uint64_t uiUnknown1B0, uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    // padding
    hkUint8 uiUnknown209;
    hkUint8 uiUnknown20A;
    hkUint8 uiUnknown20B;
    hkUint32 uiUnknown20C;
    // hkBlockStream<char> m_lastFrameContactData, not used here
    uint64_t uiUnknown210, uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238;
    uint64_t uiUnknown240, uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260, uiUnknown268;
    uint64_t uiUnknown270, uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298;
    uint64_t uiUnknown2A0, uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0, uiUnknown2C8;
    uint64_t uiUnknown2D0, uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8;
    uint64_t uiUnknown300, uiUnknown308;
    hkUint32 uiUnknown310;                  // m_contactSolverType (enum)
    hkUint32 uiUnknown314;                  // padding
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    // padding or unknown
    uint64_t uiUnknown328;
    // hknpSolverInfo m_solverInfo, not used here
    uint64_t uiUnknown330, uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358;
    uint64_t uiUnknown360, uiUnknown368, uiUnknown370, uiUnknown378, uiUnknown380, uiUnknown388;
    uint64_t uiUnknown390, uiUnknown398, uiUnknown3A0, uiUnknown3A8, uiUnknown3B0, uiUnknown3B8;
    uint64_t uiUnknown3C0, uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0, uiUnknown3E8;
    uint64_t uiUnknown3F0, uiUnknown3F8, uiUnknown400, uiUnknown408, uiUnknown410, uiUnknown418;
    uint64_t uiUnknown420, uiUnknown428, uiUnknown430, uiUnknown438, uiUnknown440, uiUnknown448;
    uint64_t uiUnknown450, uiUnknown458, uiUnknown460, uiUnknown468;
    hkBool m_enableSolverDynamicScheduling;
    // padding
    hkUint8 uiUnknown471;
    hkUint8 uiUnknown472;
    hkUint8 uiUnknown473;
    hkUint32 uiUnknown474;
    // hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities, not used here
    uint64_t uiUnknown478, uiUnknown480;
    // hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities, not used here
    uint64_t uiUnknown488, uiUnknown490;
    hkBool m_deactivationEnabled;
    // padding
    hkUint8 uiUnknown499;
    hkUint8 uiUnknown49A;
    hkUint8 uiUnknown49B;
    hkUint32 uiUnknown49C;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    // padding
    hkUint8 uiUnknown4A9;
    hkUint8 uiUnknown4AA;
    hkUint8 uiUnknown4AB;
    hkUint32 uiUnknown4AC;
    // hknpWorldSignals m_signals, not used here
    uint64_t uiUnknown4B0, uiUnknown4B8, uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8;
    uint64_t uiUnknown4E0, uiUnknown4E8, uiUnknown4F0, uiUnknown4F8, uiUnknown500, uiUnknown508;
    uint64_t uiUnknown510, uiUnknown518, uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538;
    uint64_t uiUnknown540, uiUnknown548, uiUnknown550, uiUnknown558, uiUnknown560, uiUnknown568;
    uint64_t uiUnknown570, uiUnknown578, uiUnknown580, uiUnknown588, uiUnknown590;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    hkUint64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    // hkBitField m_dirtyMaterials, not used here
    uint64_t uiUnknown5E0, uiUnknown5E8, uiUnknown5F0;
    // hkBitField m_dirtyQualities, not used here
    uint64_t uiUnknown5F8, uiUnknown600, uiUnknown608;
    // hknpShapeManager m_shapeManager, not used here
    uint64_t uiUnknown610, uiUnknown618, uiUnknown620, uiUnknown628, uiUnknown630;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    // padding
    hkUint8 uiUnknown659;
    hkUint8 uiUnknown65A;
    hkUint8 uiUnknown65B;
    hkUint32 uiUnknown65C;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    hkUint32 uiUnknown670;                  // m_simulationStage (enum)
    hkUint32 uiUnknown674;                  // padding
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    hkUint8 uiUnknown688;                   // m_simulationType (enum)
    hkBool m_mergeEventsBeforeDispatch;
    hkUint8 uiUnknown68A;                   // m_leavingBroadPhaseBehavior (enum)
    // padding
    hkUint8 uiUnknown68B;
    hkUint32 uiUnknown68C;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    void setLinearVelocity(const hkVector4f& newVel, const hkSimdFloat32& timestep, hkBool forceActivate);
    void setLinearAccelerationToMassModifier(const hkVector4f& newAcc);

    hknpBodyId m_bodyId;
    const hknpShape* m_shape;
    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x141a721f0
void hknpCharacterRigidBody::setLinearVelocity(const hkVector4f& newVel, const hkSimdFloat32& timestep, hkBool forceActivate)
{
    const hknpMotion& motion = m_world->getMotion(m_world->getBody(m_bodyId).m_motionId);

    if (!newVel.allEqual<3>(motion.m_linearVelocity, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
    {
        {
            hkVector4f currentAcc;
            currentAcc.setSub(newVel, motion.m_linearVelocity);
            currentAcc.mul(timestep.reciprocal());
            setLinearAccelerationToMassModifier(currentAcc);
        }
        {
            hkVector4f angVel;
            motion._getAngularVelocity(angVel);
            m_world->setBodyVelocity(m_bodyId, newVel, angVel);
        }
    }
    else if (forceActivate)
    {
        m_world->activateBody(m_bodyId);
    }
}
}   // namespace ns_hknpCharacterRigidBody_setLinearVelocity

// @f4 0x141a72390  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:766
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCharacterRigidBody_setAngularVelocity {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setAngularVelocity@hknpCharacterRigidBody@@QEAAXAEBVhkVector4f@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/CharacterControl/RigidBody/hknpCharacterRigidBody.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkContactPoint;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
class hknpCharacterRigidBody;
class hknpCharacterRigidBodyListener;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpCharacterRigidBody : public hkReferencedObject
{
public:
	struct ContactPointInfo;
	enum ContactType {};
	void setAngularVelocity(hkVector4f const & newAVel);
	hknpBodyId m_bodyId;
	const hknpShape* m_shape;
	hknpWorld* m_world;
	hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
	hkVector4f m_up;
	float m_maxSlopeCosine;
	float m_maxSpeedForSimplexSolver;
	float m_supportDistance;
	float m_hardSupportDistance;
	hkVector4f m_acceleration;
	float m_maxForce;
	hkArray<hknpCharacterRigidBody::ContactPointInfo,hkContainerHeapAllocator> m_manifold;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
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
	enum ScheduledBodyFlagsEnum {};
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
struct hknpContactSolverType
{
	enum Enum {};
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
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
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireReadAccess();
	void releaseReadAccess();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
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
	void setBodyVelocity(hknpBodyId bodyId, hkVector4f const & linearVelocity, hkVector4f const & angularVelocity);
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
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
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
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
class hknpMotion
{
public:
	hkVector4f m_centerOfMassAndMassFactor;
	hkQuaternionf m_orientation;
	hkHalf m_inverseInertia[4];
	hknpBodyId m_firstAttachedBodyId;
	hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_solverId;
	hkHalf m_linearVelocityCage[3];
	hkHalf m_integrationFactor;
	hknpMotionPropertiesId m_motionPropertiesId;
	hkHalf m_maxLinearAccelerationDistancePerStep;
	hkHalf m_maxRotationToPreventTunneling;
	unsigned char m_cellIndex;
	unsigned char m_spaceSplitterWeight;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkVector4f m_previousStepLinearVelocity;
	hkVector4f m_previousStepAngularVelocity;
};
struct hknpMotionIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType {};
	unsigned __int64 m_userData;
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
	hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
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
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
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
class hknpConstraintCinfo
{
public:
	hkRefPtr<hkpConstraintData> m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
template<> class hknpGrid<hknpCsAtomJacRange>
{
public:
	hkArray<hknpCsAtomJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
	struct ThreadData;
	unsigned char pad_0008[0x8];
	hknpCsContactJacGrid m_jacMovingGrid;
	hknpCsContactJacGrid m_jacFixedGrid;
	hknpCsAtomJacGrid m_jacConstraintsGrid;
	hkBlockStream<unsigned char> m_contactSolverTempsStream;
	hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
	hknpSimulationContext* m_simulationContext;
	unsigned char pad_0158[0x8];
};
struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() { m_check->releaseReadAccess(); }
};

inline const hknpBody& hkl_getBody(hknpBodyId bodyId, hknpWorld* world)
{
    hkl_ReadCheck check(&world->m_threadSafetyCheck);
    return world->m_bodyManager.m_bodies[(int)bodyId.value()];
}

inline const hknpMotion& hkl_getMotion(hknpMotionId motionId, hknpWorld* world)
{
    hkl_ReadCheck check(&world->m_threadSafetyCheck);
    return world->m_motionManager.m_motions[(int)motionId.value()];
}

void hknpCharacterRigidBody::setAngularVelocity(hkVector4f const & newAVel)
{
    const hknpBody& body = hkl_getBody(m_bodyId, m_world);
    const hknpMotion& motion = hkl_getMotion(body.m_motionId, m_world);
    hkVector4f currentAVel;
    currentAVel._setRotatedDir(motion.m_orientation, motion.m_angularVelocity);
    hkVector4f diff;
    diff.setSub(newAVel, currentAVel);
    if (!diff.allEqualZero<3>(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
    {
        hkVector4f linVel = motion.m_linearVelocity;
        m_world->setBodyVelocity(m_bodyId, linVel, newAVel);
    }
}
}   // namespace ns_hknpCharacterRigidBody_setAngularVelocity
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a724e0  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:778
namespace ns_hknpCharacterRigidBody_setPosition {
extern "C" void hknpThreadSafetyCheck_acquireReadAccess(void* self);
extern "C" void hknpThreadSafetyCheck_releaseReadAccess(void* self);
extern "C" void hknpWorld_setBodyTransform(void* self, uint32_t a, void* b, uint32_t c);

class hknpWorld;
struct hknpCharacterRigidBody {
    uint8_t unk00[0x10];
    int32_t m_bodyId;
    uint8_t unk14[0xc];
    void* m_world;
};

struct Sub {
    uint8_t unk00[0x20];
    void* unk20;
};

extern "C" void hknpCharacterRigidBody_setPosition(hknpCharacterRigidBody* self, void* position)
{
    Sub* sub = static_cast<Sub*>(self->m_world);
    int64_t idx = self->m_bodyId;
    hknpThreadSafetyCheck_acquireReadAccess(reinterpret_cast<uint8_t*>(sub) + 0x690);
    uint8_t* base = static_cast<uint8_t*>(sub->unk20);
    uint8_t* elem = base + (idx + idx * 8) * 0x10;
    hknpThreadSafetyCheck_releaseReadAccess(reinterpret_cast<uint8_t*>(sub) + 0x690);
    uint8_t transform[0x40];
    __m128 v0 = _mm_load_ps(reinterpret_cast<const float*>(elem));
    _mm_store_ps(reinterpret_cast<float*>(transform), v0);
    __m128 v1 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(transform + 0x10), v1);
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(transform + 0x20), v2);
    __m128 v3 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x30));
    _mm_store_ps(reinterpret_cast<float*>(transform + 0x30), v3);
    __m128 v4 = _mm_load_ps(reinterpret_cast<const float*>(position));
    _mm_store_ps(reinterpret_cast<float*>(transform + 0x30), v4);
    hknpWorld_setBodyTransform(self->m_world, static_cast<uint32_t>(self->m_bodyId), transform, 1);
}
}   // namespace ns_hknpCharacterRigidBody_setPosition

// @f4 0x141a725c0  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:736
// Same code as 0x141f6acc0 (matched). Original name unknown.
struct Obj {
    char m_pad_0x0[0x70];
    int m_value;
};

void hknpCharacterRigidBody_onPreCollideSignal(Obj* self) { self->m_value = 0; }

// @f4 0x141a72890  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:411
namespace ns_hknpCharacterRigidBody_onPostSolveSignal {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct hknpCharacterRigidBody;
struct hknpCharacterRigidBodyListener;

struct hknpCharacterRigidBody
{
    uint8_t pad0[0x28];
    hknpCharacterRigidBodyListener* m_listener; // +0x28
    void onPostSolveSignal();
};

struct hknpCharacterRigidBodyListener
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void filterContactPoint();
    virtual void onPostCollide();
    virtual void onPostSolve(void*);
};


void hknpCharacterRigidBody::onPostSolveSignal()
{
    if (m_listener != 0)
    {
        m_listener->onPostSolve(this);
        return;
    }
}
}   // namespace ns_hknpCharacterRigidBody_onPostSolveSignal

// @f4 0x141a728b0  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:221
// Same code as 0x1400d9800 (matched). Original name unknown.
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};

void hknpCharacterRigidBody_onCollisionDetectedForwarder(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s4();
    return;
}

// @f4 0x141a728c0  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.cpp:633
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_END")
namespace ns_hknpCharacterRigidBody_getGround_ContactPointInfo {
// hknpCharacterRigidBody::getGround (three-argument overload): averages the supporting
// contacts into ground -- surface normal and velocity are accumulated over the contact
// indices, each contact's point velocity (or its material's surface velocity) scaled by
// its sticky factor, then the normal is normalized and the sums divided by the count.
// Written after the Havok 2014.1.0 SDK headers (hkMonitorStream.h/.inl, hkThreadLocalData.h,
// hkContactPoint.h/.inl, hkFreeListArray.h, hkVector4f and hkSimdFloat32 in the shared
// prelude), whose HK_FORCE_INLINE is __forceinline on this compiler. The hknp world, body,
// motion, material and surface-velocity types are private stand-ins from their recorded
// layouts until include/ has them; the thread-local monitor slot is a placeholder global.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h and .inl
class hkMonitorStream
{
public:
    static inline hkMonitorStream* getInstancePtr();
    static inline hkMonitorStream& getInstance();

    __forceinline char* getEnd() { return m_end; }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_time1;
        __forceinline void setTime() { m_time0 = static_cast<uint32_t>(__rdtsc()); }
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;   // hkMonitorStream::hkMonitorStream__m_instance

inline hkMonitorStream* hkMonitorStream::getInstancePtr()
{
    return hkMonitorStream_m_instance.getData();
}

inline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *getInstancePtr();
}

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl (HK_TIMER_BEGIN / HK_TIMER_END)
#define HK_TIMER_BEGIN(NAME, OBJECT) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "Tt" NAME; h->setTime(); mStream.setEnd(reinterpret_cast<char*>(h + 1)); } }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "Et"; h->setTime(); mStream.setEnd(reinterpret_cast<char*>(h + 1)); } }

// src: Havok 2014.1.0 SDK, Common/Base/Types/Physics/ContactPoint/hkContactPoint.h and .inl
class hkContactPoint
{
public:
    const hkVector4f& getPosition() const { return m_position; }
    const hkVector4f& getNormal() const { return m_separatingNormal; }
    hkReal getDistance() const { return m_separatingNormal(3); }

    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

struct hknpMaterial;
struct hknpMotionId
{
    operator int() const { return m_id; }
    int m_id;
};
struct hknpBodyId
{
    operator int() const { return m_id; }
    int m_id;
};
struct hknpMaterialId
{
    operator int() const { return m_id; }
    uint16_t m_id;
};

// Private stand-in from the recorded layout (size 0x38).
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadAccess
    {
        ReadAccess(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
        ~ReadAccess() { m_check->releaseReadAccess(); }
        hknpThreadSafetyCheck* m_check;
    };

    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };

    State m_state;
    uint8_t unknown004[4];
    uint8_t unknown008[0x28];
    hkBool m_enabled;
    uint8_t unknown031[7];
};

// Private stand-in from the recorded layout (size 0x90).
struct hknpBody
{
    enum Flags { IS_STATIC = 1, IS_DYNAMIC = 2, IS_KEYFRAMED = 4, IS_ACTIVE = 8 };

    hkTransformf m_transform;
    int m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    uint8_t unknown050[0x10];
    uint32_t m_id;
    uint32_t m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    uint32_t m_broadPhaseId;
    hknpMaterialId m_materialId;
    uint8_t unknown072[0x1e];
};

// Private stand-in: only the size (0x80) and getPointVelocity are needed here.
class hknpMotion
{
public:
    void getPointVelocity(const hkVector4f& point, hkVector4f& velocityOut) const;

    uint8_t unknown000[0x80];
};

// Private stand-in from the recorded layout (size 0x50); only m_surfaceVelocity is read here.
class hknpSurfaceVelocity;
struct hknpMaterial
{
    uint8_t unknown000[0x30];
    hknpSurfaceVelocity* m_surfaceVelocity;
    uint8_t unknown038[0x18];
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/FreeListArray/hkFreeListArray.h
struct hknpMaterialEntries
{
    const hknpMaterial& operator[](int index) const { return m_elements[index]; }

    hkArray<hknpMaterial, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

// Private stand-in from the recorded layout (entries at 0x28).
class hknpMaterialLibrary
{
public:
    uint8_t unknown000[0x28];
    hknpMaterialEntries m_entries;
};

// Private stand-in: calcSurfaceVelocity sits in slot 4 (byte offset 0x20) of the recorded
// vtable; the slots before it are named by their byte offsets.
class hknpSurfaceVelocity
{
public:
    virtual ~hknpSurfaceVelocity();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void calcSurfaceVelocity(const hkVector4f& point, const hkVector4f& normal, const hkTransformf& transform, hkVector4f* linearVelocity, hkVector4f* angularVelocity) const = 0;
};

// Private stand-in from the recorded member offsets; total size not proven.
class hknpWorld
{
public:
    const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadAccess access(m_threadSafetyCheck);
        return m_bodies[bodyId];
    }
    const hknpMotion& getMotionUnchecked(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::ReadAccess access(m_threadSafetyCheck);
        return m_motions[motionId];
    }
    hknpMaterialLibrary* getMaterialLibraryUnchecked() const
    {
        hknpThreadSafetyCheck::ReadAccess access(m_threadSafetyCheck);
        return m_materialLibrary;
    }

    uint8_t unknown000[0x20];
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    uint8_t unknown030[0xb0];
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    uint8_t unknown0f0[0x4d8];
    hknpMaterialLibrary* m_materialLibrary;
    uint8_t unknown5d0[0xc0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PDB 1.10.155 (member layout)
// Private stand-in for the listener member type, which this function does not touch.
struct hknpCharacterRigidBodyListener;
struct hknpCharacterSurfaceInfo
{
    enum SupportedState { };

    hkBool m_isSurfaceDynamic;
    hkEnum<SupportedState, unsigned char> m_supportedState;
    uint8_t unknown002[2];
    float m_surfaceDistanceExcess;
    uint8_t unknown008[8];
    hkVector4f m_surfaceNormal;
    hkVector4f m_surfaceVelocity;
};

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    struct ContactPointInfo
    {
        enum ContactType { };

        hkContactPoint m_contactPoint;
        hknpBodyId m_otherBodyId;
        float m_stickyFactor;
        uint32_t m_characterShapeKey;
        uint32_t m_otherBodyShapeKey;
        hkEnum<ContactType, unsigned char> m_contactType;
        hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
        uint8_t unknown032[0xe];
    };

protected:
    void getGround(const hkArray<int, hkContainerHeapAllocator>& contactIndices, hknpCharacterSurfaceInfo& ground, const hkArray<ContactPointInfo, hkContainerHeapAllocator>& manifold) const;   // src: PC_PDB_2019 0x141a728c0

private:
    hknpBodyId m_bodyId;
    uint8_t unknown014[4];
    const hknpShape* m_shape;
    hknpWorld* m_world;
    hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
    hkVector4f m_up;
    float m_maxSlopeCosine;
    float m_maxSpeedForSimplexSolver;
    float m_supportDistance;
    float m_hardSupportDistance;
    hkVector4f m_acceleration;
    float m_maxForce;
    uint8_t unknown064[4];
    hkArray<ContactPointInfo, hkContainerHeapAllocator> m_manifold;
};

void hknpCharacterRigidBody::getGround(const hkArray<int, hkContainerHeapAllocator>& contactIndices, hknpCharacterSurfaceInfo& ground, const hkArray<ContactPointInfo, hkContainerHeapAllocator>& manifold) const
{
    HK_TIMER_BEGIN("getGround", HK_NULL);

    ground.m_surfaceVelocity.setZero();
    ground.m_surfaceNormal.setZero();
    ground.m_surfaceDistanceExcess = 0.0f;
    ground.m_isSurfaceDynamic = false;

    const int numContactIndices = contactIndices.getSize();
    for (int i = 0; i < numContactIndices; ++i)
    {
        const ContactPointInfo& contactPointInfo = manifold[contactIndices[i]];

        ground.m_surfaceNormal.add(contactPointInfo.m_contactPoint.getNormal());
        ground.m_surfaceDistanceExcess += contactPointInfo.m_contactPoint.getDistance();

        const hknpBody& otherBody = m_world->getBodyUnchecked(contactPointInfo.m_otherBodyId);
        if ((otherBody.m_flags & hknpBody::IS_STATIC) == 0)
        {
            const hknpMotion& otherMotion = m_world->getMotionUnchecked(otherBody.m_motionId);

            hkVector4f pointVelocity;
            otherMotion.getPointVelocity(contactPointInfo.m_contactPoint.getPosition(), pointVelocity);

            ground.m_surfaceVelocity.addMul(hkSimdFloat32::fromFloat(contactPointInfo.m_stickyFactor), pointVelocity);

            if ((otherBody.m_flags & hknpBody::IS_KEYFRAMED) == 0)
            {
                ground.m_isSurfaceDynamic = true;
            }
        }

        const hknpMaterialLibrary* materialLibrary = m_world->getMaterialLibraryUnchecked();
        const hknpMaterial& material = materialLibrary->m_entries[otherBody.m_materialId];
        if (material.m_surfaceVelocity)
        {
            hkVector4f surfLinVel = hkVector4f::getZero();
            hkVector4f surfAngVel = hkVector4f::getZero();
            material.m_surfaceVelocity->calcSurfaceVelocity(contactPointInfo.m_contactPoint.getPosition(), contactPointInfo.m_contactPoint.getNormal(), otherBody.m_transform, &surfLinVel, &surfAngVel);

            ground.m_surfaceVelocity.addMul(hkSimdFloat32::fromFloat(contactPointInfo.m_stickyFactor), surfLinVel);
        }
    }

    ground.m_surfaceNormal.normalize3();

    hkSimdFloat32 portion;
    portion.setFromInt32(numContactIndices);
    portion.setReciprocal(portion);

    ground.m_surfaceVelocity.mul(portion);
    ground.m_surfaceDistanceExcess *= portion.getReal();

    if (ground.m_isSurfaceDynamic)
    {
        ground.m_surfaceDistanceExcess = 0.01f;
    }
    else
    {
        ground.m_surfaceDistanceExcess -= m_hardSupportDistance;
    }

    HK_TIMER_END();
}
}   // namespace ns_hknpCharacterRigidBody_getGround_ContactPointInfo
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_END")

// @f4 0x141a73630  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hknpEventHandlerInput_hknpCharacterRigidBody {
// hkSignal2_subscribe_hknpEventHandlerInput_hknpCharacterRigidBody: subscribes a member function of a hknpCharacterRigidBody to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);



// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_hknpEventHandlerInput_hknpCharacterRigidBody(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: RTTI (class name)
class __single_inheritance hknpCharacterRigidBody;

typedef hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> SignalType;
typedef void (hknpCharacterRigidBody::*SlotMethod)(const hknpEventHandlerInput&, const hknpEvent&);

template SignalType::Slot* SignalType::hkSignal2_subscribe_hknpEventHandlerInput_hknpCharacterRigidBody<hknpCharacterRigidBody, SlotMethod>(hknpCharacterRigidBody* object, SlotMethod method, const char* name);
}   // namespace ns_hkSignal2_subscribe_hknpEventHandlerInput_hknpCharacterRigidBody

// @f4 0x141a736c0  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal1_subscribe_hknpWorld_hknpCharacterRigidBody {
// hkSignal1_subscribe_hknpWorld_hknpCharacterRigidBody: subscribes a member function of a hknpCharacterRigidBody to a Havok one-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);



// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the one-argument signal)
template <typename P0>
struct hkSignal1 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal1_subscribe_hknpWorld_hknpCharacterRigidBody(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;

// src: RTTI (class name)
class __single_inheritance hknpCharacterRigidBody;

typedef hkSignal1<hknpWorld*> SignalType;
typedef void (hknpCharacterRigidBody::*SlotMethod)(hknpWorld*);

template SignalType::Slot* SignalType::hkSignal1_subscribe_hknpWorld_hknpCharacterRigidBody<hknpCharacterRigidBody, SlotMethod>(hknpCharacterRigidBody* object, SlotMethod method, const char* name);
}   // namespace ns_hkSignal1_subscribe_hknpWorld_hknpCharacterRigidBody

// @f4 0x141a73750  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hknpStepInput_hknpCharacterRigidBody {
// hkSignal2_subscribe_hknpStepInput_hknpCharacterRigidBody: subscribes a member function of a hknpCharacterRigidBody to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);



// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_hknpStepInput_hknpCharacterRigidBody(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;

// src: RTTI (class name)
class __single_inheritance hknpCharacterRigidBody;

typedef hkSignal2<hknpWorld*, const hknpStepInput&> SignalType;
typedef void (hknpCharacterRigidBody::*SlotMethod)(hknpWorld*, const hknpStepInput&);

template SignalType::Slot* SignalType::hkSignal2_subscribe_hknpStepInput_hknpCharacterRigidBody<hknpCharacterRigidBody, SlotMethod>(hknpCharacterRigidBody* object, SlotMethod method, const char* name);
}   // namespace ns_hkSignal2_subscribe_hknpStepInput_hknpCharacterRigidBody

// @f4 0x141a737e0  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hknpSolverData_hknpCharacterRigidBody {
// hkSignal2_subscribe_hknpSolverData_hknpCharacterRigidBody: subscribes a member function of a hknpCharacterRigidBody to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);



// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_hknpSolverData_hknpCharacterRigidBody(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
class hknpSolverData;

// src: RTTI (class name)
class __single_inheritance hknpCharacterRigidBody;

typedef hkSignal2<hknpWorld*, hknpSolverData*> SignalType;
typedef void (hknpCharacterRigidBody::*SlotMethod)(hknpWorld*, hknpSolverData*);

template SignalType::Slot* SignalType::hkSignal2_subscribe_hknpSolverData_hknpCharacterRigidBody<hknpCharacterRigidBody, SlotMethod>(hknpCharacterRigidBody* object, SlotMethod method, const char* name);
}   // namespace ns_hkSignal2_subscribe_hknpSolverData_hknpCharacterRigidBody

// @f4 0x141a73a40  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpCharacterRigidBody {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_hknpCharacterRigidBody(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hknpCharacterRigidBody

// @f4 0x141a73ab0  Havok/common/base/types/hkrefptr.inl:61
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hknpCharacterRigidBodyListener_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}

// @f4 0x141a73b20  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hknpEventHandlerInput_hknpCharacterRigidBody {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_hknpEventHandlerInput_hknpCharacterRigidBody()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hknpEventHandlerInput_hknpCharacterRigidBody

// @f4 0x141a73b50  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal1_MemberSlot_operator_new_hknpWorld_hknpCharacterRigidBody {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal1_MemberSlot_operator_new_hknpWorld_hknpCharacterRigidBody()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal1_MemberSlot_operator_new_hknpWorld_hknpCharacterRigidBody

// @f4 0x141a73b80  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hknpStepInput_hknpCharacterRigidBody {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_hknpStepInput_hknpCharacterRigidBody()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hknpStepInput_hknpCharacterRigidBody

// @f4 0x141a73bb0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hknpSolverData_hknpCharacterRigidBody {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_hknpSolverData_hknpCharacterRigidBody()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hknpSolverData_hknpCharacterRigidBody

// @f4 0x141a73be0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hknpEventHandlerInput_hknpCharacterRigidBody {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_hknpEventHandlerInput_hknpCharacterRigidBody(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hknpEventHandlerInput_hknpCharacterRigidBody

// @f4 0x141a73c20  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal1_MemberSlot_operator_delete_hknpWorld_hknpCharacterRigidBody {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal1_MemberSlot_operator_delete_hknpWorld_hknpCharacterRigidBody(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal1_MemberSlot_operator_delete_hknpWorld_hknpCharacterRigidBody

// @f4 0x141a73c60  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hknpStepInput_hknpCharacterRigidBody {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_hknpStepInput_hknpCharacterRigidBody(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hknpStepInput_hknpCharacterRigidBody

// @f4 0x141a73ca0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hknpSolverData_hknpCharacterRigidBody {
extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
}

// Stand-in for the thread-local block whose field 0x58 holds the allocator.
struct ThreadBlock {
    uint8_t pad[0x58];
};

// Stand-in allocator: the second virtual slot frees a block of a given size.
struct hkMemoryAllocator {
    virtual void Reserve();
    virtual void Commit();
    virtual void Release(void* block, uint32_t size);
};

struct ThreadState : ThreadBlock {
    hkMemoryAllocator* allocator;
};

// Release a thread-local block through the allocator installed for this thread.
void hkSignal2_MemberSlot_operator_delete_hknpSolverData_hknpCharacterRigidBody(void* p) {
    if (!p)
        return;

    ThreadState* state = (ThreadState*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    state->allocator->Release(p, 0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hknpSolverData_hknpCharacterRigidBody

// @f4 0x141a73ce0  Havok/common/base/types/hkSignalSlots.hxx:19
namespace ns_hkSignal2_Slot_operator_delete_hknpSolverData {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_Slot_operator_delete_hknpSolverData(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal2_Slot_operator_delete_hknpSolverData

// @f4 0x141a73d20  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.h:90
namespace ns_hknpCharacterRigidBody_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);


// The slot of the calling thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The per-thread set of allocators.
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    uint64_t unk00;
    uint64_t m_stack_m_impl;
    uint64_t unk10;
    uint64_t m_stack_m_cur;
    uint64_t m_stack_m_end;
    uint64_t m_stack_m_firstNonLifoEnd;
    uint64_t m_stack_m_cachedEmptySlab;
    uint64_t m_stack_m_slabAllocator;
    uint64_t m_stack_m_largeAllocator;
    uint64_t m_stack_m_internalAllocator;
    uint64_t m_temp;
    hkMemoryAllocator* heap;
};

// The header of a reference-counted Havok object: the vtable, then the size it was allocated with.
struct hkReferencedHeader {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

// Frees an object's memory: with the size recorded in its header, or with `size` when none was recorded.
void hknpCharacterRigidBody_operator_delete(hkReferencedHeader* p, size_t nbytes)
{
    hkMemoryRouter::getInstance().heap->blockFree(
        p, static_cast<int>((p->memSize == 0xFFFF) ? nbytes : p->memSize));
}
}   // namespace ns_hknpCharacterRigidBody_operator_delete

// @f4 0x141a73d80  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hknpCharacterRigidBodyListener_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x141a73e80
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpEventHandlerInput_hknpCharacterRigidBody {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpCharacterRigidBody; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpCharacterRigidBody(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpEventHandlerInput_hknpCharacterRigidBody

// @f4 0x141a73ec0
namespace ns_hkSignal1_MemberSlot_scalar_deleting_dtor_hknpWorld_hknpCharacterRigidBody {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal1_MemberSlot_scalar_deleting_dtor_hknpWorld_hknpCharacterRigidBody(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkSignal1_MemberSlot_scalar_deleting_dtor_hknpWorld_hknpCharacterRigidBody

// @f4 0x141a73f00
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpStepInput_hknpCharacterRigidBody {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal2_MemberSlot_scalar_deleting_dtor_hknpStepInput_hknpCharacterRigidBody(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpStepInput_hknpCharacterRigidBody

// @f4 0x141a73f40
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpSolverData_hknpCharacterRigidBody {
// Deleting destructor of the hkSignal2 member slot that calls a hknpCharacterRigidBody handler: resets the object to
// hkSlot and returns its 32 bytes to the thread's Havok heap when asked to.  The derived class is a stand-in for the
// hkSignal2<...>::MemberSlot<...> specialisation.  src: RTTI (hkSlot)


struct hkMemoryRouter
{
	uint64_t unk00;              // 00
	uint64_t m_stack_m_impl;              // 08
	uint64_t unk10;              // 10
	uint64_t m_stack_m_cur;              // 18
	uint64_t m_stack_m_end;              // 20
	uint64_t m_stack_m_firstNonLifoEnd;              // 28
	uint64_t m_stack_m_cachedEmptySlab;              // 30
	uint64_t m_stack_m_slabAllocator;              // 38
	uint64_t m_stack_m_largeAllocator;              // 40
	uint64_t m_stack_m_internalAllocator;              // 48
	uint64_t m_temp;              // 50
	hkMemoryAllocator* heap;     // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router

class hkSlot  // src: RTTI
{
public:
	virtual ~hkSlot() {}

	uint64_t m_next_m_ptrAndInt;  // 08
	uint64_t m_object;  // 10
	uint64_t unk18;  // 18
};

template <class Owner>
class hkMemberSlot : public hkSlot
{
public:
	hkMemberSlot() {}

	static void operator delete(void* a_memory, size_t a_size)
	{
		static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(a_memory, (int32_t)a_size);
	}
};

class hknpCharacterRigidBody;  // src: RTTI

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template hkMemberSlot<hknpCharacterRigidBody>::hkMemberSlot();
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpSolverData_hknpCharacterRigidBody

// @f4 0x141a73f80
namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hknpSolverData {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpSolverDataSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpSolverDataSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hknpSolverData

// @f4 0x141a73fc0
namespace ns_hknpCharacterRigidBody_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCharacterRigidBody_dtor(void* self);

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
    hknpCharacterRigidBody_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCharacterRigidBody_scalar_deleting_dtor

// @f4 0x141a74020  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clearAndDeallocate {
struct ContactPointInfo { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    ContactPointInfo* data;
    int count;
    int capacity;
    void hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(ContactPointInfo));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clearAndDeallocate

// @f4 0x141a74080  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkSurfaceConstraintInfo_expandOne {
struct hkSurfaceConstraintInfo { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    hkSurfaceConstraintInfo* data;
    int count;
    int capacity;
    hkSurfaceConstraintInfo& hkArrayBase_hkSurfaceConstraintInfo_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
hkSurfaceConstraintInfo& Array::hkArrayBase_hkSurfaceConstraintInfo_expandOne(Allocator& alloc)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, this, sizeof(hkSurfaceConstraintInfo));
    return data[count++];
}
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInfo_expandOne

// @f4 0x141a740d0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_pushBack {
// Havok's memory allocator interface (only passed through here).
struct hkMemoryAllocator;

// hkArrayUtil::_reserveMore: grows an array's storage by one step.
void hkArrayUtil_reserveMore(hkMemoryAllocator* a_allocator, void* a_array, int a_elementSize);

// A 64-byte item of four SIMD vectors (a 4x4 matrix or transform).
struct ContactPointInfo {
    __m128 m_col0;
    __m128 m_col1;
    __m128 m_col2;
    __m128 m_col3;
};

// Havok's dynamic array base with the allocator passed in.
struct Matrix4Array {
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_pushBack(hkMemoryAllocator& a_allocator, const ContactPointInfo& a_item);

    ContactPointInfo* m_data;  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

// Appends a copy of a_item, growing the storage through the allocator first when the array is full.
void Matrix4Array::hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_pushBack(hkMemoryAllocator& alloc, const ContactPointInfo& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(&alloc, this, sizeof(ContactPointInfo));
    new (m_data + m_size) ContactPointInfo(t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_pushBack

// @f4 0x141a74140  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_reserve

// @f4 0x141a74190  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_hknpEventHandlerInput_hknpCharacterRigidBody {
struct Object
{
    void hkSignal2_MemberSlot_call_hknpEventHandlerInput_hknpCharacterRigidBody();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal2_MemberSlot_call_hknpEventHandlerInput_hknpCharacterRigidBody()
{
    callback(context);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hknpEventHandlerInput_hknpCharacterRigidBody

// @f4 0x141a741a0  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal1_MemberSlot_call_hknpWorld_hknpCharacterRigidBody {
struct Object
{
    void hkSignal1_MemberSlot_call_hknpWorld_hknpCharacterRigidBody();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal1_MemberSlot_call_hknpWorld_hknpCharacterRigidBody()
{
    callback(context);
}
}   // namespace ns_hkSignal1_MemberSlot_call_hknpWorld_hknpCharacterRigidBody

// @f4 0x141a741b0  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_hknpStepInput_hknpCharacterRigidBody {
struct Object
{
    void hkSignal2_MemberSlot_call_hknpStepInput_hknpCharacterRigidBody();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal2_MemberSlot_call_hknpStepInput_hknpCharacterRigidBody()
{
    callback(context);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hknpStepInput_hknpCharacterRigidBody

// @f4 0x141a741c0  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_hknpSolverData_hknpCharacterRigidBody {
struct Object
{
    void hkSignal2_MemberSlot_call_hknpSolverData_hknpCharacterRigidBody();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal2_MemberSlot_call_hknpSolverData_hknpCharacterRigidBody()
{
    callback(context);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hknpSolverData_hknpCharacterRigidBody

// @f4 0x141a741d0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clear {
// hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clear();
};

void Object::hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_clear

// @f4 0x141a741e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpCharacterRigidBody {
// src: reasoned name unknown; kept as the placeholder.

// Allocator interface whose fifth virtual releases a block of a given byte size.
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

// Array of 64-byte elements; the top bit of the capacity marks storage it does not own.
struct LocalArray {
    void* data;
    uint32_t size;
    uint32_t capacity;

    void FreeBuffer() {
        if (!(capacity & 0x80000000)) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->Deallocate(data, (capacity & 0x3fffffff) * 64);
        }
        data = 0;
        capacity = 0x80000000;
    }

    void hkArray_clearAndDeallocate_hknpCharacterRigidBody();
};

// Empties the array and releases its buffer when it owns one.
void LocalArray::hkArray_clearAndDeallocate_hknpCharacterRigidBody()
{
    size = 0;
    FreeBuffer();
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpCharacterRigidBody

// @f4 0x141a74240  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkSurfaceConstraintInfo_hkContainerHeapAllocator_expandOne {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct hkSurfaceConstraintInfo { uint64_t d[8]; };
struct hkArray16 { hkSurfaceConstraintInfo* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
hkSurfaceConstraintInfo* hkArray_hkSurfaceConstraintInfo_hkContainerHeapAllocator_expandOne(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(hkSurfaceConstraintInfo));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace ns_hkArray_hkSurfaceConstraintInfo_hkContainerHeapAllocator_expandOne

// @f4 0x141a742d0  Havok/physics/physics/collide/narrowphase/hknpManifold.inl:94
extern "C" {
extern __declspec(align(16)) const __m128 g_vectorfConstants_2_m128_f32_0;
extern __declspec(align(16)) const __m128 g_vectorfConstants_3_m128_f32_0;
}

struct Vec4 { __m128 m_quad; };

struct hknpPaddedManifold0
{
    int m_numPoints;                           // 0x00
    float m_minimumDistance;                   // 0x04
    unsigned char pad08[8];                    // 0x08
    Vec4 m_normal;                       // 0x10
    unsigned char pad20[0x10];                 // 0x20
    float m_distances[4];                      // 0x30
    Vec4 m_positions[4];                 // 0x40
    Vec4 m_gskPosition;                  // 0x80
    unsigned char m_manifoldType;              // 0x90
    unsigned char pad91[1];                    // 0x91
    unsigned char m_isNewSurface;              // 0x92
    unsigned char m_isNewManifold;             // 0x93
    int m_numVerticesOfQuad;                   // 0x94
    const void* m_materialB;                   // 0x98
    unsigned int m_shapeKeyA;                  // 0xa0
    unsigned int m_shapeKeyB;                  // 0xa4
    void* m_collisionCache;                    // 0xa8
    void* m_collisionCacheInMainMemory;        // 0xb0
    unsigned char padB8[0x28];                 // 0xb8
    Vec4 m_invInertiaAndMassFactorA;     // 0xe0
    Vec4 m_invInertiaAndMassFactorB;     // 0xf0

    void init(const Vec4& normal, const Vec4& position, float distance);
};

// src: PC_PDB_2019 0x141a742d0
void hknpPaddedManifold0::init(const Vec4& normal, const Vec4& position, float distance)
{
    __m128 fill = g_vectorfConstants_2_m128_f32_0;
    __m128* current = reinterpret_cast<__m128*>(this);
    for (int index = 15; index >= 0; --index)
    {
        __m128* destination = current;
        ++current;
        *destination = fill;
    }

    int* numPoints = &m_numPoints;
    m_isNewSurface = 1;
    m_isNewManifold = 1;
    m_shapeKeyA = 0xFFFFFFFF;
    m_shapeKeyB = 0xFFFFFFFF;
    m_invInertiaAndMassFactorA.m_quad = g_vectorfConstants_3_m128_f32_0;
    m_invInertiaAndMassFactorB.m_quad = g_vectorfConstants_3_m128_f32_0;
    *numPoints = 1;

    m_distances[0] = distance;
    m_distances[1] = distance;
    m_distances[2] = distance;
    m_distances[3] = distance;
    m_minimumDistance = distance;

    __m128 positionQuad = position.m_quad;
    m_positions[0].m_quad = positionQuad;
    m_positions[1].m_quad = positionQuad;
    m_positions[2].m_quad = positionQuad;
    m_positions[3].m_quad = positionQuad;
    m_normal.m_quad = normal.m_quad;
}

// @f4 0x141a74360  Havok/physics/physics/collide/narrowphase/hknpManifold.inl:45
namespace ns_hknpPaddedManifold_0_initCommon {
extern const __m128 g_vectorfConstants_2_m128_f32_0;
extern const __m128 g_vectorfConstants_3_m128_f32_0;

union Blk {
    __m128 slot[16];
    struct {
        uint8_t pad0[0x92];
        bool enabledA;
        bool enabledB;
        uint8_t pad1[0xc];
        uint64_t key;
        uint8_t pad2[0x38];
        __m128 colorA;
        __m128 colorB;
    };
};

extern "C" void hknpPaddedManifold_0_initCommon(Blk* self)
{
    const __m128 zero = g_vectorfConstants_2_m128_f32_0;
    __m128* p = self->slot;
    for (int i = 15; i >= 0; --i)
        _mm_store_ps((float*)p++, zero);
    self->enabledA = true;
    self->enabledB = true;
    self->key = (uint64_t)-1;
    self->colorA = g_vectorfConstants_3_m128_f32_0;
    self->colorB = g_vectorfConstants_3_m128_f32_0;
}
}   // namespace ns_hknpPaddedManifold_0_initCommon

// @f4 0x141a743b0  Havok/physics/physics/collide/event/hknpCollideEvents.inl:39
struct Record {
    char unk00[0x24];
    unsigned int flags;  // 24
};

struct View {
    char unk00[0x20];
    Record* record;  // 20
};

// src: reasoned; the record flag bit 21 (0x200000). Name unknown.
unsigned int hknpManifoldProcessedEvent_involvesTriggerMaterial(const View* view)
{
    return view->record->flags & 0x200000;
}

// @f4 0x141a743c0  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBody.inl:14
namespace ns_hknpCharacterRigidBody_isActive {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0xc];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x478];
    Object4* m4a0; // +0x4a0
    uint8_t pad4a8[0x1e8];
    unsigned char m690; // +0x690
};

struct Object3
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x37];
    int m78; // +0x78
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object5
{
    uint8_t pad0[0x59];
    unsigned char m59; // +0x59
};

struct Object6
{
    unsigned char m0; // +0x0
};

void hknpThreadSafetyCheck_acquireReadAccess(void*, void*);
void hknpThreadSafetyCheck_releaseReadAccess(void*);

void* hknpCharacterRigidBody_isActive(Object* apArg1, Object6* apArg2)
{
    Object2* value = apArg1->m20;
    __int64 value2 = (__int64)apArg1->m10;
    hknpThreadSafetyCheck_acquireReadAccess(&apArg1->m20->m690, apArg2);
    Object3* value3 = (Object3*)((uint8_t*)value->m20 + (value2 * 144));
    hknpThreadSafetyCheck_releaseReadAccess(&value->m690);
    if ((value3->m40 & 8) == 0)
    {
        Object5* sub = (Object5*)((void**)apArg1->m20->m4a0->m18)[(__int64)value3->m78];
        if (sub->m59 != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
        apArg2->m0 = 0;
    }
    else
    {
        apArg2->m0 = 1;
    }
    return apArg2;
}
}   // namespace ns_hknpCharacterRigidBody_isActive

// @f4 0x141a74470  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal2_MemberSlot_matchMethod_hknpEventHandlerInput_hknpCharacterRigidBody(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}

// @f4 0x141a74490  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal1_MemberSlot_matchMethod_hknpWorld_hknpCharacterRigidBody(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}

// @f4 0x141a744b0  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal2_MemberSlot_matchMethod_hknpStepInput_hknpCharacterRigidBody(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}

// @f4 0x141a744d0  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal2_MemberSlot_matchMethod_hknpSolverData_hknpCharacterRigidBody(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}

// @f4 0x141a744f0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hknpCharacterRigidBody {
struct ContactPointInfo
{
    __m128 columns[4];
};

struct MatrixArray
{
    ContactPointInfo* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern HeapAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(HeapAllocator* allocator, MatrixArray* array, uint32_t elementSize);

void hkArray_pushBack_hknpCharacterRigidBody(MatrixArray* array, const ContactPointInfo& e)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, sizeof(ContactPointInfo));
    }
    new (array->entries + array->count) ContactPointInfo(e);
    ++array->count;
}
}   // namespace ns_hkArray_pushBack_hknpCharacterRigidBody

// @f4 0x141a74560  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_hknpCharacterRigidBody {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve_hknpCharacterRigidBody(hkArray32* self, int32_t* res, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_reserve_hknpCharacterRigidBody
