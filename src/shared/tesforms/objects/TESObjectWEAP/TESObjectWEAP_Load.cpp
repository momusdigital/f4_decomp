#include "CHUNK_ID.h"
#include "BSFixedString.h"
#include "ENUM_FORM_ID.h"
#include "IKeywordFormBase.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "shared/BGSAimModel.h"
#include "shared/BGSPreloadable.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSInstanceNamingRules.h"
#include "types/BGSKeyword.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSEquipType.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSInstanceNamingRulesForm.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSZoomData.h"
#include "types/BGSPickupPutdownSounds.h"

struct FORM {
  unsigned int form;
  unsigned int length;
  unsigned int flags;
  unsigned int iFormID;
  unsigned int iVersionControl;
  unsigned short sFormVersion;
  unsigned short sVCVersion;
};

class TESFile {
public:
  char fileState[0x29c];
  FORM m_currentform;
  CHUNK_ID m_currentchunkID;
  unsigned int m_actualChunkSize;
  ENUM_FORM_ID GetTESForm();
  CHUNK_ID GetTESChunk();
  bool GetChunkData(void *apData, unsigned int auiMaxSize);
  bool NextChunk();
};

extern void *AllocateDefaultAlignedBytes(unsigned __int64 aSize);
extern __declspec(thread) unsigned etMemContextS;

// Scoped thread-local memory tag: the listing saves the slot, writes 0x62 and
// restores it after the scrap buffer is released.
struct FormMemoryScope {
  unsigned previous;
  FormMemoryScope() : previous(etMemContextS) { etMemContextS = 0x62; }
  ~FormMemoryScope() { etMemContextS = previous; }
};

// A fixed-size chunk image read field by field. The listing shows a 16-byte
// buffer, a cursor that is stored back after every byte and a zeroed word.
template <unsigned N> struct ChunkStream {
  char data[N];
  char *cursor;
  unsigned short position;
  ChunkStream() : cursor(data), position(0) {}
  template <class T> void Read(T &value) {
    char *out = reinterpret_cast<char *>(&value);
    for (unsigned i = 0; i < sizeof(T); ++i)
      out[i] = *cursor++;
  }
};

// Named defaults: the listing loads these values from memory and stores them
// through a float register, where a literal would be stored as an immediate.
const float kDefaultRumbleLeftMotorStrength = 0.5f;
const float kDefaultRumbleRightMotorStrength = 1.0f;
const float kDefaultRumbleDuration = 0.33f;
const float kDefaultSightedTransitionSeconds = 0.25f;
const float kDefaultColorRemappingIndex = 0.0f;

class ActorValueInfo;
class BGSMaterialType;
class BGSProjectile;
class DestructibleObjectData;
class EnchantmentItem;
class SpellItem;
class TESAmmo;
class TESLevItem;
class TBO_InstanceData;
class TESObjectWEAP;
enum MELEE_ATTACK_SPEED {};
enum SOUND_LEVEL {};
enum STAGGER_MAGNITUDE {};
enum WEAPONHITBEHAVIOR {};
enum WEAPON_RUMBLE_PATTERN {};

