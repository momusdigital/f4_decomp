#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "hkPlanarPrelude.h"
#include <DirectXMath.h>
#include <math.h>
#include "hkbGeneratorOutput.h"


class LocalNiPoint3
{
public:
    float x, y, z;
};

class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}
    NiMatrix3 m_Rotate;               // 0x00
    LocalNiPoint3 m_Translate;   // 0x30
    float m_fScale;                   // 0x3C
};

static inline float NiSqrt(float f)
{
    return sqrtf(f);
}

class NiQuaternion
{
public:
    NiQuaternion() {}
    float m_fW, m_fX, m_fY, m_fZ;
    void ToRotation(NiMatrix3& arRot) const;
    float Dot(const NiQuaternion& q) const { return m_fW * q.m_fW + m_fX * q.m_fX + m_fY * q.m_fY + m_fZ * q.m_fZ; }
    void Normalize()
    {
        float fInvLen = 1.0f / NiSqrt(Dot(*this));
        m_fW *= fInvLen;
        m_fX *= fInvLen;
        m_fY *= fInvLen;
        m_fZ *= fInvLen;
    }
};

// hkQuaternionf (x, y, z, w) to a normalized NiQuaternion (w, x, y, z), then to a rotation matrix
// (the game's register use needs x filled first)
static inline void HkToNi(const hkQuaternionf& arIn, NiMatrix3& arOut)
{
    NiQuaternion kRot;
    kRot.m_fX = arIn.m_vec(0);
    kRot.m_fW = arIn.m_vec(3);
    kRot.m_fY = arIn.m_vec(1);
    kRot.m_fZ = arIn.m_vec(2);
    kRot.Normalize();
    kRot.ToRotation(arOut);
}

class BSTransformDeltaEvent
{
public:
    NiTransform kDelta;         // 0x00
    hkQsTransformf kPrevious;   // 0x40
    hkQsTransformf kCurrent;    // 0x70
};

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

// hkbGeneratorOutput::Tracks (Havok 2014.1 hkbGeneratorOutput.h): a master header, then one 0x10-byte header per track.
struct hkbGeneratorOutput::Tracks
{
    struct TrackMasterHeader
    {
        int m_numBytes;      // 0x0
        int m_numTracks;     // 0x4
        char m_unused[8];    // 0x8
    };
    struct TrackHeader
    {
        short m_capacity;          // 0x0
        short m_numData;           // 0x2
        short m_dataOffset;        // 0x4
        short m_elementSizeBytes;  // 0x6
        float m_onFraction;        // 0x8
        unsigned char m_flags;     // 0xC
        signed char m_type;        // 0xD
        char pad0E[2];
    };
    TrackMasterHeader m_masterHeader;  // 0x00
    TrackHeader m_trackHeaders[1];     // 0x10
};

enum
{
    TRACK_WORLD_FROM_MODEL = 0,
    TRACK_POSE = 2,
    TRACK_FLAG_INVALID = 0x10,
};

static inline hkQsTransformf& AccessTrackTransform(const hkbGeneratorOutput& arOutput, int aiTrack)
{
    return *reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(arOutput.m_tracks) + arOutput.m_tracks->m_trackHeaders[aiTrack].m_dataOffset);
}

struct hkbCharacter
{
    char pad00[0x30];
    hkbGeneratorOutput* m_generatorOutput;  // 0x30
    char pad38[0x48];
};

// hkQuaternionf::setMul as the game's Havok build has it (kept copy 0x140834670): the real parts come from the
// copied imaginary vectors, which the shared prelude's form does not reproduce
static __forceinline void QuaternionMul(hkQuaternionf& arOut, const hkQuaternionf& q0, const hkQuaternionf& q1)
{
    const hkVector4f q0Imag = q0.getImag();
    const hkVector4f q1Imag = q1.getImag();
    const hkSimdFloat32 q0Real = q0Imag.getComponent<3>();
    const hkSimdFloat32 q1Real = q1Imag.getComponent<3>();

    hkVector4f vec;
    vec.setCross(q0Imag, q1Imag);
    vec.addMul(q0Real, q1Imag);
    vec.addMul(q1Real, q0Imag);
    const hkSimdFloat32 w = (q0Real * q1Real) - q0Imag.dot<3>(q1Imag);
    arOut.m_vec.setXYZ_W(vec, w);
}

// hkQsTransformf::setMulInverseMul (setInverse, then setMul with the quaternion product above)
static __forceinline void SetMulInverseMul(hkQsTransformf& arOut, const hkQsTransformf& a, const hkQsTransformf& b)
{
    hkQsTransformf h;
    h.setInverse(a);

    hkVector4f extraTrans;
    extraTrans._setRotatedDir(h.m_rotation, b.m_translation);
    arOut.m_translation.setAdd(h.m_translation, extraTrans);
    QuaternionMul(arOut.m_rotation, h.m_rotation, b.m_rotation);
    arOut.m_scale.setMul(h.m_scale, b.m_scale);
}

class BShkbAnimationGraph
{
public:
    char pad000[0x170];
    BSTEventSource<BSTransformDeltaEvent> TransformDeltaEventSource;   // 0x170
    char pad171[0x1C8 - 0x171];
    hkbCharacter CharacterInstance;                                    // 0x1C8
    char pad248[0x3C3 - 0x1C8 - sizeof(hkbCharacter)];
    bool bIsInLoad;                                                    // 0x3C3

    void MoveCharacter(const hkQsTransformf& arWorldFromModel);
};

// src: PC_PDB_2019 0x14161cd70 (BShkbAnimationGraph.cpp is built with /fp:fast and without EH)
void BShkbAnimationGraph::MoveCharacter(const hkQsTransformf& arWorldFromModel)
{
    hkQsTransformf prevHkTransf = AccessTrackTransform(*CharacterInstance.m_generatorOutput, TRACK_WORLD_FROM_MODEL);
    AccessTrackTransform(*CharacterInstance.m_generatorOutput, TRACK_WORLD_FROM_MODEL) = arWorldFromModel;
    if (bIsInLoad)
        return;

    hkQsTransformf deltaTransf;
    if (prevHkTransf.isOk() && AccessTrackTransform(*CharacterInstance.m_generatorOutput, TRACK_WORLD_FROM_MODEL).isOk())
    {
        SetMulInverseMul(deltaTransf, prevHkTransf, AccessTrackTransform(*CharacterInstance.m_generatorOutput, TRACK_WORLD_FROM_MODEL));
    }
    else
    {
        AccessTrackTransform(*CharacterInstance.m_generatorOutput, TRACK_WORLD_FROM_MODEL) = prevHkTransf;
        deltaTransf.setIdentity();
    }

    NiTransform deltaNiTransform;
    HkToNi(deltaTransf.m_rotation, deltaNiTransform.m_Rotate);
    BSTransformDeltaEvent aEvent;
    aEvent.kDelta.m_Rotate = deltaNiTransform.m_Rotate;
    DirectX::XMVECTOR vTranslate = DirectX::XMVectorAndInt(deltaTransf.m_translation.m_quad, DirectX::g_XMMask3);
    DirectX::XMVECTOR vScale = DirectX::XMVectorAndInt(DirectX::XMVectorSplatX(deltaTransf.m_scale.m_quad), DirectX::g_XMMaskW);
    _mm_store_ps(&aEvent.kDelta.m_Translate.x, DirectX::XMVectorOrInt(vTranslate, vScale));
    aEvent.kPrevious = prevHkTransf;
    aEvent.kCurrent = arWorldFromModel;
    TransformDeltaEventSource.Notify(aEvent);
}
