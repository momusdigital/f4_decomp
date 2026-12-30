#include "f4_common.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "types/hkbPhysicsInterface.h"
#include "types/hkbnpPhysicsInterface.h"

// hkQsTransformf::getIdentity() storage.
extern const hkQsTransformf hkQsTransformf_identityStorage_2;

// hkbContext::getWorldUpWS() and hkbContext::getPhysicsInterface(): members of the shared data-only class.
const hkVector4f& hkbContext_getWorldUpWS(const hkbContext* context);
hkbPhysicsInterface* hkbContext_getPhysicsInterface(const hkbContext* context);

struct hkBinaryReal
{
    float m_storage;

    inline hkBinaryReal(float value) : m_storage(value) {}
    inline operator float() const { return m_storage; }
};

struct hkbCharacterData
{
    hkUint64 unk00;
    hkUint64 unk08;
    hkUint64 unk10;
    hkUint64 unk18;
    hkUint64 unk20;
    hkUint64 unk28;
    hkUint64 unk30;
    hkUint64 unk38;
    hkUint64 unk40;
    hkUint64 unk48;
    hkVector4f m_modelUpMS;
};

struct hkbCharacterSetup
{
    hkUint64 unk00;
    hkUint64 unk08;
    hkUint64 unk10;
    hkUint64 unk18;
    hkUint64 unk20;
    hkUint64 unk28;
    hkUint64 unk30;
    hkUint64 unk38;
    hkbCharacterData* m_data;
};

struct hkbRagdollDriver
{
    hkUint64 unk00;
    hkUint64 unk08;
    hkUint64 unk10;
    hkUint64 unk18;
    hkQsTransformf m_lastPoseLocal;
};

class hkbCharacter
{
public:
    hkUint64 unk00;
    hkUint64 unk08;
    hkUint64 unk10;
    hkUint64 unk18;
    hkUint64 unk20;
    hkUint64 unk28;
    hkUint64 unk30;
    hkUint64 unk38;
    hkUint64 unk40;
    hkUint64 unk48;
    hkUint64 unk50;
    hkUint64 unk58;
    hkUint64 unk60;
    hkbRagdollDriver* m_ragdollDriver;
    hkUint64 unk70;
    hkbCharacterSetup* m_setup;
};

struct hkbGeneratorOutput::Tracks
{
    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkUint32 m_flags;
        hkUint32 m_type;
    };

    hkUint64 unk00;
    hkUint64 unk08;
    TrackHeader m_trackHeaders[1];

    inline const hkQsTransformf& getWorldFromModel() const
    {
        return *reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(this) + m_trackHeaders[0].m_dataOffset);
    }
};


struct hknpCharacterSurfaceInfo
{
    enum SupportedState
    {
        UNSUPPORTED = 0,
        SLIDING = 1,
        SUPPORTED = 2
    };

    hkBool m_isSurfaceDynamic;
    hkEnum<SupportedState, hkUint8> m_supportedState;
    float m_surfaceDistanceExcess;
    hkVector4f m_surfaceNormal;
    hkVector4f m_surfaceVelocity;

    __forceinline bool isValid() const
    {
        if (m_supportedState == UNSUPPORTED)
            return true;
        if (!m_surfaceNormal.isOk<3>() || !m_surfaceNormal.isNormalized<3>())
            return false;
        if (!m_surfaceVelocity.isOk<3>())
            return false;
        if (!hkMath::isFinite(m_surfaceDistanceExcess))
            return false;
        return true;
    }
};

class hknpCharacterMovementUtil
{
public:
    struct hknpMovementUtilInput
    {
        hkVector4f m_forward;
        hkVector4f m_up;
        hkVector4f m_surfaceNormal;
        hkVector4f m_currentVelocity;
        hkVector4f m_desiredVelocity;
        hkVector4f m_surfaceVelocity;
        float m_gain;
        float m_maxVelocityDelta;
        hkBool m_useMaxVelocityDelta;

        inline hknpMovementUtilInput()
        {
            m_useMaxVelocityDelta = false;
            m_gain = 0.95f;
        }
    };

    static void calculateMovement(const hknpMovementUtilInput& input, hkVector4f& velocityOut);
};

class hkbCharacterController : public hkReferencedObject
{
public:
    virtual void unknown4();
    virtual void integrate();
    virtual void isIntegratedWithPhysics();
    virtual void getPosition();
    virtual void setPosition();
    virtual void getLinearVelocity(hkVector4f& velocityOut) const;
    virtual void applyVelocityModifiers(const hkbContext& context, const hkbGeneratorOutput& currentOutput,
                                        const hkVector4f& desiredVelocity, hkBinaryReal gravityBlendFactor, float timestep,
                                        hkVector4f& newVelocityOut);
};


