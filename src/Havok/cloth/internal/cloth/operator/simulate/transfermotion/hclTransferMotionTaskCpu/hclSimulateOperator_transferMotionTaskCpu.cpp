#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;   // 0x00
        hkUint32 m_time0;   // 0x08
        hkUint32 m_time1;   // 0x0c
    };

    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    char* m_start;   // 0x00
    char* m_end;   // 0x08
    char* m_capacity;   // 0x10
    char* m_capacityMinus16;   // 0x18
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

inline void hkTimerCommand(const char* name)
{
    hkMonitorStream* stream = hkMonitorStream_m_instance.getData();
    if (stream->memoryAvailable()) {
        hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)stream->m_end;
        h->m_commandAndMonitor = name;
        h->m_time0 = (hkUint32)__rdtsc();
        stream->m_end = (char*)(h + 1);
    }
}

class hclSimClothData
{
public:
    struct ParticleData
    {
        hkReal m_mass;   // 0x00
        hkReal m_invMass;   // 0x04
        hkReal m_radius;   // 0x08
        hkReal m_friction;   // 0x0c
    };

    struct TransferMotionData
    {
        hkUint32 m_transformSetIndex;   // 0x00
        hkUint32 m_transformIndex;   // 0x04
        hkBool m_transferTranslationMotion;   // 0x08
        hkReal m_minTranslationSpeed;   // 0x0c
        hkReal m_maxTranslationSpeed;   // 0x10
        hkReal m_minTranslationBlend;   // 0x14
        hkReal m_maxTranslationBlend;   // 0x18
        hkBool m_transferRotationMotion;   // 0x1c
        hkReal m_minRotationSpeed;   // 0x20
        hkReal m_maxRotationSpeed;   // 0x24
        hkReal m_minRotationBlend;   // 0x28
        hkReal m_maxRotationBlend;   // 0x2c
    };

    hkUint64 unk00;   // 0x00
    hkUint64 unk08;   // 0x08
    hkUint64 unk10;   // 0x10
    hkUint64 unk18;   // 0x18
    hkUint64 unk20;   // 0x20
    hkUint64 unk28;   // 0x28
    hkUint64 unk30;   // 0x30
    hkArray<ParticleData> m_particleDatas;   // 0x38
    hkUint64 unk48;   // 0x48
    hkUint64 unk50;   // 0x50
    hkUint64 unk58;   // 0x58
    hkUint64 unk60;   // 0x60
    hkUint64 unk68;   // 0x68
    hkUint64 unk70;   // 0x70
    hkUint64 unk78;   // 0x78
    hkUint64 unk80;   // 0x80
    hkUint64 unk88;   // 0x88
    hkUint64 unk90;   // 0x90
    hkUint64 unk98;   // 0x98
    hkUint64 unkA0;   // 0xa0
    hkUint64 unkA8;   // 0xa8
    hkUint64 unkB0;   // 0xb0
    hkUint64 unkB8;   // 0xb8
    hkUint64 unkC0;   // 0xc0
    hkUint64 unkC8;   // 0xc8
    hkUint64 unkD0;   // 0xd0
    hkUint64 unkD8;   // 0xd8
    hkUint64 unkE0;   // 0xe0
    hkUint64 unkE8;   // 0xe8
    hkUint64 unkF0;   // 0xf0
    hkUint64 unkF8;   // 0xf8
    hkUint64 unk100;   // 0x100
    hkUint64 unk108;   // 0x108
    hkUint64 unk110;   // 0x110
    hkUint64 unk118;   // 0x118
    hkUint64 unk120;   // 0x120
    hkUint64 unk128;   // 0x128
    hkUint64 unk130;   // 0x130
    hkUint64 unk138;   // 0x138
    hkUint64 unk140;   // 0x140
    hkUint64 unk148;   // 0x148
    TransferMotionData m_transferMotionData;   // 0x150
};

class hclSimClothInstance
{
public:
    void* m_vtable;   // 0x00
    hkUint64 m_refCount;   // 0x08
    const hclSimClothData* m_simClothData;   // 0x10
    hkArray<hkVector4f> m_particlePositions;   // 0x18
    hkArray<hkVector4f> m_particlePositionsPrevious;   // 0x28
};

extern const hkReal real_42652ee0;

