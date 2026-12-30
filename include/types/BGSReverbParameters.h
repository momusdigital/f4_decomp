// BGSReverbParameters: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "types/BSIReverbType.h"

class TESFile;

class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    virtual ~BGSReverbParameters();
    virtual void InitializeData();
    virtual bool Load(TESFile *);
    virtual float DoGetDecayTime() const;
    virtual float DoGetDecayHFRatio() const;
    virtual float DoGetReflectionDelay() const;
    virtual float DoGetReverbDelay() const;
    virtual float DoGetDiffusion() const;
    virtual float DoGetDensity() const;
    virtual float DoGetHFReference() const;

    __declspec(align(8)) uint8_t Data[0xe];   // BGSReverbParameters::ReverbParams, 0x28
    unsigned int uiReverbClass;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int QReverbClassCount();
};   // 0x40
