// TESRace: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "types/EquipSlotData.h"
#include "types/BGSColorForm.h"
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "SEX.h"
#include "TESForm.h"
#include "shared/BGSPreloadable.h"
#include "types/BGSAttackDataForm.h"
#include "types/BGSBehaviorGraphModel.h"
#include "types/BGSBipedObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSPropertySheet.h"
#include "types/BGSSkinForm.h"
#include "types/BGSSoundTagComponent.h"
#include "types/BGSTextureModel.h"
#include "types/RACE_DATA.h"
#include "types/TESDescription.h"
#include "types/TESFullName.h"
#include "types/TESModel.h"
#include "types/TESSpellList.h"
#include "types/TESTexture.h"

class ActorValueInfo;
class BGSArtObject;
class BGSBodyPart;
class BGSBodyPartData;
class BGSColorForm;
class BGSDebris;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSExplosion;
class BGSHeadPart;
class BGSImpactDataSet;
class BGSMaterialType;
class BGSMovementType;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class BGSVoiceType;
class BSFixedString;
struct EquipSlotData;
class NiAVObject;
class NiPoint3;
class TESFile;
class TESNPC;
class TESObjectWEAP;
class TESQuest;

class TESModel;
class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList, public BGSSkinForm, public BGSBipedObjectForm, public BGSKeywordForm, public BGSAttackDataForm, public BGSPropertySheet, public BGSPreloadable
{
public:
    virtual ~TESRace();
    unsigned int GetModelLength(SEX) const;
    const char *GetModel(SEX, bool) const;
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *);
    void *GetBoneBaseScales(SEX) const;
    bool IsImmobile() const;
    bool QUsesHeadTrackAnims() const;
    bool QDisableWeaponCulling() const;
    bool QCanUseCrippledLimbs() const;
    BGSBodyPartData *GetBodyPartData() const;
    BGSMovementType *GetBaseMovementType(int) const;
    void SetDefaultVoiceType(SEX, BGSVoiceType *);
    BGSHeadPart *GetDefaultHeadPart(SEX, int) const;
    bool AddDefaultHeadPartSimple(SEX, BGSHeadPart *);
    bool GetHasDefaultHeadPart(SEX, BGSHeadPart *);
    void AddAvailableHairColor(SEX, BGSColorForm *);
    void AddPresetNPC(SEX, TESNPC *);
    void SetDefaultHairColor(SEX, BGSColorForm *);
    void SetDefaultFaceDetailsTextureSet(SEX, BGSTextureSet *);
    void InitializeRootBehaviorGraphNames();
    void StripFacegenTextures(NiAVObject *);
    BGSMaterialType *GetBloodImpactMaterial(int) const;
    BGSExplosion *GetOnCrippleExplosion(BGSBodyPart *) const;
    const BGSDebris *GetOnCrippleGenericDebris(BGSBodyPart *) const;
    unsigned char GetOnCrippleGenericDebrisCount(BGSBodyPart *) const;
    float GetOnCrippleGenericDebrisScale(BGSBodyPart *) const;
    BGSImpactDataSet *GetOnCrippleImpactDataSet(BGSBodyPart *) const;
    unsigned char GetOnCrippleDecalCount(BGSBodyPart *) const;
    BGSExplosion *GetDismemberExplosion(BGSBodyPart *) const;
    const BGSDebris *GetDismemberGenericDebris(BGSBodyPart *) const;
    unsigned char GetDismemberGenericDebrisCount(BGSBodyPart *) const;
    float GetDismemberGenericDebrisScale(BGSBodyPart *) const;
    BGSImpactDataSet *GetDismemberImpactDataSet(BGSBodyPart *) const;
    unsigned char GetDismemberDecalCount(BGSBodyPart *) const;
    BGSExplosion *GetExplosion(BGSBodyPart *) const;
    const BGSDebris *GetExplosionGenericDebris(BGSBodyPart *) const;
    unsigned char GetExplosionGenericDebrisCount(BGSBodyPart *) const;
    float GetExplosionGenericDebrisScale(BGSBodyPart *) const;
    BGSImpactDataSet *GetExplosionImpactDataSet(BGSBodyPart *) const;
    unsigned char GetExplosionDecalCount(BGSBodyPart *) const;
    BGSExplosion *GetSubsegmentExplosion() const;
    void AddEquipSlot(BGSEquipSlot *);
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot *) const;
    const BSFixedString &GetEquipSlotNode(BGSEquipIndex) const;
    TESObjectWEAP *QUnarmedWeapon() const;
    bool QCanUseWeaponType(int) const;
    bool QCanUseWeapons() const;
    bool QCanUseMeleeWeapons() const;
    bool QNoKnockedDowns() const;
    void *AddTintGroup(SEX, const char *);
    void *GetTintingTemplate(SEX);
    void *GetTintingTemplateEntryByID(unsigned short) const;
    void *GetMorphSlider(unsigned int) const;
    void *GetMorphGroup(SEX, unsigned int) const;
    void *GetMorphGroup(SEX, const BSFixedString &, bool);
    void *CreateFacialBoneRegion(SEX, unsigned int);
    void *GetFacialBoneRegion(SEX, const char *) const;
    void *GetFacialBoneRegion(unsigned int) const;
    SEX GetFacialBoneRegionSex(unsigned int) const;
    void *GetFacialBoneRegionByIndex(SEX, unsigned int) const;
    bool RemoveFacialBoneRegion(unsigned int);
    void *GetOwnerMorphGroupForPreset(SEX, unsigned int) const;
    void *GetOwnerMorphGroupForPreset(unsigned int) const;
    void *GetOwnerMorphGroupForSlider(SEX, unsigned int) const;
    bool ImportBodyMorphBoneModifiers(SEX, bool);
    bool ImportBodyMorphBoneBaseScales(SEX, bool);
    void GetBodyMorphBoneBaseScalesFilename(SEX, int, char *, unsigned __int64) const;
    bool ReadFacialBoneRegions(SEX);
    void GetFacialBoneRegionsFilename(SEX, char *, unsigned __int64) const;
    void *GetBodyMorphBoneModifiers(SEX, const BSFixedString &) const;
    void *GetMorphPreset(unsigned int) const;
    void SetNeckFatAdjustmentScales(SEX, const NiPoint3 &);
    void *GetNeckFatFacialBoneRegion(SEX) const;
    void SetWrinkleMapPath(SEX, const char *);
    float GetChatterMinValue() const;
    float GetChatterMaxValue() const;
    void SetChatterMinValue(float);
    void SetChatterMaxValue(float);
    void AddFaceDetailsTextureSet(SEX, BGSTextureSet *);
    virtual const char *GetFormEditorID() const;
    virtual bool SetFormEditorID(const char *);
    float CalculateMeleeAttackTime(const TESObjectWEAP *) const;
    void SetMovementTypeSpeedOverrides(BGSMovementType *, void *);

    TESModel pSkeletonModel[2];   // 0xc0
    TESModel pSkeletonChargenModel[2];   // 0x120
    RACE_DATA Data;   // 0x180
    float fClampFaceGeoValue;   // 0x280
    float fClampFaceGeoValue2;   // 0x284
    BGSTextureModel pBodyTextureModels[2];   // 0x288
    BGSBehaviorGraphModel pBehaviorGraph[2];   // 0x2e8
    BSFixedString pRootBehaviorGraphName[2];   // 0x348
    BSFixedString pBehaviorGraphProjectName[2];   // 0x358
    BGSVoiceType *pDefaultVoiceType[2];   // 0x368
    BGSBodyPartData *pBodyPartData;   // 0x378
    BGSSoundTagComponent SoundTagComponent;   // 0x380
    __declspec(align(8)) uint8_t AttachParents[0x18];   // BGSAttachParentArray, 0x388
    BSFixedString cFormEditorID;   // 0x3a0
    BGSMaterialType *pBloodImpactMaterial;   // 0x3a8
    BGSArtObject *pDismemberBlood;   // 0x3b0
    BGSTextureSet *pMeatCapTextureSet;   // 0x3b8
    BGSTextureSet *pMeatCollarTextureSet;   // 0x3c0
    BGSSoundDescriptorForm *pCorpseOpenSound;   // 0x3c8
    BGSSoundDescriptorForm *pCorpseCloseSound;   // 0x3d0
    BSFixedString cBipedObjectNameA[32];   // 0x3d8
    ActorValueInfo *pBipedObjectConditionA[32];   // 0x4d8
    BSTArray<EquipSlotData,BSTArrayHeapAllocator> EquipSlotArray;   // 0x5d8
    unsigned int uiValidEquipTypes;   // 0x5f0
    TESObjectWEAP *pUnarmedWeapon;   // 0x5f8
    TESRace *pMorphRace;   // 0x600
    TESRace *pArmorParentRace;   // 0x608
    TESQuest *pDialogueQuest;   // 0x610
    __declspec(align(8)) uint8_t SpeedOverrideA[0x18];   // BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE,BSTArrayHeapAllocator>, 0x618
    BSTArray<BSFixedString,BSTArrayHeapAllocator> pPhonemeTargetsA;   // 0x630
    __declspec(align(8)) uint8_t MorphSliders[0x30];   // BSTHashMap<unsigned int,BGSCharacterMorph::Slider *,BSTDefaultScatterTable>, 0x648
    BGSMovementType *pBaseMoveTypesA[4];   // 0x678
    void *pFaceRelatedData[2];   // TESRace::FaceRelatedData *, 0x698
    void *pBodyMorphData[2];   // TESRace::BodyMorphData *, 0x6a8
    TESTexture HairColorLookupTexture;   // 0x6b8
    TESTexture HairColorLookupTextureExt;   // 0x6c8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const TESModel *GetTESModel(SEX, bool) const;
    TESModel *GetTESModel(SEX, bool);
    const NiPoint3 &GetWeight(SEX) const;
    float GetHeight(SEX) const;
    bool GetChildRace() const;
    BGSVoiceType *GetDefaultVoiceType(SEX) const;
    bool GoesOverWater() const;
    bool QFootIKUseWorldRaycasts() const;
    bool QUsesLargeActorPathing() const;
    bool QUseSubsegmentDamage() const;
    bool QUseOptimalSpeeds() const;
    bool QUseLowPriorityPushable() const;
    float QAngleTolerance() const;
    float QAimAngleTolerance() const;
    void SetBodyPartData(BGSBodyPartData *);
    BGSSoundDescriptorForm *GetSoundForTag(const BSFixedString &) const;
    bool UseBipedObjectFor1stPerson(int);
    bool AddDefaultHeadPart(SEX, BGSHeadPart *);
    void SetDefaultHeadPart(SEX, unsigned int, BGSHeadPart *);
    void RemoveDefaultHeadPart(SEX, BGSHeadPart *);
    BSTArray<BGSColorForm *,BSTArrayHeapAllocator> *QAvailableHairColors(SEX) const;
    BSTArray<TESNPC *,BSTArrayHeapAllocator> *QAvailableHeadPresets(SEX) const;
    BGSArtObject *GetDismemberBloodArt(int) const;
    const BGSTextureSet *GetMeatCapTextureSet(int) const;
    const BGSTextureSet *GetMeatCollarTextureSet(int) const;
    const BSTArray<EquipSlotData,BSTArrayHeapAllocator> &QEquipSlotArray() const;
    void SetCanUseEquipType(unsigned int, bool);
    bool QCanUseEquipType(unsigned int) const;
    static float GetSexFaceOffset(SEX);
    const char *GetWrinkleMapPath(SEX) const;
    unsigned int GetBipedObjectCount();
    BSTArray<BGSTextureSet *,BSTArrayHeapAllocator> *QFaceDetailsTextureSets(SEX) const;
    void SetFaceDetailsTextureSet(SEX, unsigned int, BGSTextureSet *);
    bool GetIsVampire() const;
};   // 0x6d8
