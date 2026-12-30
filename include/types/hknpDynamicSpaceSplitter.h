// hknpDynamicSpaceSplitter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"
#include "types/hknpSpaceSplitter.h"

class hkAabb;
class hkIntSpaceUtil;
class hkVector4f;
struct hknpSpaceSplitterData;
class hknpWorld;

class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
    virtual ~hknpDynamicSpaceSplitter();
    void getCellIdxImpl(const hkVector4f &, int *) const;
    void islandActivatedImpl(int, const hkAabb &);
    void applyThreadDataImpl(const hknpSpaceSplitterData *, int, const hkIntSpaceUtil *);
    virtual void onShiftWorld(const hkVector4f &);
    void calcInitialCellPositionsImpl(hknpWorld *);

    int m_totalPopulation;   // 0x28
    int m_populationCount[16];   // 0x2c
    hkVector4f m_clusterCenters[16];   // 0x70
};   // 0x170
