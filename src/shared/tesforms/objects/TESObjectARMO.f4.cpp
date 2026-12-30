// Functions of shared/tesforms/objects/TESObjectARMO in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSExtraData.h"
#include "TESForm.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "shared/BSDataBufferHeapAllocator.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSMessageIcon.h"
#include "types/TESDescription.h"
#include "types/TESFullName.h"
#include "types/TESTexture.h"
#include "types/TESObjectARMA.h"
#include "types/TESRace.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSMaterialType.h"
#include "types/BGSInstanceNamingRules.h"
#include "types/DestructibleObjectData.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/BGSMaterialSwap.h"
#include "types/TESIcon.h"
#include "types/BGSInstanceNamingRulesForm.h"

// @f4 0x140331c80  shared/tesforms/objects/TESObjectARMO.cpp:199
namespace ns_TESObjectARMO_Load {
class BGSAttachParentArray;
class BGSModelMaterialSwap;
class TESFile;
class TESForm;
class TESModel;
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

class MemoryManager {
public:
  struct AutoScrapBuffer {
    char *pPtr;
    AutoScrapBuffer(unsigned __int64, unsigned __int64);
    ~AutoScrapBuffer();
  };
};

class TESFile {
public:
  char fileState[0x2b0];
  unsigned short formVersion;
  char chunkHeader[6];
  unsigned uiChunkSize;
};
extern int TESFile_GetTESForm(TESFile *self);
extern void TESForm_LoadForm(TESForm *self, class TESFile *apFile);
extern void TESForm_SetInitialized(TESForm *self, bool abInit);
extern int TESFile_GetTESChunk(TESFile *self);
extern bool TESFile_GetChunkData_char(TESFile *self, char *apData);
extern bool TESFile_NextChunk(TESFile *self);
extern void BGSMessageIcon_SetMessageIconTextureName(BGSMessageIcon *self, char const *apTexture);
extern void TESTexture_SetTextureName(TESTexture *self, char const *apTextureName);
extern void BGSTypedFormValuePair_Load(void *arpPairs, class TESFile *apFile);
extern bool TESFile_GetChunkData_uint(TESFile *self, void *apData, unsigned int auiMaxSize);
extern void TESForm_LoadVMData(TESForm const *self, class TESFile *apFile);
extern void TESDescription_LoadDescriptionData(class TESDescription *apDesc, class TESFile *apFile);
extern void BGSModelMaterialSwap_LoadColorRemappingIndexChunk(class BGSModelMaterialSwap *apModel,
                          class TESFile *apFile);
extern void BGSMod_Template_Items_Load(void *self, class TESFile *apFile);
extern void BGSAttachParentArray_Load_TESFile(BGSAttachParentArray *self, class TESFile *apFile,
                          class TESForm *apOwner);
extern void TESObjectARMO_InstanceData_Load(void *self, class TESFile *apFile);
extern void TESFullName_LoadFullNameChunk(class TESFullName *apFullName, class TESFile *apFile);
extern unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase *self, void *arFunctor,
                                  unsigned int auiAllocSize,
                                  unsigned int auiElemSize);
extern void BGSModelMaterialSwap_LoadModelMaterialSwapChunk(class BGSModelMaterialSwap *apModel,
                          class TESFile *apFile);
extern void TESForm_LoadSoundTagComponent(TESForm *self, class TESFile *apFile);
extern void TESModel_LoadModelChildDataChunk(class TESModel *apModel, class TESFile *apFile);
extern void BGSKeywordForm_Load(BGSKeywordForm *self, class TESFile *apFile);
extern void BGSDestructibleObjectForm_LoadChunk(class BGSDestructibleObjectForm *apDestruct,
                          class TESFile *apFile);
class TESForm {
public:
  virtual ~TESForm();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void InitializeData();
  virtual void ClearData();
  virtual void Load();
  virtual void LoadPartial();
  virtual void LoadEdit();
  virtual void CreateDuplicateForm();
  virtual void AddChange();
  virtual void RemoveChange();
  virtual void FindInFileFast();
  virtual void CheckSaveGame();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void InitLoadGame();
  virtual void FinishLoadGame();
  virtual void Revert();
  virtual void InitItemImpl();
  virtual void GetRevertFile();
  virtual void GetDescriptionOwnerFile();
  virtual void GetSavedFormType();
  virtual void GetFormDetailedString();
  virtual void GetKnown();
  virtual void GetRandomAnim();
  virtual void GetPlayable();
  virtual void IsHeadingMarker();
  virtual void IsHeadtrackMarker();
  virtual void GetDangerous();
  virtual void QHasCurrents();
  virtual void GetObstacle();
  virtual void QIsLODLandObject();
  virtual void GetOnLocalMap();
  virtual void GetMustUpdate();
  virtual void SetOnLocalMap();
  virtual void GetIgnoredBySandbox();
  virtual void SetDelete();
  virtual void SetAltered();
  virtual void SaveObjectBound();
  virtual void LoadBoundObjectData(TESFile *);
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform(TESFile *);
  virtual void IsBoundObject();
  virtual void IsObject();
  virtual void IsMagicItem();
  virtual void IsWater();
  virtual void Reserved50();
  virtual void Reserved51();
  virtual void GetRefCount();
  virtual void GetTextForParsedSubTag();
  virtual void Copy();
  virtual void BelongsInGroup();
  virtual void CreateGroupData();
  virtual void GetFormEditorIDLength();
  virtual void GetFormEditorID();
  virtual bool SetFormEditorID(const char *);
  virtual void IsParentForm();
  virtual void IsParentFormTree();
  virtual void IsFormTypeChild();
  virtual void LoopingActivate();
  virtual void Activate();
  virtual void SetFormID();
  virtual void GetObjectTypeName();
  virtual void QAvailableInGame();
  virtual void *GetObjectTemplate();
  char formData[0x18];
};

