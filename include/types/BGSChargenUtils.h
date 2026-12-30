// BGSChargenUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "SEX.h"

class Actor;
class BGSColorForm;
class BGSHeadPart;
class BGSTextureSet;
struct ChargenCharacterUpdateEvent;
class NiPoint2;
class NiPoint3;
class TESNPC;
class TESObjectREFR;

class BGSChargenUtils : public BSTEventSource<ChargenCharacterUpdateEvent>
{
public:
    // src: PC_PDB_2019
    enum UndoType
    {
        UNDO_WEIGHT,
        UNDO_SCULPT,
        UNDO_HAIRCOLOR,
        UNDO_HAIRSTYLE,
        UNDO_BEARD,
        UNDO_DETAILS,
        UNDO_COLOR,
        UNDO_MORPHS,
        UNDO_NONE,
    };

    void Initialize(TESObjectREFR *, int);
    void PreLoadAllPresetTextures();
    void UnloadAllPresetTextures();
    void ClearMetadata();
    void ChangeSex(SEX);
    void CopyFromCharacterPreset(unsigned int);
    void CopyToActor(Actor &);
    const NiPoint3 &GetWeight() const;
    void SetWeight(const NiPoint3 &);
    static bool ConvertWeightToTriangleCoord(NiPoint2 &, const NiPoint3 &);
    static float GetBodyMorphOffsetFromTriangleCoord(NiPoint2 &);
    BGSColorForm *GetHairColor(unsigned int) const;
    unsigned int GetHairColorDefaultIndex() const;
    unsigned int GetHairColorIndex() const;
    void SetHairColor(unsigned int);
    unsigned int GetComplexionDefaultIndex() const;
    BGSHeadPart *GetHeadPart(int, unsigned int) const;
    unsigned int GetHeadPartDefaultIndex(int) const;
    unsigned int GetHeadPartIndex(int) const;
    void SetHeadPart(int, unsigned int);
    int GetHeadPartTypeFromFacialRegion(unsigned int) const;
    unsigned int GetFacialRegionFromHeadPartType(int) const;
    int GetBanterEventFromFacialRegion(unsigned int) const;
    unsigned int GetFacialRegionFromTextureValue(unsigned int) const;
    void ResetHead();
    unsigned int GetFacialBoneRegionCount() const;
    unsigned int GetFacialBoneRegionID(unsigned int) const;
    const char *GetFacialBoneRegionName(unsigned int) const;
    float GetFacialBoneRegionValue(unsigned int, int) const;
    void SetFacialBoneRegionValue(unsigned int, int, float);
    bool GetValidBoneRegionScalingAxis(unsigned int, int);
    bool GetBoneRegionSliderExists(unsigned int) const;
    bool GetValidBoneRegionSliderAxis(unsigned int, int);
    float GetFacialBoneRegionSliderValue(unsigned int, int);
    void SetFacialBoneRegionSliderValue(unsigned int, int, float);
    unsigned int GetFacialMorphPresetCount(unsigned int) const;
    const char *GetFacialMorphPresetName(unsigned int, unsigned int) const;
    float GetFacialMorphPresetValue(unsigned int, unsigned int &) const;
    void SetFacialMorphPresetValue(unsigned int, unsigned int, float);
    bool GetFacialRegionSupportsIntensity(unsigned int) const;
    void *GetMorphGroupFromBoneRegion(unsigned int) const;
    void ResetFacialBoneRegions();
    void RandomizeFacialBoneRegions();
    void RandomizeFacialMorphSliders();
    unsigned int GetSkinToneColorCount() const;
    BGSColorForm *GetSkinToneColor(unsigned int) const;
    unsigned int GetSkinToneColorIndex() const;
    void SetSkinToneColorIndex(unsigned int);
    void SetSkinToneValue(float);
    const char *GetFacePartCustomizationGroupName(unsigned int) const;
    unsigned int GetFacePartCustomizationEntryCount(unsigned int) const;
    const char *GetFacePartCustomizationEntryName(unsigned int, unsigned int) const;
    unsigned int GetFacePartCustomizationGroupIndexFromBoneRegion(unsigned int) const;
    float GetFacePartCustomizationEntryValue(unsigned int, unsigned int) const;
    void SetFacePartCustomizationEntryValue(unsigned int, unsigned int, float);
    unsigned int GetActiveFacePartCustomizationEntry(unsigned int);
    unsigned int GetFaceExtraGroupCount() const;
    const char *GetFaceExtraGroupName(unsigned int) const;
    unsigned int GetFaceExtraCount(unsigned int) const;
    float GetFaceExtraIntensity(unsigned int, unsigned int, bool) const;
    void SetFaceExtraIntensity(unsigned int, unsigned int, float, bool);
    unsigned int GetFaceExtraColorCount(unsigned int, unsigned int) const;
    const char *GetFaceExtraName(unsigned int, unsigned int) const;
    unsigned int GetFaceExtraColorIndex(unsigned int, unsigned int) const;
    void SetFaceExtraColorIndex(unsigned int, unsigned int, unsigned int);
    void ClearFaceExtras();
    void RemoveTemporaryFaceExtra(unsigned int);
    bool GetHasFaceExtrasApplied() const;
    void DoUpdate();
    void CreateUndoPoint(int, unsigned int);
    void Undo();
    void CreateSavePoint(int, unsigned int);
    void Load();
    void GenerateCharacterCustomizationTextureArrays();
    void *GetFacePartCustomizationTemplateEntry(unsigned int, unsigned int) const;

