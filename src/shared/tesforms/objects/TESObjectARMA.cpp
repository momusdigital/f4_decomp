// Functions of shared/tesforms/objects/TESObjectARMA in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <string.h>
#include <new>
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include "shared/HashMap.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "BSPointerHandle.h"
#include "shared/BGSObjectInstanceT.h"
#include "SEX.h"
#include "shared/BSStaticStringT.h"
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "types/BGSFootstepSet.h"
#include "types/TESRace.h"
#include "types/BGSListForm.h"
#include "types/OBJ_ARMA.h"
#include "types/TESModel.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/TESObject.h"
#include "types/TESRaceForm.h"
#include "shared/HandleManager.h"

// @f4 0x14032dd10  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESObjectARMA_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14032dd30  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESObjectARMA_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESObjectARMA_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14032dd70  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESObjectARMA_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14032dd80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectARMA_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectARMA_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectARMA_lambda_3917b636_operator_call

// @f4 0x14032ddd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectARMA_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectARMA_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESObjectARMA_lambda_4b841932_operator_call

// @f4 0x14032de20  shared/tesforms/objects/TESObjectARMA.cpp:49
namespace ns_TESObjectARMA_ctor {
class BGSTextureSet;
class BGSArtObject;
class TESRace;

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

class TESObject {
public:
    TESObject();
    virtual void InitializeData();

    uint64_t formFlags;
    uint64_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t pad1b;
    uint32_t pad1c;
};

class TESRaceForm {
public:
    TESRaceForm();
    virtual void ClearRace();

    TESRace* formRace;
};

class BGSBipedObjectForm {
public:
    BGSBipedObjectForm();
    virtual void ClearBiped();

    uint64_t bipedObjectData;
};

struct OBJ_ARMA {
    OBJ_ARMA()
        : malePriority(0)
        , femalePriority(0)
        , weightSliderMale(0)
        , weightSliderFemale(0)
        , unknown04(0)
        , detectionSoundValue(0)
        , pad06(0)
        , weaponAdjust(0.0f)
    {
    }

    int8_t malePriority;
    int8_t femalePriority;
    uint8_t weightSliderMale;
    uint8_t weightSliderFemale;
    uint8_t unknown04;
    uint8_t detectionSoundValue;
    uint8_t pad06;
    uint8_t pad07;
    float weaponAdjust;
    uint32_t pad0c;
};

class BGSModelMaterialSwap {
public:
    BGSModelMaterialSwap();

    uint64_t field00;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t field28;
    uint64_t pSwapForm;
    uint64_t field38;
};

class TESObjectARMA : public TESObject, public TESRaceForm, public BGSBipedObjectForm {
public:
    TESObjectARMA();
    virtual void InitializeData();

    OBJ_ARMA data;
    BGSModelMaterialSwap bipedModel[2];
    BGSModelMaterialSwap bipedModelFacebones[2];
    BGSModelMaterialSwap bipedModel1stPerson[2];
    BGSTextureSet* pSkinTexturesA[2];
    BGSListForm* pSkinTextureSwapListsA[2];
    BSTArrayHeapAllocator additionalRacesAlloc;
    BSTArrayBase additionalRacesBase;
    BGSFootstepSet* pFootstepSet;
    BGSArtObject* pArtObject;
    void* pScaleModifiers[2];
};

// src: PC_PDB_2019 0x14032de20
TESObjectARMA::TESObjectARMA()
{
    BSTArrayHeapAllocator_ctor(&additionalRacesAlloc);
    BSTArrayBase_ctor(&additionalRacesBase);
    formType = 0x69;
    // The reduced class declaration omits virtual slots before InitializeData.
    TESObjectARMA::InitializeData();
}
}   // namespace ns_TESObjectARMA_ctor

// @f4 0x14032e080  shared/tesforms/objects/TESObjectARMA.cpp:65
namespace ns_TESObjectARMA_InitializeData {
class BGSTextureSet;
class BGSArtObject;
class BSScaleModifierMap;


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void clear() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class BGSModelMaterialSwap {
public:
    virtual ~BGSModelMaterialSwap();
    virtual void Unused08();
    virtual void InitializeData();

    char pad08[0x38];
};

class TESObjectARMA {
public:
    virtual ~TESObjectARMA();
    void InitializeData();

    char pad08[0x38];                                    // TESObject, TESRaceForm and BGSBipedObjectForm bases
    OBJ_ARMA data;                                       // 0x40
    BGSModelMaterialSwap bipedModel[2];                  // 0x50
    BGSModelMaterialSwap bipedModelFacebones[2];         // 0xd0
    BGSModelMaterialSwap bipedModel1stPerson[2];         // 0x150
    BGSTextureSet* pSkinTexturesA[2];                    // 0x1d0
    BGSListForm* pSkinTextureSwapListsA[2];              // 0x1e0
    BSTArray<TESRace*, BSTArrayHeapAllocator> AdditionalRaces;   // 0x1f0
    BGSFootstepSet* pFootstepSet;                        // 0x208
    BGSArtObject* pArtObject;                            // 0x210
    BSScaleModifierMap* pScaleModifiers[2];              // 0x218
};

// src: PC_PDB_2019 0x14032e080
void TESObjectARMA::InitializeData()
{
    memset(&data, 0, sizeof(data));
    bipedModel[0].InitializeData();
    bipedModel[1].InitializeData();
    bipedModelFacebones[0].InitializeData();
    bipedModelFacebones[1].InitializeData();
    bipedModel1stPerson[0].InitializeData();
    bipedModel1stPerson[1].InitializeData();
    pSkinTexturesA[0] = 0;
    pSkinTexturesA[1] = 0;
    pSkinTextureSwapListsA[0] = 0;
    pSkinTextureSwapListsA[1] = 0;
    pScaleModifiers[1] = 0;
    pScaleModifiers[0] = 0;
    AdditionalRaces.clear();
    pFootstepSet = 0;
    pArtObject = 0;
}
}   // namespace ns_TESObjectARMA_InitializeData

// @f4 0x14032e160  shared/tesforms/objects/TESObjectARMA.cpp:87
namespace ns_TESObjectARMA_ClearData {
typedef uint64_t (*MemberCallback_11)(uint64_t);
class BGSModelMaterialSwap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t ClearDataComponent() = 0;
};
class DispatchInterface_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t ClearDataComponent() = 0;
};
class DispatchInterface_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t ClearDataComponent() = 0;
};
class DispatchInterface_45 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t ClearDataComponent() = 0;
};
class DispatchInterface_57 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t ClearDataComponent() = 0;
};

uint64_t TESObjectARMA_ClearData(uint64_t self)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self + 0x50);
    (*reinterpret_cast<const MemberCallback_11*>(value61 + 0x18))((self + 0x50));
    reinterpret_cast<BGSModelMaterialSwap*>(self + 0x90)->ClearDataComponent();
    reinterpret_cast<DispatchInterface_2b*>(self + 0xd0)->ClearDataComponent();
    reinterpret_cast<DispatchInterface_38*>(self + 0x110)->ClearDataComponent();
    reinterpret_cast<DispatchInterface_45*>(self + 0x150)->ClearDataComponent();
    return reinterpret_cast<DispatchInterface_57*>(self + 0x190)->ClearDataComponent();
}
}   // namespace ns_TESObjectARMA_ClearData

