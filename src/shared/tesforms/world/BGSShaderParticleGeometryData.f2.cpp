// Functions of shared/tesforms/world/BGSShaderParticleGeometryData in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include <math.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "types/BSShaderProperty.h"
#include "types/NiCamera.h"

// @f4 0x14038f8c0  shared/tesforms/world/BGSShaderParticleGeometryData.cpp:335
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern float cosf_2(float);
extern float sinf_2(float);
extern float DEG_TO_RAD_BGSShaderParticleGeometryData;
extern const float real_3d88888d;

class BSParticleShaderCubeEmitter {
public:
    unsigned char emitterState[0xed0];
    __m128 kOcclusionWorldViewProj[4];
    NiPoint3 kCameraOffsetVector;
    NiPoint3 kOffsetVector;
    NiPoint3 kCompositeOffsetVector;
    NiPoint3 kFrameVelocityVector;
    NiPoint3 kWindVelocity;
    NiPoint3 kGravityVelocity;
    float fRotation;
    float fRotationVelocity;
    float fDensity;
};


class BSEffectShaderProperty : public BSShaderProperty {
public:
    BSParticleShaderCubeEmitter *pEnvCubeEmitter;
};

class BSGeometry {
public:
    unsigned char geometryState[0x130];
    BSShaderProperty *spProperties[2];
};


class BGSShaderParticleGeometryData {
public:
    static void UpdateShaderGeometry(BSGeometry *apGeometry, NiCamera *apCamera, float afTime,
                                     float afCubeSize, float afDensity, float afWindMagnitude,
                                     float afWindAngle);
};

// src: PC_PDB_2019 0x14038f8c0
void BGSShaderParticleGeometryData::UpdateShaderGeometry(BSGeometry *apGeometry, NiCamera *apCamera,
                                                        float afTime, float afCubeSize, float afDensity,
                                                        float afWindMagnitude, float afWindAngle) {
    if (!apGeometry || !apCamera)
        return;
    BSEffectShaderProperty *property = static_cast<BSEffectShaderProperty *>(apGeometry->spProperties[1]);
    BSParticleShaderCubeEmitter *emitter = property->pEnvCubeEmitter;
    NiPoint3 velocity = emitter->kGravityVelocity + emitter->kWindVelocity;
    emitter->kFrameVelocityVector = velocity * real_3d88888d;
    NiPoint3 position = emitter->kOffsetVector + velocity * afTime;
    float initialRotation = emitter->fRotation;
    float spin = emitter->fRotationVelocity;
    position.x = fmodf(position.x + afCubeSize, afCubeSize);
    position.y = fmodf(position.y + afCubeSize, afCubeSize);
    position.z = fmodf(position.z + afCubeSize, afCubeSize);
    float turnPeriod = DEG_TO_RAD_BGSShaderParticleGeometryData * 360.0f;
    emitter->kOffsetVector = position;
    emitter->fRotation = fmodf(initialRotation + spin * afTime, turnPeriod);
    if (afWindAngle != -1.0f && afWindMagnitude != -1.0f) {
        float z = NiPoint3::ZERO.z;
        float y = sinf_2(afWindAngle);
        float x = cosf_2(afWindAngle);
        emitter->kWindVelocity = NiPoint3(x, y, z) * afWindMagnitude;
    }
    const NiPoint3 &origin = apCamera->m_kWorld.m_Translate;
    NiPoint3 relative;
    relative.x = fmodf(position.x - origin.x, afCubeSize);
    relative.y = fmodf(position.y - origin.y, afCubeSize);
    relative.z = fmodf(position.z - origin.z, afCubeSize);
    emitter->kCompositeOffsetVector = relative;
    const NiPoint4 &axis = apCamera->m_kWorld.m_Rotate.m_pEntry[0];
    emitter->kCameraOffsetVector = NiPoint3(axis.v.x, axis.v.y, axis.v.z) * afCubeSize * 0.5f;
    if (ceilf(afDensity) != ceilf(emitter->fDensity))
        property->ClearRenderPasses();
    emitter->fDensity = afDensity < 40.0f ? afDensity : 40.0f;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140390a60  bsshader/shaders/BSParticleShaderEmitter.h:270
extern "C" {
    extern float real_42200000;
}

struct TargetStruct {
    uint8_t unk00[0xf60];
    float value;
};

extern "C" void BSParticleShaderCubeEmitter_SetDensity(TargetStruct* self, float afDensity)
{
    float threshold = real_42200000;
    if (afDensity < threshold)
    {
        self->value = afDensity;
        return;
    }

    self->value = threshold;
}