class EnchantmentItem;
class TESBoundObject : public TESForm {
  char boundState[0x68 - 0x20];
};
class TESRaceForm {
public:
  void *methods;
  TESRace *pRace;
};
class TESEnchantableForm {
public:
  void *methods;
  EnchantmentItem *pFormEnchanting;
  unsigned short castingType, usEnchantmentAmount;
};
class TESModel {
public:
  void *methods;
  char state[40];
  void SetModel(const char *path) {
    typedef void (*Fn)(TESModel *, const char *);
    static_cast<Fn *>(methods)[8](this, path);
  }
};
class BGSModelMaterialSwap : public TESModel {
public:
  BGSMaterialSwap* pSwapForm;
  float fColorRemappingIndex;
};
class TESBipedModelForm {
public:
  void *methods;
  BGSModelMaterialSwap worldModel[2];
  TESIcon inventoryIcon[2];
  BGSMessageIcon messageIcon[2];
  TESModel ConstraintTemplate;
};
class BGSEquipType {
public:
  void *methods;
  BGSEquipSlot *pEquipSlot;
  void SetEquipSlot(BGSEquipSlot *slot) {
    typedef void (*Fn)(BGSEquipType *, BGSEquipSlot *);
    static_cast<Fn *>(methods)[8](this, slot);
  }
};
class BGSBipedObjectForm {
public:
  void *methods;
  unsigned slotMask, flags;
};
class BGSBlockBashData {
public:
  void *methods;
  BGSImpactDataSet *pImpactDataSet;
  BGSMaterialType *pMaterialType;
};
class BGSAttachParentArray {
public:
  char state[24];
};
struct ArrayAllocation {
  const void *methods;
  BSTArrayHeapAllocator *allocator;
};
extern const void *const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *const BSTArrayBase_IAllocatorFunctor_vftable[];
template <class T> struct BSTArray : public BSTArrayHeapAllocator {
  BSTArrayBase base;
};
class TESObjectARMO : public TESBoundObject {
public:
  TESFullName fullName;
  TESRaceForm raceForm;
  TESEnchantableForm enchantable;
  BGSDestructibleObjectForm destructible;
  BGSPickupPutdownSounds pickupPutdownSounds;
  TESBipedModelForm bipedModel;
  BGSEquipType equipType;
  BGSBipedObjectForm bipedObject;
  BGSBlockBashData blockBashData;
  BGSKeywordForm keywords;
  TESDescription description;
  BGSInstanceNamingRulesForm instanceNamingRules;