// @f4 0x14032eb00  shared/tesforms/objects/TESObjectARMA.cpp:657
namespace ns_TESObjectARMA_UseModel {
class TESRace {
public:
    unsigned char pad00[0x608];
    TESRace* pArmorParentRace;
};

struct RaceArray {
    TESRace** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

class TESObjectARMA {
public:
    unsigned char pad00[0x28];
    TESRace* pRace;
    unsigned char pad30[0x1c0];
    RaceArray AdditionalRaces;
    bool UseModel(TESRace* apRace);
};

// src: PC_PDB_2019 0x14032eb00
bool TESObjectARMA::UseModel(TESRace* apRace)
{
    if (pRace == apRace)
        return true;

    uint32_t index = 0;
    if (AdditionalRaces.size != 0) {
        TESRace** race = AdditionalRaces.data;
        do {
            if (*race == apRace)
                return true;
            ++index;
            ++race;
        } while (index < AdditionalRaces.size);
    }

    bool result = false;
    if (apRace && apRace->pArmorParentRace)
        result = UseModel(apRace->pArmorParentRace);
    return result;
}
}   // namespace ns_TESObjectARMA_UseModel

// @f4 0x14032eb60  shared/tesforms/objects/TESObjectARMA.cpp:100
namespace ns_TESObjectARMA_InitItemImpl {
class TESFile;
class TESFileArray;
class TESForm {
public:
  virtual void InitItemImpl();
  TESFileArray* sourceFiles;
  unsigned formFlags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  bool initialized() const { return ((formFlags >> 3) & 1) != 0; }
  TESFile *GetFile(int);
  static void AddCompileIndex(unsigned &, TESFile *);
};
class TESRace : public TESForm {};
class BGSTextureSet : public TESForm {};
class BGSArtObject : public TESForm {};
class BGSFootstepSet : public TESForm {};
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern void SetDwordBitAt10Mask8(unsigned *, bool);

struct BGSModelMaterialSwap {
  virtual void Destroy();
  virtual void Initialize();
  virtual void Clear();
  virtual void Copy(const BGSModelMaterialSwap *);
  virtual void InitItem(TESForm *);
  char modelData[56];
};
struct RaceArray : BSTArrayHeapAllocator, BSTArrayBase {
  TESRace **items() { return static_cast<TESRace **>(data); }
  void removeAt(unsigned index) {
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(data, index, size - moved, moved, sizeof(TESRace *));
    --size;
  }
};
class TESObjectARMA : public TESForm {
public:
  void *raceComponent[2], *bipedComponent[2];
  char data[16];
  BGSModelMaterialSwap bipedModel[2], bipedModelFacebones[2],
      bipedModel1stPerson[2];
  BGSTextureSet *pSkinTexturesA[2];
  BGSListForm *pSkinTextureSwapListsA[2];
  RaceArray AdditionalRaces;
  BGSFootstepSet *pFootstepSet;
  BGSArtObject *pArtObject;
  virtual void InitItemImpl();
};

// src: PC_PDB_2019 0x14032eb60
void TESObjectARMA::InitItemImpl() {
  unsigned uiid;
  if (initialized())
    return;
  for (unsigned i = 0; i < 2; ++i) {
    bipedModel[i].InitItem(this);
    bipedModel1stPerson[i].InitItem(this);
    {
      unsigned uiID =
          static_cast<unsigned>(reinterpret_cast<uintptr_t>(pSkinTexturesA[i]));
      if (uiID) {
        AddCompileIndex(uiID, GetFile(-1));
        pSkinTexturesA[i] = dynamic_cast<BGSTextureSet *>(TESForm_GetFormByNumericID(uiID));
      }
    }
    {
      unsigned uiID = static_cast<unsigned>(
          reinterpret_cast<uintptr_t>(pSkinTextureSwapListsA[i]));
      if (uiID) {
        AddCompileIndex(uiID, GetFile(-1));
        pSkinTextureSwapListsA[i] =
            dynamic_cast<BGSListForm *>(TESForm_GetFormByNumericID(uiID));
      }
    }
  }
  for (unsigned i = 0; i < AdditionalRaces.size; ++i) {
    unsigned uitempint = static_cast<unsigned>(
        reinterpret_cast<uintptr_t>(AdditionalRaces.items()[i]));
    AddCompileIndex(uitempint, GetFile(-1));
    TESForm *race = TESForm_GetFormByNumericID(uitempint);
    if (race && race->formType == 0x11)
      AdditionalRaces.items()[i] = static_cast<TESRace *>(race);
    else
      AdditionalRaces.removeAt(i--);
  }
  if (pFootstepSet) {
    unsigned itmpID =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(pFootstepSet));
    AddCompileIndex(itmpID, GetFile(-1));
    TESForm *set = TESForm_GetFormByNumericID(itmpID);
    if (set && set->formType == 0x73)
      pFootstepSet = static_cast<BGSFootstepSet *>(set);
  }
  {
    uiid = static_cast<unsigned>(reinterpret_cast<uintptr_t>(pArtObject));
    if (uiid) {
      AddCompileIndex(uiid, GetFile(-1));
      pArtObject = dynamic_cast<BGSArtObject *>(TESForm_GetFormByNumericID(uiid));
    }
  }
  SetDwordBitAt10Mask8(reinterpret_cast<unsigned *>(this), true);
}
}   // namespace ns_TESObjectARMA_InitItemImpl

