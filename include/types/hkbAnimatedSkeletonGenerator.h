// hkbAnimatedSkeletonGenerator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbGenerator.h"

class hkaAnimatedSkeleton;
class hkbContext;
class hkbGeneratorOutput;

class hkbAnimatedSkeletonGenerator : public hkbGenerator
{
public:
    virtual ~hkbAnimatedSkeletonGenerator();
    virtual void update(const hkbContext &, float);
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    void setAnimatedSkeleton(hkaAnimatedSkeleton *);

    __declspec(align(8)) uint8_t m_animatedSkeleton[0x8];   // hkRefPtr<hkaAnimatedSkeleton>, 0x88
};   // 0x90
