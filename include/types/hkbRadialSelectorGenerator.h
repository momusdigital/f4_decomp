// hkbRadialSelectorGenerator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbGenerator.h"

class hkStringPtr;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;

class hkbRadialSelectorGenerator : public hkbGenerator
{
public:
    virtual ~hkbRadialSelectorGenerator();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual void updateSync(const hkbContext &);
    static float computeFractionOfInterval(float, float, float);

    __declspec(align(8)) uint8_t m_generatorPairs[0x10];   // hkArray<hkbRadialSelectorGenerator::GeneratorPair,hkContainerHeapAllocator>, 0x88
    float m_angle;   // 0x98
    float m_radius;   // 0x9c
    int m_currentGeneratorPairIndex;   // 0xa0
    int m_currentEndpointIndex;   // 0xa4
    float m_currentFraction;   // 0xa8
    hkBool m_hasSetLocalTime;   // 0xac
    signed char m_pad[4];   // 0xad

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void chooseBestPair();
};   // 0xb8
