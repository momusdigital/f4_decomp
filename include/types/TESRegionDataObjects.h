// TESRegionDataObjects: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/TESRegionData.h"

class TESFile;
class TESRegionData;
class TESRegionObjectList;

class TESRegionDataObjects : public TESRegionData
{
public:
    virtual ~TESRegionDataObjects();
    virtual bool LoadRegionDataObjectsOld(TESFile *);
    virtual bool LoadRegionDataObjects(TESFile *);
    virtual TESRegionObjectList *GetObjectList();
    virtual bool GetGeneratedObjects();
    virtual void SetGeneratedObjects(bool);
    virtual int GetID() const;
    virtual TESRegionData *Copy() const;
    virtual TESRegionData *Blend(const TESRegionData *) const;
    virtual void BlendInto(const TESRegionData *, unsigned int);
    virtual bool Validate() const;

    TESRegionObjectList *pObjects;   // 0x10
    bool bGeneratedObjects;   // 0x18
};   // 0x20
