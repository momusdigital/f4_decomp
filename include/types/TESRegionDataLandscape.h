// TESRegionDataLandscape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/TESRegionData.h"

class TESFile;
class TESRegionData;
class TESTexture;

class TESRegionDataLandscape : public TESRegionData
{
public:
    virtual ~TESRegionDataLandscape();
    virtual bool LoadRegionDataLandscape(TESFile *);
    virtual void GetCanopyShadowTexture(BSStringT<char,-1,DynamicMemoryManagementPol> &) const;
    virtual bool SetCanopyShadowTexture(const BSStringT<char,-1,DynamicMemoryManagementPol> &);
    virtual TESRegionData *Blend(const TESRegionData *) const;
    virtual void BlendInto(const TESRegionData *, unsigned int);
    virtual bool Validate() const;

    TESTexture *pCanopyShadowTexture;   // 0x10
};   // 0x18
