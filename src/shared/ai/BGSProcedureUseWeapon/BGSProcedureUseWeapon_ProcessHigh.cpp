#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "Actor.h"
#include "ActorValue.h"
#include "IKeywordFormBase.h"
#include "AIProcess.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "NiPoint3.h"
#include "NiPointer.h"
// Q14: Use the named count in the default DecRef body. Its temporaries share the cleanup flag slot.
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSTSingletonImplicit.h"
#include <intrin.h>
#include <math.h>
#include <stddef.h>
#include "shared/BGSPackageDataList.h"
#include "shared/BGSAimModel.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSPreloadable.h"
#include "shared/BGSLocalizedStringDL.h"
#include "shared/BSTArrayConstIterator.h"
#include "ActorPackage.h"
#include "enums/GUN_STATE.h"
#include "enums/PACKAGE_OBJECT_TYPE.h"

class TESRace;

class BGSAction;
class BGSEquipSlot;
class ExtraDataList;
class TBO_InstanceData;
// src: PC_PDB_2019 TESBoundObject and its embedded components
class NiNPShortPoint3 {
public:
  short x, y, z;
};
namespace BGSMod { namespace Template {
class Item;
class Items : public BaseFormComponent {
public:
  BSTArray<Item *, BSTArrayHeapAllocator> ItemA;
};
}}
class BGSTransform;
class BGSPreviewTransform : public BaseFormComponent {
public:
  BGSTransform *pTransform;
};
class BGSSoundTagComponent : public BaseFormComponent {};
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {
public:
  typedef TBO_InstanceData InstanceData;
  struct BOUND_DATA {
    NiNPShortPoint3 BoundMin, BoundMax;
  } BoundData;
  BGSMod::Template::Items ObjectTemplate;
  BGSPreviewTransform PreviewTransform;
  BGSSoundTagComponent SoundTagComponent;
};
class TESIdleForm;
class TESQuest;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// General form of the smart pointer specialized for ExtraDataList in the shared headers.
// Q14: Check for null inside the reference manager so deletion and decrement share a condition.
template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Release(T *apObject) {
    if (apObject && apObject->DecRef() == 0)
      delete apObject;
  }
};
template <class T, template <class> class RefManager> class BSTSmartPointer {
public:
  ~BSTSmartPointer() { Release(); }
  void Release() { RefManager<T>::Release(pPtr); }
  T *pPtr;
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};

class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData = 0); // Q14: default argument, so EquipObject takes a plain object
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> spInstanceData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT() : BGSObjectInstance(0, 0) {}
  T *GetObject() const { return static_cast<T *>(pObject); }
  typename T::InstanceData *GetInstanceData() const {
    return static_cast<typename T::InstanceData *>(spInstanceData.pPtr);
  }
};

enum WEAPON_TYPE {};
enum STAGGER_MAGNITUDE {};
enum SOUND_LEVEL {};
enum WEAPONHITBEHAVIOR {};
class BGSBlockBashData;
class BGSImpactDataSet;
class BGSKeywordForm;
class BGSMaterialSwap;
class BGSSoundDescriptorForm;
class BGSZoomData;
class EnchantmentItem;
class SpellItem;
class TESAmmo;
class TESLevItem;
// src: PC_PDB_2019 TESObjectWEAP base classes through WeaponData
class BSFixedStringCS {
public:
  BSStringPool::Entry *pData;
};
class TESFullName : public BaseFormComponent {
public:
  BGSLocalizedString strFullName;
};
namespace BSResource { class ID; }
class TESModel : public BaseFormComponent {
public:
  BSFixedString cModel;
  BSResource::ID *pTexturesA;
  BSResource::ID *pMaterialsA;
  unsigned int *pAddonsA;
  unsigned char uiNumTextures, uiNumTexturesSRGB, uiNumAddons, NumMaterials, cFlags;
};
class BGSModelMaterialSwap : public TESModel {
public:
  BGSMaterialSwap *pSwapForm;
  float fColorRemappingIndex;
};
class TESTexture : public BaseFormComponent {
public:
  BSFixedString TextureName;
};
class TESIcon : public TESTexture {};
class TESEnchantableForm : public BaseFormComponent {
public:
  EnchantmentItem *pFormEnchanting;
  unsigned short eCastingType, iAmountofEnchantment;
};
class DestructibleObjectData;
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
  DestructibleObjectData *pData;
};
class BGSEquipType : public BaseFormComponent {
public:
  BGSEquipSlot *pEquipSlot;
};
class BGSMessageIcon : public BaseFormComponent {
public:
  TESIcon Icon;
};
class BGSPickupPutdownSounds : public BaseFormComponent {
public:
  BGSSoundDescriptorForm *pPickupSound;
  BGSSoundDescriptorForm *pPutdownSound;
};
class BGSMaterialType;
class BGSBlockBashData : public BaseFormComponent {
public:
  BGSImpactDataSet *pBlockBashImpactDataSet;
  BGSMaterialType *pAltBlockMaterialType;
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
  BGSKeyword **pKeywordsA;
  unsigned int uiNumKeywords;
};
class TESDescription : public BaseFormComponent {
public:
  unsigned int uiFileOffset, uiChunkOffset;
  BGSLocalizedStringDL DescriptionText;
};
class BGSInstanceNamingRules;
class BGSInstanceNamingRulesForm : public BaseFormComponent {
public:
  BGSInstanceNamingRules *pInstanceNamingRules;
};
class TESObjectWEAP : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap,
                      public TESIcon, public TESEnchantableForm, public BGSDestructibleObjectForm,
                      public BGSEquipType, public BGSPreloadable, public BGSMessageIcon,
                      public BGSPickupPutdownSounds, public BGSBlockBashData, public BGSKeywordForm,
                      public TESDescription, public BGSInstanceNamingRulesForm {
public:
  struct RangedData;
  class InstanceData : public TBO_InstanceData {
  public:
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
    BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *pEnchantments;
    BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator> *pMaterialSwapA;
    BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator> *pDamageTypesA;
    BSTArray<BSTTuple<TESForm *, unsigned int>, BSTArrayHeapAllocator> *pActorValuesA;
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
    bool IsFlagSet(unsigned int auiBit) const { return (uiFlags >> auiBit) & 1; }
  };
  // Q14: IsFlagSet is our name for the flag test the header getters share.
  bool IsFlagSet(const InstanceData *apData, unsigned int auiBit) const {
    return apData ? apData->IsFlagSet(auiBit) : WeaponData.IsFlagSet(auiBit);
  }
  // src: PC_PDB_2019 0x1404de8c0 TESObjectWEAP::QHoldInputToPower
  bool QHoldInputToPower(const InstanceData *apData) const { return IsFlagSet(apData, 11); }
  struct Data : public InstanceData {};
  Data WeaponData;
};
static_assert(offsetof(TESObjectWEAP, WeaponData) == 0x198, "WeaponData");
static_assert(offsetof(TESObjectWEAP, WeaponData.uiFlags) == 0x2a8, "uiFlags");
// src: PC_PDB_2019 0x140663530 TESObjectWEAP::IsVariablePowerWeapon
// @f4-second-body 0x140663530
bool TESObjectWEAP_IsVariablePowerWeapon(const TESObjectWEAP *self, const TESObjectWEAP::InstanceData *apData) {
  return self->WeaponData.eType == 7 || (apData ? apData->fFullPowerSeconds : self->WeaponData.fFullPowerSeconds) > 0.0f;
}

class BGSEquipIndex {
public:
  unsigned int uiIndex;
  bool operator==(BGSEquipIndex aRhs) const { return uiIndex == aRhs.uiIndex; }
};

class EquippedItemData : public NiRefObject {};
class EquippedItem {
public:
  EquippedItem() : Item(0, 0), pEquipSlot(0), spData(0) { EquipIndex.uiIndex = 0xffffffff; }
  BGSObjectInstance Item;
  const BGSEquipSlot *pEquipSlot;
  BGSEquipIndex EquipIndex;
  NiPointer<EquippedItemData> spData;
};
class EquippedWeapon : public EquippedItem {};

class BGSAttackData : public NiRefObject {
public:
  struct AttackData {
    float fDamageMult;
    float fAttackChance;
    void *pAttackSpell;
    unsigned int uiFlags;
    float fAttackAngle;
    float fStrikeAngle;
    int iStaggerOffset;
    void *pAttackType;
    float fKnockdown;
    float fRecoveryTime;
    float fActionPointsMult;
  };
  BSFixedString Event;
  AttackData Data;
  BGSEquipSlot *pWeaponEquipSlot;
  BGSEquipSlot *pRequiredEquipSlot;
};