// @f4 0x14032ee10  shared/tesforms/objects/TESObjectARMA.cpp:390
namespace ns_TESObjectARMA_AddToBiped {
enum SEX { MALE, FEMALE };

class BSFixedString {
public:
    unsigned int QLength() const throw();
    const char *pString;
};

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm() throw();
    TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class BGSTextureSet;

class TESModel {
public:
    virtual ~TESModel() throw();
    BSFixedString model;
    char modelData[0x38 - 0x10];
};

class BGSModelMaterialSwap : public TESModel {
public:
    char swapData[0x40 - 0x38];
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();

    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class Actor;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    Actor *AsActor() throw() { return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0; }
    char refrData[0x440 - 0x30];
};

class Actor : public TESObjectREFR {
public:
    bool GetFlag5() const throw() { return ((uiFlags440 >> 5) & 1) != 0; }
    unsigned int uiFlags440;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) throw() : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const throw() { return m_pObject; }
    operator T*() const throw() { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) throw() : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
class TESObjectARMO;
class TESObjectARMA;

class BipedAnim {
public:
    void SetBipedPart(const BGSObjectInstanceT<TESObjectARMO> &arArmor, TESObjectARMA *apArma, TESModel *apModel, BGSTextureSet *apSkinTexture) throw();
    char bipedData[0x1e50];
    ObjectRefHandle ActorRef;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T *operator->() const throw() { return pObject; }
    T *get() const throw() { return pObject; }
    bool operator==(const BSTSmartPointer &arRhs) const throw() { return pObject == arRhs.pObject; }
    T *pObject;
};

class PlayerCharacter {
public:
    virtual void Unk00() throw();
    virtual void GetFormComponentType() throw();
    virtual void InitializeDataComponent() throw();
    virtual void ClearDataComponent() throw();
    virtual void InitComponent() throw();
    virtual void Unk05() throw();
    virtual void Unk06() throw();
    virtual void InitializeData() throw();
    virtual void ClearData() throw();
    virtual void Load() throw();
    virtual void LoadPartial() throw();
    virtual void LoadEdit() throw();
    virtual void CreateDuplicateForm() throw();
    virtual void AddChange() throw();
    virtual void RemoveChange() throw();
    virtual void FindInFileFast() throw();
    virtual void CheckSaveGame() throw();
    virtual void SaveGame() throw();
    virtual void LoadGame() throw();
    virtual void InitLoadGame() throw();
    virtual void FinishLoadGame() throw();
    virtual void Revert() throw();
    virtual void InitItemImpl() throw();
    virtual void GetRevertFile() throw();
    virtual void GetDescriptionOwnerFile() throw();
    virtual void GetSavedFormType() throw();
    virtual void GetFormDetailedString() throw();
    virtual void GetKnown() throw();
    virtual void GetRandomAnim() throw();
    virtual void GetPlayable() throw();
    virtual void IsHeadingMarker() throw();
    virtual void IsHeadtrackMarker() throw();
    virtual void GetDangerous() throw();
    virtual void QHasCurrents() throw();
    virtual void GetObstacle() throw();
    virtual void QIsLODLandObject() throw();
    virtual void GetOnLocalMap() throw();
    virtual void GetMustUpdate() throw();
    virtual void SetOnLocalMap() throw();
    virtual void GetIgnoredBySandbox() throw();
    virtual void SetDelete() throw();
    virtual void SetAltered() throw();
    virtual void SaveObjectBound() throw();
    virtual void LoadObjectBound() throw();
    virtual void SavePreviewTransform() throw();
    virtual void LoadPreviewTransform() throw();
    virtual void IsBoundObject() throw();
    virtual void IsObject() throw();
    virtual void IsMagicItem() throw();
    virtual void IsWater() throw();
    virtual void Unk32() throw();
    virtual void Unk33() throw();
    virtual void GetRefCount() throw();
    virtual void GetTextForParsedSubTag() throw();
    virtual void Copy() throw();
    virtual void BelongsInGroup() throw();
    virtual void CreateGroupData() throw();
    virtual void GetFormEditorIDLength() throw();
    virtual void GetFormEditorID() throw();
    virtual void SetFormEditorID() throw();
    virtual void IsParentForm() throw();
    virtual void IsParentFormTree() throw();
    virtual void IsFormTypeChild() throw();
    virtual void LoopingActivate() throw();
    virtual void Activate() throw();
    virtual void SetFormID() throw();
    virtual void GetObjectTypeName() throw();
    virtual void QAvailableInGame() throw();
    virtual void GetObjectTemplate() throw();
    virtual void GetPreviewTransform() throw();
    virtual void GetSoundTagComponent() throw();
    virtual void GetFilledSlots() throw();
    virtual void GetFilledSlotsImpl() throw();
    virtual void GetDesirability() throw();
    virtual void Predestroy() throw();
    virtual void PreModelLoaderQueueing() throw();
    virtual void Unk4C() throw();
    virtual void Unk4D() throw();
    virtual void IsTalking() throw();
    virtual void ForceEditorLocation() throw();
    virtual void Update3DPosition() throw();
    virtual void UpdateSoundCallBack() throw();
    virtual void SetDialoguewithPlayer() throw();
    virtual void AddDynamicIdleCRC() throw();
    virtual void GetPreviousDynamicIdleCRCS() throw();
    virtual void GetFullLODRef() throw();
    virtual void SetFullLODRef() throw();
    virtual void GetSequencer() throw();
    virtual void QCanUpdateSync() throw();
    virtual void GetAllowPromoteToPersistent() throw();
    virtual void DoesFloat() throw();
    virtual void CheckForCurrentAliasPackage() throw();
    virtual void GetCurrentScene() throw();
    virtual void SetCurrentScene() throw();
    virtual void UpdateInDialogue() throw();
    virtual void GetExclusiveBranch() throw();
    virtual void SetExclusiveBranch() throw();
    virtual void StopCurrentDialogue() throw();
    virtual void FadeCurrentDialogue() throw();
    virtual void PauseCurrentDialogue() throw();
    virtual void ResumeCurrentDialogue() throw();
    virtual void SetActorCause() throw();
    virtual void GetActorCause() throw();
    virtual void GetActorWidthOrRefDiameter() throw();
    virtual void GetActorHeightOrRefBound() throw();
    virtual void GetStartingAngle() throw();
    virtual void GetStartingLocation() throw();
    virtual void SetStartingPosition() throw();
    virtual void UpdateRefLight() throw();
    virtual void RemoveItem() throw();
    virtual void AddWornOutfitImpl() throw();
    virtual void AddWornItem() throw();
    virtual void Unk70() throw();
    virtual void Unk71() throw();
    virtual void SetEquipStateLocked() throw();
    virtual void SendContainerChangedEvent() throw();
    virtual void UnequipArmorFromSlot() throw();
    virtual void RemoveAllObjectsWorn() throw();
    virtual void PostRemoveWornObject() throw();
    virtual void Set3DUpdateFlag() throw();
    virtual void ClearAll3DUpdateFlags() throw();
    virtual void AdjustItemWeight() throw();
    virtual void AddObjecttoContainer() throw();
    virtual void GetLookingAtLocation() throw();
    virtual void GetMagicCaster() throw();
    virtual void GetMagicTarget() throw();
    virtual void IsChild() throw();
    virtual void GetTemplateActorBase() throw();
    virtual void SetTemplateActorBase() throw();
    virtual void GetFaceNodeSkinned() throw();
    virtual void GetFaceNode() throw();
    virtual void ClampToGround() throw();
    virtual void DetachHavok() throw();
    virtual void InitHavok() throw();
    virtual void Load3D() throw();
    virtual void Release3DRelatedData() throw();
    virtual void Set3D() throw();
    virtual void ShouldBackgroundClone() throw();
    virtual void IsReadyForAttach() throw();
    virtual void Unk8B() throw();
    virtual void Unk8C() throw();
    virtual void GetFullyLoaded3D() throw();
    virtual void Is3rdPersonVisible() throw();
    virtual void PopulateGraphProjectsToLoad() throw();
    virtual void GetTESModel() throw();
    virtual void GetVisualsRace() throw();
    virtual void GetPhysicsTransform() throw();
    virtual void GetBoundMin() throw();
    virtual void GetBoundMax() throw();
    virtual void GetBehaviorRootNameOverrides() throw();
    virtual void GetBehaviorRootNameReplacement() throw();
    virtual void GetBehaviorRootData() throw();
    virtual void OnHeadInitialized() throw();
    virtual void InitNonNPCAnimation() throw();
    virtual void CheckAndFixSkinAndBoneOrder() throw();
    virtual void ModifyAnimationUpdateData() throw();
    virtual void ShouldSaveAnimationOnUnloading() throw();
    virtual void ShouldSaveAnimationOnSaving() throw();
    virtual void ShouldPerformRevert() throw();
    virtual void UpdateAnimation() throw();
    virtual void CollectPickNodes() throw();
    virtual const BSTSmartPointer<BipedAnim> &GetBiped(bool abFirstPerson) throw();
};
extern PlayerCharacter *pPlayer_2;

class TESObjectARMA : public TESForm {
public:
    void AddToBiped(const BGSObjectInstanceT<TESObjectARMO> &arArmor, const BSTSmartPointer<BipedAnim> &aspBiped, SEX aeSex);

