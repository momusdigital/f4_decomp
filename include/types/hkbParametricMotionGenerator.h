// hkbParametricMotionGenerator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkAabb.h"
#include "types/hkbProceduralBlenderGenerator.h"

struct hkGeometry;
class hkStringPtr;
class hkVector4f;
class hkbCharacter;
class hkbContext;

class hkbParametricMotionGenerator : public hkbProceduralBlenderGenerator
{
public:
    virtual ~hkbParametricMotionGenerator();
    bool isValid(int) const;
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void precompute(const hkbContext &);
    void copyNode(const hkbParametricMotionGenerator &, bool);
    virtual int getNumGenerators() const;
    virtual void computeBlendWeights(float *) const;
    virtual void cleanup();
    void paramToAnimationSpace(const hkVector4f &, hkVector4f &) const;
    void clampAnimationSpaceParam(const hkVector4f &, hkVector4f &) const;

    uint8_t m_motionSpace[0x1];   // hkEnum<enum hkbParametricMotionGenerator::MotionSpaceType,signed char>, 0x90
    __declspec(align(8)) uint8_t m_generators[0x10];   // hkArray<hkRefPtr<hkbGenerator>,hkContainerHeapAllocator>, 0x98
    float m_xAxisParameterValue;   // 0xa8
    float m_yAxisParameterValue;   // 0xac
    hkAabb m_paramsDomain;   // 0xb0
    hkGeometry *m_animationSpace;   // 0xd0
    __declspec(align(8)) uint8_t m_clipDurations[0x10];   // hkArray<hkSimdFloat32,hkContainerHeapAllocator>, 0xd8
};   // 0xf0
