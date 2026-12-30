// TESRegionData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct REGION_DATA_BASE;
class TESRegion;

class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual bool LoadRegionData(REGION_DATA_BASE *);
    virtual void Initialize(TESRegion *);
    virtual int GetID() const;
    virtual TESRegionData *Copy() const;
    virtual TESRegionData *Blend(const TESRegionData *) const;
    virtual void BlendInto(const TESRegionData *, unsigned int);
    virtual bool Validate() const;
    bool SetPriority(unsigned char);

    bool bOverride;   // 0x8
    bool bIgnore;   // 0x9
    unsigned char cPriority;   // 0xa

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetOverride() const;
    void SetOverride(const bool);
    unsigned char GetPriority() const;
};   // 0x10
