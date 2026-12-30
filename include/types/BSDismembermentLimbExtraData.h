// BSDismembermentLimbExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"

class BSFixedString;
class NiRTTI;

class BSDismembermentLimbExtraData : public NiExtraData
{
public:
    // src: PC_PDB_2019
    enum GEOMETRY_TYPE
    {
        GEOMETRY_TYPE_LIMB,
        GEOMETRY_TYPE_BODY_STUMP,
        GEOMETRY_TYPE_LIMB_STUMP,
        GEOMETRY_TYPE_BODY_MEAT_CUFF,
        GEOMETRY_TYPE_LIMB_MEAT_CUFF,
        GEOMETRY_TYPE_COUNT,
    };

    virtual ~BSDismembermentLimbExtraData();
    virtual const NiRTTI *GetRTTI() const;
    static const BSFixedString &Tag();

    int iValue;   // 0x18
    int eGeometryType;   // 0x1c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int GetValue() const;
};   // 0x20
