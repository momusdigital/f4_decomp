// Functions of gamebryo/corelibs/niparticle/NiPSysRotationModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <math.h>
#include <cmath>
#include "shared/NiQuaternion.h"
#include "shared/NiColorA.h"
#include "fields/NiPSysData.h"
#include "types/NiNode.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiControllerManager.h"
#include "types/NiCloningProcess.h"
#include "types/NiStream.h"
#include "types/NiObjectGroup.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/NiProperty.h"
#include "types/NiRTTI.h"
#include "types/IRendererResourceManager.h"

// @f4 0x141c78380  gamebryo/corelibs/niparticle/NiPSysRotationModifier.cpp:239
namespace ns_NiPSysRotationModifier_IsEqual {
// NiPSysRotationModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the rotation speeds, angles, flags and axis are the same.

struct NiPSysRotationModifier
{
	char pad00[0x30];
	float m_fInitialRotSpeed;  // +0x30
	float m_fInitialRotSpeedVar;  // +0x34
	float m_fInitialRotAngle;  // +0x38
	float m_fInitialRotAngleVar;  // +0x3C
	float m_kInitialAxis_x;  // +0x40
	float m_kInitialAxis_y;  // +0x44
	float m_kInitialAxis_z;  // +0x48
	bool m_bRandomInitialAxis;  // +0x4C
	bool m_bRandomRotSpeedSign;  // +0x4D
};

bool NiPSysModifier_IsEqual(NiPSysRotationModifier* self, NiPSysRotationModifier* other);

bool NiPSysRotationModifier_IsEqual(NiPSysRotationModifier* self, NiPSysRotationModifier* pkObject)
{
	return NiPSysModifier_IsEqual(self, pkObject) && pkObject->m_fInitialRotSpeed == self->m_fInitialRotSpeed
		&& pkObject->m_fInitialRotSpeedVar == self->m_fInitialRotSpeedVar
		&& pkObject->m_bRandomRotSpeedSign == self->m_bRandomRotSpeedSign
		&& pkObject->m_fInitialRotAngle == self->m_fInitialRotAngle
		&& pkObject->m_fInitialRotAngleVar == self->m_fInitialRotAngleVar
		&& pkObject->m_bRandomInitialAxis == self->m_bRandomInitialAxis
		&& pkObject->m_kInitialAxis_x == self->m_kInitialAxis_x
		&& pkObject->m_kInitialAxis_y == self->m_kInitialAxis_y
		&& pkObject->m_kInitialAxis_z == self->m_kInitialAxis_z;
}
}   // namespace ns_NiPSysRotationModifier_IsEqual

// @f4 0x141c785b0  gamebryo/corelibs/niparticle/NiPSysRotationModifier.cpp:53
namespace ns_NiPSysRotationModifier_Update {
struct Tag {};

extern unsigned char real_41fb53d2[];
extern unsigned char NI_TWO_PI_NiPSysRotationModifier[];
extern unsigned char fTenPi[];
extern unsigned char S2_NiPSysRotationModifier[];

bool NiPSysRotationModifier_Update(__int64 self, float fTime, __int64 pkData, Tag a3)
{
    float* pfRotationAngles = *(float* *)&((fields::NiPSysData *)pkData)->m_pfRotationAngles;
    if (pfRotationAngles != 0)
    {
        float* pfRotationSpeeds = *(float* *)&((fields::NiPSysData *)pkData)->m_pfRotationSpeeds;
        unsigned int zero = 0;
        unsigned short us = (unsigned short)zero;
        if (us < *(unsigned short *)&((fields::NiPSysData *)pkData)->m_usActive)
        {
            float twoPi = *(float*)NI_TWO_PI_NiPSysRotationModifier;
            float maxSpeedInit = *(float*)real_41fb53d2;
            unsigned int guard = *(unsigned int*)S2_NiPSysRotationModifier;
            float zeroF = 0.0f;
            float maxSpeed = *(float*)fTenPi;
            do
            {
                __int64 pkInfo = *(__int64 *)&((fields::NiPSysData *)pkData)->m_pkParticleInfo;
                unsigned __int64 idx = (unsigned __int64)us;
                float age = fTime;
                __int64 floatOff = (__int64)(idx << 2);
                __int64 infoOff = (__int64)(idx << 5);
                age = age - *(float*)(infoOff + pkInfo + 0x14);
                if (!(age >= zeroF))
                {
                    age = zeroF;
                }
                float spd = age * *(float*)((uint8_t*)pfRotationSpeeds + floatOff);
                float newVal = spd + *(float*)((uint8_t*)pfRotationAngles + floatOff);
                *(float*)((uint8_t*)pfRotationAngles + floatOff) = newVal;
                unsigned char bit = (unsigned char)((unsigned char)guard & (unsigned char)1);
                if (bit == 0)
                {
                    guard = (unsigned int)(guard | (unsigned int)1);
                    maxSpeed = maxSpeedInit;
                }
                if (!(newVal <= maxSpeed))
                {
                    *(int*)((uint8_t*)pfRotationAngles + floatOff) = (int)zero;
                    goto Lnext;
                }
                if (!(newVal <= twoPi))
                {
                    do
                    {
                        newVal = newVal - twoPi;
                    } while (newVal > twoPi);
                    *(float*)((uint8_t*)pfRotationAngles + floatOff) = newVal;
                }
            Lnext:
                us = (unsigned short)(us + 1);
            } while (us < *(unsigned short *)&((fields::NiPSysData *)pkData)->m_usActive);
            *(float*)fTenPi = maxSpeed;
            *(int*)S2_NiPSysRotationModifier = (int)guard;
        }
    }
    return true;
}
}   // namespace ns_NiPSysRotationModifier_Update