  struct InstanceData {
    char instanceState[0x30];
    void *pDamageTypesA;
    void *pActorValuesA;
    float fWeight, fColorRemappingIndex;
    unsigned uiValue, uiHealth, eStaggerRating;
    unsigned short usRating, usIndex;
  } data;
  struct ArmorAddon {
    unsigned short usIndex;
    TESObjectARMA *pArmorAddon;
  };
  BSTArray<ArmorAddon> ModelArray;
  TESObjectARMO *pTemplate;
  BGSAttachParentArray AttachParents;
  virtual bool Load(TESFile *);
};
// src: PC_PDB_2019 0x140331c80
bool TESObjectARMO::Load(TESFile *apFile) {
  unsigned char form = static_cast<unsigned char>(TESFile_GetTESForm(apFile));
  unsigned short usindex = 0;
  if (form != 29)
    return false;
  BSTArray<ArmorAddon> &models = ModelArray;
  if (models.data)
    models.base.size = 0;
  TESForm_LoadForm(this, apFile);
  TESForm_SetInitialized(this, false);
  while (int chunk = TESFile_GetTESChunk(apFile)) {
    switch (chunk) {
    case 'DIDE': {
      MemoryContext editorContext(0x62);
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_uint(apFile, buffer, apFile->uiChunkSize);
      SetFormEditorID(buffer);
      break;
    }
    case 'DNBO':
      LoadBoundObjectData(apFile);
      break;
    case 'DAMV':
      TESForm_LoadVMData(this, apFile);
      break;
    case 'LMBO':
    case 'ETBO':
    case 'TLBO':
      if (void *items = GetObjectTemplate())
        BGSMod_Template_Items_Load(items, apFile);
      break;
    case 'PCTS':
      TESForm_LoadSoundTagComponent(this, apFile);
      break;
    case 'NRTP':
      LoadPreviewTransform(apFile);
      break;
    case 'LLUF':
      TESFullName_LoadFullNameChunk(&fullName, apFile);
      break;
    case '2OCI': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_char(apFile, buffer);
      TESTexture_SetTextureName(&bipedModel.inventoryIcon[1], buffer);
      break;
    }
    case 'NOCI': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_char(apFile, buffer);
      TESTexture_SetTextureName(&bipedModel.inventoryIcon[0], buffer);
      break;
    }
    case '2CIM': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_char(apFile, buffer);
      BGSMessageIcon_SetMessageIconTextureName(&bipedModel.messageIcon[1], buffer);
      break;
    }
    case 'OCIM': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_char(apFile, buffer);
      BGSMessageIcon_SetMessageIconTextureName(&bipedModel.messageIcon[0], buffer);
      break;
    }
    case '2DOM': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_char(apFile, buffer);
      bipedModel.worldModel[0].SetModel(buffer);
      break;
    }
    case '4DOM': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_char(apFile, buffer);
      bipedModel.worldModel[1].SetModel(buffer);
      break;
    }
    case 'TCMB': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_char(apFile, buffer);
      bipedModel.ConstraintTemplate.SetModel(buffer);
      break;
    }
    case 'C2OM':
      BGSModelMaterialSwap_LoadColorRemappingIndexChunk(&bipedModel.worldModel[0], apFile);
      break;
    case 'S2OM':
      BGSModelMaterialSwap_LoadModelMaterialSwapChunk(&bipedModel.worldModel[0], apFile);
      break;
    case 'T2OM':
      TESModel_LoadModelChildDataChunk(&bipedModel.worldModel[0], apFile);
      break;
    case 'C4OM':
      BGSModelMaterialSwap_LoadColorRemappingIndexChunk(&bipedModel.worldModel[1], apFile);
      break;
    case 'S4OM':
      BGSModelMaterialSwap_LoadModelMaterialSwapChunk(&bipedModel.worldModel[1], apFile);
      break;
    case 'T4OM':
      TESModel_LoadModelChildDataChunk(&bipedModel.worldModel[1], apFile);
      break;
    case 'DRNI': {
      unsigned id = 0;
      TESFile_GetChunkData_uint(apFile, &id, 4);
      instanceNamingRules.pInstanceNamingRules =
          reinterpret_cast<BGSInstanceNamingRules *>(static_cast<size_t>(id));
      break;
    }
    case 'MANZ': {
      unsigned uiputdownTemp = 0;
      TESFile_GetChunkData_uint(apFile, &uiputdownTemp, 4);
      pickupPutdownSounds.pPutdownSound =
          reinterpret_cast<BGSSoundDescriptorForm *>(
              static_cast<size_t>(uiputdownTemp));
      break;
    }
    case 'MANY': {
      unsigned uipickupTemp = 0;
      TESFile_GetChunkData_uint(apFile, &uipickupTemp, 4);
      pickupPutdownSounds.pPickupSound =
          reinterpret_cast<BGSSoundDescriptorForm *>(
              static_cast<size_t>(uipickupTemp));
      break;
    }
    case 'MANR': {
      unsigned id = 0;
      TESFile_GetChunkData_uint(apFile, &id, 4);
      raceForm.pRace = reinterpret_cast<TESRace *>(static_cast<size_t>(id));
      break;
    }
    case 'MANT': {
      unsigned id = 0;
      TESFile_GetChunkData_uint(apFile, &id, 4);
      pTemplate = reinterpret_cast<TESObjectARMO *>(static_cast<size_t>(id));
      break;
    }
    case 'MTIE': {
      unsigned id = 0;
      TESFile_GetChunkData_uint(apFile, &id, 4);
      enchantable.pFormEnchanting =
          reinterpret_cast<EnchantmentItem *>(static_cast<size_t>(id));
      break;
    }
    case 'SDIB': {
      unsigned id = 0;
      TESFile_GetChunkData_uint(apFile, &id, 4);
      blockBashData.pImpactDataSet =
          reinterpret_cast<BGSImpactDataSet *>(static_cast<size_t>(id));
      break;
    }
    case 'TMAB': {
      unsigned id = 0;
      TESFile_GetChunkData_uint(apFile, &id, 4);
      blockBashData.pMaterialType =
          reinterpret_cast<BGSMaterialType *>(static_cast<size_t>(id));
      break;
    }

    case 'MANP':
    case 'DGPA':
    case 'MANG':
    case 'RPPA':
      BGSAttachParentArray_Load_TESFile(&AttachParents, apFile, this);
      break;
    case 'ATAD': {
      struct OldData {
        unsigned value;
        float weight;
        unsigned health;
      } olddata;
      olddata.value = 0;
      olddata.weight = 0;
      olddata.health = 0;
      TESFile_GetChunkData_uint(apFile, &olddata, sizeof(olddata));
      data.fWeight = olddata.weight;
      data.uiValue = olddata.value;
      data.uiHealth = olddata.health;
      break;
    }
    case 'AMAD':
      BGSTypedFormValuePair_Load(&data.pDamageTypesA, apFile);
      break;
    case 'GMVA':
      BGSTypedFormValuePair_Load(&data.pActorValuesA, apFile);
      break;
    case 'CMAD':
    case 'DTSD':
    case 'TSED':
      BGSDestructibleObjectForm_LoadChunk(&destructible, apFile);
      break;
    case 'CSED':
      TESDescription_LoadDescriptionData(&description, apFile);
      break;
    case 'LDOM': {
      unsigned id;
      TESFile_GetChunkData_uint(apFile, &id, 4);
      ArmorAddon addon;
      addon.usIndex = usindex;
      addon.pArmorAddon =
          reinterpret_cast<TESObjectARMA *>(static_cast<size_t>(id));
      unsigned oldCapacity = models.capacity;
      ArrayAllocation f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, &models};
      unsigned index =
          BSTArrayBase_AddUninitialized(&models.base, &f, oldCapacity, sizeof(ArmorAddon));
      f.methods = BSTArrayBase_IAllocatorFunctor_vftable;
      new (static_cast<ArmorAddon *>(models.data) + index) ArmorAddon(addon);
      break;
    }
    case 'MANF':
      TESObjectARMO_InstanceData_Load(&data, apFile);
      if (apFile->formVersion < 68)
        data.usRating = static_cast<unsigned short>(data.usRating * 0.01f);
      break;
    case 'PYTE': {
      unsigned id = 0;
      TESFile_GetChunkData_uint(apFile, &id, 4);
      equipType.SetEquipSlot(
          reinterpret_cast<BGSEquipSlot *>(static_cast<size_t>(id)));
      break;
    }
    case '2DOB':
    case 'TDMB':
      TESFile_GetChunkData_uint(apFile, &bipedObject.slotMask, 4);
      break;
    case 'TMAE': {
      unsigned short stempval = 0;
      TESFile_GetChunkData_uint(apFile, &stempval, 2);
      enchantable.usEnchantmentAmount = stempval;
      break;
    }
    case 'XDNI':
      TESFile_GetChunkData_uint(apFile, &usindex, 2);
      break;
    case 'ZISK':
      BGSKeywordForm_Load(&keywords, apFile);
      break;
    }
    if (!TESFile_NextChunk(apFile))
      break;
  }
  return true;
}
}   // namespace ns_TESObjectARMO_Load

