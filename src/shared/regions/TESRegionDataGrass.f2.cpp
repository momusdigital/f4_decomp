// Functions of shared/regions/TESRegionDataGrass in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "types/TESRegionGrassObjectList.h"

// @f4 0x14028c9c0  shared/regions/TESRegionDataGrass.cpp:264
class TESRegionData;
extern bool TESRegionData_SetPriority(TESRegionData *, unsigned char);
class TESRegionData {
public:
  virtual ~TESRegionData();
  virtual bool LoadRegionData(void *);
  virtual void Initialize(void *);
  virtual unsigned GetID() const;
  virtual TESRegionData *Copy() const;
  virtual TESRegionData *Blend(const TESRegionData *) const;
  virtual void BlendInto(const TESRegionData *, unsigned);
  virtual bool Validate() const;
  virtual bool LoadRegionDataOld(void *);
  virtual TESRegionGrassObjectList *GetGrassObjects() const;
  bool bOverride, bIgnore;
  unsigned char cPriority;
};
class TESRegionDataGrass : public TESRegionData {
public:
  TESRegionGrassObjectList *pObjects;
  void BlendInto(TESRegionData const *, unsigned);
};

// src: PC_PDB_2019 0x14028c9c0
void TESRegionDataGrass::BlendInto(TESRegionData const *apRegionData,
                                   unsigned aiTotalBlending) {
  if (!apRegionData || apRegionData->GetID() != 6 || !aiTotalBlending)
    return;
  if (bIgnore) {
    bOverride = apRegionData->bOverride;
    TESRegionData_SetPriority(this, apRegionData->cPriority);
    GetGrassObjects()->Clear();
    apRegionData->GetGrassObjects()->Copy(GetGrassObjects());
  } else if (!apRegionData->bIgnore) {
    if (bOverride) {
      if (apRegionData->bOverride && apRegionData->cPriority > cPriority) {
        bOverride = apRegionData->bOverride;
        TESRegionData_SetPriority(this, apRegionData->cPriority);
        GetGrassObjects()->Clear();
        apRegionData->GetGrassObjects()->Copy(GetGrassObjects());
      }
    } else if (apRegionData->bOverride) {
      bOverride = apRegionData->bOverride;
      TESRegionData_SetPriority(this, apRegionData->cPriority);
      GetGrassObjects()->Clear();
      apRegionData->GetGrassObjects()->Copy(GetGrassObjects());
    } else {
      unsigned char cOther = apRegionData->cPriority, cOwn = cPriority;
      GetGrassObjects()->MergeLists(cOwn, apRegionData->GetGrassObjects(), cOther);
      int own = cPriority, other = apRegionData->cPriority;
      float ownWeight = float(own * own) + float((100 - own) * other);
      float otherWeight = float((100 - other) * own + other * other);
      TESRegionData_SetPriority(this, static_cast<unsigned char>(
                              floorf((ownWeight + otherWeight) * 0.005f)));
    }
  }
}