// The engine's scatter table (bstscattertable.h) and hash map (bsthashmap.h), as in the matched 0x14011b8c0: only the
// members this procedure uses.
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}
template <class K, class V> struct BSTScatterTableDefaultKVStorage {
  const K &QKey() const { return Key; }
  const V &QValue() const { return Value; }
  K Key;
  V Value;
};
template <class K, class V, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<K, V> {
  BSTScatterTableEntry *pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy {
  unsigned int Hash(const K &aKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
    return uiHash;
  }
  bool IsEqual(const K &aLhs, const K &aRhs) const { return aLhs.pData == aRhs.pData; }
};
template <class Entry> class BSTScatterTableHeapAllocator {};
template <class Entry, unsigned int N> class BSTStaticScatterTableAllocator {
public:
  Entry LocalEntriesA[N];
};
template <class K, class V, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int MinSize>
struct BSTScatterTableTraits {
  typedef K KeyType;
  typedef V ValueType;
  typedef BSTScatterTableEntry<K, V, Storage> EntryType;
  typedef HashPolicy HashPolicyType;
  typedef Allocator AllocatorType;
};
template <class Traits> class BSTScatterTableKernel : public Traits, public Traits::HashPolicyType {
public:
  typedef typename Traits::KeyType KeyType;
  typedef typename Traits::ValueType ValueType;
  typedef typename Traits::EntryType EntryType;

  unsigned int HashToIndex(unsigned int auiHash) const { return auiHash & (uiSize - 1); }
  const EntryType *HashToEntry(const EntryType *apTable, unsigned int auiHash) const {
    return apTable + HashToIndex(auiHash);
  }
  static EntryType *GetOccupied(EntryType *apStart, const EntryType *apEnd) {
    bool bFound = false;
    while (!bFound && apStart < apEnd) {
      if (apStart->pNext)
        bFound = true;
      else
        ++apStart;
    }
    return apStart;
  }
  const EntryType *GetAt(const EntryType *apTable, unsigned int auiHash, const KeyType &aKey) const {
    const EntryType *pResult = 0;
    if (apTable) {
      const EntryType *pEntry = HashToEntry(apTable, auiHash);
      if (pEntry && pEntry->pNext) {
        do {
          if (this->IsEqual(pEntry->Key, aKey)) {
            pResult = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pTerminator);
      }
    }
    return pResult;
  }
  unsigned int uiSize;
  unsigned int uiFree;
  unsigned int uiLastFree;
  EntryType *pTerminator;
};
struct VisitReferenceHandle;
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
  typedef typename Traits::KeyType KeyType;
  typedef typename Traits::ValueType ValueType;
  typedef typename Traits::EntryType EntryType;

  struct ConstIterator {
    ConstIterator() : pCurr(0), pEnd(0) {}
    ConstIterator(EntryType *apCurr, const EntryType *apEnd) : pCurr(apCurr), pEnd(apEnd) {}
    ConstIterator(const ConstIterator &arRhs) : pCurr(arRhs.pCurr), pEnd(arRhs.pEnd) {}

    bool operator!=(const ConstIterator &arRhs) const { return pCurr != arRhs.pCurr; }
    bool operator==(const ConstIterator &arRhs) const { return pCurr == arRhs.pCurr; }
    const ConstIterator &operator++() {
      do {
        ++pCurr;
      } while (pCurr < pEnd && !pCurr->pNext);
      return *this;
    }
    EntryType *pCurr;
    const EntryType *pEnd;
  };
  struct Iterator : public ConstIterator {
    Iterator() : ConstIterator() {}
    Iterator(EntryType *apCurr, const EntryType *apEnd) : ConstIterator(apCurr, apEnd) {}
    Iterator(const Iterator &arRhs) : ConstIterator(arRhs) {}

    const Iterator &operator++() {
      ConstIterator::operator++();
      return *this;
    }
  };
  void ForEachImpl(const VisitReferenceHandle &arFunctor) const; // ForEachImpl
  unsigned int SizeImpl() const { return this->uiSize - this->uiFree; }
  Iterator BeginImpl() {
    EntryType *pCurr = 0;
    const EntryType *pEnd = 0;
    if (pTable) {
      pEnd = pTable + this->uiSize;
      pCurr = this->BSTScatterTableKernel<Traits>::GetOccupied(pTable, pEnd);
    }
    return Iterator(pCurr, pEnd);
  }
  Iterator EndImpl() {
    EntryType *pEnd = pTable ? (pTable + this->uiSize) : 0;
    return Iterator(pEnd, pEnd);
  }
  void GetAtImpl(const ConstIterator &aIter, ValueType &aValue) const {
    if (aIter.pCurr)
      aValue = aIter.pCurr->QValue();
  }
  bool GetAtImpl(const KeyType &aKey, ValueType &aValue) const {
    const unsigned int uiHash = this->Hash(aKey);
    const EntryType *pEntry = this->BSTScatterTableKernel<Traits>::GetAt(pTable, uiHash, aKey);
    const bool bFound = (pEntry != 0);
    if (bFound)
      aValue = pEntry->QValue();
    return bFound;
  }
  EntryType *pTable;
};
template <class K, class V>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<
          BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >,
                                8> > {};
template <class K, class V, unsigned int N>
struct BSTStaticScatterTable
    : public BSTScatterTableBase<
          BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                BSTStaticScatterTableAllocator<
                                    BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage>, N>,
                                N> > {};
template <class K, class V, class Table> struct BSTHashMapTraits {
  typedef K KeyType;
  typedef V ValueType;
  typedef Table TableType;
};
template <class Traits> class BSTHashMapBase : public Traits, public Traits::TableType {
public:
  typedef typename Traits::KeyType KeyType;
  typedef typename Traits::ValueType ValueType;
  typedef typename Traits::TableType::Iterator Iterator;
  typedef typename Traits::TableType::ConstIterator ConstIterator;
  unsigned int Size() const { return this->SizeImpl(); }
  template <class F> void ForEach(const F &arFunctor) const { this->ForEachImpl(arFunctor); }
  Iterator Begin() { return this->BeginImpl(); }
  Iterator End() { return this->EndImpl(); }
  void GetAt(const ConstIterator &aIter, ValueType &aValue) const { this->GetAtImpl(aIter, aValue); }
  bool GetAt(const KeyType &aKey, ValueType &aValue) const { return this->GetAtImpl(aKey, aValue); }
};
template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table<K, V> > > {};
template <class K, class V, unsigned int N>
class BSTStaticHashMap : public BSTStaticScatterTable<K, V, N> {
public:
  bool GetAt(const K &aKey, V &aValue) const { return this->GetAtImpl(aKey, aValue); }
};

class BGSAttackDataMap : public NiRefObject {
public:
  typedef BSTHashMap<BSFixedString, NiPointer<BGSAttackData>, BSTDefaultScatterTable> MapType;
  MapType AttackDataMap;
  TESRace *pDefaultDataRace;
};
static_assert(offsetof(BGSAttackDataMap, AttackDataMap.uiSize) == 0x1c, "attack map size");
static_assert(offsetof(BGSAttackDataMap, AttackDataMap.pTable) == 0x38, "attack map table");
// bstarray.h: iterators and the array walk, as in the matched 0x14011b8c0 and the game's kept copy
// BSTArray<BGSInventoryItem>::ForEach 0x1401afab0.
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
template <class T, class Allocator> class BSTArrayWithOps : public BSTArray<T, Allocator> {
public:
  BSTArrayWithOps() {}
  explicit BSTArrayWithOps(unsigned int auiInitialSize) {
    this->InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiInitialSize, sizeof(T));
  }
  ~BSTArrayWithOps() { Clear(true); }
  void DestructItems(unsigned int aiStart, unsigned int aiCount) {
    T *pBuf = static_cast<T *>(this->QBuffer()) + aiStart;
    for (unsigned int i = 0; i < aiCount; ++i)
      (pBuf + i)->~T();
  }
  void Clear(bool abFreeMemory) {
    if (this->QBuffer()) {
      DestructItems(0, this->size);
      if (abFreeMemory)
        this->Deallocate();
      this->size = 0;
    }
  }
  unsigned int QSize() const { return this->size; }
  T &operator[](unsigned int auiIndex) { return static_cast<T *>(this->QBuffer())[auiIndex]; }
  bool QEmpty() const { return this->size == 0; }
  BSTArrayConstIterator<T> begin() const {
    return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T *>(this->QBuffer()));
  }
  BSTArrayConstIterator<T> end() const {
    return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T *>(this->QBuffer()) + this->size);
  }
  template <class Functor> BSContainer::ForEachResult ForEach(Functor &arFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    BSTArrayConstIterator<T> it = begin();
    BSTArrayConstIterator<T> itEnd = end();
    for (; it != itEnd; ++it) {
      eResult = arFunctor(*it);
      if (eResult != BSContainer::kContinue)
        break;
    }
    return eResult;
  }
};
template <class T, class Functor, class Allocator, class U>
unsigned int Find(const BSTArray<T, Allocator> &arArray, const U &arValue, unsigned int aiStartIndex,
                  const Functor &arFunctor) {
  const unsigned int uiSize = arArray.size;
  unsigned int uiFound = 0xffffffff;
  for (unsigned int i = aiStartIndex; i < uiSize && uiFound == 0xffffffff; ++i) {
    if (arFunctor(static_cast<const T *>(arArray.data)[i], arValue))
      uiFound = i;
  }
  return uiFound;
}
namespace InteractionUtils {
struct InteractionCombatData {
  const void *pClipData;
  const void *pAnimData;
  void *pSubgraph;
  BSFixedString Event;
  bool bFlag;
};
}
template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
};
// Q14: Acquire in the initializer so Add receives a single retained copy.
template <> inline NiPointer<BGSAttackData>::NiPointer(const NiPointer &arPtr)
    : m_pObject(Acquire(arPtr.m_pObject)) {}