// @f4 0x1403343d0  shared/extradata/BGSObjectInstanceExtra.h:200
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_cf880af0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <int N, class Allocator> class BSTDataBuffer {
  struct Header {
    unsigned bytes : 24;
    unsigned kind : 8;
  };

public:
  char *pBuffer;
  unsigned uiSize;
  template <class T> __forceinline void find(unsigned kind, const T *&data, unsigned &count) const {
    if (pBuffer) {
      const Header *entry = reinterpret_cast<const Header *>(pBuffer + uiSize);
      if (entry) {
        unsigned offset = 0;
        for (unsigned i = 0; i < N; ++i, ++entry) {
          if (entry->kind == kind) {
            data = reinterpret_cast<const T *>(pBuffer + offset);
            count = entry->bytes / sizeof(T);
            return;
          }
          if (entry->kind == 255)
            break;
          offset += entry->bytes;
        }
      }
    }
    data = 0;
    count = 0;
  }
};

namespace BGSMod {
namespace Property {
enum Operation { Set, Multiply, Add, All };
struct Mod {
  unsigned __int64 Data;
  unsigned uiTarget : 11;
  unsigned eOp : 2;
  unsigned eType : 3;
  short sStep;
};
} // namespace Property
class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
public:
  __forceinline const Property::Mod *PropertyMods(unsigned &arCount) const {
    const Property::Mod *data;
    find(1, data, arCount);
    return data;
  }
  template <class Visitor> __forceinline int ForEachPropertyMod(const Visitor &visitor) const {
    unsigned count;
    const Property::Mod *mods = PropertyMods(count);
    int result = 1;
    for (unsigned j = 0; result == 1 && j < count; ++j)
      result = visitor(mods[j]);
    return result;
  }
};
namespace Template {
class Item {
public:
  char fullName[16];
  Container properties;
};
} // namespace Template
namespace Attachment {
class Mod : public TESForm {
public:
  char nameDescriptionAndModel[104];
  Container properties;
  char attachmentsAndKeywords[42];
  unsigned char cTargetFormType, cMaxRank, cLvlsPerTierScaledOffset;
  char cPriority;
  __forceinline bool isCollection() const { return ((iFormFlags >> 7) & 1) != 0; }
};
} // namespace Attachment
} // namespace BGSMod

class BGSObjectInstanceExtra : public BSExtraData {
public:
  const BSTDataBuffer<1, BSDataBufferHeapAllocator> *pValues;
  unsigned short usItemIndex;
  template <class Callback> void ForEachModIndexData(const Callback &callback) const;
  template <class Visitor> void ForEachMod(const Visitor &visitor) const;
  template <class Visitor>
  void ForEachAttachmentIndexAndRank(const Visitor &visitor, bool abIgnoreCollections) const;
  template <class Visitor>
  void ForEachObjectModPropertyModAndRank(const Visitor &arFunctor, const TESBoundObject *apObject,
                                          bool abInOpOrder) const;
};

namespace BGSMod {
struct ObjectIndexData {
  unsigned uiObjectID;
  unsigned char ucIndex, ucRank, bDisabled;
};
} // namespace BGSMod
class PriorityArray : public BSTArray<char, BSScrapArrayAllocator> {
public:
  void reserve(unsigned count) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    InitialReserve(functor, count, sizeof(char));
  }
  void addZero() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    unsigned i = AddUninitialized(functor, capacity, sizeof(char));
    new (static_cast<char *>(data) + i) char();
  }
  PriorityArray() {
    reserve(32);
    addZero();
  }
  __forceinline ~PriorityArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
struct ModPriorityCollector {
  PriorityArray &priorities;
};
struct PriorityVisit {
  const bool &ignoreCollections;
  const ModPriorityCollector &collector;
};
struct IndexVisit {
  const PriorityVisit &visit;
};