// @f4 0x141c786b0  gamebryo/corelibs/niparticle/NiPSysRotationModifier.cpp:89
namespace ns_NiPSysRotationModifier_Initialize {
class NiParticlesData;
class NiPSysData;
class NiPSysModifier;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class NiParticleInfo;
namespace BSSkin
{
class Instance;
}
namespace BSStringPool
{
struct Entry;
}


// src: PC_PDB_2019 NiObject
namespace BSRandom
{
float Float(float aMin, float aMax);
float Float0To1();
} // namespace BSRandom
extern float s_fSinTableA[512];
extern float s_fCosTableA[512];
extern const float NI_TWO_PI_NiPSysRotationModifier;
extern const float TWOPI_NiPSysRotationModifier;
extern IRendererResourceManager *IRendererResourceManager_pInstance;

inline float NiSqrt(float value)
{
    return sqrtf(value);
}
inline float NiCosQ(float angle)
{
    int index = static_cast<int>((512.0f / NI_TWO_PI_NiPSysRotationModifier) * angle) & 511;
    return s_fCosTableA[index];
}

// src: PC_PDB_2019 0x140323310
inline void NiSinCosQ(float angle, float &sine, float &cosine)
{
    int index = static_cast<int>((512.0f / NI_TWO_PI_NiPSysRotationModifier) * angle) & 511;
    sine = s_fSinTableA[index];
    cosine = s_fCosTableA[index];
}

// src: PC_PDB_2019 NiPoint3
class NiPoint3
{
  public:
    NiPoint3()
    {
    }
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z)
    {
    }
    NiPoint3 operator+(const NiPoint3 &other) const
    {
        return NiPoint3(x + other.x, y + other.y, z + other.z);
    }
    NiPoint3 operator-(const NiPoint3 &other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }
    NiPoint3 operator*(float scale) const
    {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
    float Dot(const NiPoint3 &other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }
    NiPoint3 Cross(const NiPoint3 &other) const
    {
        return NiPoint3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
    }
    float Length() const
    {
        return NiSqrt(Dot(*this));
    }
    void Unitize()
    {
        float length = Length();
        if (length > 1e-6f)
        {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        }
        else
        {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
    float x, y, z;
};
// src: PC_PDB_2019 NiParticleInfo
class NiParticleInfo
{
  public:
    NiPoint3 m_kVelocity;
    float m_fAge, m_fLifeSpan, m_fLastUpdate;
    unsigned short m_usGeneration, m_usCode;
    short sSubTexFrame;
    unsigned short sSubTexFrameCount;
};
// src: PC_PDB_2019 NiParticlesData
class NiParticlesData : public NiObject
{
  public:
    unsigned char GetFlag(unsigned int bit) const
    {
        return static_cast<unsigned char>(usFlags >> bit) & 1;
    }
    bool m_bIsOldRotatingParticlesObject;
    unsigned short m_usVertices, m_usActive;
    __declspec(align(16)) NiBound m_kBound;
    NiQuaternion *m_pkRotations;
    NiPoint3 *pPositions;
    NiColorA *pColors;
    float *m_pfRadii;
    float *m_pfSizes;
    float *m_pfRotationAngles;
    NiPoint3 *m_pkRotationAxes;
    NiColorA *m_pkSubTextureOffsets;
    unsigned char *m_pucTextureIndices;
    unsigned int m_uiSubTextureOffsetCount;
    float fAspectRatio, fSpeedToAspectAspect2, fSpeedToAspectSpeed1, fSpeedToAspectSpeed2;
    unsigned short usFlags;
};
// src: PC_PDB_2019 NiPSysData
class NiPSysData : public NiParticlesData
{
  public:
    NiParticleInfo *m_pkParticleInfo;
    float *m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles, m_usAddedParticlesBase;
};
// src: PC_PDB_2019 NiPSysModifier
class NiPSysModifier : public NiObject
{
  public:
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *) = 0;
    virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *) = 0;
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem *m_pkTarget;
    bool m_bActive;
};
// src: PC_PDB_2019 NiPSysRotationModifier
class NiPSysRotationModifier : public NiPSysModifier
{
  public:
    virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *);
    float m_fInitialRotSpeed, m_fInitialRotSpeedVar, m_fInitialRotAngle, m_fInitialRotAngleVar;
    NiPoint3 m_kInitialAxis;
    bool m_bRandomInitialAxis, m_bRandomRotSpeedSign;
};