typedef BSTTuple<NiPointer<BGSAttackData>, float> AttackChance;
template <class T> class BSScrapArray : public BSTArrayWithOps<T, BSScrapArrayAllocator> {
public:
  BSScrapArray() {}
  explicit BSScrapArray(unsigned int auiInitialSize) : BSTArrayWithOps<T, BSScrapArrayAllocator>(auiInitialSize) {}
};
typedef BSScrapArray<AttackChance> PotentialAttackArray;
// BSTArray<BSTTuple<NiPointer<BGSAttackData>,float>,BSScrapArrayAllocator>::Add<NiPointer<BGSAttackData>,float>
extern unsigned int BSTArray_Add_NiPointer_BGSAttackData(PotentialAttackArray *self, NiPointer<BGSAttackData> aP0, float aP1);
// BSTArray<BSTTuple<NiPointer<BGSAttackData>,float>,BSScrapArrayAllocator>::RemoveFast
extern void BSTArray_RemoveFast_BGSAttackData(PotentialAttackArray *self, unsigned int aiIndex, unsigned int aiHowMany);
typedef BSScrapArray<InteractionUtils::InteractionCombatData> AttackAnimationArray;

// BGSAttackData::GetAttackClipData
extern bool BGSAttackData_GetAttackClipData_InteractionUtils(const InteractionUtils::InteractionCombatData &arAttackAnimation, float &arfHitFrameTime,
                          NiPoint3 &arHitFrameTranslation, NiPoint3 &arClipTranslation);

// The ActionInput family, as in the matched sibling 0x140711700.

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float fData;
      unsigned int uiData;
    };
    Data(float afValue) : fData(afValue) {}
    Data(unsigned int auiValue) : uiData(auiValue) {}
  };

protected:
  ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR *apRef, BGSAction *apAction, TESObjectREFR *apTarget,
              Data aData);

public:
  virtual ~ActionInput();
  virtual void *GetActorState() const;
  virtual void *GetActionQueue() const;
  virtual void *GetAnimationSequencer() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  ACTIONPRIORITY ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
  BSFixedString AnimEvent;
  BSFixedString TargetAnimEvent;
  int iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned int uiSequenceIndex;
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR *apRef, BGSAction *apAction, TESObjectREFR *apTarget,
                Data aData)
      : ActionInput(aePriority, apRef, apAction, apTarget, aData), uiFlags(0) {}
  virtual ~BGSActionData() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  unsigned int uiFlags;
};
class TESActionData : public BGSActionData {
public:
  TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR *apRef, BGSAction *apAction, TESObjectREFR *apTarget,
                Data aData)
      : BGSActionData(aePriority, apRef, apAction, apTarget, aData) {}
  virtual void *GetActorState() const;
  virtual void *GetActionQueue() const;
  virtual void *GetAnimationSequencer() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
};

enum DEFAULT_OBJECT; // src: PC_PDB_2019 QDefaultObject's parameter type; the values here are the game's indices
class BGSKeyword : public TESForm {};
class BGSAction : public BGSKeyword {};
class BGSDefaultObjectManager : public TESForm {
public:
  TESForm *QDefaultObject(DEFAULT_OBJECT aeObject) { return objects[aeObject]; }
  BGSAction *QDefaultAction(int aeObject) { return static_cast<BGSAction *>(QDefaultObject(static_cast<DEFAULT_OBJECT>(aeObject))); }
  TESForm *objects[394];
};

class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  void *pStackData;
  static BGSInventoryItem &GetScratchItem();
};
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
  template <class Functor> void ForEach(Functor &arFunctor) const;
  BSTArrayWithOps<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
  float fCachedWeight;
  ObjectRefHandle hOwner;
  mutable BSReadWriteLock RWLock;
};
static_assert(offsetof(BGSInventoryList, DataA) == 0x58, "inventory array");
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self); // BSReadWriteLock::LockForRead
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self); // BSReadWriteLock::UnlockRead
class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { BSReadWriteLock_LockForRead(pLock); }
  ~BSAutoReadLock() {
    if (pLock)
      BSReadWriteLock_UnlockRead(pLock);
  }
  BSReadWriteLock *pLock;
};
class GetObjectbyPackObjTypeFunctor {
public:
  GetObjectbyPackObjTypeFunctor(int aeType) : eType(aeType), pFound(0), iCount(0) {}
  BSContainer::ForEachResult operator()(const BGSInventoryItem &arItem);
  int eType;
  TESBoundObject *pFound;
  int iCount;
};
class TESContainer;
extern TESContainer *TESObjectREFR_HasContainer(const TESObjectREFR *self); // TESObjectREFR::HasContainer
// TESContainer's item walk with the inventory functor (not in the PDB mapping), declared from the call site
struct ContainerItemVisitor {
  BGSInventoryItem *pScratchItem;
  GetObjectbyPackObjTypeFunctor *pFunctor;
};
extern void TESContainer_ForEachContainerObject_lambda_186ccedc(TESContainer *self, ContainerItemVisitor &arVisitor);
template <class Functor> void BGSInventoryList::ForEach(Functor &arFunctor) const {
  BSAutoReadLock lock(&RWLock);
  DataA.ForEach(arFunctor);
}
// TESObjectREFR::ForEachInventoryItem<Functor>(Functor &, bool), as in the kept instance 0x1404204e0: the inventory list,
// or the base object's container when the reference has no list yet.
template <class Functor>
void ForEachInventoryItem(const TESObjectREFR *apThis, Functor &arFunctor, bool abSkipIfOriginalContainer) {
  if (apThis->pInventoryList) {
    apThis->pInventoryList->ForEach(arFunctor);
  } else if (!abSkipIfOriginalContainer) {
    if (TESContainer *pcontainer = TESObjectREFR_HasContainer(apThis)) {
      ContainerItemVisitor visitor = {&BGSInventoryItem::GetScratchItem(), &arFunctor};
      TESContainer_ForEachContainerObject_lambda_186ccedc(pcontainer, visitor);
    }
  }
}

class ActorEquipManager;
// ActorEquipManager::EquipObject
extern bool ActorEquipManager_EquipObject(ActorEquipManager *self, Actor *apActor, const BGSObjectInstance &arObject,
                          unsigned int auiStackID, unsigned int auiNumber, const BGSEquipSlot *apSlot, bool abQueueEquip,
                          bool abForceEquip, bool abPlaySounds, bool abApplyNow, bool abLocked);
// ActorEquipManager::UnequipObject
extern bool ActorEquipManager_UnequipObject(ActorEquipManager *self, Actor *apActor, const BGSObjectInstance &arObject,
                          unsigned int auiNumber, const BGSEquipSlot *apSlot, unsigned int auiStackID,
                          bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                          const BGSEquipSlot *apSlotBeingReplaced);
// ActorEquipManager::UnequipFormType
extern void ActorEquipManager_UnequipFormType(ActorEquipManager *self, Actor &arActor, ENUM_FORM_ID aeFormType, bool abMultiple);
extern ActorEquipManager *BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

// The Actor and TESObjectREFR members that return a class by value keep the member calling convention.
class ActorCalls {
public:
  BGSEquipIndex Actor_GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) const; // GetWeaponEquipIndex
  BGSObjectInstance Actor_GetEquippedItem(BGSEquipIndex aEquipIndex) const;                      // GetEquippedItem
  BGSObjectInstanceT<TESObjectWEAP> Actor_GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;      // GetCurrentWeapon
  BGSEquipIndex TESObjectREFR_GetEquipIndex(const BGSEquipSlot *apEquipSlot) const;                    // GetEquipIndex
};
static inline const ActorCalls *Calls(const Actor *apActor) { return reinterpret_cast<const ActorCalls *>(apActor); }
// Actor virtuals beyond the shared declaration. Slot names follow the calls here.
static inline void DrawWeaponMagicHands(Actor *apActor, bool abDraw) {
  typedef void (*Draw)(Actor *, bool);
  (*reinterpret_cast<Draw **>(apActor))[201](apActor, abDraw);
}
static inline void InitiateGetUpPackage(Actor *apActor) {
  typedef void (*GetUp)(Actor *);
  (*reinterpret_cast<GetUp **>(apActor))[249](apActor);
}

extern bool Actor_IsInSittingSleepingState(Actor *self, bool abIncludeMount);         // Actor::IsInSittingSleepingState
enum ATTACK_STATE_ENUM {};
extern ATTACK_STATE_ENUM Actor_GetAttackState(const Actor *self, BGSEquipIndex aEquipIndex); // Actor::GetAttackState
extern bool Actor_IsInActiveCombat(const Actor *self);                         // Actor::IsInActiveCombat
extern void Actor_SetLookAtTarget_NiPoint3(Actor *self, const NiPoint3 &arPoint, float afAngleTolerance, float afRotationSpeed,
                          float afRotationAcceleration); // Actor::SetLookAtTarget
extern void Actor_ClearLookAtTarget(Actor *self);                  // Actor::ClearLookAtTarget
extern bool Actor_HasObjects(const Actor *self, TESBoundObject *apObj, int aeFormID, int ainumber, unsigned int aId,
                          int &aeMatchId);                       // Actor::HasObjects