// These calls pass the instance or item as the first argument and return an item pointer.
extern const BGSMod::Template::Item *BGSObjectInstanceExtra_GetItem(const BGSObjectInstanceExtra *, const TESBoundObject &);
extern const BGSMod::Template::Item *BGSMod_Template_Item_GetParentItem(const BGSMod::Template::Item *);
extern BGSMod::Attachment::Mod *BGSObjectInstanceExtra_GetModFromID(unsigned);
// The callback argument points to a capture that refers to the priority visitor.
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_aed367fd(const BGSObjectInstanceExtra *, const IndexVisit &);
struct PropertyVisitor;
// The property callback receives the captured filter, operation flags, object, mod and rank by reference.
extern int BGSMod_Container_ForEachPropertyMod_lambda_f58185c5(const BGSMod::Container *, const PropertyVisitor &);

class TESObjectARMO {
public:
  struct InstanceData;
};
struct ArmorPropertyVisitor {
  TESObjectARMO::InstanceData *&instance;
  const TESBoundObject *&object;
  typedef void (*Apply)(TESObjectARMO::InstanceData &, const BGSMod::Property::Mod &, const TESBoundObject *,
                        unsigned char);
  struct Definition {
    Apply pSetFunc;
    const void *pGetFunc;
    const char *pName;
    const void *pDisplayName;
    const void *pDisplayScale;
    bool bHigherIsBad;
  };
  void operator()(const BGSMod::Property::Mod &property, const BGSMod::Attachment::Mod *mod,
                  unsigned char rank) const;
};
extern const ArmorPropertyVisitor::Definition BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[];
__forceinline void ArmorPropertyVisitor::operator()(const BGSMod::Property::Mod &property,
                                                    const BGSMod::Attachment::Mod *mod,
                                                    unsigned char rank) const {
  if (mod && mod->cTargetFormType && mod->cTargetFormType != 29)
    return;
  unsigned target = property.uiTarget;
  if (target < 14) {
    Apply apply = BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[target].pSetFunc;
    if (apply)
      apply(*instance, property, object, rank);
  }
}

using namespace BGSMod;
struct PropertyVisitor {
  Property::Operation &efilter;
  bool &bfoundmul;
  bool &bfoundadd;
  const ArmorPropertyVisitor &arFunctor;
  Attachment::Mod *&pcurrentmod;
  unsigned char &ccurrentrank;
  PropertyVisitor(Property::Operation &filter, bool &add, bool &mul, const ArmorPropertyVisitor &apply,
                  Attachment::Mod *&mod, unsigned char &rank)
      : efilter(filter), bfoundmul(mul), bfoundadd(add), arFunctor(apply), pcurrentmod(mod),
        ccurrentrank(rank) {}
  __forceinline int operator()(const Property::Mod &prop) const {
    if (efilter != Property::All) {
      if (prop.eOp == Property::Multiply)
        bfoundmul = true;
      else if (prop.eOp == Property::Add)
        bfoundadd = true;
    }
    if (efilter == Property::All || prop.eOp == efilter)
      arFunctor(prop, pcurrentmod, ccurrentrank);
    return 1;
  }
};
struct RankedModVisitor {
  const bool &abInOpOrder;
  const char &cpri;
  Attachment::Mod *&pcurrentmod;
  unsigned char &ccurrentrank;
  const PropertyVisitor &propvisitor;
  RankedModVisitor(const bool &ordered, const char &priority, Attachment::Mod *&mod, unsigned char &rank,
                   PropertyVisitor &properties)
      : abInOpOrder(ordered), cpri(priority), pcurrentmod(mod), ccurrentrank(rank), propvisitor(properties) {}
  __forceinline int operator()(Attachment::Mod &mod, unsigned char rank) const {
    if (!abInOpOrder || mod.cPriority == cpri) {
      pcurrentmod = &mod;
      ccurrentrank = rank;
      BGSMod_Container_ForEachPropertyMod_lambda_f58185c5(&mod.properties, propvisitor);
      pcurrentmod = 0;
      ccurrentrank = 1;
    }
    return 1;
  }
};

struct ModIndexVisitor {
  const bool &ignoreCollections;
  const RankedModVisitor &visitor;
  __forceinline int operator()(Attachment::Mod &mod, const ObjectIndexData &entry) const {
    if (!entry.bDisabled && (!ignoreCollections || !mod.isCollection()))
      return visitor(mod, entry.ucRank);
    return 1;
  }
};
template <class Callback>
__forceinline void BGSObjectInstanceExtra::ForEachModIndexData(const Callback &callback) const {
  if (pValues) {
    unsigned count;
    const ObjectIndexData *entries;
    pValues->find(0, entries, count);
    for (unsigned j = 0; j < count; ++j) {
      const ObjectIndexData &entry = entries[j];
      if (!callback(entry))
        break;
    }
  }
}
template <class Visitor> struct ModLookupVisitor {
  const Visitor &visitor;
  __forceinline int operator()(const ObjectIndexData &entry) const {
    Attachment::Mod *mod = BGSObjectInstanceExtra_GetModFromID(entry.uiObjectID);
    if (mod)
      return visitor(*mod, entry);
    return 1;
  }
};
template <class Visitor> __forceinline void BGSObjectInstanceExtra::ForEachMod(const Visitor &visitor) const {
  ModLookupVisitor<Visitor> findMod = {visitor};
  ForEachModIndexData(findMod);
}
template <class Visitor>
__forceinline void BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank(const Visitor &visitor,
                                                                         bool abIgnoreCollections) const {
  ModIndexVisitor callback = {abIgnoreCollections, visitor};
  ForEachMod(callback);
}

