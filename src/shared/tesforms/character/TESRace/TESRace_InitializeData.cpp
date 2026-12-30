#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "ActorValue.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <string.h>
#include "types/BGSDebris.h"
#include "types/BGSImpactDataSet.h"
#include "types/TESModel.h"
#include "shared/TESObjectWEAP.h"

class BGSExplosion;
enum RACE_SIZE : int { kMediumRace = 1 };
enum BIPED_OBJECT : int { kNoBipedObject = -1 };
struct RACE_DATA {
  float fHeight[2];
  NiPoint3 kWeight[2];
  int iFlags;
  float fAccelerate;
  float fDecelerate;
  RACE_SIZE eRaceSize;
  BIPED_OBJECT eHeadObject;
  BIPED_OBJECT eHairObject;
  BIPED_OBJECT eBeardObject;
  float fInjuredHealthPercent;
  BIPED_OBJECT eShieldObject;
  BIPED_OBJECT eBodyObject;
  float fAimAngleTolerance;
  float fFlightRadius;
  float fAngleAccelerate;
  float fAngleTolerance;
  unsigned int uiFlags2;
  NiPoint3 MountOffset;
  NiPoint3 DismountOffset;
  NiPoint3 MountCameraOffset;
  BIPED_OBJECT ePipboyObject;
  short sXPValue;
  BGSExplosion *pOnCrippleExplosion;
  BGSDebris *pOnCrippleGenericDebris;
  BGSImpactDataSet *pOnCrippleImpactDataSet;
  float fOnCrippleGenericDebrisScale;
  unsigned char cOnCrippleGenericDebrisCount;
  unsigned char cOnCrippleDecalCount;
  BGSExplosion *pDismemberExplosion;
  BGSDebris *pDismemberGenericDebris;
  BGSImpactDataSet *pDismemberImpactDataSet;
  float fDismemberGenericDebrisScale;
  unsigned char cDismemberGenericDebrisCount;
  unsigned char cDismemberDecalCount;
  BGSExplosion *pExplosion;
  BGSDebris *pExplosionGenericDebris;
  BGSImpactDataSet *pExplosionImpactDataSet;
  float fExplosionGenericDebrisScale;
  unsigned char cExplosionGenericDebrisCount;
  unsigned char cExplosionDecalCount;
  BGSExplosion *pSubsegmentExplosion;
  float fMaxPitch;
  float fMaxRoll;
  float fDefaultHeadHeight;
};