    void *raceComponent[2];
    void *bipedComponent[2];
    char data[0x10];
    BGSModelMaterialSwap bipedModel[2];
    BGSModelMaterialSwap bipedModelFacebones[2];
    BGSModelMaterialSwap bipedModel1stPerson[2];
    BGSTextureSet *pSkinTexturesA[2];
};

// src: PC_PDB_2019 0x14032ee10
void TESObjectARMA::AddToBiped(const BGSObjectInstanceT<TESObjectARMO> &arArmor, const BSTSmartPointer<BipedAnim> &aspBiped, SEX aeSex) {
    bool bFirstPerson = aspBiped == pPlayer_2->GetBiped(true);
    if (aeSex == FEMALE) {
        if (bFirstPerson && !bipedModel1stPerson[FEMALE].model.QLength()) {
            if (bipedModel1stPerson[MALE].model.QLength())
                aeSex = MALE;
            else
                bFirstPerson = false;
        }
        if (!bFirstPerson && !bipedModel[FEMALE].model.QLength())
            aeSex = MALE;
    }
    if (bFirstPerson && aeSex == MALE && !bipedModel1stPerson[MALE].model.QLength())
        bFirstPerson = false;

    bool bFacebones = false;
    BGSTextureSet *pSkinTexture = pSkinTexturesA[aeSex];
    TESModel *pModel;
    if (!bFirstPerson) {
        {
            ObjectRefHandle hrequester = aspBiped->ActorRef;
            NiPointer<TESObjectREFR> sprequester;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hrequester, sprequester);
            if (sprequester) {
                if (sprequester->AsActor())
                    bFacebones = static_cast<Actor *>(sprequester.m_pObject)->GetFlag5() && bipedModelFacebones[aeSex].model.QLength();
            }
        }
        if (bFacebones)
            pModel = &bipedModelFacebones[aeSex];
        else
            pModel = &bipedModel[aeSex];
    } else {
        pModel = &bipedModel1stPerson[aeSex];
    }
    aspBiped->SetBipedPart(arArmor, this, pModel, pSkinTexture);
}
}   // namespace ns_TESObjectARMA_AddToBiped

// @f4 0x14032efa0  shared/tesforms/objects/TESObjectARMA.cpp:458
namespace ns_TESObjectARMA_GetBipedTESModel_TESForm {

class BGSMaterialSwap;

class TESObjectREFR : public TESForm {
public:
    uint8_t ucRefrData[0x420];
    uint32_t uiFlagsLow : 5;
    uint32_t bFacebones : 1;
    uint32_t uiFlagsHigh : 26;

    bool IsFacebones() const {
        return bFacebones != 0;
    }
};

class TESNPC;

TESNPC* TESObjectREFR_GetOwnerAsNPC(TESObjectREFR* apRef);
int32_t TESActorBase_GetSex(TESNPC* apNPC);
uint32_t BSFixedString_QLength(BSFixedString* apStr);

// src: PC_PDB_2019 0x14032efa0
class TESObjectARMA : public TESForm {
public:
    uint8_t ucArmaBase[0x30];
    BGSModelMaterialSwap bipedModel[2];

    static TESModel* GetBipedTESModel(TESForm* apObj, TESObjectREFR* apRef);
};

TESModel* TESObjectARMA_GetFacebonesTESModel(TESObjectARMA* apArma, int32_t aeSex);

TESModel* TESObjectARMA::GetBipedTESModel(TESForm* apObj, TESObjectREFR* apRef) {
    TESObjectARMA* pArma = dynamic_cast<TESObjectARMA*>(apObj);
    if (!pArma) {
        return 0;
    }

    if (!apRef) {
        return &pArma->bipedModel[0];
    }

    TESNPC* pNPC = TESObjectREFR_GetOwnerAsNPC(apRef);
    int32_t eSex = pNPC ? TESActorBase_GetSex(pNPC) : 0;

    TESObjectREFR* pActor = (apRef->cFormType == 0x41) ? apRef : 0;
    if (pActor && apRef->IsFacebones()) {
        TESModel* pModel = TESObjectARMA_GetFacebonesTESModel(pArma, eSex);
        if (pModel) {
            return pModel;
        }
    }

    if (eSex == 1 && !BSFixedString_QLength(&pArma->bipedModel[1].cModel)) {
        eSex = 0;
    }

    return &pArma->bipedModel[eSex];
}
}   // namespace ns_TESObjectARMA_GetBipedTESModel_TESForm

// @f4 0x14032f090  shared/tesforms/objects/TESObjectARMA.cpp:492
namespace ns_TESObjectARMA_GetBipedTESModel_SEX {
int BSFixedString_QLength(void* candidate);

// Selects one of the two 64-byte records behind the header; request 1 falls
// back to the first record when its candidate is unavailable.
void* TESObjectARMA_GetBipedTESModel(char* self, int aSex)
{
    int index = aSex;

    if (index == 1) {
        if (BSFixedString_QLength(self + 0x98) == 0) {
            index = 0;
        }
    }

    return self + 0x50 + static_cast<long long>(index) * 64;
}
}   // namespace ns_TESObjectARMA_GetBipedTESModel_SEX

// @f4 0x14032f0e0  shared/tesforms/objects/TESObjectARMA.cpp:507
namespace ns_TESObjectARMA_GetBipedTESModel1stPerson {

struct TESModel {
    const void* dispatch;
    BSFixedString cModel;
    uint64_t modelData[6];
};

uint32_t BSFixedString_QLength(const BSFixedString*);

struct TESObjectARMA {
    uint8_t formData[0x150];
    TESModel models[2];

    TESModel* TESObjectARMA_GetBipedTESModel1stPerson(int32_t index);
};

TESModel* TESObjectARMA::TESObjectARMA_GetBipedTESModel1stPerson(int32_t aSex)
{
    if (aSex == SEX_FEMALE && !BSFixedString_QLength(&models[1].cModel)) {
        aSex = SEX_MALE;
    }
    return &models[aSex];
}
}   // namespace ns_TESObjectARMA_GetBipedTESModel1stPerson

