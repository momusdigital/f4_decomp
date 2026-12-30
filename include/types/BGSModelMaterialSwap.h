// BGSModelMaterialSwap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/TESModel.h"

class BGSMaterialSwap;
class BaseFormComponent;
class NiAVObject;
class TBO_InstanceData;
class TESFile;
class TESForm;
class TESObjectREFR;

class BGSModelMaterialSwap : public TESModel
{
public:
    virtual ~BGSModelMaterialSwap();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    static void LoadModelMaterialSwapChunk(BGSModelMaterialSwap *, TESFile *);
    static void LoadColorRemappingIndexChunk(BGSModelMaterialSwap *, TESFile *);
    virtual void InitComponent(TESForm *);
    virtual void CopyComponent(BaseFormComponent *);
    static void SwapMaterials(NiAVObject *, const BGSModelMaterialSwap *, const BGSMaterialSwap *, const TBO_InstanceData *, void *);
    void SwapMaterials(NiAVObject *) const;
    static bool HasMaterialSwap(TESForm *, TESObjectREFR *);
    virtual BGSModelMaterialSwap *GetAsModelMaterialSwap();
    static void Apply(NiAVObject *, const BGSMaterialSwap *, float, float, void *);

    BGSMaterialSwap *pSwapForm;   // 0x30
    float fColorRemappingIndex;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetMaterialSwapForm(BGSMaterialSwap *);
    void SetColorRemappingIndex(float);
};   // 0x40
