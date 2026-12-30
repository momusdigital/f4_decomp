// Functions of Havok/cloth/cloth/action/simplewind/hclSimpleWindAction in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hclAction.h"

// @f4 0x141e24d60  Havok/cloth/cloth/action/simplewind/hclSimpleWindAction.cpp:64
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const float real_3f800000;

class hclSimClothData : public hkReferencedObject {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
    char m_simulationInfo[32];
    hkStringPtr m_name;
    hkArray<ParticleData> m_particleDatas;
    hkArray<hkUint16> m_fixedParticles, m_triangleIndices;
    hkArray<hkUint8> m_triangleFlips;
    float m_totalMass;
};
class hclSimClothInstance : public hkReferencedObject {
public:
    const hclSimClothData *m_simClothData;
    hkArray<hkVector4f> m_particlePositions, m_particlePositionsPrevious, m_particleNormals;
};
class hclSimpleWindAction : public hclAction {
public:
    hkVector4f m_windDirection;
    float m_windMinSpeed, m_windMaxSpeed, m_windFrequency, m_maximumDrag;
    hkVector4f m_airVelocity;
    float m_currentTime;
    virtual void apply(hclSimClothInstance *simClothInstance, float timeStep,
                       hkVector4f *forceAccumulatorInOut) const;
};

// src: PC_PDB_2019 0x141e24d60
void hclSimpleWindAction::apply(hclSimClothInstance *simClothInstance, float timeStep,
                                hkVector4f *forceAccumulatorInOut) const {
    const hclSimClothData *data = simClothInstance->m_simClothData;
    int count = simClothInstance->m_particlePositions.getSize();
    if (data->m_totalMass == 0.0f)
        return;
    float inverseMass = real_3f800000 / data->m_totalMass;
    float inverseStep = real_3f800000 / timeStep;
    const hclSimClothData::ParticleData *particles = data->m_particleDatas.begin();
    const hkVector4f *positions = simClothInstance->m_particlePositions.begin();
    const hkVector4f *previous = simClothInstance->m_particlePositionsPrevious.begin();
    if (simClothInstance->m_particleNormals.getSize() == count) {
        const hkVector4f *normals = simClothInstance->m_particleNormals.begin();
        for (int i = 0; i < count; ++i,
             ++forceAccumulatorInOut, ++particles, ++positions, ++previous, ++normals) {
            hkVector4f velocity;
            velocity.setSub(*positions, *previous);
            velocity.setMul(hkSimdFloat32::convert(_mm_set1_ps(-inverseStep)), velocity);
            velocity.add(m_airVelocity);
            hkVector4f projected = *normals;
            projected.mul(m_windDirection);
            float drag = hkMath::fabs(projected.horizontalAdd<3>().getReal()) * m_maximumDrag;
            float weight = particles->m_mass * inverseMass;
            forceAccumulatorInOut->addMul(hkSimdFloat32::convert(_mm_set1_ps(weight * drag)), velocity);
        }
    } else {
        for (int i = 0; i < count; ++i,
             ++forceAccumulatorInOut, ++particles, ++positions, ++previous) {
            hkVector4f velocity;
            velocity.setSub(*positions, *previous);
            velocity.setMul(hkSimdFloat32::convert(_mm_set1_ps(-inverseStep)), velocity);
            velocity.add(m_airVelocity);
            float drag = 0.7f * m_maximumDrag;
            float weight = particles->m_mass * inverseMass;
            forceAccumulatorInOut->addMul(hkSimdFloat32::convert(_mm_set1_ps(weight * drag)), velocity);
        }
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