// @f4 0x14032f130  shared/tesforms/objects/TESObjectARMA.cpp:522
namespace ns_TESObjectARMA_GetBipedModel {

extern "C" uint32_t BSFixedString_QLength(const void* str);
extern const char str_empty[];

struct BGSModelMaterialSwapVtbl
{
    char pad00[0x38];
    const char* (*getModel)(void*);
};

struct BGSModelMaterialSwap
{
    BGSModelMaterialSwapVtbl* vtbl;
    char pad08[0x38];
};


struct BGSBipedObjectForm
{
    char pad00[0x10];
};

struct TESObjectARMA : TESObject, TESRaceForm, BGSBipedObjectForm
{
    char pad40[0x10];
    BGSModelMaterialSwap bipedModel[3];

    const char* GetBipedModel(SEX aeSex);
};

// src: PC_PDB_2019 0x14032f130
const char* TESObjectARMA::GetBipedModel(SEX aeSex)
{
    int index = (int)aeSex;
    if (aeSex == SEX_FEMALE)
    {
        uint32_t length = BSFixedString_QLength((const uint8_t*)this + 0x98);
        if (length == 0)
            index = 0;
    }

    BGSModelMaterialSwap* model = (BGSModelMaterialSwap*)((uint8_t*)this + 0x50 + ((uint64_t)index << 6));
    if (model != 0)
        return model->vtbl->getModel(model);
    return str_empty;
}
}   // namespace ns_TESObjectARMA_GetBipedModel

// @f4 0x14032f190  shared/tesforms/objects/TESObjectARMA.cpp:532
namespace ns_TESObjectARMA_GetFacebonesTESModel {
int BSFixedString_QLength(void* entry);

void* TESObjectARMA_GetFacebonesTESModel(uint8_t* base, int aSex)
{
    int slot = aSex;
    int zero = 0;
    void* result = 0;

    if (aSex == SEX_FEMALE)
    {
        if (!BSFixedString_QLength(base + 0x118))
            slot = zero;
    }

    int64_t offset = (int64_t)slot << 6;
    if (BSFixedString_QLength(base + 0xd8 + offset))
        result = base + 0xd0 + offset;

    return result;
}
}   // namespace ns_TESObjectARMA_GetFacebonesTESModel

// @f4 0x14032f210  shared/tesforms/objects/TESObjectARMA.cpp:553
namespace ns_TESObjectARMA_SetBipedModel {
// The element's vtable; slot 8 is at +0x40.  src: reasoned name
struct ElementVtbl {
    void* m_pad000[8];
    void (*Apply)(void* pSelf, void* pArg);   // +0x40
};

// One 64-byte element.  src: reasoned name
struct BGSModelMaterialSwap {
    ElementVtbl* m_pVTable;   // +0x00
    uint8_t m_pad008[0x38];
};

// The object holding the element array at +0x50.  src: reasoned name
struct TESObjectARMA {
    uint8_t m_pad000[0x50];
    BGSModelMaterialSwap m_elements[1];
    void SetBipedModel(int index, void* pArg);
};

// The follow-up call.  src: traced callee
extern "C" void TESObjectARMA_UpdateBipedFacebonesModel(void* pSelf, int index, bool bFlag);

// Applies the element handler and then the follow-up.  src: reasoned name
void TESObjectARMA::SetBipedModel(int aeSex, void* apModelName)
{
    BGSModelMaterialSwap* pElement = &m_elements[aeSex];
    pElement->m_pVTable->Apply(pElement, apModelName);
    TESObjectARMA_UpdateBipedFacebonesModel(this, aeSex, true);
}
}   // namespace ns_TESObjectARMA_SetBipedModel

// @f4 0x14032f260  shared/tesforms/objects/TESObjectARMA.cpp:562
namespace ns_TESObjectARMA_UpdateBipedFacebonesModel {
// 260-character formatting buffer. FormatFixedString260 writes the formatted
// text into it and leaves the resulting character pointer in "text".
class FixedStringBuffer260
{
public:
    FixedStringBuffer260() : text(0), length(0) {}
    char buffer[260];   // +0x000
    char* text;         // +0x108
    uint32_t length;    // +0x110
};

namespace BSResource
{
    struct ID
    {
        ID(const char* name);
        int8_t unk_00[0x10];
    };

    class IEntryDB
    {
    public:
        bool ExistsIn(const ID& id) const;
    };
}

class TESNPC
{
public:
    static void GetChargenModelName(char* buffer, unsigned int size, const char* model, bool unk);
};

int FormatFixedString260(FixedStringBuffer260* out, const char* format, ...);

extern BSResource::IEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

// Model data stored once per gender slot.
class TESModel
{
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual const char* GetModelName();
    uint8_t unk_08[0x24];
    uint8_t flags;      // +0x2c
    uint8_t unk_2d[0x13];
};

// Model swap slot paired with each model, also one per gender.
class BGSModelMaterialSwap
{
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent() throw();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void GetModel();
    virtual void SetModelName(const char* name);
    uint8_t unk_08[0x38];
};

class TESObjectARMA
{
public:
    uint8_t unk_00[0x50];
    TESModel models[2];       // +0x50
    BGSModelMaterialSwap swaps[2];    // +0xd0
public:
    void UpdateBipedFacebonesModel(int index, bool useChargen);
};

void TESObjectARMA::UpdateBipedFacebonesModel(int aSex, bool aSearchResources)
{
    TESModel* model = &models[aSex];
    const char* source = model->GetModelName();
    if (!source || !*source)
        return;

    char faceBonesFile[260] = {0};
    bool exists = model->flags & 1;
    if (aSearchResources)
    {
        FixedStringBuffer260 fullFaceBonesPath;
        if (faceBonesFile[0] == 0)
            TESNPC::GetChargenModelName(faceBonesFile, 260, source, false);
        FormatFixedString260(&fullFaceBonesPath, "Meshes\\%s", faceBonesFile);
        const char* pathText = fullFaceBonesPath.text;
        if (pathText == 0) pathText = "";
        BSResource::IEntryDB* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        exists = db->ExistsIn(BSResource::ID(pathText));
    }

    if (exists != false)
    {
        if (!faceBonesFile[0])
            TESNPC::GetChargenModelName(faceBonesFile, 260, source, false);
        swaps[aSex].SetModelName(faceBonesFile);
        model->flags |= 1;
    }
    else
    {
        swaps[aSex].SetModelName("");
        model->flags &= ~1;
    }
}
}   // namespace ns_TESObjectARMA_UpdateBipedFacebonesModel

