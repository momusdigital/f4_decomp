// ExtraPortalRefData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BSExtraData;
class PortalLinkedRefData;

class ExtraPortalRefData : public BSExtraData
{
public:
    virtual ~ExtraPortalRefData();
    void Clear();
    virtual bool CompareImpl(const BSExtraData &) const;

    PortalLinkedRefData *pData;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetPortalLinkedRefData(PortalLinkedRefData *);
};   // 0x20
