#pragma once
// The members of BGSChargenUtils by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSChargenUtils
{
    unsigned int mLock_OwningThread;   // 0x00
    unsigned int mLock_uiLockCount;   // 0x04
    void *pSinksA_pBuffer;   // 0x08
    unsigned int pSinksA_iAllocSize;   // 0x10
    char pad14[0x4];
    unsigned int pSinksA_iSize;   // 0x18
    char pad1c[0x4];
    void *pPendingRegistersA_pBuffer;   // 0x20
    unsigned int pPendingRegistersA_iAllocSize;   // 0x28
    char pad2c[0x4];
    unsigned int pPendingRegistersA_iSize;   // 0x30
    char pad34[0x4];
    void *pPendingUnregistersA_pBuffer;   // 0x38
    unsigned int pPendingUnregistersA_iAllocSize;   // 0x40
    char pad44[0x4];
    unsigned int pPendingUnregistersA_iSize;   // 0x48
    char pad4c[0x4];
    unsigned char cNotifying;   // 0x50
    char pad51[0x7];
    void *rTargetActor;   // 0x58
    void *pTargetNPC;   // 0x60
    void *pCacheNPC;   // 0x68
    void *pCharacterPresetsA;   // 0x70
    void *HairColorsA_pBuffer;   // 0x78
    unsigned int HairColorsA_iAllocSize;   // 0x80
    char pad84[0x4];
    unsigned int HairColorsA_iSize;   // 0x88
    char pad8c[0x4];
    void *pComplexionsA;   // 0x90
    char pad98[0xfc];
    unsigned int FacialBoneRegionAxisRemapping_uiSize;   // 0x194
    unsigned int FacialBoneRegionAxisRemapping_uiFree;   // 0x198
    unsigned int FacialBoneRegionAxisRemapping_uiLastFree;   // 0x19c
    void *FacialBoneRegionAxisRemapping_pTerminator;   // 0x1a0
    char pad1a8[0x8];
    void *FacialBoneRegionAxisRemapping_pTable;   // 0x1b0
    char pad1b8[0xc];
    unsigned int TextureValueToFacialBoneRegionMap_uiSize;   // 0x1c4
    unsigned int TextureValueToFacialBoneRegionMap_uiFree;   // 0x1c8
    unsigned int TextureValueToFacialBoneRegionMap_uiLastFree;   // 0x1cc
    void *TextureValueToFacialBoneRegionMap_pTerminator;   // 0x1d0
    char pad1d8[0x8];
    void *TextureValueToFacialBoneRegionMap_pTable;   // 0x1e0
    char pad1e8[0xc];
    unsigned int SliderAxisMapping_uiSize;   // 0x1f4
    unsigned int SliderAxisMapping_uiFree;   // 0x1f8
    unsigned int SliderAxisMapping_uiLastFree;   // 0x1fc
    void *SliderAxisMapping_pTerminator;   // 0x200
    char pad208[0x8];
    void *SliderAxisMapping_pTable;   // 0x210
    char pad218[0xc];
    unsigned int RegionIDToMorphGroupMap_uiSize;   // 0x224
    unsigned int RegionIDToMorphGroupMap_uiFree;   // 0x228
    unsigned int RegionIDToMorphGroupMap_uiLastFree;   // 0x22c
    void *RegionIDToMorphGroupMap_pTerminator;   // 0x230
    char pad238[0x8];
    void *RegionIDToMorphGroupMap_pTable;   // 0x240
    char pad248[0xc];
    unsigned int RegionIDToTintGroupMap_uiSize;   // 0x254
    unsigned int RegionIDToTintGroupMap_uiFree;   // 0x258
    unsigned int RegionIDToTintGroupMap_uiLastFree;   // 0x25c
    void *RegionIDToTintGroupMap_pTerminator;   // 0x260
    char pad268[0x8];
    void *RegionIDToTintGroupMap_pTable;   // 0x270
    char pad278[0xc];
    unsigned int HeadPartTypeToRegionIDMap_uiSize;   // 0x284
    unsigned int HeadPartTypeToRegionIDMap_uiFree;   // 0x288
    unsigned int HeadPartTypeToRegionIDMap_uiLastFree;   // 0x28c
    void *HeadPartTypeToRegionIDMap_pTerminator;   // 0x290
    char pad298[0x8];
    void *HeadPartTypeToRegionIDMap_pTable;   // 0x2a0
    char pad2a8[0xc];
    unsigned int RegionIDToEventTypeMap_uiSize;   // 0x2b4
    unsigned int RegionIDToEventTypeMap_uiFree;   // 0x2b8
    unsigned int RegionIDToEventTypeMap_uiLastFree;   // 0x2bc
    void *RegionIDToEventTypeMap_pTerminator;   // 0x2c0
    char pad2c8[0x8];
    void *RegionIDToEventTypeMap_pTable;   // 0x2d0
    void *MorphGroupsA_pBuffer;   // 0x2d8
    unsigned int MorphGroupsA_iAllocSize;   // 0x2e0
    char pad2e4[0x4];
    unsigned int MorphGroupsA_iSize;   // 0x2e8
    char pad2ec[0x10];
    unsigned int MorphPresets_uiSize;   // 0x2fc
    unsigned int MorphPresets_uiFree;   // 0x300
    unsigned int MorphPresets_uiLastFree;   // 0x304
    void *MorphPresets_pTerminator;   // 0x308
    char pad310[0x8];
    void *MorphPresets_pTable;   // 0x318
    void *FacePartCustomizationGroupsA_pBuffer;   // 0x320
    unsigned int FacePartCustomizationGroupsA_iAllocSize;   // 0x328
    char pad32c[0x4];
    unsigned int FacePartCustomizationGroupsA_iSize;   // 0x330
    char pad334[0x4];
    void *FacePartCustomizationGroupEntriesA_pBuffer;   // 0x338
    unsigned int FacePartCustomizationGroupEntriesA_iAllocSize;   // 0x340
    char pad344[0x4];
    unsigned int FacePartCustomizationGroupEntriesA_iSize;   // 0x348
    char pad34c[0x4];
    void *pSkinToneCustomizationPalette;   // 0x350
    void *FaceExtraGroupsA_pBuffer;   // 0x358
    unsigned int FaceExtraGroupsA_iAllocSize;   // 0x360
    char pad364[0x4];
    unsigned int FaceExtraGroupsA_iSize;   // 0x368
    char pad36c[0x4];
    void *FaceExtraEntriesA_pBuffer;   // 0x370
    unsigned int FaceExtraEntriesA_iAllocSize;   // 0x378
    char pad37c[0x4];
    unsigned int FaceExtraEntriesA_iSize;   // 0x380
    char pad384[0x4];
    unsigned int uiTempFaceExtra;   // 0x388
    char pad38c[0x4];
    int kUndoData_eType;   // 0x390
    unsigned int kUndoData_uiTargetID;   // 0x394
    float kUndoData_fFeatureModifier;   // 0x398
    unsigned int kUndoData_uiFeatureIndex;   // 0x39c
    float kUndoData_kTransform_Pos_y;   // 0x3a0
    float kUndoData_kTransform_Pos_z;   // 0x3a4
    float kUndoData_kTransform_Rot_x;   // 0x3a8
    float kUndoData_kTransform_Rot_y;   // 0x3ac
    float kUndoData_kTransform_Rot_z;   // 0x3b0
    float kUndoData_kTransform_Scale;   // 0x3b4
    void *kUndoData_kTintEntries_EntriesA_pBuffer;   // 0x3b8
    unsigned int kUndoData_kTintEntries_EntriesA_iAllocSize;   // 0x3c0
    char pad3c4[0x4];
    unsigned int kUndoData_kTintEntries_EntriesA_iSize;   // 0x3c8
    char pad3cc[0x10];
    unsigned int kUndoData_MorphSliderValues_uiSize;   // 0x3dc
    unsigned int kUndoData_MorphSliderValues_uiFree;   // 0x3e0
    unsigned int kUndoData_MorphSliderValues_uiLastFree;   // 0x3e4
    void *kUndoData_MorphSliderValues_pTerminator;   // 0x3e8
    char pad3f0[0x8];
    void *kUndoData_MorphSliderValues_pTable;   // 0x3f8
    int kSaveData_eType;   // 0x400
    unsigned int kSaveData_uiTargetID;   // 0x404
    float kSaveData_fFeatureModifier;   // 0x408
    unsigned int kSaveData_uiFeatureIndex;   // 0x40c
    float kSaveData_kTransform_Pos_y;   // 0x410
    float kSaveData_kTransform_Pos_z;   // 0x414
    float kSaveData_kTransform_Rot_x;   // 0x418
    float kSaveData_kTransform_Rot_y;   // 0x41c
    float kSaveData_kTransform_Rot_z;   // 0x420
    float kSaveData_kTransform_Scale;   // 0x424
    void *kSaveData_kTintEntries_EntriesA_pBuffer;   // 0x428
    unsigned int kSaveData_kTintEntries_EntriesA_iAllocSize;   // 0x430
    char pad434[0x4];
    unsigned int kSaveData_kTintEntries_EntriesA_iSize;   // 0x438
    char pad43c[0x10];
    unsigned int kSaveData_MorphSliderValues_uiSize;   // 0x44c
    unsigned int kSaveData_MorphSliderValues_uiFree;   // 0x450
    unsigned int kSaveData_MorphSliderValues_uiLastFree;   // 0x454
    void *kSaveData_MorphSliderValues_pTerminator;   // 0x458
    char pad460[0x8];
    void *kSaveData_MorphSliderValues_pTable;   // 0x468
    int DetailUndoData_eType;   // 0x470
    unsigned int DetailUndoData_uiTargetID;   // 0x474
    float DetailUndoData_fFeatureModifier;   // 0x478
    unsigned int DetailUndoData_uiFeatureIndex;   // 0x47c
    float DetailUndoData_kTransform_Pos_y;   // 0x480
    float DetailUndoData_kTransform_Pos_z;   // 0x484
    float DetailUndoData_kTransform_Rot_x;   // 0x488
    float DetailUndoData_kTransform_Rot_y;   // 0x48c
    float DetailUndoData_kTransform_Rot_z;   // 0x490
    float DetailUndoData_kTransform_Scale;   // 0x494
    void *DetailUndoData_kTintEntries_EntriesA_pBuffer;   // 0x498
    unsigned int DetailUndoData_kTintEntries_EntriesA_iAllocSize;   // 0x4a0
    char pad4a4[0x4];
    unsigned int DetailUndoData_kTintEntries_EntriesA_iSize;   // 0x4a8
    char pad4ac[0x10];
    unsigned int DetailUndoData_MorphSliderValues_uiSize;   // 0x4bc
    unsigned int DetailUndoData_MorphSliderValues_uiFree;   // 0x4c0
    unsigned int DetailUndoData_MorphSliderValues_uiLastFree;   // 0x4c4
    void *DetailUndoData_MorphSliderValues_pTerminator;   // 0x4c8
    char pad4d0[0x8];
    void *DetailUndoData_MorphSliderValues_pTable;   // 0x4d8
    char pad4e0[0xc];
    unsigned int MorphSliderDeltas_uiSize;   // 0x4ec
    unsigned int MorphSliderDeltas_uiFree;   // 0x4f0
    unsigned int MorphSliderDeltas_uiLastFree;   // 0x4f4
    void *MorphSliderDeltas_pTerminator;   // 0x4f8
    char pad500[0x8];
    void *MorphSliderDeltas_pTable;   // 0x508
    unsigned int uiLastCharacterPreset;   // 0x510
    bool bNeedsCustomizationUpdate;   // 0x514
    bool bNeedsFaceUpdate;   // 0x515
    bool bNeedsBodyUpdate;   // 0x516
    bool bNeedsMorphUpdate;   // 0x517
    bool bNeedsFullUpdate;   // 0x518
    bool bPlayableOnly;   // 0x519
    char pad51a[0x26];
    void *spCustomizationData_pPtr;   // 0x540
};
}
