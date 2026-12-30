// TESObjectARMA: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "SEX.h"
#include "types/BGSBipedObjectForm.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/OBJ_ARMA.h"
#include "types/TESObject.h"
#include "types/TESRaceForm.h"

class BGSArtObject;
class BGSFootstepSet;
class BGSListForm;
class BGSTextureSet;
class TESFile;
class TESForm;
class TESModel;
class TESObjectREFR;
class TESRace;

class TESObjectARMA : public TESObject, public TESRaceForm, public BGSBipedObjectForm
{
public:
    virtual ~TESObjectARMA();
    virtual void InitializeData();
    virtual bool Load(TESFile *);
    bool UseModel(TESRace *);
    virtual void InitItemImpl();
    TESModel *GetBipedTESModel(SEX);
    static TESModel *GetBipedTESModel(TESForm *, TESObjectREFR *);
    const char *GetBipedModel(SEX);
    TESModel *GetFacebonesTESModel(SEX);
    void UpdateBipedFacebonesModel(SEX, bool);
    bool ImportBoneScaleModifiers(SEX, bool);
    unsigned char GetPriority(SEX) const;
    unsigned int GetTextureCount(SEX) const;

    OBJ_ARMA data;   // 0x40
    BGSModelMaterialSwap bipedModel[2];   // 0x50
    BGSModelMaterialSwap bipedModelFacebones[2];   // 0xd0
    BGSModelMaterialSwap bipedModel1stPerson[2];   // 0x150
    BGSTextureSet *pSkinTexturesA[2];   // 0x1d0
    BGSListForm *pSkinTextureSwapListsA[2];   // 0x1e0
    BSTArray<TESRace *,BSTArrayHeapAllocator> AdditionalRaces;   // 0x1f0
    BGSFootstepSet *pFootstepSet;   // 0x208
    BGSArtObject *pArtObject;   // 0x210
    void *pScaleModifiers[2];   // BSTHashMap<BSFixedString,NiPoint3,BSTDefaultScatterTable> *, 0x218

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    TESModel *GetBipedTESModel1stPerson(SEX);
    void SetBipedModel(SEX, const char *);
    void UpdateRangeValues();
};   // 0x228
