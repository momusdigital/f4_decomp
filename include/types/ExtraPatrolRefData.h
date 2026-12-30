// ExtraPatrolRefData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BSExtraData;
class PatrolRefData;

class ExtraPatrolRefData : public BSExtraData
{
public:
    virtual ~ExtraPatrolRefData();
    void Clear();
    virtual bool CompareImpl(const BSExtraData &) const;

    PatrolRefData *pPatrolData;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetPatrolRefData(PatrolRefData *);
};   // 0x20
