// TESRegionObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSStringT.h"
#include "f4_common.h"
#include "types/TESRegionObjectBase.h"

class TESForm;
class TESRegionObjectList;

class TESRegionObject : public TESRegionObjectBase
{
public:
    // src: PC_PDB_2019
    enum REGION_OBJECT_WATER_STATE
    {
        ROWS_ABOVE_ONLY_ATLEAST,
        ROWS_ABOVE_ONLY_ATMOST,
        ROWS_BELOW_ONLY_ATLEAST,
        ROWS_BELOW_ONLY_ATMOST,
        ROWS_BOTH_ATLEAST,
        ROWS_BOTH_ATMOST,
        ROWS_BOTH_ATMOST_ABOVE,
        ROWS_BOTH_ATMOST_BELOW,
        ROWS_COUNT,
    };

    virtual ~TESRegionObject();
    virtual int GetID() const;
    virtual TESForm *GetObjectA() const;
    bool SetMinSlopeDegrees(const unsigned char);
    float GetDimension(bool, bool) const;
    void ConstrainData();
    TESRegionObject *Copy(bool, TESRegionObject *) const;
    static int ValidObject(TESForm *);

    TESForm *pForm;   // 0x8
    __declspec(align(8)) uint8_t Data[0x2c];   // TESRegionObject::REGION_OBJECT_DATA, 0x10
    TESRegionObjectList *pChildren;   // 0x40
    TESRegionObject *pParent;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AddToSaveArray(void *, int);
    void SetParent(TESRegionObject *);
    bool SetDensity(const float);
    bool SetCluster(const unsigned char);
    unsigned char GetMinSlopeDegrees() const;
    unsigned char GetMaxSlopeDegrees() const;
    bool SetMaxSlopeDegrees(const unsigned char);
    unsigned short GetParentRadius() const;
    bool SetParentRadius(const unsigned short);
    bool SetGenerateNearRadius(const unsigned short);
    float GetMinimumZ() const;
    bool SetMinimumZ(const float);
    float GetMaximumZ() const;
    bool SetMaximumZ(const float);
    float GetSinkVariance() const;
    float GetSizeVariance() const;
    float GetSink() const;
    void SetFlags(const unsigned char);
    void SetColorFalloff(unsigned int);
    void SetVertColor(unsigned int);
    bool IsFormLandTexture() const;
    bool IsFormBoundObject() const;
    static void GetTextForWaterState(int, BSStringT<char,-1,DynamicMemoryManagementPol> &);
};   // 0x50
