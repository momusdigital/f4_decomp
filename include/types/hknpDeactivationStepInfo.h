// hknpDeactivationStepInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkFixedArray.h"

class hkBitField;
class hkUnionFind;
struct hknpBodyId;
class hknpCdPairStream;
struct hknpDeactivationThreadData;
class hknpSimulationThreadContext;
class hknpWorld;

class hknpDeactivationStepInfo
{
public:
    hknpDeactivationThreadData &getThreadData(int);
    void addBodyPairSt(const hknpWorld &, hknpBodyId, hknpBodyId);
    void addActiveBodyPairsBegin();
    void addActiveBodyPairs(const hknpCdPairStream &);
    void addActiveBodyPairsEnd();
    void combineActivityBitFields(hkBitField &);
    void createDeactivatedIslands(const hknpSimulationThreadContext &, const hknpWorld &, const hkBitField &, void *, bool);

    hkUnionFind *m_unionFind;   // 0x0
    hkFixedArray<int> *m_buffer;   // 0x8
    __declspec(align(8)) uint8_t m_data[0x180];   // hknpDeactivationThreadData[384], 0x10
    int m_numBodies;   // 0x190
    int m_numThreads;   // 0x194
    bool m_canAddEdges;   // 0x198
};   // 0x1a0
