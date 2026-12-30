// BGSMaterialType: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "shared/NiColor.h"
#include "types/TESModel.h"

class BGSImpactDataSet;
class BSFixedString;
class TESFile;

class NiColor;
class BGSMaterialType : public TESForm
{
public:
    virtual ~BGSMaterialType();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    bool QCanTunnel() const;
    bool IsDescendant(const BGSMaterialType *) const;
    const BSFixedString &GetModelForBreakableFX() const;
    static BGSMaterialType *GetMaterialFromID(unsigned int);
    static bool GetIsStairs(unsigned int);

    TESModel BreakableFXModel;   // 0x20
    BGSMaterialType *pParentType;   // 0x50
    BGSImpactDataSet *pHavokImpactDataSet;   // 0x58
    BSFixedString MaterialName;   // 0x60
    unsigned int uiMaterialID;   // 0x68
    NiColor MaterialColor;   // 0x6c
    float fBuoyancy;   // 0x78
    unsigned int uiFlags;   // 0x7c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const NiColor &QMaterialColor() const;
    bool QIsStairs() const;
    static const NiColor &GetColorByMaterial(unsigned int);
    static bool GetMaterialName(unsigned int, BSFixedString &);
    void CalcMaterialID();
};   // 0x80