extern bool Actor_ChangeGunState(Actor *self, int aeGunState);          // Actor::ChangeGunState
extern bool Actor_CanUseGunState(const Actor *self, int aeGunState);    // Actor::CanUseGunState
extern unsigned int Actor_GetCurrentAmmoCount(const Actor *self, BGSEquipIndex aEquipIndex); // Actor::GetCurrentAmmoCount
extern bool Actor_IsSneaking(const Actor *self);                    // Actor::IsSneaking
extern bool Actor_CanRangedAttack(const Actor *self, BGSEquipIndex aEquipIndex); // Actor::CanRangedAttack
extern bool Actor_IsPathing(const Actor *self);                    // Actor::IsPathing
extern bool Actor_CanMeleeAttack(const Actor *self);                    // Actor::CanMeleeAttack
extern const NiPointer<BGSAttackDataMap> &Actor_GetAttackDataMap(const Actor *self); // Actor::GetAttackDataMap
extern bool Actor_GetAttackArray(const Actor *self, AttackAnimationArray &arAttackAnimationArray); // Actor::GetAttackArray
extern bool Actor_GetBlocking(const Actor *self);                    // Actor::GetBlocking
extern float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR *self, const TESObjectREFR *apRef, bool abDisabled, bool abSameSpace,
                           bool abDiffZHeight); // TESObjectREFR::GetDistanceSqFromReference
// Q14: Pass explicit ObjectRefHandle copies by const reference for SetForcedTarget and SetTarget.
// The shared handle is trivially copyable. Both calls take the address of a copy.
extern void ExtraDataList_SetForcedTarget(ExtraDataList *self, const ObjectRefHandle &ahRef);

extern void AIProcess_SetPickNewIdle(AIProcess *self, bool abNew); // AIProcess::SetPickNewIdle
// AIProcess::SetTarget
extern void AIProcess_SetTarget(AIProcess *self, Actor *apActor, const ObjectRefHandle &ahRef);
extern void AIProcess_SetAlwaysHit(AIProcess *self, bool abAlwaysHit);                     // AIProcess::SetAlwaysHit
extern void AIProcess_SetProcedureHeadTrackTarget(AIProcess *self, Actor *apForActor, TESObjectREFR *apRef); // SetProcedureHeadTrackTarget
extern void AIProcess_ClearProcedureHeadTrackTarget(AIProcess *self, Actor *apForActor, bool abHoldDefault); // ClearProcedureHeadTrackTarget
extern void AIProcess_SetTorchEvalTimer(AIProcess *self, float afTime);                          // AIProcess::SetSleepingTimer
extern void AIProcess_SetDoNoDamage(AIProcess *self, bool abDoNoDamage);                     // AIProcess::SetDoNoDamage
extern void AIProcess_SetPreventCombat(AIProcess *self, bool abPreventCombat);                  // AIProcess::SetPreventCombat
extern bool AIProcess_AimAtTarget(AIProcess *self, Actor *apActor, TESObjectREFR *apTarget, bool abHighArc,
                          float afAngleTolerance, int aeAimLocation); // AIProcess::AimAtTarget
extern void AIProcess_SetDetectAlert(AIProcess *self, bool abFistsDrawn);         // AIProcess::SetFistsDrawn
extern void AIProcess_SetFistsDrawn(AIProcess *self, bool abFistsDrawn);         // AIProcess::SetFistsDrawn
extern bool AIProcess_GetEquippedWeapon(const AIProcess *self, BGSEquipIndex aEquipIndex,
                          EquippedWeapon &arWeapon); // AIProcess::GetEquippedWeapon

extern float CombatFormulas_CalcWeaponPower(const EquippedWeapon &arEquippedWeapon, const Actor &arFiringActor,
                           bool abPreviousPower); // CombatFormulas::CalcWeaponPower
extern int ActorUtils_GetAttackAction_BGSObjectInstanceT(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon); // ActorUtils::GetAttackAction
extern float CombatFormulas_CalcAttackActionPointsDrain(ActorValueOwner *apActor, BGSAttackData *apAttackData,
                           const BGSObjectInstanceT<TESObjectWEAP> &arWeapon); // CalcAttackActionPointsDrain
extern float CombatAIFormulas_CalcAttackChance(Actor *apActor, Actor *apTarget, BGSAttackData *apAttackData); // CalcAttackChance
extern bool RandomBool_float(float afPercentTrue);                                          // RandomBool
extern bool CombatUtilities_IsTargetWithinStrikeAngle(Actor *apAttacker, TESObjectREFR *apTarget, BGSAttackData *apAttackData, float afAngleMult,
                          float *afDelta, bool abStriking); // CombatUtilities::IsTargetWithinStrikeAngle
extern int BSRandom_Int_2(int aMin, int aMax);              // BSRandom::Int
extern float BSRandom_Float(float aMin, float aMax);        // BSRandom::Float
extern float BSRandom_Float0To1();                              // BSRandom::Float0To1

class IPackageData {
public:
  virtual ~IPackageData();
};
class BGSPackageDataBool : public IPackageData {
public:
  unsigned char bUnused : 1;
  bool bData : 1;
};
class BGSPackageDataInt : public IPackageData {
public:
  BSFixedString Name;
  int iData;
};
class BGSPackageDataFloat : public IPackageData {
public:
  BSFixedString Name;
  float fData;
  // Q14: Keep the getter inside GetFloatParam so a missing parameter still selects the default.
  float GetValue() const { return fData; }
};
struct AITargetContext {
  AITargetContext(Actor *apActor, TESQuest *apQuest) : pActor(apActor), pQuest(apQuest) {}
  Actor *pActor;
  TESQuest *pQuest;
};
class IAITarget {
public:
  virtual ~IAITarget();
  virtual void AllocateLocation();
  virtual void GetAsPackageLocation();
  virtual void IsRefAtLocation();
  virtual ObjectRefHandle GetTargetHandle(AITargetContext &arContext) const;
  virtual void GetObjectA();
  virtual void GetAcquireType();
  virtual void IsValidTarget();
  virtual bool HasNextTarget() const;
  virtual void AdvanceTarget();
};
class BGSPackageDataTargetSelector : public IAITarget, public IPackageData {};

class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  virtual void Clone();
  virtual void RecycleChildren();
  virtual void IsInSameSpaceAs();
  virtual void GetRefDistanceSqFrom();
  virtual bool IsRefAt(TESObjectREFR *apRef) const;
};

class BGSProcessContext;
class IVisitProcedures;
enum PROCESS_TYPE {};
class IProcedureTreeExecState {
public:
  virtual ~IProcedureTreeExecState();
};
class BGSProcedureTravelExecState : public IProcedureTreeExecState {
public:
  void Init(const IAIWorldLocation *apDestination);
  void Process(BGSProcessContext &arContext, bool abRideHorse);
};
class BGSProcedureTreeExecStateFactory {
public:
  static IProcedureTreeExecState *Create(const BSFixedString &arType);
  static void DestroySafe(IProcedureTreeExecState *apExecState);
};
struct ExecStateCreator {
  virtual void unk0();
  virtual IProcedureTreeExecState *Create();
};
template <class K, class T, unsigned int N> class BSTFactoryManager {
public:
  T *GetFactory(const K &arName) const { // as in the kept instances 0x140004370 and 0x140011bc0
    T *pfactory = 0;
    Creators.GetAt(arName, pfactory);
    return pfactory;
  }
  void *unk00;
  BSTStaticHashMap<K, T *, N> Creators;
};
typedef BSTFactoryManager<BSFixedString, ExecStateCreator, 256> ExecStateFactoryManager;
static_assert(offsetof(ExecStateFactoryManager, Creators.uiSize) == 0xc, "factory map size");
static_assert(offsetof(ExecStateFactoryManager, Creators.pTable) == 0x1820, "factory map table");
extern ExecStateFactoryManager &BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureTravelExecState;
inline IProcedureTreeExecState *BGSProcedureTreeExecStateFactory::Create(const BSFixedString &arType) {
  IProcedureTreeExecState *pexecState = 0;
  if (ExecStateCreator *pfactory = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().GetFactory(arType))
    pexecState = pfactory->Create();
  return pexecState;
}

class BGSProcedureUseWeaponExecState : public IProcedureTreeExecState {
public:
  void *pEventSink;
  IAIWorldLocation *pLocation;
  IAIWorldLocation *pTargetLocation;
  BGSProcedureTravelExecState *pTravelExecState;
  TESBoundObject *pWeaponObject;
  unsigned int uiWeaponType;
  ObjectRefHandle hAttacker;
  ObjectRefHandle hAttackTarget;
  unsigned int eUseWeaponStatus;
  float fUseItemTimer;
  short sShotsToFire;
  short sShotsFired;
  short sVolleysFired;
  unsigned char ucPowerAttacks;
  unsigned char ucNormalAttacks;
};

