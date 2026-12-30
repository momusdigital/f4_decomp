// BGSGamebryoSequenceGenerator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbGenerator.h"

class hkbContext;
class hkbGeneratorOutput;

class BGSGamebryoSequenceGenerator : public hkbGenerator
{
public:
    virtual ~BGSGamebryoSequenceGenerator();
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);

    char *m_pSequence;   // 0x88
    uint8_t m_eBlendModeFunction[0x1];   // hkEnum<enum BGSGamebryoSequenceGenerator::BlendModeFunction,signed char>, 0x90
    float m_fPercent;   // 0x94
    uint8_t m_eUseTimePercentage[0x1];   // hkEnum<enum BGSGamebryoSequenceGenerator::UseTimeVariable,signed char>, 0x98
    float m_fTimePercent;   // 0x9c
    __declspec(align(8)) uint8_t m_events[0x10];   // hkArray<BGSGamebryoSequenceTrigger,hkContainerHeapAllocator>, 0xa0
    float m_fTime;   // 0xb0
    hkBool m_bDelayedActivate;   // 0xb4
    hkBool m_bLooping;   // 0xb5
};   // 0xb8
