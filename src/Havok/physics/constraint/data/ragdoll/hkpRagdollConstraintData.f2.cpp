// Functions of Havok/physics/constraint/data/ragdoll/hkpRagdollConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419303e0  Havok/physics/constraint/data/ragdoll/hkpRagdollConstraintData.cpp:201
extern const float real_40490fdb;
extern const float real_c2c80000;
extern const float real_3727c5ac;

struct hkpRagdollConstraintData
{
    char pad00[0x30];
    hkRotationf rotationA;
    char pad60[0x10];
    hkRotationf rotationB;
    char padA0[0x12];
    unsigned char solvingMethod;
    char padB3[0x85];
    float twistMinAngle;
    float twistMaxAngle;
    char pad140[0x18];
    float coneMinAngle;
    float coneMaxAngle;
    char pad160[0x18];
    float planesMinAngle;
    float planesMaxAngle;
    char pad180[0x12];
    unsigned char setupEnabled;
    char pad193[0x0d];

    hkBool isValid() const;
};

// src: PC_PDB_2019 0x1419303e0
hkBool hkpRagdollConstraintData::isValid() const
{
    if (setupEnabled == 0 && solvingMethod == 0)
        return false;

    bool valid = rotationA.isOrthonormal(real_3727c5ac) &&
                 rotationB.isOrthonormal(real_3727c5ac) &&
                 coneMinAngle == real_c2c80000 &&
                 coneMaxAngle >= 0.0f &&
                 coneMaxAngle <= real_40490fdb &&
                 planesMinAngle <= planesMaxAngle &&
                 twistMinAngle <= twistMaxAngle;
    return hkBool(valid);
}
