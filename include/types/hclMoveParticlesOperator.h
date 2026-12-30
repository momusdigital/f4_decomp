// hclMoveParticlesOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclOperator.h"

class hclBuffer;
class hclBufferUsageTracker;
class hclSimClothInstance;

class hclMoveParticlesOperator : public hclOperator
{
public:
    virtual ~hclMoveParticlesOperator();
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void _execute_simd(hclSimClothInstance *, const hclBuffer &) const;
    void _execute_float(hclSimClothInstance *, const hclBuffer &) const;

    __declspec(align(8)) uint8_t m_vertexParticlePairs[0x10];   // hkArray<hclMoveParticlesOperator::VertexParticlePair,hkContainerHeapAllocator>, 0x20
    unsigned int m_simClothIndex;   // 0x30
    unsigned int m_refBufferIdx;   // 0x34

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void executeCpu(hclSimClothInstance *, const hclBuffer &) const;
};   // 0x38