class BGSProcessParams {
public:
  Actor &rProcessingActor;
  TESQuest *pQuest;
  BGSPackageDataList &PackageData;
  ActorPackage &rActorPackage;
  IVisitProcedures &rVisitor;
  float fSeconds;
  PROCESS_TYPE eProcessLevel;
  bool bPackageDone;
  bool bEvaluateConditions;
  bool bContinueProcessing;
  bool bProcedureControlsSpeedAtPathEnd;
  bool bLoadIntoFurniture;
};
static_assert(sizeof(BGSProcessParams) == 0x38, "BGSProcessParams");
class BGSProcessContext {
public:
  BGSProcessContext(BGSProcessParams &arParams, IProcedureTreeExecState &arExecState)
      : rParams(arParams), rExecState(arExecState), bNodeDone(false), bNodeSucceeded(false), bSuccessCompletesPackage(false) {}
  void SetNodeFailed();
  void SetNodeSucceeded();
  Actor &QProcessingActor() const { return rParams.rProcessingActor; }
  BGSPackageDataList &QPackageData() const { return rParams.PackageData; }
  float QSeconds() const { return rParams.fSeconds; }
  IProcedureTreeExecState &QExecState() const { return rExecState; }
  bool QNodeDone() const { return bNodeDone; }
  BGSProcessParams &rParams;
  IProcedureTreeExecState &rExecState;
  bool bNodeDone;
  bool bNodeSucceeded;
  bool bSuccessCompletesPackage;
};

// BGSProcedureBase::ParameterArray::GetParam
extern IPackageData *BGSProcedureBase_ParameterArray_GetParam_2(const void *self, unsigned int aiIndex, BGSPackageDataList &aPackageDataList);
// Q14: Keep GetSmartPointer visible to the compiler. HandleEntry is our name.
struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.operator->());
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != nullptr;
}

// The equipped-weapon visitor (0x140712f00, a template instance not in the PDB mapping) and its lambda's captures.
struct EquippedWeaponCheck {
  EquippedWeaponCheck(BGSEquipIndex &arIndex, TESForm *&apItem, Actor *apActor,
                      BGSObjectInstanceT<TESObjectWEAP> &arWeapon, BGSProcedureUseWeaponExecState *apState,
                      bool &abHasAmmo, int &aeType, bool &abNeedsAmmo)
      : pweaponEquipIndex(&arIndex), ppequipppedItem(&apItem), pactor(apActor), pcurrentWeapon(&arWeapon),
        pexecState(apState), pbequippedWeaponMatchesAndHasAmmo(&abHasAmmo), peweapPackObjType(&aeType),
        pbequippedWeaponMatchesAndNeedsAmmo(&abNeedsAmmo) {}
  BGSEquipIndex *pweaponEquipIndex;
  TESForm **ppequipppedItem;
  Actor *pactor;
  BGSObjectInstanceT<TESObjectWEAP> *pcurrentWeapon;
  BGSProcedureUseWeaponExecState *pexecState;
  bool *pbequippedWeaponMatchesAndHasAmmo;
  int *peweapPackObjType;
  bool *pbequippedWeaponMatchesAndNeedsAmmo;
};
struct EquippedWeaponVisitor {
  EquippedWeaponVisitor(const EquippedWeaponCheck &arCheck) : pCheck(&arCheck) {}
  const EquippedWeaponCheck *pCheck;
};
extern void AIProcess_ForEachEquippedItem_lambda_3d582481(AIProcess *self, unsigned char aeFormType, const EquippedWeaponVisitor &arVisitor);

// The reference visitor the game runs over a handle table (0x140713010) and its lambda's captures.
struct NearbyReferenceCheck {
  NearbyReferenceCheck(Actor *apActor, NiPointer<TESObjectREFR> &arTarget, float &arDistance, float &arRadius,
                       bool &arReady, BGSProcedureUseWeaponExecState *apState, AIProcess *&arProc)
      : pactor(apActor), pspattackTarget(&arTarget), pfdistSquaredToTarget(&arDistance), pfhalfCircleRadiusSq(&arRadius),
        pbreadyToFire(&arReady), pexecState(apState), ppproc(&arProc) {}
  Actor *pactor;
  NiPointer<TESObjectREFR> *pspattackTarget;
  float *pfdistSquaredToTarget;
  float *pfhalfCircleRadiusSq;
  bool *pbreadyToFire;
  BGSProcedureUseWeaponExecState *pexecState;
  AIProcess **ppproc;
};
struct VisitReferenceHandle {
  const NearbyReferenceCheck *pCheck;
};
class LoadedReferenceMap {
public:
  void ForEach(const NearbyReferenceCheck &arFunctor) const {
    BSAutoReadLock readLock(&Lock);
    VisitReferenceHandle visitor = {&arFunctor};
    Map.ForEach(visitor);
  }
  mutable BSReadWriteLock Lock;
  BSTHashMap<ObjectRefHandle, ObjectRefHandle, BSTDefaultScatterTable> Map;
};
class BGSLoadedReferenceCollection {
public:
  LoadedReferenceMap ItemsMap;
  LoadedReferenceMap WeaponsMap;
  LoadedReferenceMap AmmoMap;
  LoadedReferenceMap ContainersMap;
  LoadedReferenceMap ActorsMap;
};
static_assert(offsetof(BGSLoadedReferenceCollection, ActorsMap) == 0xe0, "ActorsMap");
extern BGSLoadedReferenceCollection *pLoadedReferenceCollection;

extern float fAIUseWeaponAnimationTimeoutSeconds_uValue_str;
extern float fAIUseWeaponToleranceDegrees_uValue_str;
extern float fAIAimBlockedHalfCircleRadius_uValue_str;
extern float fCombatAngleTolerance_uValue_str;
extern float fCombatAttackStrikeAngleMult_uValue_str;
extern float fTorchEvaluationTimer_uValue_str;
extern float DEG_TO_RAD_BGSProcedureUseWeapon;

class BGSProcedureBase {
public:
  virtual ~BGSProcedureBase();
  virtual void Copy();
  virtual void Compare();
  virtual void Save();
  virtual void Load();
  virtual void InitItem();
  virtual void Validate();
  virtual void ValidateExecState();
  virtual void CreateExecState();
  virtual void InitExecState(BGSProcessContext &arContext) const;
  struct ParameterArray {
    void *pTypes;
  } Parameters;
};
class BGSProcedureUseWeapon : public BGSProcedureBase {
protected:
  bool GetBoolParam(const BGSProcessContext &arContext, unsigned int auiIndex, bool aDefault) const {
    BGSPackageDataBool *pdata = static_cast<BGSPackageDataBool *>(BGSProcedureBase_ParameterArray_GetParam_2(&Parameters, auiIndex, arContext.QPackageData()));
    return pdata ? pdata->bData : aDefault;
  }
  float GetFloatParam(const BGSProcessContext &arContext, unsigned int auiIndex, float aDefault) const {
    BGSPackageDataFloat *pdata = static_cast<BGSPackageDataFloat *>(BGSProcedureBase_ParameterArray_GetParam_2(&Parameters, auiIndex, arContext.QPackageData()));
    return pdata ? pdata->GetValue() : aDefault;
  }
  void ProcessHigh(BGSProcessContext &arContext) const;
};

