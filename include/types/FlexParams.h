// FlexParams: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct FlexParams
{
public:
    int mNumIterations;   // 0x0
    float mGravity[3];   // 0x4
    float mRadius;   // 0x10
    float mSolidRestDistance;   // 0x14
    float mFluidRestDistance;   // 0x18
    float mDynamicFriction;   // 0x1c
    float mStaticFriction;   // 0x20
    float mParticleFriction;   // 0x24
    float mRestitution;   // 0x28
    float mAdhesion;   // 0x2c
    float mSleepThreshold;   // 0x30
    float mMaxSpeed;   // 0x34
    float mShockPropagation;   // 0x38
    float mDissipation;   // 0x3c
    float mDamping;   // 0x40
    float mInertiaBias;   // 0x44
    float mWind[3];   // 0x48
    float mDrag;   // 0x54
    float mLift;   // 0x58
    bool mFluid;   // 0x5c
    float mCohesion;   // 0x60
    float mSurfaceTension;   // 0x64
    float mViscosity;   // 0x68
    float mVorticityConfinement;   // 0x6c
    float mAnisotropyScale;   // 0x70
    float mAnisotropyMin;   // 0x74
    float mAnisotropyMax;   // 0x78
    float mSmoothing;   // 0x7c
    float mSolidPressure;   // 0x80
    float mFreeSurfaceDrag;   // 0x84
    float mBuoyancy;   // 0x88
    float mDiffuseThreshold;   // 0x8c
    float mDiffuseBuoyancy;   // 0x90
    float mDiffuseDrag;   // 0x94
    int mDiffuseBallistic;   // 0x98
    float mDiffuseSortAxis[3];   // 0x9c
    float mPlasticThreshold;   // 0xa8
    float mPlasticCreep;   // 0xac
    float mCollisionDistance;   // 0xb0
    float mParticleCollisionMargin;   // 0xb4
    float mShapeCollisionMargin;   // 0xb8
    float mPlanes[8][4];   // 0xbc
    int mNumPlanes;   // 0x13c
    int mRelaxationMode;   // 0x140
    float mRelaxationFactor;   // 0x144
};   // 0x148