// Only the size matters here: bound data, template, preview transform and
// sound tag component are not touched.
class TESBoundObject : public TESForm {
public:
  char objectData[0x48];
};
class TESFullName : public BaseFormComponent {
public:
  BSFixedString strFullName; // a localized string: one pooled-string pointer
  static void LoadFullNameChunk(TESFullName *apFullName, TESFile *apFile);
};
class BGSModelMaterialSwap;
class TESModel : public BaseFormComponent {
public:
  virtual const char *GetModel() const;
  virtual void SetModel(const char *apModel);
  virtual BGSModelMaterialSwap *GetAsModelMaterialSwap();
  char modelData[0x28]; // name and texture tables, not touched here
  static void LoadModelChunk(TESModel *apModel, TESFile *apFile);
  static void LoadModelChildDataChunk(TESModel *apModel, TESFile *apFile);
};
class BGSModelMaterialSwap : public TESModel {
public:
  BGSMaterialSwap *pSwapForm;
  float fColorRemappingIndex;
  BGSModelMaterialSwap();
  static void *operator new(size_t aSize) {
    return AllocateDefaultAlignedBytes(aSize);
  }
  static void LoadColorRemappingIndexChunk(BGSModelMaterialSwap *apModel,
                                           TESFile *apFile);
  static void LoadModelMaterialSwapChunk(BGSModelMaterialSwap *apModel,
                                         TESFile *apFile);
};
class TESTexture : public BaseFormComponent {
public:
  BSFixedString TextureName;
  static void LoadTextureChunk(TESTexture *apTexture, TESFile *apFile);
};
class TESIcon : public TESTexture {};
class TESEnchantableForm : public BaseFormComponent {
public:
  EnchantmentItem *pFormEnchanting;
  unsigned short eCastingType;
  unsigned short iAmountofEnchantment;
};
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
  DestructibleObjectData *pData;
  static void LoadChunk(BGSDestructibleObjectForm *apDestruct,
                        TESFile *apFile);
};
class BGSMessageIcon : public BaseFormComponent {
public:
  TESIcon Icon;
  static void LoadMessageIcon(BGSMessageIcon *apIcon, TESFile *apFile);
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
  BGSKeyword **pKeywordsA;
  unsigned int uiNumKeywords;
  void Load(TESFile *apFile);
};
class TESDescription : public BaseFormComponent {
public:
  unsigned int uiFileOffset;
  unsigned int uiChunkOffset;
  unsigned int DescriptionText; // a deferred-load localized string id
  static void LoadDescriptionData(TESDescription *apDesc, TESFile *apFile);
};
class BGSAttachParentArray : public BaseFormComponent {
public:
  void *keywordValues[2]; // the typed keyword value array base, not touched here
  void Load(TESFile *apFile, TESForm *apOwner);
};
namespace BGSMod {
namespace Template {
class Items {
public:
  void Load(TESFile *apFile);
};
} // namespace Template
namespace Attachment {
class Mod;
}
} // namespace BGSMod

class TESObjectWEAP : public TESBoundObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public TESIcon,
                      public TESEnchantableForm,
                      public BGSDestructibleObjectForm,
                      public BGSEquipType,
                      public BGSPreloadable,
                      public BGSMessageIcon,
                      public BGSPickupPutdownSounds,
                      public BGSBlockBashData,
                      public BGSKeywordForm,
                      public TESDescription,
                      public BGSInstanceNamingRulesForm {
public:
  struct RangedData {
    BGSProjectile *pOverrideProjectile;
    float fFireSeconds;
    float fFiringRumbleLeftMotorStrength;
    float fFiringRumbleRightMotorStrength;
    float fFiringRumbleDuration;
    float fReloadSeconds;
    float fBoltChargeSeconds;
    float fSightedTransitionSeconds;
    unsigned int fRumblePeriod;
    WEAPON_RUMBLE_PATTERN eRumblePattern;
    unsigned char cNumProjectiles;
    RangedData()
        : pOverrideProjectile(0), fFireSeconds(0.0f),
          fFiringRumbleLeftMotorStrength(kDefaultRumbleLeftMotorStrength),
          fFiringRumbleRightMotorStrength(kDefaultRumbleRightMotorStrength),
          fFiringRumbleDuration(kDefaultRumbleDuration),
          fReloadSeconds(0.0f), fBoltChargeSeconds(0.0f),
          fSightedTransitionSeconds(kDefaultSightedTransitionSeconds), fRumblePeriod(0),
          eRumblePattern(static_cast<WEAPON_RUMBLE_PATTERN>(0)),
          cNumProjectiles(1) {}
  };
  // The instance-data base (vtable and reference count) is flattened into this
  // struct: only the field offsets are used.
  struct InstanceData {
    virtual ~InstanceData();
    unsigned int uiRefCount;
    BGSSoundDescriptorForm *pAttackSound;
    BGSSoundDescriptorForm *pAttackSound2D;
    BGSSoundDescriptorForm *pAttackLoop;
    BGSSoundDescriptorForm *pAttackFailSound;
    BGSSoundDescriptorForm *pIdleSound;
    BGSSoundDescriptorForm *pEquipSound;
    BGSSoundDescriptorForm *pUnEquipSound;
    BGSSoundDescriptorForm *pFastEquipSound;
    BGSBlockBashData *pBlockBashData;
    BGSImpactDataSet *pImpactDataSet;
    TESLevItem *pNPCAddAmmoList;
    TESAmmo *pAmmo;
    BGSEquipSlot *pEquipSlot;
    SpellItem *pEffect;
    BGSKeywordForm *pKeywords;
    BGSAimModel *pAimModel;
    BGSZoomData *pZoomData;
    RangedData *pRangedData;
    // Four array pointers, kept untyped: only their addresses are passed on.
    void *pEnchantments;
    void *pMaterialSwapA;
    void *pDamageTypesA;
    void *pActorValuesA;
    float fAttackSeconds;
    float fReloadSpeed;
    float fSpeed;
    float fReach;
    float fMinRange;
    float fMaxRange;
    float fAttackDelaySec;
    float fDamageToWeaponMult;
    float fOutOfRangeDamageMult;
    float fSecondaryDamage;
    float fCriticalChargeBonus;
    float fWeight;
    float fSoundLevelMult;
    float fAttackActionPointCost;
    float fFullPowerSeconds;
    float fMinPowerPerShot;
    float fColorRemappingIndex;
    float fCriticalDamageMult;
    STAGGER_MAGNITUDE eStaggerValue;
    unsigned int uiValue;
    unsigned int uiFlags;
    SOUND_LEVEL eSoundLevel;
    WEAPONHITBEHAVIOR eHitBehavior;
    ActorValueInfo *pSkill;
    ActorValueInfo *pResistance;
    unsigned short usAmmoCapacity;
    unsigned short usAttackDamage;
    unsigned short usRank;
    unsigned char cAccuracyBonus;
    char eType;
    void SetupBowData(const RangedData &arRangedData);
  };
  struct Data : public InstanceData {
    void Load(TESFile *apFile);
    void LoadCriticalData(TESFile *apFile);
  };
  Data WeaponData;
  BGSModelMaterialSwap *p1stPersonModel;
  TESObjectWEAP *pTemplate;
  BGSMod::Attachment::Mod *pEmbeddedWeaponMod;
  BGSAttachParentArray AttachParents;
  virtual bool Load(TESFile *apFile);
  void SetMeleeAttackSpeed(MELEE_ATTACK_SPEED aSpeed);
};