// Q14: IsBow5 is our name. Widen the signed type before comparing the range.
static inline bool IsBow5(int e) { return e >= 5 && e <= 7; }
static inline Actor *ToActor(TESObjectREFR *apRef) {
  return apRef ? (apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0) : 0;
}
#define AFLAG(p, n) static_cast<bool>((p->Data.uiFlags >> n) & 1)
// src: PC_PDB_2019 0x14070f300
void BGSProcedureUseWeapon::ProcessHigh(BGSProcessContext &arContext) const {
  Actor *actor = &arContext.QProcessingActor();
  AIProcess *pproc = actor->pCurrentProcess;
  if (!pproc)
    return;
  if (Actor_IsInSittingSleepingState(actor, false)) {
    InitiateGetUpPackage(actor);
    return;
  }
  AIProcess_SetPickNewIdle(pproc, false);
  BGSProcedureUseWeaponExecState *pexecState = static_cast<BGSProcedureUseWeaponExecState *>(&arContext.QExecState());
  BGSPackageDataList &data = arContext.QPackageData();
  BGSEquipIndex weaponEquipIndex = Calls(actor)->Actor_GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>());
  ATTACK_STATE_ENUM eattackState = Actor_GetAttackState(actor, weaponEquipIndex);
  if (pexecState->eUseWeaponStatus == 17) {
    if (eattackState == 2 || eattackState == 4 || eattackState == 12) {
      pexecState->eUseWeaponStatus = 18;
      pexecState->fUseItemTimer = fAIUseWeaponAnimationTimeoutSeconds_uValue_str;
    } else if (eattackState == 0 || pexecState->fUseItemTimer <= 0.0f) {
      pexecState->eUseWeaponStatus = 11;
      pexecState->fUseItemTimer = 0.0f;
    }
  } else if (pexecState->eUseWeaponStatus == 18) {
    if (eattackState == 0 || eattackState == 3 || eattackState == 5 || eattackState == 13 || eattackState == 14) {
      pexecState->eUseWeaponStatus = 10;
      pexecState->fUseItemTimer = 0.0f;
    } else if (pexecState->fUseItemTimer <= 0.0f) {
      pexecState->eUseWeaponStatus = 11;
      pexecState->fUseItemTimer = 0.0f;
    }
  }
  if (!pexecState->pWeaponObject && !pexecState->uiWeaponType) {
    InitExecState(arContext);
    if (!pexecState->pWeaponObject && !pexecState->uiWeaponType) {
      arContext.SetNodeFailed();
      return;
    }
  }
  NiPointer<TESObjectREFR> spattackTarget;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(pexecState->hAttackTarget, spattackTarget);
  AITargetContext targContext(actor, arContext.rParams.pQuest);
  if (IAITarget *ptargets = static_cast<BGSPackageDataTargetSelector *>(BGSProcedureBase_ParameterArray_GetParam_2(&Parameters, 2, data))) {
    ObjectRefHandle hupdatedTarget = ptargets->GetTargetHandle(targContext);
    NiPointer<TESObjectREFR> spupdatedTarget;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hupdatedTarget, spupdatedTarget);
    while (!spupdatedTarget && ptargets->HasNextTarget()) {
      ptargets->AdvanceTarget();
      hupdatedTarget = ptargets->GetTargetHandle(targContext);
      BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hupdatedTarget, spupdatedTarget);
    }
    if (spupdatedTarget && spupdatedTarget != spattackTarget) {
      pexecState->hAttackTarget = hupdatedTarget;
      spattackTarget = spupdatedTarget;
    }
  }
  if (!spattackTarget) {
    arContext.SetNodeFailed();
    return;
  }
  AIProcess_SetTarget(pproc, actor, ObjectRefHandle(pexecState->hAttackTarget));
  int eaimLocation = 3;
  if (spattackTarget) {
    bool bforceTarget = static_cast<BGSPackageDataBool *>(BGSProcedureBase_ParameterArray_GetParam_2(&Parameters, 3, data))->bData;
    if (bforceTarget) {
      ExtraDataList_SetForcedTarget(actor->spExtraList.pPtr, ObjectRefHandle(pexecState->hAttackTarget));
      actor->AddChange(0x80000000);
    }
    AIProcess_SetAlwaysHit(pproc, bforceTarget);
  }
  IAIWorldLocation *plocation = pexecState->pLocation;
  if (plocation && !plocation->IsRefAt(actor)) {
    if (!pexecState->pTravelExecState) {
      BGSProcedureTreeExecStateFactory::DestroySafe(pexecState->pTravelExecState);
      pexecState->pTravelExecState =
          static_cast<BGSProcedureTravelExecState *>(BGSProcedureTreeExecStateFactory::Create(BGSTypedItem_TypeName_BGSProcedureTravelExecState));
      pexecState->pTravelExecState->Init(pexecState->pLocation);
    }
    bool barrived = false;
    if (pexecState->pTravelExecState) {
      BGSProcessContext childContext(arContext.rParams, *pexecState->pTravelExecState);
      pexecState->pTravelExecState->Process(childContext, false);
      barrived = childContext.QNodeDone();
    }
    if (!barrived) {
      pexecState->eUseWeaponStatus = 1;
      pexecState->fUseItemTimer = 0.0f;
      return;
    }
  }
  if (spattackTarget && !Actor_IsInActiveCombat(actor)) {
    bool bheadTrack = GetBoolParam(arContext, 4, false);
    // Q14: Put the conversion factor first to keep the two angle loads in order.
    Actor_SetLookAtTarget_NiPoint3(actor, spattackTarget->data.Location, DEG_TO_RAD_BGSProcedureUseWeapon * fCombatAngleTolerance_uValue_str, 1.0f, 1.0f);
    if (bheadTrack)
      AIProcess_SetProcedureHeadTrackTarget(pproc, actor, spattackTarget);
  } else {
    Actor_ClearLookAtTarget(actor);
    AIProcess_ClearProcedureHeadTrackTarget(pproc, actor, true);
  }
  TESForm *pequipppedItem = Calls(actor)->Actor_GetEquippedItem(weaponEquipIndex).pObject;
  BGSObjectInstanceT<TESObjectWEAP> currentWeapon = Calls(actor)->Actor_GetCurrentWeapon(weaponEquipIndex);
  int eweapPackObjType = pexecState->uiWeaponType;
  bool bneedWeaponOrTarget = true;
  switch (eweapPackObjType) {
  case POTYPE_NONE:
  case POTYPE_WEAP_NONE:
    bneedWeaponOrTarget = false;
    break;
  case POTYPE_WEAP:
  case POTYPE_AMMO:
  case POTYPE_WEAP_MELEE:
  case POTYPE_WEAP_RANGED: {
    int eout;
    if (!Actor_HasObjects(actor, pexecState->pWeaponObject, eweapPackObjType, 1, 0, eout)) {
      arContext.SetNodeFailed();
      pexecState->eUseWeaponStatus = 3;
      return;
    }
  } break;
  default:
    pexecState->eUseWeaponStatus = 2;
    return;
  }
  bool bequippedWeaponMatchesAndHasAmmo = false;
  bool bequippedWeaponMatchesAndNeedsAmmo = false;
  // Q14: Construct the equipment check and its visitor at the call. The capture type names are ours.
  AIProcess_ForEachEquippedItem_lambda_3d582481(pproc, 0x2b, EquippedWeaponCheck(weaponEquipIndex, pequipppedItem, actor, currentWeapon, pexecState,
      bequippedWeaponMatchesAndHasAmmo, eweapPackObjType, bequippedWeaponMatchesAndNeedsAmmo));
  if (!bequippedWeaponMatchesAndHasAmmo) {
    if (bequippedWeaponMatchesAndNeedsAmmo) {
      pexecState->eUseWeaponStatus = 16;
      return;
    }
    // Q14: Keep the two equip paths separate and return early on an empty inventory search.
    if (pexecState->pWeaponObject) {
      if (ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, actor, pexecState->pWeaponObject, 0, 1, 0, true, false, true, false, false))
        pexecState->eUseWeaponStatus = 4;
    } else {
      GetObjectbyPackObjTypeFunctor functor(eweapPackObjType);
      ForEachInventoryItem(actor, functor, false);
      if (!functor.pFound)
        return;
      if (ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, actor, functor.pFound, 0, 1, 0, true, false, true, false, false))
        pexecState->eUseWeaponStatus = 4;
    }
    return;
  }
  // two-handed melee and bows (types 5..7)
  if (currentWeapon.pObject && IsBow5(static_cast<int>(currentWeapon.GetObject()->WeaponData.eType))) {
    AIProcess_SetTorchEvalTimer(pproc, fTorchEvaluationTimer_uValue_str);
    ActorEquipManager_UnequipFormType(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, *actor, LIGH_ID, false);
  }
  BGSPackageDataBool *prandomShots = static_cast<BGSPackageDataBool *>(BGSProcedureBase_ParameterArray_GetParam_2(&Parameters, 5, data));
  BGSPackageDataBool *pdoNoDamage = static_cast<BGSPackageDataBool *>(BGSProcedureBase_ParameterArray_GetParam_2(&Parameters, 7, data));
  BGSPackageDataBool *pcheckDistance = static_cast<BGSPackageDataBool *>(BGSProcedureBase_ParameterArray_GetParam_2(&Parameters, 8, data));
  BGSPackageDataInt *pvolleys = static_cast<BGSPackageDataInt *>(BGSProcedureBase_ParameterArray_GetParam_2(&Parameters, 11, data));
  BGSPackageDataBool *pallowCombat = static_cast<BGSPackageDataBool *>(BGSProcedureBase_ParameterArray_GetParam_2(&Parameters, 14, data));
  BGSPackageDataBool *pholdFire = static_cast<BGSPackageDataBool *>(BGSProcedureBase_ParameterArray_GetParam_2(&Parameters, 15, data));
  BGSPackageDataBool *pcheckClip = static_cast<BGSPackageDataBool *>(BGSProcedureBase_ParameterArray_GetParam_2(&Parameters, 16, data));
  BGSPackageDataInt *paimLocation = static_cast<BGSPackageDataInt *>(BGSProcedureBase_ParameterArray_GetParam_2(&Parameters, 19, data));
  bool brandomShots = prandomShots->bData;
  bool bdoNoDamage = pdoNoDamage->bData;
  bool bcheckDistance = pcheckDistance->bData;
  int inumVolleys = pvolleys->iData;
  bool ballowCombat = pallowCombat ? pallowCombat->bData : false;
  bool bholdFire = pholdFire ? pholdFire->bData : false;
  float fpowerAttackChance = GetFloatParam(arContext, 18, 0.0f);
  bool bunlimitedVolleys = false;
  bool bcheckClip = pcheckClip ? pcheckClip->bData : false;
  if (paimLocation)
    eaimLocation = paimLocation->iData;
  if (fpowerAttackChance > 100.0f)
    fpowerAttackChance = 100.0f;
  else if (fpowerAttackChance < 0.0f)
    fpowerAttackChance = 0.0f;
  // Q14: Record unlimited volleys before normalizing the count.
  if (inumVolleys <= 0) {
    bunlimitedVolleys = true;
    inumVolleys = 1;
  }
  AIProcess_SetDoNoDamage(pproc, bdoNoDamage);
  AIProcess_SetPreventCombat(pproc, !ballowCombat);
  if (pexecState->sShotsToFire <= 0 && (currentWeapon.pObject || !bneedWeaponOrTarget)) {
    pexecState->sShotsToFire = 1;
    if (brandomShots) {
      BGSPackageDataInt *pminShots = static_cast<BGSPackageDataInt *>(BGSProcedureBase_ParameterArray_GetParam_2(&Parameters, 12, data));
      BGSPackageDataInt *pmaxShots = static_cast<BGSPackageDataInt *>(BGSProcedureBase_ParameterArray_GetParam_2(&Parameters, 13, data));
      int iminShots = pminShots->iData;
      int imaxShots = pmaxShots->iData;
      if (iminShots > imaxShots) {
        // Q14: Save the upper bound first in both range swaps.
        int itemp = imaxShots;
        imaxShots = iminShots;
        iminShots = itemp;
      }
      int ishots = BSRandom_Int_2(iminShots < 1 ? 1 : iminShots, imaxShots < 1 ? 1 : imaxShots);
      pexecState->sShotsToFire = ishots > 0 ? ishots : pexecState->sShotsToFire;
    }
  }
  if (pexecState->sShotsToFire > 0 && pexecState->sShotsFired >= pexecState->sShotsToFire) {
    ++pexecState->sVolleysFired;
    pexecState->sShotsToFire = -1;
    pexecState->sShotsFired = 0;
    if (currentWeapon.pObject &&
        (currentWeapon.GetObject()->WeaponData.eType == 10 || currentWeapon.GetObject()->WeaponData.eType == 11) &&
        !bunlimitedVolleys && pexecState->sVolleysFired >= inumVolleys) {
      DrawWeaponMagicHands(actor, false);
      if (ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, actor, currentWeapon, 1, 0, 0xffffffff, true, false, true, false, 0))
        pexecState->fUseItemTimer = 0.0f;
    } else if (brandomShots) {
      BGSPackageDataFloat *pminTime = static_cast<BGSPackageDataFloat *>(BGSProcedureBase_ParameterArray_GetParam_2(&Parameters, 9, data));
      BGSPackageDataFloat *pmaxTime = static_cast<BGSPackageDataFloat *>(BGSProcedureBase_ParameterArray_GetParam_2(&Parameters, 10, data));
      float fminTime = pminTime->fData;
      float fmaxTime = pmaxTime->fData;
      if (fminTime > fmaxTime) {
        // Q14: Save the upper time bound first.
        float ftemp = fmaxTime;
        fmaxTime = fminTime;
        fminTime = ftemp;
      }
      pexecState->fUseItemTimer = BSRandom_Float(fminTime, fmaxTime);
      if (currentWeapon.pObject &&
          (currentWeapon.GetObject()->WeaponData.eType == 7 || currentWeapon.GetObject()->WeaponData.eType == 9)) {
        BGSDefaultObjectManager &rdefaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
        // Q14: Bind rdefaults before all nine actions. Let 0.0f construct the Data argument here.
        TESActionData actionData(ActionInput::Normal, actor, rdefaults.QDefaultAction(39), 0, 0.0f);
        actionData.DoIt();
      }
      pexecState->eUseWeaponStatus = 13;
    }
  }
  if (eweapPackObjType == POTYPE_WEAP_NONE) {
    if (currentWeapon.pObject) {
      ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, actor, currentWeapon, 1, 0, 0xffffffff, true, false, true, false, 0);
      pexecState->eUseWeaponStatus = 4;
      return;
    }
  } else if (!currentWeapon.pObject) {
    TESBoundObject *pweapon = pexecState->pWeaponObject;
    if (!pweapon) {
      GetObjectbyPackObjTypeFunctor functor(eweapPackObjType);
      ForEachInventoryItem(actor, functor, false);
      pweapon = functor.pFound;
    }
    bool bequipped = pweapon && ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, actor, pweapon, 0, 1, 0, true,
                                           false, true, false, false);
    if (!bequipped) {
      arContext.SetNodeFailed();
      return;
    }
    pexecState->eUseWeaponStatus = 4;
    return;
  }
  bool breadyToFire = pexecState->fUseItemTimer <= 0.0f;
  if (breadyToFire) {
    if (!bunlimitedVolleys && pexecState->sVolleysFired >= inumVolleys) {
      arContext.SetNodeSucceeded();
      return;
    }
    if (spattackTarget) {
      breadyToFire = AIProcess_AimAtTarget(pproc, actor, spattackTarget, false, fAIUseWeaponToleranceDegrees_uValue_str * DEG_TO_RAD_BGSProcedureUseWeapon, eaimLocation);
      if (!breadyToFire)
        pexecState->eUseWeaponStatus = 5;
    }
    if (breadyToFire && pexecState->pTargetLocation && spattackTarget) {
      breadyToFire = pexecState->pTargetLocation->IsRefAt(spattackTarget);
      if (!breadyToFire)
        pexecState->eUseWeaponStatus = 6;
    }
    if (breadyToFire && bcheckDistance) {
      float fdistSquaredToTarget = TESObjectREFR_GetDistanceSqFromReference(actor, spattackTarget, false, false, true);
      float fhalfCircleRadiusSq = fAIAimBlockedHalfCircleRadius_uValue_str * fAIAimBlockedHalfCircleRadius_uValue_str;
      // Q14: Pass the nearby check as a temporary. The capture type names are ours.
      pLoadedReferenceCollection->ActorsMap.ForEach(NearbyReferenceCheck(actor, spattackTarget, fdistSquaredToTarget,
                                                          fhalfCircleRadiusSq, breadyToFire, pexecState, pproc));
    }
  }
  if (actor->nWeaponState != 3) {
    DrawWeaponMagicHands(actor, true);
    if (currentWeapon.pObject)
      AIProcess_SetDetectAlert(pproc, true);
    else
      AIProcess_SetFistsDrawn(pproc, true);
    pexecState->eUseWeaponStatus = 8;
    return;
  }
  const ActorState &ractorState = *actor; // Q14: Read the state word twice through the base reference.
  if (ractorState.nGunState >= 1 && ractorState.nGunState <= 3) {
    Actor_ChangeGunState(actor, GUN_STATE_READY);
    return;
  }
  if (breadyToFire) {
    if (currentWeapon.pObject &&
        (currentWeapon.GetObject()->WeaponData.eType == 7 || currentWeapon.GetObject()->WeaponData.eType == 9)) {
      ATTACK_STATE_ENUM eweaponAttackState = Actor_GetAttackState(actor, weaponEquipIndex);
      if (bholdFire) {
        if (Actor_CanUseGunState(actor, GUN_STATE_SIGHTED) && actor->nGunState != 6 && actor->nGunState != 8) {
          BGSDefaultObjectManager &rdefaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
          TESActionData actionData(ActionInput::Normal, actor, rdefaults.QDefaultAction(110), spattackTarget,
                                   ActionInput::Data(weaponEquipIndex.uiIndex));
          actionData.DoIt();
        }
        return;
      }
      if (!Actor_GetCurrentAmmoCount(actor, weaponEquipIndex)) {
        if (GetBoolParam(arContext, 6, false) && !Actor_IsSneaking(actor)) {
          actor->bForceSneak = 1;
          return;
        }
        BGSDefaultObjectManager &rdefaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
        TESActionData actionData(ActionInput::Normal, actor, rdefaults.QDefaultAction(108), spattackTarget,
                                 ActionInput::Data(weaponEquipIndex.uiIndex));
        pexecState->eUseWeaponStatus = actionData.DoIt() ? 19 : 11;
        return;
      }
      TESObjectWEAP::InstanceData *pinstance = currentWeapon.GetInstanceData();
      bool bautomatic = currentWeapon.GetObject()->IsFlagSet(pinstance, 9);
      bool bchargingAttack = TESObjectWEAP_IsVariablePowerWeapon(currentWeapon.GetObject(), pinstance) ||
                             currentWeapon.GetObject()->QHoldInputToPower(pinstance);
      if (!bautomatic && !bchargingAttack) {
        bool bcanFire = false;
        switch (actor->nGunState) {
        case 0:
          bcanFire = !Actor_CanUseGunState(actor, GUN_STATE_READY) && !Actor_CanUseGunState(actor, GUN_STATE_SIGHTED);
          break;
        case 5:
        case 6:
          bcanFire = true;
          break;
        }
        if (!bcanFire)
          pexecState->eUseWeaponStatus = 20;
        if (Actor_CanRangedAttack(actor, weaponEquipIndex) && bcanFire) {
          if (GetBoolParam(arContext, 6, false) && Actor_IsSneaking(actor))
            actor->bForceSneak = 0;
          int iattackAction = ActorUtils_GetAttackAction_BGSObjectInstanceT(currentWeapon);
          BGSDefaultObjectManager &rdefaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
          TESActionData actionData(ActionInput::Normal, actor, rdefaults.QDefaultAction(iattackAction), spattackTarget,
                                   ActionInput::Data(weaponEquipIndex.uiIndex));
          if (actionData.DoIt()) {
            pexecState->fUseItemTimer = 2.0f;
            pexecState->eUseWeaponStatus = 18;
          } else {
            pexecState->eUseWeaponStatus = 11;
          }
        } else if (eweaponAttackState == 4) {
          if (bcanFire) {
            BGSDefaultObjectManager &rdefaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
            TESActionData actionData(ActionInput::Normal, actor, rdefaults.QDefaultAction(37), spattackTarget,
                                     ActionInput::Data(weaponEquipIndex.uiIndex));
            if (actionData.DoIt()) {
              pexecState->fUseItemTimer = 2.0f;
              pexecState->eUseWeaponStatus = 9;
            } else {
              pexecState->eUseWeaponStatus = 11;
            }
          }
        } else if (eweaponAttackState == 10) {
          BGSDefaultObjectManager &rdefaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
          TESActionData actionData(ActionInput::Normal, actor, rdefaults.QDefaultAction(39), spattackTarget,
                                   ActionInput::Data(weaponEquipIndex.uiIndex));
          if (actionData.DoIt()) {
            pexecState->fUseItemTimer = fAIUseWeaponAnimationTimeoutSeconds_uValue_str;
            pexecState->eUseWeaponStatus = 17;
          } else {
            pexecState->eUseWeaponStatus = 11;
          }
        }
        return;
      }
      if (GetBoolParam(arContext, 6, false) && Actor_IsSneaking(actor))
        actor->bForceSneak = 0;
      bool breleaseTrigger = false;
      if (bchargingAttack && eweaponAttackState != 0) {
        EquippedWeapon equippedWeapon;
        if (actor->pCurrentProcess && AIProcess_GetEquippedWeapon(actor->pCurrentProcess, weaponEquipIndex, equippedWeapon))
          breleaseTrigger = CombatFormulas_CalcWeaponPower(equippedWeapon, *actor, false) == 1.0f;
      }
      if (bautomatic)
        breleaseTrigger = pexecState->sShotsFired >= pexecState->sShotsToFire;
      if ((bchargingAttack && (eweaponAttackState != 15 || breleaseTrigger)) ||
          (bautomatic && (!(eweaponAttackState == 15 || eweaponAttackState == 16) || breleaseTrigger))) {
        int iattackAction = breleaseTrigger ? 39 : ActorUtils_GetAttackAction_BGSObjectInstanceT(currentWeapon);
        BGSDefaultObjectManager &rdefaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
        TESActionData actionData(ActionInput::Normal, actor, rdefaults.QDefaultAction(iattackAction), spattackTarget,
                                 ActionInput::Data(weaponEquipIndex.uiIndex));
        bool bsuccess = actionData.DoIt();
        if (breleaseTrigger) {
          if (bsuccess) {
            pexecState->fUseItemTimer = 2.0f;
            pexecState->eUseWeaponStatus = 18;
          } else {
            pexecState->eUseWeaponStatus = 11;
          }
        }
      }
      return;
    }
    if (Actor_IsPathing(actor) || bholdFire)
      return;
    if (!Actor_CanMeleeAttack(actor))
      return;
    bool battacked = false;
    Actor *ptargetActor = ToActor(spattackTarget);
    {
      if (ptargetActor) {
        ATTACK_STATE_ENUM etargetAttackState = Actor_GetAttackState(ptargetActor, weaponEquipIndex);
        float fblockChance = GetFloatParam(arContext, 17, 0.0f);
        if (fblockChance > 0.0f && (etargetAttackState == 3 || etargetAttackState == 5) &&
            BSRandom_Float0To1() * 100.0f <= fblockChance) {
          pexecState->fUseItemTimer = 1.2f;
          pexecState->eUseWeaponStatus = 12;
          return;
        }
      }
    }
    NiPointer<BGSAttackDataMap> spattackDataMap = Actor_GetAttackDataMap(actor);
    float ftotalChance = 0.0f;
    if (!pexecState->ucNormalAttacks && !pexecState->ucPowerAttacks) {
      float fpowerAttacks = fpowerAttackChance * 0.2f;
      float fwholePowerAttacks = floorf(fpowerAttacks);
      pexecState->ucPowerAttacks = static_cast<unsigned char>(fwholePowerAttacks);
      if (fpowerAttacks != fwholePowerAttacks && BSRandom_Float(0.0f, 100.0f) < fpowerAttackChance)
        ++pexecState->ucPowerAttacks;
      pexecState->ucNormalAttacks = 20 - pexecState->ucPowerAttacks;
    }
    int irandomAttack = BSRandom_Int_2(0, pexecState->ucNormalAttacks + pexecState->ucPowerAttacks);
    bool bpowerAttack = irandomAttack < pexecState->ucPowerAttacks;
    PotentialAttackArray potentialAttackArray(spattackDataMap->AttackDataMap.Size());
    AttackAnimationArray attackAnimationArray;
    Actor_GetAttackArray(actor, attackAnimationArray);
    for (BGSAttackDataMap::MapType::Iterator it = spattackDataMap->AttackDataMap.Begin();
         it != spattackDataMap->AttackDataMap.End();) {
      NiPointer<BGSAttackData> spattackData;
      spattackDataMap->AttackDataMap.GetAt(it, spattackData);
      ++it;
      // Q14: Join the first two filters so both paths release the attack at the loop bottom.
      if (AFLAG(spattackData, 1) ||
          !(Calls(actor)->TESObjectREFR_GetEquipIndex(spattackData->pWeaponEquipSlot) == weaponEquipIndex))
        continue;
      if (bpowerAttack != AFLAG(spattackData, 2))
        continue;
      if (!(spattackData->Data.fAttackChance > 0.0f))
        continue;
      // Q14: Pass the event comparison to Find as in its retained lambda specialization.
      unsigned int uianimIndex = Find(attackAnimationArray, spattackData->Event, 0,
          [](const InteractionUtils::InteractionCombatData &arData, const BSFixedString &arEvent) {
            return arData.Event.pData == arEvent.pData;
          });
      if (uianimIndex == 0xffffffff)
        continue;
      if (bcheckClip && !AFLAG(spattackData, 3)) {
        float attackTime;
        NiPoint3 attackVector;
        NiPoint3 attackTranslation;
        BGSAttackData_GetAttackClipData_InteractionUtils(attackAnimationArray[uianimIndex], attackTime, attackVector, attackTranslation);
        // Q14: Use the vector dot product to compute squared displacement.
        if (attackVector.Dot(attackVector) > 0.001f)
          continue;
      }
      ActorValueInfo &ractionPoints = *ActorValue::QInstance().pACTION_POINTS;
      if (actor->GetActorValue(ractionPoints) > 0.0f ||
          CombatFormulas_CalcAttackActionPointsDrain(actor, spattackData, currentWeapon) <= 0.0f) {
        float fattackChance = ptargetActor ? CombatAIFormulas_CalcAttackChance(actor, ptargetActor, spattackData) : 10.0f;
        if (fattackChance > 0.0f) {
          BSTArray_Add_NiPointer_BGSAttackData(&potentialAttackArray, spattackData, fattackChance);
          ftotalChance += fattackChance;
        }
      }
    }
    bool bkeepLooking = true;
    if (bpowerAttack && !potentialAttackArray.size) {
      BGSDefaultObjectManager &rdefaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
      TESActionData actionData(ActionInput::Normal, actor, rdefaults.QDefaultAction(59), spattackTarget,
                               ActionInput::Data(weaponEquipIndex.uiIndex));
      if (actionData.DoIt()) {
        bkeepLooking = false;
        --pexecState->ucPowerAttacks;
        battacked = true;
        pexecState->fUseItemTimer = fAIUseWeaponAnimationTimeoutSeconds_uValue_str;
        pexecState->eUseWeaponStatus = 17;
      }
    }
    while (bkeepLooking && potentialAttackArray.size) {
      float frandom = BSRandom_Float(0.0f, ftotalChance);
      unsigned int uiattackIndex = 0;
      unsigned int uiattackCount = potentialAttackArray.size;
      for (unsigned int i = 0; i < uiattackCount; ++i) {
        frandom -= potentialAttackArray[i].second;
        if (frandom < 0.0f) {
          uiattackIndex = i;
          break;
        }
      }
      if (RandomBool_float(potentialAttackArray[uiattackIndex].second)) {
        NiPointer<BGSAttackData> spattack = potentialAttackArray[uiattackIndex].first;
        if (CombatUtilities_IsTargetWithinStrikeAngle(actor, spattackTarget, spattack, fCombatAttackStrikeAngleMult_uValue_str, 0, false)) {
          bool bpower = AFLAG(spattack, 2);
          BGSDefaultObjectManager &rdefaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
          TESActionData actionData(ActionInput::Normal, actor, rdefaults.QDefaultAction(bpower ? 59 : 37),
                                   spattackTarget, ActionInput::Data(weaponEquipIndex.uiIndex));
          actionData.AnimEvent = spattack->Event;
          if (actionData.DoIt()) {
            bkeepLooking = false;
            battacked = true;
            if (bpower)
              --pexecState->ucPowerAttacks;
            else
              --pexecState->ucNormalAttacks;
            pexecState->fUseItemTimer = fAIUseWeaponAnimationTimeoutSeconds_uValue_str;
            pexecState->eUseWeaponStatus = 17;
          }
        }
      }
      ftotalChance -= potentialAttackArray[uiattackIndex].second;
      BSTArray_RemoveFast_BGSAttackData(&potentialAttackArray, uiattackIndex, 1);
    }
    if (!battacked) {
      if (Actor_GetBlocking(actor)) {
        pexecState->eUseWeaponStatus = 14;
        actor->bWantBlocking = 0;
      } else {
        pexecState->eUseWeaponStatus = 15;
      }
    }
  } else {
    if (spattackTarget)
      AIProcess_AimAtTarget(pproc, actor, spattackTarget, false, fAIUseWeaponToleranceDegrees_uValue_str * DEG_TO_RAD_BGSProcedureUseWeapon, eaimLocation);
    pexecState->fUseItemTimer -= arContext.QSeconds();
    if (pexecState->fUseItemTimer <= 0.0f) {
      BGSProcedureTreeExecStateFactory::DestroySafe(pexecState->pTravelExecState);
      pexecState->pTravelExecState = 0;
    }
  }
}
