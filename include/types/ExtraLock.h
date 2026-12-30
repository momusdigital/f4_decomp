// ExtraLock: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BSExtraData;
struct REFR_LOCK;

class ExtraLock : public BSExtraData
{
public:
    virtual ~ExtraLock();
    virtual bool CompareImpl(const BSExtraData &) const;

    REFR_LOCK *pLock;   // 0x18
};   // 0x20