// The named visitor represents the caller's anonymous type. Its two captures supply the instance and base
// object. src: PC_PDB_2019 0x1403343d0
template <>
void BGSObjectInstanceExtra::ForEachObjectModPropertyModAndRank<ArmorPropertyVisitor>(
    const ArmorPropertyVisitor &arFunctor, const TESBoundObject *apObject, bool abInOpOrder) const {
  if (!pValues && usItemIndex == 0xffff)
    return;
  Attachment::Mod *pcurrentmod = 0;
  unsigned char ccurrentrank = 1;
  Property::Operation efilter = abInOpOrder ? Property::Set : Property::All;
  bool bfoundmul = false, bfoundadd = false;
  PropertyVisitor propvisitor(efilter, bfoundadd, bfoundmul, arFunctor, pcurrentmod, ccurrentrank);
  PriorityArray priorityA;
  if (abInOpOrder) {
    const bool ignoreCollections = true;
    ModPriorityCollector collector = {priorityA};
    PriorityVisit visit = {ignoreCollections, collector};
    IndexVisit indexVisit = {visit};
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_aed367fd(this, indexVisit);
  }
  for (unsigned i = 0; i < priorityA.size;) {
    char cpri = static_cast<const char *>(priorityA.data)[i++];
    efilter = abInOpOrder ? Property::Set : Property::All;
    for (unsigned pass = 0; pass < 3;) {
      if (apObject && cpri == 0) {
        for (const Template::Item *item = BGSObjectInstanceExtra_GetItem(this, *apObject); item; item = BGSMod_Template_Item_GetParentItem(item)) {
          item->properties.ForEachPropertyMod(propvisitor);
        }
      }
      RankedModVisitor visit(abInOpOrder, cpri, pcurrentmod, ccurrentrank, propvisitor);
      ForEachAttachmentIndexAndRank(visit, false);
      if (!abInOpOrder)
        break;
      ++pass;
      if (pass == 1 && !bfoundmul)
        ++pass;
      if (pass == 1)
        efilter = Property::Multiply;
      else if (pass == 2) {
        if (!bfoundadd)
          break;
        efilter = Property::Add;
      }
    }
  }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_cf880af0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140334b10  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_ctor {
// The constructor of ConcreteObjectFormFactory<TESObjectARMO, 29, 1, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 29 (0x1d); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectARMO;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESObjectARMO, 29, 1, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_ctor

// @f4 0x140334c90
namespace ns_ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_dtor {
// The destructor of ConcreteFormFactory<TESObjectARMO, 29>: clears the factory slot of form type 29 (0x1d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectARMO;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectARMO, 29>::ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_dtor();
}   // namespace ns_ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_dtor

// @f4 0x140334cf0
namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_dtor {
// The destructor of ConcreteFormFactory<TESObjectARMO, 29>: clears the factory slot of form type 29 (0x1d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectARMO;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESObjectARMO_29_1_1_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESObjectARMO_29_1_1_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectARMO, 29>::ConcreteObjectFormFactory_TESObjectARMO_29_1_1_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_dtor

// @f4 0x1429c5230  shared/tesforms/objects/tesobjectarmobridge.cxx:141
namespace ns_init_fPropModScaleArmofColorRemappingIndex {
// src: PC_PDB_2019 0x1429c5230: fPropModScaleArmofColorRemappingIndex. One definition, two functions: its dynamic initializer 0x1429c5230 and its atexit
// destructor 0x142b64b20.
SettingT<GameSettingCollection> fPropModScaleArmofColorRemappingIndex("fPropModScaleArmofColorRemappingIndex", 1.0f);
}   // namespace ns_init_fPropModScaleArmofColorRemappingIndex

// @f4 0x1429c52a0  shared/tesforms/objects/tesobjectarmobridge.cxx:136
// src: PC_PDB_2019 0x1429c52a0: fPropModScaleArmofWeight. One definition, two functions: its dynamic initializer 0x1429c52a0 and its atexit
// destructor 0x142b64b60.
SettingT<GameSettingCollection> fPropModScaleArmofWeight("fPropModScaleArmofWeight", 1.0f);

// @f4 0x1429c5310  shared/tesforms/objects/tesobjectarmobridge.cxx:138
namespace ns_init_fPropModScaleArmouiHealth {
// src: PC_PDB_2019 0x1429c5310: fPropModScaleArmouiHealth. One definition, two functions: its dynamic initializer 0x1429c5310 and its atexit
// destructor 0x142b64ba0.
SettingT<GameSettingCollection> fPropModScaleArmouiHealth("fPropModScaleArmouiHealth", 1.0f);
}   // namespace ns_init_fPropModScaleArmouiHealth

// @f4 0x1429c5380  shared/tesforms/objects/tesobjectarmobridge.cxx:137
// src: PC_PDB_2019 0x1429c5380: fPropModScaleArmouiValue. One definition, two functions: its dynamic initializer 0x1429c5380 and its atexit
// destructor 0x142b64be0.
SettingT<GameSettingCollection> fPropModScaleArmouiValue("fPropModScaleArmouiValue", 1.0f);

// @f4 0x1429c53f0  shared/tesforms/objects/tesobjectarmobridge.cxx:140
namespace ns_init_fPropModScaleArmousIndex {
// src: PC_PDB_2019 0x1429c53f0: fPropModScaleArmousIndex. One definition, two functions: its dynamic initializer 0x1429c53f0 and its atexit
// destructor 0x142b64c20.
SettingT<GameSettingCollection> fPropModScaleArmousIndex("fPropModScaleArmousIndex", 1.0f);
}   // namespace ns_init_fPropModScaleArmousIndex

// @f4 0x1429c5460  shared/tesforms/objects/tesobjectarmobridge.cxx:139
// src: PC_PDB_2019 0x1429c5460: fPropModScaleArmousRating. One definition, two functions: its dynamic initializer 0x1429c5460 and its atexit
// destructor 0x142b64c60.
SettingT<GameSettingCollection> fPropModScaleArmousRating("fPropModScaleArmousRating", 1.0f);

// @f4 0x1429c5550  shared/tesforms/objects/tesobjectarmobridge.cxx:135
namespace ns_init_sPropModNameArmoEnchantment {
// src: PC_PDB_2019 0x1429c5550: sPropModNameArmoEnchantment. One definition, two functions: its dynamic initializer 0x1429c5550 and its atexit
// destructor 0x142b64cd0.
SettingT<GameSettingCollection> sPropModNameArmoEnchantment("sPropModNameArmoEnchantment", "Enchantment");
}   // namespace ns_init_sPropModNameArmoEnchantment

// @f4 0x1429c55b0  shared/tesforms/objects/tesobjectarmobridge.cxx:141
// src: PC_PDB_2019 0x1429c55b0: sPropModNameArmofColorRemappingIndex. One definition, two functions: its dynamic initializer 0x1429c55b0 and its atexit
// destructor 0x142b64d10.
SettingT<GameSettingCollection> sPropModNameArmofColorRemappingIndex("sPropModNameArmofColorRemappingIndex", "fColorRemappingIndex");

// @f4 0x1429c5610  shared/tesforms/objects/tesobjectarmobridge.cxx:136
namespace ns_init_sPropModNameArmofWeight {
// src: PC_PDB_2019 0x1429c5610: sPropModNameArmofWeight. One definition, two functions: its dynamic initializer 0x1429c5610 and its atexit
// destructor 0x142b64d50.
SettingT<GameSettingCollection> sPropModNameArmofWeight("sPropModNameArmofWeight", "fWeight");
}   // namespace ns_init_sPropModNameArmofWeight

// @f4 0x1429c5670  shared/tesforms/objects/tesobjectarmobridge.cxx:138
// src: PC_PDB_2019 0x1429c5670: sPropModNameArmouiHealth. One definition, two functions: its dynamic initializer 0x1429c5670 and its atexit
// destructor 0x142b64d90.
SettingT<GameSettingCollection> sPropModNameArmouiHealth("sPropModNameArmouiHealth", "uiHealth");

// @f4 0x1429c56d0  shared/tesforms/objects/tesobjectarmobridge.cxx:137
namespace ns_init_sPropModNameArmouiValue {
// src: PC_PDB_2019 0x1429c56d0: sPropModNameArmouiValue. One definition, two functions: its dynamic initializer 0x1429c56d0 and its atexit
// destructor 0x142b64dd0.
SettingT<GameSettingCollection> sPropModNameArmouiValue("sPropModNameArmouiValue", "uiValue");
}   // namespace ns_init_sPropModNameArmouiValue

// @f4 0x1429c5730  shared/tesforms/objects/tesobjectarmobridge.cxx:140
// src: PC_PDB_2019 0x1429c5730: sPropModNameArmousIndex. One definition, two functions: its dynamic initializer 0x1429c5730 and its atexit
// destructor 0x142b64e10.
SettingT<GameSettingCollection> sPropModNameArmousIndex("sPropModNameArmousIndex", "usIndex");

// @f4 0x1429c5790  shared/tesforms/objects/tesobjectarmobridge.cxx:139
namespace ns_init_sPropModNameArmousRating {
// src: PC_PDB_2019 0x1429c5790: sPropModNameArmousRating. One definition, two functions: its dynamic initializer 0x1429c5790 and its atexit
// destructor 0x142b64e50.
SettingT<GameSettingCollection> sPropModNameArmousRating("sPropModNameArmousRating", "usRating");
}   // namespace ns_init_sPropModNameArmousRating

// @f4 0x142b64b20
// src: PC_PDB_2019 0x1429c5230: fPropModScaleArmofColorRemappingIndex. One definition, two functions: its dynamic initializer 0x1429c5230 and its atexit
// destructor 0x142b64b20.
SettingT<GameSettingCollection> fPropModScaleArmofColorRemappingIndex("fPropModScaleArmofColorRemappingIndex", 1.0f);

// @f4 0x142b64b60
namespace ns_atexit_fPropModScaleArmofWeight {
// src: PC_PDB_2019 0x1429c52a0: fPropModScaleArmofWeight. One definition, two functions: its dynamic initializer 0x1429c52a0 and its atexit
// destructor 0x142b64b60.
SettingT<GameSettingCollection> fPropModScaleArmofWeight("fPropModScaleArmofWeight", 1.0f);
}   // namespace ns_atexit_fPropModScaleArmofWeight

// @f4 0x142b64ba0
// src: PC_PDB_2019 0x1429c5310: fPropModScaleArmouiHealth. One definition, two functions: its dynamic initializer 0x1429c5310 and its atexit
// destructor 0x142b64ba0.
SettingT<GameSettingCollection> fPropModScaleArmouiHealth("fPropModScaleArmouiHealth", 1.0f);

// @f4 0x142b64be0
namespace ns_atexit_fPropModScaleArmouiValue {
// src: PC_PDB_2019 0x1429c5380: fPropModScaleArmouiValue. One definition, two functions: its dynamic initializer 0x1429c5380 and its atexit
// destructor 0x142b64be0.
SettingT<GameSettingCollection> fPropModScaleArmouiValue("fPropModScaleArmouiValue", 1.0f);
}   // namespace ns_atexit_fPropModScaleArmouiValue

// @f4 0x142b64c20
// src: PC_PDB_2019 0x1429c53f0: fPropModScaleArmousIndex. One definition, two functions: its dynamic initializer 0x1429c53f0 and its atexit
// destructor 0x142b64c20.
SettingT<GameSettingCollection> fPropModScaleArmousIndex("fPropModScaleArmousIndex", 1.0f);

// @f4 0x142b64c60
namespace ns_atexit_fPropModScaleArmousRating {
// src: PC_PDB_2019 0x1429c5460: fPropModScaleArmousRating. One definition, two functions: its dynamic initializer 0x1429c5460 and its atexit
// destructor 0x142b64c60.
SettingT<GameSettingCollection> fPropModScaleArmousRating("fPropModScaleArmousRating", 1.0f);
}   // namespace ns_atexit_fPropModScaleArmousRating

// @f4 0x142b64ca0
namespace ns_atexit_sArmorFactory {
// Destroys the global ConcreteFormFactory<TESObjectARMO, 29>: clears the factory slot of form type 29 (0x1d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectARMO;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESObjectARMO (form type 29).
extern ConcreteFormFactory<TESObjectARMO, 29> sArmorFactory;

// Destroys the global factory at shutdown.
void atexit_sArmorFactory()
{
    sArmorFactory.ConcreteFormFactory<TESObjectARMO, 29>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sArmorFactory

// @f4 0x142b64cd0
// src: PC_PDB_2019 0x1429c5550: sPropModNameArmoEnchantment. One definition, two functions: its dynamic initializer 0x1429c5550 and its atexit
// destructor 0x142b64cd0.
SettingT<GameSettingCollection> sPropModNameArmoEnchantment("sPropModNameArmoEnchantment", "Enchantment");

// @f4 0x142b64d10
namespace ns_atexit_sPropModNameArmofColorRemappingIndex {
// src: PC_PDB_2019 0x1429c55b0: sPropModNameArmofColorRemappingIndex. One definition, two functions: its dynamic initializer 0x1429c55b0 and its atexit
// destructor 0x142b64d10.
SettingT<GameSettingCollection> sPropModNameArmofColorRemappingIndex("sPropModNameArmofColorRemappingIndex", "fColorRemappingIndex");
}   // namespace ns_atexit_sPropModNameArmofColorRemappingIndex

// @f4 0x142b64d50
// src: PC_PDB_2019 0x1429c5610: sPropModNameArmofWeight. One definition, two functions: its dynamic initializer 0x1429c5610 and its atexit
// destructor 0x142b64d50.
SettingT<GameSettingCollection> sPropModNameArmofWeight("sPropModNameArmofWeight", "fWeight");

// @f4 0x142b64d90
namespace ns_atexit_sPropModNameArmouiHealth {
// src: PC_PDB_2019 0x1429c5670: sPropModNameArmouiHealth. One definition, two functions: its dynamic initializer 0x1429c5670 and its atexit
// destructor 0x142b64d90.
SettingT<GameSettingCollection> sPropModNameArmouiHealth("sPropModNameArmouiHealth", "uiHealth");
}   // namespace ns_atexit_sPropModNameArmouiHealth

// @f4 0x142b64dd0
// src: PC_PDB_2019 0x1429c56d0: sPropModNameArmouiValue. One definition, two functions: its dynamic initializer 0x1429c56d0 and its atexit
// destructor 0x142b64dd0.
SettingT<GameSettingCollection> sPropModNameArmouiValue("sPropModNameArmouiValue", "uiValue");

// @f4 0x142b64e10
namespace ns_atexit_sPropModNameArmousIndex {
// src: PC_PDB_2019 0x1429c5730: sPropModNameArmousIndex. One definition, two functions: its dynamic initializer 0x1429c5730 and its atexit
// destructor 0x142b64e10.
SettingT<GameSettingCollection> sPropModNameArmousIndex("sPropModNameArmousIndex", "usIndex");
}   // namespace ns_atexit_sPropModNameArmousIndex

// @f4 0x142b64e50
// src: PC_PDB_2019 0x1429c5790: sPropModNameArmousRating. One definition, two functions: its dynamic initializer 0x1429c5790 and its atexit
// destructor 0x142b64e50.
SettingT<GameSettingCollection> sPropModNameArmousRating("sPropModNameArmousRating", "usRating");