class ActorValueInfo : public TESForm {
public:
  char nameAndDescription[40], modifiedCallback[32], formEditorID[16];
  const ActorValueInfo *pDependentActorValues[15];
  char derivationFunction[32];
  const char *sEnumNames[10];
  BSFixedString strAbbreviation;
  int iOldActorValue;
  unsigned uFlags;
  bool IsFlagSet(unsigned bit) const { return (uFlags >> bit) & 1; }
  ActorValue::AVType eAVType;
};
class BGSPropertySheet : public BaseFormComponent {
public:
  void SetPropertyValue(const ActorValueInfo &, float);
  void *pProperties;
};
class BGSAttachParentArray : public BaseFormComponent {
public:
  void *parents;
  unsigned int count, capacity;
};
class BGSVoiceType;
class TESNPC {
public:
  static const NiPoint3 &QDefaultMorphWeight();
};
enum SEX : int { kMale, kFemale };
class BGSVoiceType {
public:
  static BGSVoiceType *QDefaultVoiceType(SEX aeSex);
};
extern float fDefaultAngleTolerance_uValue_str, fDefaultHealth_uValue_str, fDefaultActionPoints_uValue_str, fDefaultMass_uValue_str;
extern const char str_empty[];
inline const BSFixedString &BSShaderDataEmptyPath() {
  static BSFixedString empty(str_empty);
  return empty;
}
struct ActorValueArray
    : public BSTArray<ActorValueInfo *, BSTArrayHeapAllocator> {
  bool empty() const { return size == 0; }
  ActorValueInfo **begin() const {
    return empty() ? 0 : static_cast<ActorValueInfo **>(data);
  }
  ActorValueInfo **end() const {
    return empty() ? 0 : static_cast<ActorValueInfo **>(data) + size;
  }
};
struct TESDataHandler {
  char singletonAndEventSources[96];
  void *pObjectList;
  ActorValueArray pFormArrayA[159];
  const ActorValueArray &actorValues() const { return pFormArrayA[98]; }
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class RaceFormComponents : public TESForm {
  char fullName[16], description[24], spellList[16], skinForm[16];
  char bipedObjectForm[16], keywordForm[32], attackDataForm[16];
};
class TESQuest;
class TESRace : public RaceFormComponents, public BGSPropertySheet {
public:
  virtual void InitializeData();
  BaseFormComponent preloadable;
  TESModel pSkeletonModel[2], pSkeletonChargenModel[2];
  RACE_DATA Data;
  float fClampFaceGeoValue, fClampFaceGeoValue2;
  TESModel pBodyTextureModels[2], pBehaviorGraph[2];
  BSFixedString pRootBehaviorGraphName[2], pBehaviorGraphProjectName[2];
  BGSVoiceType *pDefaultVoiceType[2];
  void *pBodyPartData, *soundTagComponent;
  BGSAttachParentArray AttachParents;
  BSFixedString cFormEditorID;
  void *pBloodImpactMaterial, *pDismemberBlood, *pMeatCapTextureSet,
      *pMeatCollarTextureSet;
  void *pCorpseOpenSound, *pCorpseCloseSound;
  BSFixedString cBipedObjectNameA[32];
  ActorValueInfo *pBipedObjectConditionA[32];
  BSTArray<void *, BSTArrayHeapAllocator> EquipSlotArray;
  unsigned uiValidEquipTypes;
  TESObjectWEAP* pUnarmedWeapon;
  TESRace *pMorphRace, *pArmorParentRace;
  TESQuest* pDialogueQuest;
  BSTArray<void *, BSTArrayHeapAllocator> SpeedOverrideA;
  BSTArray<BSFixedString, BSTArrayHeapAllocator> pPhonemeTargetsA;
  char MorphSliders[48];
  void *pBaseMoveTypesA[4], *pFaceRelatedData[2], *pBodyMorphData[2];
};
// src: PC_PDB_2019 0x1405fe4c0
void TESRace::InitializeData() {
  memset(&Data, 0, sizeof(Data));
  for (int sex = 0; sex < 2; ++sex) {
    Data.fHeight[sex] = 1.0f;
    Data.kWeight[sex] = TESNPC::QDefaultMorphWeight();
  }
  Data.fAccelerate = 1.0f;
  Data.fDecelerate = 1.0f;
  Data.eRaceSize = kMediumRace;
  Data.eHeadObject = kNoBipedObject;
  Data.eHairObject = kNoBipedObject;
  Data.eBeardObject = kNoBipedObject;
  Data.eShieldObject = kNoBipedObject;
  Data.eBodyObject = kNoBipedObject;
  Data.ePipboyObject = kNoBipedObject;
  Data.fAimAngleTolerance = 0;
  Data.fFlightRadius = 0;
  Data.fAngleAccelerate = 0.25f;
  Data.fAngleTolerance = fDefaultAngleTolerance_uValue_str;
  Data.fAngleTolerance = fDefaultAngleTolerance_uValue_str;
  Data.uiFlags2 = 0;
  Data.MountOffset = NiPoint3::ZERO;
  Data.DismountOffset = NiPoint3::ZERO;
  Data.MountCameraOffset.x = 0;
  Data.MountCameraOffset.y = -300;
  Data.MountCameraOffset.z = 0;
  Data.sXPValue = 0;
  pDefaultVoiceType[0] = BGSVoiceType::QDefaultVoiceType(kMale);
  pDefaultVoiceType[1] = BGSVoiceType::QDefaultVoiceType(kFemale);
  fClampFaceGeoValue = 0;
  fClampFaceGeoValue2 = 0;
  uiValidEquipTypes = ~0U;
  pBodyPartData = 0;
  pMorphRace = 0;
  pArmorParentRace = 0;
  for (int sex = 0; sex < 2; ++sex) {
    pSkeletonModel[sex].InitializeDataComponent();
    pSkeletonChargenModel[sex].InitializeDataComponent();
    pBehaviorGraph[sex].InitializeDataComponent();
  }
  pBloodImpactMaterial = 0;
  pDismemberBlood = 0;
  pMeatCapTextureSet = 0;
  pMeatCollarTextureSet = 0;
  pCorpseOpenSound = 0;
  pCorpseCloseSound = 0;
  pUnarmedWeapon = 0;
  for (int slot = 0; slot < 32; ++slot) {
    cBipedObjectNameA[slot] = BSShaderDataEmptyPath();
    pBipedObjectConditionA[slot] = 0;
  }
  memset(pBaseMoveTypesA, 0, sizeof(pBaseMoveTypesA));
  pFaceRelatedData[0] = 0;
  pFaceRelatedData[1] = 0;
  pBodyMorphData[0] = 0;
  pBodyMorphData[1] = 0;
  for (ActorValueInfo *value : BSTSingletonSDMBase_pinstanceS_TESDataHandler->actorValues()) {
    if (value && value->eAVType == 1 && !value->IsFlagSet(1))
      BGSPropertySheet::SetPropertyValue(*value, 0);
  }
  const float defaultHealth = fDefaultHealth_uValue_str;
  const ActorValueInfo &health = *ActorValue::QInstance().pHEALTH;
  BGSPropertySheet::SetPropertyValue(health, defaultHealth);
  const float defaultActionPoints = fDefaultActionPoints_uValue_str;
  BGSPropertySheet::SetPropertyValue(*ActorValue::QInstance().pACTION_POINTS,
                                     defaultActionPoints);
  const float defaultMass = fDefaultMass_uValue_str;
  BGSPropertySheet::SetPropertyValue(*ActorValue::QInstance().pMASS,
                                     defaultMass);
  BGSPropertySheet::SetPropertyValue(*ActorValue::QInstance().pCARRY_WEIGHT, 0);
  BGSPropertySheet::SetPropertyValue(
      *ActorValue::QInstance().pRESTORE_HEALTH_RATE, 0);
  BGSPropertySheet::SetPropertyValue(
      *ActorValue::QInstance().pRESTORE_CONDITION_RATE, 0);
  BGSPropertySheet::SetPropertyValue(*ActorValue::QInstance().pRESTORE_AP_RATE,
                                     0);
  Data.fMaxPitch = 90.0f;
  Data.fMaxRoll = 90.0f;
  AttachParents.InitializeDataComponent();
  pDialogueQuest = 0;
}