extern void TESForm_LoadForm(TESForm *self, TESFile *apFile);
extern void TESForm_SetInitialized(TESForm *self, bool abInit);
extern void TESForm_LoadVMData(const TESForm *self, TESFile *apFile);
extern void TESForm_LoadSoundTagComponent(TESForm *self, TESFile *apFile);
// Typed form-value pair loader; the array pointer reference is left untyped.
extern void BGSTypedFormValuePair_Load(void *&arpPairs, TESFile *apFile);
// The ranged-data struct stream reader of the file class.
extern bool TESFile_GetChunkDataStructStream_TESObjectWEAP_RangedData(TESFile *self, TESObjectWEAP::RangedData &aStruct);

// src: PC_PDB_2019 0x14034b4a0
bool TESObjectWEAP::Load(TESFile *apFile) {
  unsigned int uitempID = 0;
  // The listing compares only the low byte of the form type.
  if (static_cast<unsigned char>(apFile->GetTESForm()) != 0x2b)
    return false;
  TESForm_LoadForm(this, apFile);
  TESForm_SetInitialized(this, false);
  while (int chunk = apFile->GetTESChunk()) {
    switch (chunk) {
    case '8MAN':
      if (apFile->GetChunkData(&uitempID, 4))
        WeaponData.pUnEquipSound =
            reinterpret_cast<BGSSoundDescriptorForm *>(
                static_cast<size_t>(uitempID));
      break;
    case '7MAN':
      if (apFile->GetChunkData(&uitempID, 4))
        WeaponData.pAttackLoop = reinterpret_cast<BGSSoundDescriptorForm *>(
            static_cast<size_t>(uitempID));
      break;
    case '4DOM': {
      char buffer[260];
      apFile->GetChunkData(buffer, sizeof(buffer));
      if (!p1stPersonModel)
        p1stPersonModel = new BGSModelMaterialSwap;
      p1stPersonModel->SetModel(buffer);
      break;
    }
    case '9MAN':
      if (apFile->GetChunkData(&uitempID, 4))
        WeaponData.pEquipSound = reinterpret_cast<BGSSoundDescriptorForm *>(
            static_cast<size_t>(uitempID));
      break;
    case 'ATAD':
      if (apFile->m_currentform.sFormVersion < 54) {
        ChunkStream<10> stream;
        apFile->GetChunkData(stream.data, 10);
        stream.Read(WeaponData.uiValue);
        stream.Read(WeaponData.fWeight);
        stream.Read(WeaponData.usAttackDamage);
      }
      break;
    case 'AMAD':
      BGSTypedFormValuePair_Load(WeaponData.pDamageTypesA, apFile);
      break;
    case 'C4OM':
      BGSModelMaterialSwap::LoadColorRemappingIndexChunk(p1stPersonModel,
                                                         apFile);
      break;
    case 'CSED':
      TESDescription::LoadDescriptionData(this, apFile);
      break;
    case 'CDOM': {
      float fval = kDefaultColorRemappingIndex;
      apFile->GetChunkData(&fval, 4);
      static_cast<BGSModelMaterialSwap *>(this)->fColorRemappingIndex = fval;
      break;
    }
    case 'DAMV':
      TESForm_LoadVMData(this, apFile);
      break;
    case 'DGPA':
    case 'RPPA':
    case 'MANG':
    case 'MANP':
      AttachParents.Load(apFile, this);
      break;
    case 'DIDE': {
      FormMemoryScope scope;
      MemoryManager::AutoScrapBuffer scrap(apFile->m_actualChunkSize, 8);
      char *ptemp = static_cast<char *>(scrap.pPtr);
      apFile->GetChunkData(ptemp, apFile->m_actualChunkSize);
      SetFormEditorID(ptemp);
      break;
    }
    case 'DNBO':
      LoadObjectBound(apFile);
      break;
    case 'DMZW':
      if (apFile->GetChunkData(&uitempID, 4))
        WeaponData.pZoomData =
            reinterpret_cast<BGSZoomData *>(static_cast<size_t>(uitempID));
      break;
    case 'DMAW':
      if (apFile->GetChunkData(&uitempID, 4))
        WeaponData.pAimModel =
            reinterpret_cast<BGSAimModel *>(static_cast<size_t>(uitempID));
      break;
    case 'DRNI': {
      unsigned int uiid = 0;
      apFile->GetChunkData(&uiid, 4);
      pInstanceNamingRules = reinterpret_cast<BGSInstanceNamingRules *>(
          static_cast<size_t>(uiid));
      break;
    }
    case 'CMAD':
    case 'TSED':
    case 'DTSD':
      BGSDestructibleObjectForm::LoadChunk(this, apFile);
      break;
    case 'ESAM': {
      unsigned int speed = 2;
      apFile->GetChunkData(&speed, 4);
      SetMeleeAttackSpeed(static_cast<MELEE_ATTACK_SPEED>(speed));
      break;
    }
    case 'LLUF':
      TESFullName::LoadFullNameChunk(this, apFile);
      break;
    case 'GMVA':
      BGSTypedFormValuePair_Load(WeaponData.pActorValuesA, apFile);
      break;
    case 'MANC': {
      unsigned int tempint = 0;
      apFile->GetChunkData(&tempint, 4);
      pTemplate =
          reinterpret_cast<TESObjectWEAP *>(static_cast<size_t>(tempint));
      break;
    }
    case 'MANY': {
      unsigned int uipickupTemp = 0;
      apFile->GetChunkData(&uipickupTemp, 4);
      pPickupSound = reinterpret_cast<BGSSoundDescriptorForm *>(
          static_cast<size_t>(uipickupTemp));
      break;
    }
    case 'MANZ': {
      unsigned int uiputdownTemp = 0;
      apFile->GetChunkData(&uiputdownTemp, 4);
      pPutdownSound = reinterpret_cast<BGSSoundDescriptorForm *>(
          static_cast<size_t>(uiputdownTemp));
      break;
    }
    case 'MAND':
      WeaponData.Load(apFile);
      break;
    case 'MANF': {
      RangedData rangedData;
      TESFile_GetChunkDataStructStream_TESObjectWEAP_RangedData(apFile, rangedData);
      WeaponData.SetupBowData(rangedData);
      break;
    }
    case 'MANN':
      if (apFile->m_currentform.sFormVersion >= 76) {
        apFile->GetChunkData(&uitempID, 4);
        pEmbeddedWeaponMod = reinterpret_cast<BGSMod::Attachment::Mod *>(
            static_cast<size_t>(uitempID));
      }
      break;
    case 'MANI':
      if (apFile->GetChunkData(&uitempID, 4))
        WeaponData.pImpactDataSet = reinterpret_cast<BGSImpactDataSet *>(
            static_cast<size_t>(uitempID));
      break;
    case 'MANL':
      if (apFile->GetChunkData(&uitempID, 4))
        WeaponData.pNPCAddAmmoList =
            reinterpret_cast<TESLevItem *>(static_cast<size_t>(uitempID));
      break;
    case 'MANS':
      if (apFile->GetChunkData(&uitempID, 4))
        WeaponData.pAttackSound = reinterpret_cast<BGSSoundDescriptorForm *>(
            static_cast<size_t>(uitempID));
      break;
    case 'MANX':
      if (apFile->GetChunkData(&uitempID, 4))
        WeaponData.pAttackSound2D =
            reinterpret_cast<BGSSoundDescriptorForm *>(
                static_cast<size_t>(uitempID));
      break;
    case 'MANT':
      if (apFile->GetChunkData(&uitempID, 4))
        WeaponData.pAttackFailSound =
            reinterpret_cast<BGSSoundDescriptorForm *>(
                static_cast<size_t>(uitempID));
      break;
    case 'MANU':
      if (apFile->GetChunkData(&uitempID, 4))
        WeaponData.pIdleSound = reinterpret_cast<BGSSoundDescriptorForm *>(
            static_cast<size_t>(uitempID));
      break;
    case 'MANV': {
      unsigned int uitempint;
      apFile->GetChunkData(&uitempint, 4);
      WeaponData.eSoundLevel =
          static_cast<SOUND_LEVEL>(uitempint > 5 ? 1 : uitempint);
      break;
    }
    case 'MTIE': {
      unsigned int uiid = 0;
      apFile->GetChunkData(&uiid, 4);
      pFormEnchanting =
          reinterpret_cast<EnchantmentItem *>(static_cast<size_t>(uiid));
      break;
    }
    case 'PCTS':
      TESForm_LoadSoundTagComponent(this, apFile);
      break;
    case 'OCIM':
      BGSMessageIcon::LoadMessageIcon(this, apFile);
      break;
    case 'NRTP':
      LoadPreviewTransform(apFile);
      break;
    case 'NOCI':
      TESTexture::LoadTextureChunk(this, apFile);
      break;
    case 'PYTE': {
      unsigned int temp = 0;
      apFile->GetChunkData(&temp, 4);
      SetEquipSlot(reinterpret_cast<BGSEquipSlot *>(static_cast<size_t>(temp)));
      break;
    }
    case 'SDIB': {
      unsigned int itemp = 0;
      apFile->GetChunkData(&itemp, 4);
      pBlockBashImpactDataSet =
          reinterpret_cast<BGSImpactDataSet *>(static_cast<size_t>(itemp));
      break;
    }
    case 'S4OM':
      BGSModelMaterialSwap::LoadModelMaterialSwapChunk(p1stPersonModel,
                                                       apFile);
      break;
    case 'SDOM': {
      unsigned int uitempint = 0;
      apFile->GetChunkData(&uitempint, 4);
      static_cast<BGSModelMaterialSwap *>(this)->pSwapForm =
          reinterpret_cast<BGSMaterialSwap *>(static_cast<size_t>(uitempint));
      break;
    }
    case 'ETBO':
    case 'LMBO':
    case 'TLBO': {
      BGSMod::Template::Items *pItems = GetObjectTemplate();
      if (pItems)
        pItems->Load(apFile);
      break;
    }
    case 'TDRC':
      WeaponData.LoadCriticalData(apFile);
      break;
    case 'DDOM':
    case 'DSOM':
    case 'LDOM':
    case 'TDOM':
      TESModel::LoadModelChunk(this, apFile);
      break;
    case 'T4OM':
      TESModel::LoadModelChildDataChunk(p1stPersonModel, apFile);
      break;
    case 'TMAB': {
      unsigned int itemp = 0;
      apFile->GetChunkData(&itemp, 4);
      pAltBlockMaterialType =
          reinterpret_cast<BGSMaterialType *>(static_cast<size_t>(itemp));
      break;
    }
    case 'ZISK':
      BGSKeywordForm::Load(apFile);
      break;
    case 'TMAE': {
      unsigned short stempval = 0;
      apFile->GetChunkData(&stempval, 2);
      iAmountofEnchantment = stempval;
      break;
    }
    }
    if (!apFile->NextChunk())
      break;
  }
  if (WeaponData.eType < -1 || WeaponData.eType > 11)
    WeaponData.eType = 0;
  return true;
}