// @f4 0x14032f3b0  shared/tesforms/objects/TESObjectARMA.cpp:610
namespace ns_TESObjectARMA_ImportBoneScaleModifiers {
class BSFixedString {
public:
  const void *pData;
  BSFixedString(const char *) throw();
  ~BSFixedString() throw();
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A(float a, float b, float c) {
    x = a;
    y = b;
    z = c;
  }
  explicit NiPoint3A(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  bool nearlyEqual(const NiPoint3A &other) const {
    __m128 difference = _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
    __m128 magnitude =
        _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), difference), difference);
    return (_mm_movemask_ps(_mm_cmple_ps(magnitude, _mm_set1_ps(0.0001f))) &
            7) == 7;
  }
};
extern NiPoint3 NiPoint3_ZERO;
extern const char str_empty[];
namespace BSResource {
class NameContext {
public:
  char cBuff[260];
  const char *pName;
};
} // namespace BSResource
namespace BSModelDB {
class NameContext : public BSResource::NameContext {
public:
  NameContext(const char *) throw();
  ~NameContext() throw();
};
} // namespace BSModelDB
namespace Json {
enum ValueType { nullValue };
class Value {
public:
  void *value_;
  unsigned type_;
  void *comments_;
  size_t start_, limit_;
  Value(ValueType) throw();
  ~Value() throw();
  unsigned size() const throw();
  Value &operator[](unsigned) throw();
  const Value &operator[](const char *) const throw();
  const char *asCString() const throw();
  float asFloat() const throw();
};
} // namespace Json
bool ReadJSONFile(const char *, Json::Value &) throw();
int FormatTextBuffer(char *, size_t, const char *, ...) throw();
extern bool FilePathUtilities_SplitExt(const char *, BSStaticStringT<260> &,
                          BSStaticStringT<260> &) throw();
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool) throw();
static inline MemoryManager *memoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}
extern char BSTScatterTableKernel_deadbeef_BSFixedString_NiPoint3;
struct ScaleKernel;
struct NoOpPreviousValue {};
extern void BSTScatterTableBase_dtor_BSFixedString_NiPoint3(ScaleKernel *) throw();
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned) throw();
extern bool BSTScatterTableKernel_SetAt_BSFixedString_NiPoint3_NoOpPreviousValueFunctor(ScaleKernel *, void *, unsigned,
                          const BSFixedString &, const NiPoint3 &,
                          NoOpPreviousValue &) throw();
extern void BSTScatterTableBase_Rehash_BSFixedString_NiPoint3(ScaleKernel *) throw();
struct ScaleKernel {
  unsigned allocatorState, capacity, freeCount, freeOffset;
  void *sentinel, *allocator, *entries;
  ScaleKernel()
      : capacity(0), freeCount(0), freeOffset(0), sentinel(&BSTScatterTableKernel_deadbeef_BSFixedString_NiPoint3),
        entries(0) {}
  void Set(const BSFixedString &key, const NiPoint3 &point) {
    unsigned hash;
    NoOpPreviousValue previous;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
    unsigned bucketHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_NiPoint3_NoOpPreviousValueFunctor(this, entries, bucketHash, key, point, previous))
      BSTScatterTableBase_Rehash_BSFixedString_NiPoint3(this);
  }
};
class ScaleMap {
public:
  void *policy;
  ScaleKernel kernel;
  __forceinline void *operator new(size_t n) throw() {
    return MemoryManager_Allocate(memoryManager(), n, 0, false);
  }
  void operator delete(void *p) throw() {
    MemoryManager_Deallocate(memoryManager(), p, false);
  }
  ~ScaleMap() { BSTScatterTableBase_dtor_BSFixedString_NiPoint3(&kernel); }
};
class BGSModelMaterialSwap {
public:
  struct Methods {
    void *base[7];
    const char *(*GetModel)(BGSModelMaterialSwap *);
  } *methods;
  char modelData[56];
};
class TESObjectARMA {
public:
  char formData[80];
  BGSModelMaterialSwap bipedModel[2];
  char otherModels[328];
  ScaleMap *pScaleModifiers[2];
  bool ImportBoneScaleModifiers(SEX, bool);
};
// src: PC_PDB_2019 0x14032f3b0
bool TESObjectARMA::ImportBoneScaleModifiers(SEX aeSex, bool aClearIfNotFound) {
  if (aClearIfNotFound && pScaleModifiers[aeSex]) {
    delete pScaleModifiers[aeSex];
    pScaleModifiers[aeSex] = 0;
  }
  bool imported = false;
  BGSModelMaterialSwap &model = bipedModel[aeSex];
  const char *name = model.methods->GetModel(&model);
  if (name && *name) {
    BSStaticStringT<260> cpath, cext;
    FilePathUtilities_SplitExt(name, cpath, cext);
    BSModelDB::NameContext ctx(cpath.c_str());
    char cbuf[260];
    FormatTextBuffer(cbuf, sizeof(cbuf), "%s.sclp", ctx.pName);
    Json::Value kroot(Json::nullValue);
    if (ReadJSONFile(cbuf, kroot) && kroot.size()) {
      delete pScaleModifiers[aeSex];
      pScaleModifiers[aeSex] = new ScaleMap;
      unsigned count = kroot.size();
      for (unsigned i = 0; i < count; ++i) {
        const Json::Value &entry = kroot[i];
        BSFixedString cbone(entry["Name"].asCString());
        const Json::Value &scale = entry["Scale"];
        NiPoint3A kvec(scale["x"].asFloat() - 1.0f, scale["y"].asFloat() - 1.0f,
                       scale["z"].asFloat() - 1.0f);
        if (!kvec.nearlyEqual(NiPoint3A(NiPoint3_ZERO)))
          pScaleModifiers[aeSex]->kernel.Set(cbone, kvec);
        imported = true;
      }
    }
  }
  return imported;
}
}   // namespace ns_TESObjectARMA_ImportBoneScaleModifiers

// @f4 0x14032f810  shared/tesforms/objects/TESObjectARMA.cpp:694
namespace ns_TESObjectARMA_UpdateRangeValues {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
bool TESModelDB_ExistsIn(const char* path);

struct BGSModelMaterialSwap {
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual const char* GetName();
    char pad[0x38];
};

struct TESObjectARMA {
    char pad0[0x42];
    uint8_t counts[2];
    char pad1[0x50 - 0x44];
    BGSModelMaterialSwap slots[2];

    void TESObjectARMA_UpdateRangeValues();
};

void TESObjectARMA::TESObjectARMA_UpdateRangeValues()
{
    for (int i = 0; i < 2; ++i) {
        int idx = i & 1;
        uint8_t count = 0;
        const char* name = slots[idx].GetName();
        if (name && *name) {
            size_t len = strlen(name);
            if (name[len - 6] == '_') {
                char psearch[260];
                FormatTextBuffer(psearch, 260, "%s\\%s", "Meshes", name);
                size_t n = strlen(psearch);
                for (count = 0; count <= 9; ++count) {
                    psearch[n - 5] = (char)('0' + count);
                    if (!TESModelDB_ExistsIn(psearch))
                        break;
                }
            }
        }
        counts[idx] = count;
    }
}
}   // namespace ns_TESObjectARMA_UpdateRangeValues