    __declspec(align(8)) uint8_t rTargetActor[0x8];   // Actor &, 0x58
    TESNPC *pTargetNPC;   // 0x60
    TESNPC *pCacheNPC;   // 0x68
    const BSTArray<TESNPC *,BSTArrayHeapAllocator> *pCharacterPresetsA;   // 0x70
    BSTArray<BGSColorForm *,BSTArrayHeapAllocator> HairColorsA;   // 0x78
    const BSTArray<BGSTextureSet *,BSTArrayHeapAllocator> *pComplexionsA;   // 0x90
    BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> HeadPartsA[10];   // 0x98
    __declspec(align(8)) uint8_t FacialBoneRegionAxisRemapping[0x30];   // BSTHashMap<unsigned int,BGSChargenUtils::AxisRemappingData,BSTDefaultScatterTable>, 0x188
    __declspec(align(8)) uint8_t TextureValueToFacialBoneRegionMap[0x30];   // BSTHashMap<unsigned int,unsigned int,BSTDefaultScatterTable>, 0x1b8
    __declspec(align(8)) uint8_t SliderAxisMapping[0x30];   // BSTHashMap<unsigned int,int,BSTDefaultScatterTable>, 0x1e8
    __declspec(align(8)) uint8_t RegionIDToMorphGroupMap[0x30];   // BSTHashMap<unsigned int,BGSCharacterMorph::Group const *,BSTDefaultScatterTable>, 0x218
    __declspec(align(8)) uint8_t RegionIDToTintGroupMap[0x30];   // BSTHashMap<unsigned int,BGSCharacterTint::Template::Group const *,BSTDefaultScatterTable>, 0x248
    __declspec(align(8)) uint8_t HeadPartTypeToRegionIDMap[0x30];   // BSTHashMap<enum BGSHeadPart::HeadPartType,unsigned int,BSTDefaultScatterTable>, 0x278
    __declspec(align(8)) uint8_t RegionIDToEventTypeMap[0x30];   // BSTHashMap<unsigned int,enum LooksMenuEvent::EventType,BSTDefaultScatterTable>, 0x2a8
    __declspec(align(8)) uint8_t MorphGroupsA[0x18];   // BSTArray<BGSCharacterMorph::Group const *,BSTArrayHeapAllocator>, 0x2d8
    __declspec(align(8)) uint8_t MorphPresets[0x30];   // BSTHashMap<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHea, 0x2f0
    __declspec(align(8)) uint8_t FacePartCustomizationGroupsA[0x18];   // BSTArray<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator>, 0x320
    __declspec(align(8)) uint8_t FacePartCustomizationGroupEntriesA[0x18];   // BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTAr, 0x338
    void *pSkinToneCustomizationPalette;   // const BGSCharacterTint::Template::Palette *, 0x350
    __declspec(align(8)) uint8_t FaceExtraGroupsA[0x18];   // BSTArray<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator>, 0x358
    __declspec(align(8)) uint8_t FaceExtraEntriesA[0x18];   // BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTAr, 0x370
    unsigned int uiTempFaceExtra;   // 0x388
    __declspec(align(8)) uint8_t kUndoData[0x70];   // BGSChargenUtils::UndoData, 0x390
    __declspec(align(8)) uint8_t kSaveData[0x70];   // BGSChargenUtils::UndoData, 0x400
    __declspec(align(8)) uint8_t DetailUndoData[0x70];   // BGSChargenUtils::UndoData, 0x470
    __declspec(align(8)) uint8_t MorphSliderDeltas[0x30];   // BSTHashMap<BSFixedString const &,float,BSTDefaultScatterTable>, 0x4e0
    unsigned int uiLastCharacterPreset;   // 0x510
    bool bNeedsCustomizationUpdate;   // 0x514
    bool bNeedsFaceUpdate;   // 0x515
    bool bNeedsBodyUpdate;   // 0x516
    bool bNeedsMorphUpdate;   // 0x517
    bool bNeedsFullUpdate;   // 0x518
    bool bPlayableOnly;   // 0x519
    __declspec(align(8)) uint8_t CharacterCustomizationTextureArraysHandles[0x20];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<B, 0x520
    __declspec(align(8)) uint8_t spCustomizationData[0x8];   // BSTSmartPointer<BSFaceGenUtils::FaceGenData,BSTSmartPointerIntrusiveRefCount>, 0x540

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void RandomizeAll();
    void ResetAll();
    void CopyToNPC(TESNPC &);
    float GetBodyMorphRegionValue(unsigned int) const;
    void SetBodyMorphRegionValue(unsigned int, float);
    void ResetBodyMorphRegions();
    void RandomizeBodyMorphRegions();
    unsigned int QComplexionCount() const;
    void RandomizeHead();
    void ResetFacialBoneRegion(unsigned int);
    void ResetFacialMorphSliders();
    int GetFacePartCustomizationEntrySlot(unsigned int, unsigned int) const;
    void ForceFullUpdate();
    void ClearSaveData();
};   // 0x548