inline void ReadCameraVectors(IRendererResourceManager *manager, NiPoint3 &up, NiPoint3 &right, NiPoint3 &direction)
{
    // The shared headers do not yet declare this renderer interface's virtual entries.
    typedef void (*CameraVectors)(IRendererResourceManager *, NiPoint3 &, NiPoint3 &, NiPoint3 &);
    CameraVectors *table = *reinterpret_cast<CameraVectors **>(manager);
    table[51](manager, up, right, direction);
}

static_assert(sizeof(NiObject) == 16, "NiObject");
static_assert(sizeof(NiPoint3) == 12, "NiPoint3");
static_assert(sizeof(BSFixedString) == 8, "BSFixedString");
static_assert(sizeof(NiBound) == 16, "NiBound");
static_assert(sizeof(NiParticleInfo) == 32, "particle info");
static_assert(offsetof(NiParticleInfo, m_kVelocity) == 0, "velocity");
static_assert(sizeof(NiParticlesData) == 144, "NiParticlesData");
static_assert(sizeof(NiPSysData) == 176, "NiPSysData");
static_assert(offsetof(NiParticlesData, m_pfRotationAngles) == 88, "angles");
static_assert(offsetof(NiParticlesData, m_pkRotationAxes) == 96, "axes");
static_assert(offsetof(NiParticlesData, usFlags) == 140, "flags");
static_assert(offsetof(NiPSysData, m_pkParticleInfo) == 144, "particle records");
static_assert(offsetof(NiPSysData, m_pfRotationSpeeds) == 152, "speeds");
static_assert(sizeof(NiPSysModifier) == 48, "NiPSysModifier");
static_assert(sizeof(NiPSysRotationModifier) == 80, "rotation modifier");
static_assert(offsetof(NiPSysRotationModifier, m_fInitialRotSpeed) == 48, "initial speed");
static_assert(offsetof(NiPSysRotationModifier, m_fInitialRotAngle) == 56, "initial angle");
static_assert(offsetof(NiPSysRotationModifier, m_kInitialAxis) == 64, "initial axis");
static_assert(offsetof(NiPSysRotationModifier, m_bRandomInitialAxis) == 76, "random axis");
static_assert(offsetof(NiPSysRotationModifier, m_bRandomRotSpeedSign) == 77, "random speed sign");

// src: PC_PDB_2019 0x141c786b0
void NiPSysRotationModifier::Initialize(NiPSysData *pkData, unsigned short usNewParticle, NiPoint3 *)
{
    NiPoint3 *axes = pkData->m_pkRotationAxes;
    if (axes)
    {
        NiPoint3 &axis = axes[usNewParticle];
        if (m_bRandomInitialAxis)
        {
            float z = NiCosQ(BSRandom::Float0To1() * 3.1415927f);
            float radius = NiSqrt(1.0f - z * z);
            float random = BSRandom::Float0To1();
            float twoPi = NI_TWO_PI_NiPSysRotationModifier;
            float azimuth = random * twoPi;
            float sine, cosine;
            NiSinCosQ(azimuth, sine, cosine);
            // Convert the planar cosine/sine basis to the particle axis basis.
            NiPoint3 planar(cosine, sine, 0.0f);
            planar.y *= radius;
            planar.x *= radius;
            axis.z = z;
            axis.x = planar.y;
            axis.y = planar.x;
        }
        else
            axis = m_kInitialAxis;
    }
    if (pkData->m_pfRotationAngles)
    {
        if (pkData->m_pkParticleInfo && pkData->GetFlag(1))
        {
            NiPoint3 kcamup, kcamright, kcamdir;
            ReadCameraVectors(IRendererResourceManager_pInstance, kcamup, kcamright, kcamdir);
            NiPoint3 velocity = pkData->m_pkParticleInfo[usNewParticle].m_kVelocity;
            velocity.Unitize();
            NiPoint3 projected = kcamup * velocity.Dot(kcamup) + kcamright * velocity.Dot(kcamright);
            projected.Unitize();
            NiPoint3 crossed = projected.Cross(kcamup);
            crossed.Unitize();
            m_fInitialRotAngle = acosf(projected.Dot(kcamup));
            if ((crossed - kcamdir).Length() < 0.5f)
                m_fInitialRotAngle = TWOPI_NiPSysRotationModifier - m_fInitialRotAngle;
        }
        float angle = BSRandom::Float(-1.0f, 1.0f) * m_fInitialRotAngleVar + m_fInitialRotAngle;
        pkData->m_pfRotationAngles[usNewParticle] = angle;
        float speed = BSRandom::Float(-1.0f, 1.0f) * m_fInitialRotSpeedVar + m_fInitialRotSpeed;
        if (m_bRandomRotSpeedSign && BSRandom::Float0To1() <= 0.5f)
            speed = -speed;
        pkData->m_pfRotationSpeeds[usNewParticle] = speed;
    }
}
}   // namespace ns_NiPSysRotationModifier_Initialize

// @f4 0x142af3c70  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysRotationModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysRotationModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysRotationModifier = result;
}

// @f4 0x142af3c90  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysRotationModifier;

void init_ISQRT_FACTOR_NiPSysRotationModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysRotationModifier = result;
}