// @f4 0x14032f910  shared/tesforms/objects/TESObjectARMA.cpp:739
namespace ns_TESObjectARMA_GetTextureCount {
void* BGSListForm_QSizeOfArray(void* entry);

class TESObjectARMA {
public:
    void* TESObjectARMA_GetTextureCount(int index);
};

void* TESObjectARMA::TESObjectARMA_GetTextureCount(int aeSex)
{
    void* entry = ((void**)(this + 0x1e0))[aeSex];
    if (entry != nullptr)
    {
        return BGSListForm_QSizeOfArray(entry);
    }
    return nullptr;
}
}   // namespace ns_TESObjectARMA_GetTextureCount

// @f4 0x14032f930  shared/tesforms/objects/TESObjectARMA.cpp:582
struct Object;
struct Arg2;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Arg2
{
	unsigned __int64 u0;
};

Object* TESObjectARMA_lambda_5bbfc2ca_ctor(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	apThis->u0 = auiArg1;
	apThis->u8 = apArg2->u0;
	return apThis;
}

// @f4 0x14032f950  shared/tesforms/objects/TESObjectARMA.cpp:576
// TESNPC::GetChargenModelName  // src: PDB 1.10.155
void TESNPC_GetChargenModelName(char* nameBuffer, unsigned int bufferSize, char* modelName, bool useDefault);

// <lambda_5bbfc2ca2213cd11744c5fe683b51275>::operator()  // src: PDB 1.10.155
// Fills the chargen model name buffer when it is empty and returns it.
char* TESObjectARMA_lambda_5bbfc2ca_operator_call(char** capture)
{
    char* nameBuffer = capture[0];
    if (*nameBuffer == 0)
        TESNPC_GetChargenModelName(nameBuffer, 0x104u, capture[1], false);
    return capture[0];
}

// @f4 0x14032f9a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectARMA_lambda_23ff41c2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectARMA_lambda_23ff41c2_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectARMA_lambda_23ff41c2_operator_call

// @f4 0x14032fa20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectARMA_lambda_682205f3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectARMA_lambda_682205f3_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectARMA_lambda_682205f3_operator_call

// @f4 0x14032faa0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectARMA_lambda_3145ecc9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectARMA_lambda_3145ecc9_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectARMA_lambda_3145ecc9_operator_call

// @f4 0x14032fb30  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectARMA_lambda_23f25ee9_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x14032fb50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectARMA_lambda_23f25ee9_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESObjectARMA_lambda_23f25ee9_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectARMA_lambda_23f25ee9_helper_func_cdecl

// @f4 0x14032fbc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectARMA_lambda_2b61371f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectARMA_lambda_2b61371f_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESObjectARMA_lambda_2b61371f_operator_call

// @f4 0x14032fc10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectARMA_lambda_2b61371f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectARMA_lambda_2b61371f_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESObjectARMA_lambda_2b61371f_helper_func_cdecl

// @f4 0x14032fc70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectARMA_lambda_1e444ad6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectARMA_lambda_1e444ad6_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESObjectARMA_lambda_1e444ad6_operator_call

// @f4 0x14032fcc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectARMA_lambda_1e444ad6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectARMA_lambda_1e444ad6_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESObjectARMA_lambda_1e444ad6_helper_func_cdecl

// @f4 0x14032fec0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiPoint3_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSFixedString_NiPoint3(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_NiPoint3_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_NiPoint3_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_NiPoint3_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSFixedString_NiPoint3(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiPoint3_BSTScatterTableKernel

// @f4 0x14032ff60  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESRace_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESRace_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESRace_BSTArrayHeapAllocator_ctor

// @f4 0x140330020  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_NiPoint3_ctor {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);


struct Result {
    BSFixedString str;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" Result* BSTScatterTableDefaultKVStorage_BSFixedString_NiPoint3_ctor(Result* self, const void* aKey, const uint32_t* aValue)
{
    BSFixedString_ctor_2(&self->str, aKey);
    self->unk08 = aValue[0];
    self->unk0c = aValue[1];
    self->unk10 = aValue[2];
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_NiPoint3_ctor

// @f4 0x140330060  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_NiPoint3 {

// src: reasoned
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* self, const char* text);

// src: reasoned
struct NamedPointEntry {
    BSFixedString name;
    NiPoint3 position;
    void* owner;
};

// src: reasoned
NamedPointEntry* BSTScatterTableEntry_ctor_NiPoint3(NamedPointEntry* self,
                               void* apNext,
                               const char* aKey,
                               const NiPoint3* aValue) {
    BSFixedString_ctor_2(&self->name, aKey);
    self->position = *aValue;
    self->owner = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_NiPoint3

// @f4 0x1403300e0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESObjectARMA_105_ctor {
class TESObjectARMA;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectARMA, 105>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(105, this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectARMA_105_ctor

// @f4 0x1403301b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESRace_BSTArrayHeapAllocator_dtor {
struct TESRace;  // TESRace
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESRace*, BSTArrayHeapAllocator>
struct TESRacePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESRace_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESRacePtrArray::BSTArray_TESRace_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESRace_BSTArrayHeapAllocator_dtor

// @f4 0x1403301f0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESObjectARMA_105_dtor {
class TESObjectARMA;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectARMA, 105>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(105);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectARMA_105_dtor

// @f4 0x140330290
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESObjectARMA_105_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectARMA;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectARMA, 105>* ConcreteFormFactory_TESObjectARMA_105_scalar_deleting_dtor(ConcreteFormFactory<TESObjectARMA, 105>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectARMA, 105>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESObjectARMA_105_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140330300
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESObjectARMA_105_57_1_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectARMA;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectARMA, 105>* ConcreteObjectFormFactory_TESObjectARMA_105_57_1_scalar_deleting_dtor(ConcreteFormFactory<TESObjectARMA, 105>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectARMA, 105>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectARMA_105_57_1_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140330370
namespace ns_TESObjectARMA_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESObjectARMA_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectARMA_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESObjectARMA_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESObjectARMA_scalar_deleting_dtor

// @f4 0x1403303d0  bscore/BSTArray.inl:602
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_TESRace_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}

// @f4 0x140330430  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESRace_BSTArrayHeapAllocator_AddUninitialized {
struct TESRace;  // TESRace

// BSTArray<TESRace*, BSTArrayHeapAllocator>
struct TESRacePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESRacePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESRace*));
}
}   // namespace ns_BSTArray_TESRace_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140330470  bscore/BSTScatterTable.h:1665
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSFixedString_NiPoint3(void*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(count) * 32, 0, false);
}

// @f4 0x1403304c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESRace_BSTArrayHeapAllocator_Clear {
struct TESRace;  // TESRace

// BSTArray<TESRace*, BSTArrayHeapAllocator>
struct TESRacePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESRacePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESRace_BSTArrayHeapAllocator_Clear