class hclSimulateOperator
{
public:
    void _transferMotionTaskCpu(hclSimClothInstance* simClothInstance, const hkTransformf& previousWorldFromModel,
                                const hkTransformf& newWorldFromModel, float timeStep) const;
};

inline hkReal hclSafeInvert(const hkReal& x)
{
    return hkMath::equal(x, 0.0f) ? 0.0f : 1.0f / x;
}

// src: PC_PDB_2019 0x141fb79d0
void hclSimulateOperator::_transferMotionTaskCpu(hclSimClothInstance* simClothInstance,
                                                 const hkTransformf& previousWorldFromModel,
                                                 const hkTransformf& newWorldFromModel, float timeStep) const
{
    hkTimerCommand("TtTransfer Motion");

    const hclSimClothData* simClothData = simClothInstance->m_simClothData;
    const hkReal invTimeStep = 1.0f / timeStep;

    hkTransformf previousModelFromWorld;
    previousModelFromWorld.setInverse(previousWorldFromModel);

    hkTransformf deltaTransform;
    deltaTransform.setMul(previousModelFromWorld, newWorldFromModel);

    hkReal translationBlend = 0.0f;
    if (simClothData->m_transferMotionData.m_transferTranslationMotion) {
        const hkReal minBlend = simClothData->m_transferMotionData.m_minTranslationBlend;
        translationBlend = minBlend;
        hkVector4f velocity;
        velocity.setAll(invTimeStep);
        velocity.mul(deltaTransform.getTranslation());
        const hkReal speed = velocity.length<3>().getReal();
        if (speed >= simClothData->m_transferMotionData.m_maxTranslationSpeed) {
            translationBlend = simClothData->m_transferMotionData.m_maxTranslationBlend;
        } else if (speed > simClothData->m_transferMotionData.m_minTranslationSpeed) {
            const hkReal range = simClothData->m_transferMotionData.m_maxTranslationSpeed - simClothData->m_transferMotionData.m_minTranslationSpeed;
            const hkReal invRange = hclSafeInvert(range);
            translationBlend = (simClothData->m_transferMotionData.m_maxTranslationBlend - minBlend) * (speed - simClothData->m_transferMotionData.m_minTranslationSpeed) * invRange + minBlend;
        }
    }

    hkQuaternionf deltaRotation;
    deltaRotation.set(deltaTransform.getRotation());

    hkReal rotationBlend = 0.0f;
    if (simClothData->m_transferMotionData.m_transferRotationMotion) {
        const hkReal angularSpeed = invTimeStep * deltaRotation.getAngleSr().getReal() * real_42652ee0;
        const hkReal minBlend = simClothData->m_transferMotionData.m_minRotationBlend;
        rotationBlend = minBlend;
        if (angularSpeed >= simClothData->m_transferMotionData.m_maxRotationSpeed) {
            rotationBlend = simClothData->m_transferMotionData.m_maxRotationBlend;
        } else if (angularSpeed > simClothData->m_transferMotionData.m_minRotationSpeed) {
            const hkReal range = simClothData->m_transferMotionData.m_maxRotationSpeed - simClothData->m_transferMotionData.m_minRotationSpeed;
            const hkReal invRange = hclSafeInvert(range);
            rotationBlend = (simClothData->m_transferMotionData.m_maxRotationBlend - minBlend) * (angularSpeed - simClothData->m_transferMotionData.m_minRotationSpeed) * invRange + minBlend;
        }
    }

    if (translationBlend > 0.0f || rotationBlend > 0.0f) {
        hkTransformf blendDelta;
        blendDelta.setIdentity();
        hkVector4f translationBlendV;
        translationBlendV.setAll(translationBlend);
        blendDelta.getTranslation().setMul(translationBlendV, deltaTransform.getTranslation());

        if (deltaRotation.m_vec.lengthSquared<3>().isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>())) {
            hkQuaternionf newRotation;
            hkVector4f axis;
            deltaRotation.getAxis(axis);
            newRotation.setAxisAngle(axis, rotationBlend * deltaRotation.getAngleSr().getReal());
            blendDelta.getRotation().set(newRotation);
        }

        hkTransformf worldFromBlendedModel;
        worldFromBlendedModel.setMul(previousWorldFromModel, blendDelta);

        hkTransformf worldDelta;
        worldDelta.setMul(worldFromBlendedModel, previousModelFromWorld);

        hkVector4f* positions = simClothInstance->m_particlePositions.begin();
        hkVector4f* previousPositions = simClothInstance->m_particlePositionsPrevious.begin();
        const hclSimClothData::ParticleData* particleData = simClothData->m_particleDatas.begin();
        const hkUint32 numParticles = simClothInstance->m_simClothData->m_particleDatas.getSize();

        hkVector4f zero;
        zero.setZero();
        const int numBatches = numParticles >> 2;
        for (int i = 0; i < numBatches; i++) {
            hkVector4f mass0; mass0.setAll(particleData[0].m_mass);
            hkVector4f mass1; mass1.setAll(particleData[1].m_mass);
            hkVector4f mass2; mass2.setAll(particleData[2].m_mass);
            hkVector4f mass3; mass3.setAll(particleData[3].m_mass);
            const hkVector4fComparison isFixed0 = mass0.equal(zero);
            const hkVector4fComparison isFixed1 = mass1.equal(zero);
            const hkVector4fComparison isFixed2 = mass2.equal(zero);
            const hkVector4fComparison isFixed3 = mass3.equal(zero);

            hkVector4f currentPos[4];
            currentPos[0] = positions[0];
            currentPos[1] = positions[1];
            currentPos[2] = positions[2];
            currentPos[3] = positions[3];
            hkVector4f previousPos[4];
            previousPos[0] = previousPositions[0];
            previousPos[1] = previousPositions[1];
            previousPos[2] = previousPositions[2];
            previousPos[3] = previousPositions[3];

            hkVector4f transferredCurrentPos[4];
            transferredCurrentPos[0].setTransformedPos(worldDelta, currentPos[0]);
            transferredCurrentPos[1].setTransformedPos(worldDelta, currentPos[1]);
            transferredCurrentPos[2].setTransformedPos(worldDelta, currentPos[2]);
            transferredCurrentPos[3].setTransformedPos(worldDelta, currentPos[3]);
            hkVector4f transferredPrevPos[4];
            transferredPrevPos[0].setTransformedPos(worldDelta, previousPos[0]);
            transferredPrevPos[1].setTransformedPos(worldDelta, previousPos[1]);
            transferredPrevPos[2].setTransformedPos(worldDelta, previousPos[2]);
            transferredPrevPos[3].setTransformedPos(worldDelta, previousPos[3]);

            positions[0].setSelect(isFixed0, currentPos[0], transferredCurrentPos[0]);
            positions[1].setSelect(isFixed1, currentPos[1], transferredCurrentPos[1]);
            positions[2].setSelect(isFixed2, currentPos[2], transferredCurrentPos[2]);
            positions[3].setSelect(isFixed3, currentPos[3], transferredCurrentPos[3]);
            previousPositions[0].setSelect(isFixed0, previousPos[0], transferredPrevPos[0]);
            previousPositions[1].setSelect(isFixed1, previousPos[1], transferredPrevPos[1]);
            previousPositions[2].setSelect(isFixed2, previousPos[2], transferredPrevPos[2]);
            previousPositions[3].setSelect(isFixed3, previousPos[3], transferredPrevPos[3]);

            previousPositions += 4;
            particleData += 4;
            positions += 4;
        }

        const int numRemaining = numParticles & 3;
        for (int i = 0; i < numRemaining; i++) {
            hkVector4f mass; mass.setAll(particleData[i].m_mass);
            const hkVector4fComparison isFixed = mass.equal(zero);
            hkVector4f currentPos[1] = { positions[i] };
            hkVector4f previousPos[1] = { previousPositions[i] };
            hkVector4f transferredCurrentPos[1];
            transferredCurrentPos[0].setTransformedPos(worldDelta, currentPos[0]);
            positions[i].setSelect(isFixed, currentPos[0], transferredCurrentPos[0]);
            hkVector4f transferredPrevPos[1];
            transferredPrevPos[0].setTransformedPos(worldDelta, previousPos[0]);
            previousPositions[i].setSelect(isFixed, previousPos[0], transferredPrevPos[0]);
        }
    }

    hkTimerCommand("Et");
}