class hkbnpCharacterController : public hkbCharacterController  // src: PC_PDB_2019 0x141a6b830
{
public:
    virtual void applyVelocityModifiers(const hkbContext& context, const hkbGeneratorOutput& currentOutput,
                                        const hkVector4f& desiredVelocity, hkBinaryReal gravityBlendFactor, float timestep,
                                        hkVector4f& newVelocityOut);

    const hkbnpPhysicsInterface& m_physicsInterface;
    hknpCharacterSurfaceInfo m_groundInfo;
};

void hkbnpCharacterController::applyVelocityModifiers(const hkbContext& context, const hkbGeneratorOutput& currentOutput,
                                                      const hkVector4f& desiredVelocity, hkBinaryReal gravityBlendFactor,
                                                      float timestep, hkVector4f& newVelocityOut)  // src: PC_PDB_2019 0x141a6b830
{
    if (m_groundInfo.isValid() && m_groundInfo.m_supportedState == hknpCharacterSurfaceInfo::SUPPORTED &&
        gravityBlendFactor >= 1e-4f)
    {
        const hkVector4f& up = hkbContext_getWorldUpWS(&context);

        hkVector4f currentVelocity;
        hkVector4f modifiedVelocity;
        getLinearVelocity(currentVelocity);

        hknpCharacterMovementUtil::hknpMovementUtilInput muInput;
        if (context.m_character && context.m_character->m_setup && context.m_character->m_setup->m_data)
        {
            muInput.m_forward.setRotatedDir(currentOutput.m_tracks->getWorldFromModel().m_rotation,
                                            context.m_character->m_setup->m_data->m_modelUpMS);
        }
        else
        {
            if (!desiredVelocity.allEqualZero<3>(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
            {
                muInput.m_forward = desiredVelocity;
            }
            else if (!currentVelocity.allEqualZero<3>(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
            {
                muInput.m_forward = currentVelocity;
            }
            else
            {
                muInput.m_forward = hkVector4f::getConstant<HK_QUADREAL_1000>();
            }
            muInput.m_forward.normalize<3>();
        }

        muInput.m_up = up;
        muInput.m_useMaxVelocityDelta = true;
        muInput.m_desiredVelocity = desiredVelocity;
        muInput.m_maxVelocityDelta = 1.8446726e+019f;
        muInput.m_surfaceNormal = m_groundInfo.m_surfaceNormal;
        muInput.m_currentVelocity = currentVelocity;
        if (context.m_character && context.m_character->m_ragdollDriver &&
            !context.m_character->m_ragdollDriver->m_lastPoseLocal.isApproximatelyEqual(hkQsTransformf_identityStorage_2, 1.192092896e-07F))
        {
            muInput.m_surfaceVelocity.setZero();
        }
        else
        {
            muInput.m_surfaceVelocity = m_groundInfo.m_surfaceVelocity;
        }

        hknpCharacterMovementUtil::calculateMovement(muInput, modifiedVelocity);

        if (!(m_groundInfo.m_surfaceDistanceExcess <= 0.0f))
        {
            hkVector4f gravity;
            hkbContext_getPhysicsInterface(&context)->getGravity(gravity);
            modifiedVelocity.addMul(gravity.dot<3>(m_groundInfo.m_surfaceNormal) * hkSimdFloat32::fromFloat(timestep),
                                    m_groundInfo.m_surfaceNormal);
        }

        modifiedVelocity.sub(m_groundInfo.m_surfaceVelocity);
        if (modifiedVelocity.dot<3>(up) > hkSimdFloat32::fromFloat(0.001f))
        {
            const hkVector4f& normal = m_groundInfo.m_surfaceNormal;
            hkVector4f direction = modifiedVelocity;
            const hkSimdFloat32 length = direction.normalizeWithLength<3>();
            modifiedVelocity = direction;
            const hkSimdFloat32 upDot = normal.dot<3>(up);
            hkSimdFloat32 scale;
            scale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(upDot);
            scale = scale * length;
            // Q14: both axes are copied together before the cross product
            struct SurfaceBasis
            {
                hkVector4f normal;
                __m128 direction;
            };
            const SurfaceBasis basis = { normal, direction.m_quad };
            hkVector4f perp;
            perp.setCross(basis.normal, hkVector4f(basis.direction));
            modifiedVelocity.setCross(perp, up);
            modifiedVelocity.mul(scale);
        }
        modifiedVelocity.add(m_groundInfo.m_surfaceVelocity);

        newVelocityOut.setInterpolate(desiredVelocity, modifiedVelocity, hkSimdFloat32::fromFloat(gravityBlendFactor.m_storage));
    }
    else
    {
        hkbCharacterController::applyVelocityModifiers(
            context, currentOutput, desiredVelocity,
            hkBinaryReal(float(m_groundInfo.m_supportedState == hknpCharacterSurfaceInfo::UNSUPPORTED) * gravityBlendFactor),
            timestep, newVelocityOut);
    }
}