// @f4 0x140330540  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESObjectARMA_105_Create {
class MemoryManager;
class TESObjectARMA;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectARMA* TESObjectARMA_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectARMA, static_cast<ENUM_FORM_ID>(105)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectARMA* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectARMA* ConcreteFormFactory<TESObjectARMA, static_cast<ENUM_FORM_ID>(105)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x228;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESObjectARMA_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESObjectARMA_105_Create

// @f4 0x1403305a0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESObjectARMA_105_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectARMA factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectARMAFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x69);
}
}   // namespace ns_ConcreteFormFactory_TESObjectARMA_105_GetFormID

// @f4 0x1403305b0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESObjectARMA_105_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESObjectARMA_105_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESObjectARMA_105_GetFormName

// @f4 0x1403305c0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_NiPoint3 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry_BSFixedString_NiPoint3(Table* t, Entry* apTable) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &apTable[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_NiPoint3

// @f4 0x140330610  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESObjectARMA_105_57_1_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectARMA factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectARMAFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectARMA_105_57_1_GetObjectCategory

// @f4 0x140330620  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESObjectARMA_105_57_1_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESObjectARMA_105_57_1_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectARMA_105_57_1_GetObjectName

// @f4 0x140330630  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESObjectARMA_105_57_1_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, TESObjectARMA factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_TESObjectARMA_105_57_1_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(57);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectARMA_105_57_1_GetObjectType

// @f4 0x140330640  bscore/BSTScatterTable.h:217
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_NiPoint3(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}

// @f4 0x140330660  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_NiPoint3(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x140330670  bscore/BSTScatterTable.h:701
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable_NiPoint3(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}

// @f4 0x140330690  bscore/BSTArray.inl:1478
namespace ns_BSTArray_TESRace_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_TESRace_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_TESRace_BSTArrayHeapAllocator_MoveItems

// @f4 0x1403306e0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSFixedString_NiPoint3 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSFixedString_NiPoint3_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BSFixedString_NiPoint3(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 24> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSFixedString_NiPoint3_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedString_NiPoint3
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403307f0  bscore/BSTArray.inl:1146
void BSTArray_TESRace_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140330860  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_NiPoint3_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSFixedString_NiPoint3_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_NiPoint3_BSTScatterTableHeapAllocator

// @f4 0x140330a00  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiPoint3_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_NiPoint3_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedString_NiPoint3(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_NiPoint3_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_NiPoint3_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFixedString_NiPoint3(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiPoint3_BSTScatterTableHeapAllocator

// @f4 0x1429c4f00  bscore/bscoremath.h:47
extern float DEG_1_TESObjectARMA;
extern float real_41700000;
extern float DEG_15_TESObjectARMA;

void init_DEG_15_TESObjectARMA()
{
	DEG_15_TESObjectARMA = real_41700000 * DEG_1_TESObjectARMA;
}

// @f4 0x1429c4f20  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESObjectARMA {
extern float DEG_TO_RAD_TESObjectARMA;
extern float DEG_1_TESObjectARMA;

void init_DEG_1_TESObjectARMA()
{
    DEG_1_TESObjectARMA = DEG_TO_RAD_TESObjectARMA;
}
}   // namespace ns_init_DEG_1_TESObjectARMA

// @f4 0x1429c4f40  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESObjectARMA[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectARMA()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESObjectARMA, 0);
}

// @f4 0x1429c5010  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectARMA {
extern float fHk2BSScaleSC_TESObjectARMA;
extern float fBS2HkScaleSC_TESObjectARMA;

float init_bhkConvert_fBS2HkScaleSC_TESObjectARMA()
{
    fBS2HkScaleSC_TESObjectARMA = 1.0f / fHk2BSScaleSC_TESObjectARMA;
    return 1.0f / fHk2BSScaleSC_TESObjectARMA;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectARMA

// @f4 0x1429c5030  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectARMA {
extern float DEG_15_TESObjectARMA;
extern float fMaxAngleToConsiderForwardC_TESObjectARMA;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectARMA()
{
    fMaxAngleToConsiderForwardC_TESObjectARMA = DEG_15_TESObjectARMA;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectARMA

// @f4 0x1429c5050  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectARMA {
extern float DEG_1_TESObjectARMA;
extern float fSmallAngleS_TESObjectARMA;

void init_Movement_Constants_fSmallAngleS_TESObjectARMA()
{
    fSmallAngleS_TESObjectARMA = DEG_1_TESObjectARMA;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectARMA

// @f4 0x1429c5070  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectARMA {
extern float DEG_1_TESObjectARMA;
extern float fSmallAngleSpeedS_TESObjectARMA;

void init_Movement_Constants_fSmallAngleSpeedS_TESObjectARMA()
{
    fSmallAngleSpeedS_TESObjectARMA = DEG_1_TESObjectARMA;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectARMA

// @f4 0x1429c5090  shared/tesforms/objects/TESObjectARMA.cpp:44
extern void* sArmorAddOnFactory;
extern void* ConcreteObjectFormFactory_TESObjectARMA_105_57_1_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sArmorAddOnFactory();
int atexit_atonexit(void (*apFunc)());

void init_sArmorAddOnFactory()
{
	IFormFactory_RegisterFormFactory(0x69, &sArmorAddOnFactory);
	sArmorAddOnFactory = ConcreteObjectFormFactory_TESObjectARMA_105_57_1_vftable;
	atexit_atonexit(atexit_sArmorAddOnFactory);
}

// @f4 0x1429c50c0  bshavok/bhkconvert.h:61
extern "C" float fBS2HkScaleSC_TESObjectARMA;
extern "C" float vBS2HkScaleSC_TESObjectARMA;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESObjectARMA;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESObjectARMA;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESObjectARMA()
{
    float v = fBS2HkScaleSC_TESObjectARMA;
    vBS2HkScaleSC_TESObjectARMA = v;
    vBS2HkScaleSC_m128_f32_1_TESObjectARMA = v;
    vBS2HkScaleSC_m128_f32_2_TESObjectARMA = v;
}

// @f4 0x1429c50f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectARMA {
extern "C" float fHk2BSScaleSC_TESObjectARMA;
extern "C" float vHk2BSScaleSC_TESObjectARMA;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESObjectARMA;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESObjectARMA;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESObjectARMA()
{
    float v = fHk2BSScaleSC_TESObjectARMA;
    vHk2BSScaleSC_TESObjectARMA = v;
    vHk2BSScaleSC_m128_f32_1_TESObjectARMA = v;
    vHk2BSScaleSC_m128_f32_2_TESObjectARMA = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectARMA

// @f4 0x142b64930

// one slot of a table of 0x200000 handle entries (16 bytes each)
struct HandleTableEntry {
    BSHandleRefObject* object;
    uint64_t bits;
};

extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// src: reasoned name (drops the reference of every slot in the table, last slot first)
void ReleaseHandleTableEntries()
{
    int count = 0x200000 - 1;
    HandleTableEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    do {
        --entry;
        if (entry->object)
            entry->object->DecRefCount();
    } while (--count >= 0);
}
