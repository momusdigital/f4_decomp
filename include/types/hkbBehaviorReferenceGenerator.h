// hkbBehaviorReferenceGenerator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStringPtr.h"
#include "types/hkbGenerator.h"

class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;

class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
    virtual ~hkbBehaviorReferenceGenerator();
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    hkbBehaviorGraph *getBehavior() const;
    void setBehavior(hkbBehaviorGraph *);

    hkStringPtr m_behaviorName;   // 0x88
    hkbBehaviorGraph *m_behavior;   // 0x90
};   // 0x98
