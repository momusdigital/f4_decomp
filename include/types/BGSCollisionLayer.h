// BGSCollisionLayer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "types/TESDescription.h"

class TESFile;

class BGSCollisionLayer : public TESForm, public TESDescription
{
public:
    virtual ~BGSCollisionLayer();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    virtual void ClearData();
    unsigned __int64 GenerateBitField() const;
    static const BGSCollisionLayer *GetCollisionLayerFromIndex(unsigned int);

    unsigned int uiCollisionIdx;   // 0x38
    unsigned int uiDebugColor;   // 0x3c
    unsigned int uiFlags;   // 0x40
    BSFixedString Name;   // 0x48
    BSTArray<BGSCollisionLayer *,BSTArrayHeapAllocator> CollidesWithA;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int QCollisionIdx() const;
};   // 0x68
