// Functions of shared/misc/BGSInteractionUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/BSTArrayIterator.h"
#include "SEX.h"
#include "types/ScrapHeap.h"
#include "types/TESRace.h"
#include "types/IAnimationEventDataForEachFunctor.h"
#include "types/ClipGeneratorData.h"
#include "types/BoundAnimationData.h"

// @f4 0x140199410  shared/misc/BGSInteractionUtils.cpp:483
namespace ns_InteractionUtils_CollectActionIdlesAndInteractionData {
class BSFixedString {
public:
  ~BSFixedString() throw();
  const char *data;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
  BSScrapArrayAllocator() throw() : pScrapHeap(0), data(0), capacity(0) {}
  void Deallocate() throw();
  ScrapHeap* pScrapHeap;
  void *data;
  unsigned int capacity;
};

extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, const BSTArrayBase::IAllocatorFunctor &arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray(unsigned int auiReserveSize) throw() {
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(T));
  }
  void DestructItems(unsigned aiStartIndex, unsigned aiCount) throw() {
    T *item = static_cast<T *>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
      item->~T();
  }
  ~BSScrapArray() throw() {
    if (data) {
      DestructItems(0, size);
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

struct BGSBehaviorRootData {
  BSFixedString BehaviorRootFilename;
  BSFixedString BehaviorRootName;
  SubgraphIdentifier Identifier;
  bool bActive;
};
struct CollectQualifyingIdlesHelperData {
  void *pIdle;
  BSFixedString First;
  BSFixedString Second;
  void *pExtra;
};
namespace InteractionUtils {
struct InteractionData;
}

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned int formFlags, formID;
};
class TESRace : public TESForm {};
class TESObjectREFR {
public:
  virtual void v000() const;
  virtual void GetFormComponentType() const;
  virtual void InitializeDataComponent() const;
  virtual void ClearDataComponent() const;
  virtual void InitComponent() const;
  virtual void v005() const;
  virtual void v006() const;
  virtual void InitializeData() const;
  virtual void ClearData() const;
  virtual void Load() const;
  virtual void LoadPartial() const;
  virtual void LoadEdit() const;
  virtual void CreateDuplicateForm() const;
  virtual void AddChange() const;
  virtual void RemoveChange() const;
  virtual void FindInFileFast() const;
  virtual void CheckSaveGame() const;
  virtual void SaveGame() const;
  virtual void LoadGame() const;
  virtual void InitLoadGame() const;
  virtual void FinishLoadGame() const;
  virtual void Revert() const;
  virtual void InitItemImpl() const;
  virtual void GetRevertFile() const;
  virtual void GetDescriptionOwnerFile() const;
  virtual void GetSavedFormType() const;
  virtual void GetFormDetailedString() const;
  virtual void GetKnown() const;
  virtual void GetRandomAnim() const;
  virtual void GetPlayable() const;
  virtual void IsHeadingMarker() const;
  virtual void IsHeadtrackMarker() const;
  virtual void GetDangerous() const;
  virtual void QHasCurrents() const;
  virtual void GetObstacle() const;
  virtual void QIsLODLandObject() const;
  virtual void GetOnLocalMap() const;
  virtual void GetMustUpdate() const;
  virtual void SetOnLocalMap() const;
  virtual void GetIgnoredBySandbox() const;
  virtual void SetDelete() const;
  virtual void SetAltered() const;
  virtual void SaveObjectBound() const;
  virtual void LoadObjectBound() const;
  virtual void SavePreviewTransform() const;
  virtual void LoadPreviewTransform() const;
  virtual void IsBoundObject() const;
  virtual void IsObject() const;
  virtual void IsMagicItem() const;
  virtual void IsWater() const;
  virtual void v032() const;
  virtual void v033() const;
  virtual void GetRefCount() const;
  virtual void GetTextForParsedSubTag() const;
  virtual void Copy() const;
  virtual void BelongsInGroup() const;
  virtual void CreateGroupData() const;
  virtual void GetFormEditorIDLength() const;
  virtual void GetFormEditorID() const;
  virtual void SetFormEditorID() const;
  virtual void IsParentForm() const;
  virtual void IsParentFormTree() const;
  virtual void IsFormTypeChild() const;
  virtual void LoopingActivate() const;
  virtual void Activate() const;
  virtual void SetFormID() const;
  virtual void GetObjectTypeName() const;
  virtual void QAvailableInGame() const;
  virtual void GetObjectTemplate() const;
  virtual void GetPreviewTransform() const;
  virtual void GetSoundTagComponent() const;
  virtual void GetFilledSlots() const;
  virtual void GetFilledSlotsImpl() const;
  virtual void GetDesirability() const;
  virtual void Predestroy() const;
  virtual void PreModelLoaderQueueing() const;
  virtual void v04c() const;
  virtual void v04d() const;
  virtual void IsTalking() const;
  virtual void ForceEditorLocation() const;
  virtual void Update3DPosition() const;
  virtual void UpdateSoundCallBack() const;
  virtual void SetDialoguewithPlayer() const;
  virtual void AddDynamicIdleCRC() const;
  virtual void GetPreviousDynamicIdleCRCS() const;
  virtual void GetFullLODRef() const;
  virtual void SetFullLODRef() const;
  virtual void GetSequencer() const;
  virtual void QCanUpdateSync() const;
  virtual void GetAllowPromoteToPersistent() const;
  virtual void DoesFloat() const;
  virtual void CheckForCurrentAliasPackage() const;
  virtual void GetCurrentScene() const;
  virtual void SetCurrentScene() const;
  virtual void UpdateInDialogue() const;
  virtual void GetExclusiveBranch() const;
  virtual void SetExclusiveBranch() const;
  virtual void StopCurrentDialogue() const;
  virtual void FadeCurrentDialogue() const;
  virtual void PauseCurrentDialogue() const;
  virtual void ResumeCurrentDialogue() const;
  virtual void SetActorCause() const;
  virtual void GetActorCause() const;
  virtual void GetActorWidthOrRefDiameter() const;
  virtual void GetActorHeightOrRefBound() const;
  virtual void GetStartingAngle() const;
  virtual void GetStartingLocation() const;
  virtual void SetStartingPosition() const;
  virtual void UpdateRefLight() const;
  virtual void RemoveItem() const;
  virtual void AddWornOutfitImpl() const;
  virtual void AddWornItem() const;
  virtual void v070() const;
  virtual void v071() const;
  virtual void SetEquipStateLocked() const;
  virtual void SendContainerChangedEvent() const;
  virtual void UnequipArmorFromSlot() const;
  virtual void RemoveAllObjectsWorn() const;
  virtual void PostRemoveWornObject() const;
  virtual void Set3DUpdateFlag() const;
  virtual void ClearAll3DUpdateFlags() const;
  virtual void AdjustItemWeight() const;
  virtual void AddObjecttoContainer() const;
  virtual void GetLookingAtLocation() const;
  virtual void GetMagicCaster() const;
  virtual void GetMagicTarget() const;
  virtual void IsChild() const;
  virtual void GetTemplateActorBase() const;
  virtual void SetTemplateActorBase() const;
  virtual void GetFaceNodeSkinned() const;
  virtual void GetFaceNode() const;
  virtual void ClampToGround() const;
  virtual void DetachHavok() const;
  virtual void InitHavok() const;
  virtual void Load3D() const;
  virtual void Release3DRelatedData() const;
  virtual void Set3D() const;
  virtual void ShouldBackgroundClone() const;
  virtual void IsReadyForAttach() const;
  virtual void v08b() const;
  virtual void v08c() const;
  virtual void GetFullyLoaded3D() const;
  virtual void Is3rdPersonVisible() const;
  virtual void PopulateGraphProjectsToLoad() const;
  virtual void GetTESModel() const;
  virtual TESRace *GetVisualsRace() const throw();
  virtual void GetPhysicsTransform() const;
  virtual void GetBoundMin() const;
  virtual void GetBoundMax() const;
  virtual void GetBehaviorRootNameOverrides() const;
  virtual void GetBehaviorRootNameReplacement() const;
  virtual bool GetBehaviorRootData(bool abOnlyCollectActiveRoots, BSScrapArray<BGSBehaviorRootData> &arBehaviorRoots) const throw();
};
enum DEFAULT_OBJECT : int {};
struct EVENT_COLLECT_FILTER;

extern bool CollectQualifyingIdlesForBehaviors(const BSScrapArray<BGSBehaviorRootData> &arRootA, const unsigned int &arRaceIDC, DEFAULT_OBJECT eAction, const TESObjectREFR *apActionRef, const TESObjectREFR *apActivatedRef, const EVENT_COLLECT_FILTER *apFilter, bool abIgnoreConditionsC, BSScrapArray<CollectQualifyingIdlesHelperData> &arIdleA) throw();
extern bool CreateInteractionDataForIdles_BSScrapArray_CollectQualifyingIdlesHelperData(const BSScrapArray<CollectQualifyingIdlesHelperData> &arIdleA, BSScrapArray<InteractionUtils::InteractionData> &arEntryDataA) throw();

namespace InteractionUtils {
bool CollectActionIdlesAndInteractionData(const TESObjectREFR &arActorC, const TESObjectREFR *apTargetRefrC, unsigned int auiAction, bool abOnlyCollectActiveRoots, BSScrapArray<InteractionData> &arIdleDataA);

// src: PC_PDB_2019 0x140199410
bool CollectActionIdlesAndInteractionData(const TESObjectREFR &arActorC, const TESObjectREFR *apTargetRefrC, unsigned int auiAction, bool abOnlyCollectActiveRoots, BSScrapArray<InteractionData> &arIdleDataA) {
  bool bresult = false;
  BSScrapArray<BGSBehaviorRootData> rootDataA(16);
  BSScrapArray<CollectQualifyingIdlesHelperData> idleDataA(32);
  TESRace *prace = arActorC.GetVisualsRace();
  if (arActorC.GetBehaviorRootData(abOnlyCollectActiveRoots, rootDataA) && prace) {
    unsigned int uiRaceID = prace->formID;
    if (CollectQualifyingIdlesForBehaviors(rootDataA, uiRaceID, static_cast<DEFAULT_OBJECT>(auiAction), &arActorC, apTargetRefrC, 0, false, idleDataA))
      bresult = CreateInteractionDataForIdles_BSScrapArray_CollectQualifyingIdlesHelperData(idleDataA, arIdleDataA);
  }
  return bresult;
}
}
}   // namespace ns_InteractionUtils_CollectActionIdlesAndInteractionData

// @f4 0x140199b60  shared/misc/BGSInteractionUtils.cpp:547
namespace ns_InteractionUtils_GetInteractionDataForIdle {
// src: PC_PDB_2019 0x140199b60

extern "C" {
    void BSTArrayBase_ctor(void* arrayBase);
    bool BSTArrayBase_InitialReserve(void* arrayBase, void const* functor, uint32_t count, uint32_t itemSize);
    bool BSTArrayBase_SetAllocSize(void* arrayBase, void const* functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);
    void BSTArrayBase_dtor(void* arrayBase);
    bool CreateInteractionDataForIdles_BSScrapArray_CollectQualifyingIdlesHelperData(void const* interactionIdleA, void* arIdleDataA);
}

class TESIdleForm;

class BSFixedString {
public:
    void* pData;
    ~BSFixedString();
};


struct BGSBehaviorRootData {
    BSFixedString str0;
    BSFixedString str8;
    SubgraphIdentifier subGraphId;
    bool bFlag;
};

struct CollectQualifyingIdlesHelperData {
    SubgraphIdentifier subGraphId;
    BSFixedString str08;
    BSFixedString str10;
    const TESIdleForm* pIdle;
};

namespace InteractionUtils {
    struct InteractionData {
        char pad[0x38];
    };
}

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;
    void* data;
    uint32_t capacity;

    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}
    void Deallocate();
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(uint32_t a_capacity = 0) {
        BSTArrayBase_ctor(static_cast<BSTArrayBase*>(this));
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        BSTArrayBase_InitialReserve(static_cast<BSTArrayBase*>(this), &functor, a_capacity, sizeof(T));
    }

    ~BSTArray() {
        if (this->data) {
            DestructItems(0, this->size);
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
    }

    void DestructItems(uint32_t a_start, uint32_t a_count) {
        T* p = (T*)this->data + a_start;
        for (uint32_t i = 0; i < a_count; ++i) {
            p[i].~T();
        }
    }
    void Reserve(uint32_t a_count) {
        if (this->size + a_count > this->capacity) {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            BSTArrayBase_SetAllocSize(static_cast<BSTArrayBase*>(this), &functor, this->capacity, this->size + a_count, sizeof(T));
        }
    }

    T* begin() {
        T* p = (T*)this->data;
        if (this->size == 0) {
            p = 0;
        }
        return p;
    }

    T* end() {
        if (!this->size) {
            return 0;
        }
        return (T*)this->data + this->size;
    }

    const T* begin() const {
        const T* p = (const T*)this->data;
        if (this->size == 0) {
            p = 0;
        }
        return p;
    }

    const T* end() const {
        if (!this->size) {
            return 0;
        }
        return (const T*)this->data + this->size;
    }

    template <class A1, class A2, class A3, class A4>
    uint32_t Add(A1&& a1, A2&& a2, A3&& a3, A4&& a4);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray(uint32_t a_capacity = 0) : BSTArray<T, BSScrapArrayAllocator>(a_capacity) {}
};

class TESObjectREFR {
public:
    virtual void dummy_0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void dummy_5();
    virtual void dummy_6();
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
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void dummy_50();
    virtual void dummy_51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void dummy_76();
    virtual void dummy_77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void dummy_112();
    virtual void dummy_113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void dummy_139();
    virtual void dummy_140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>&) const;
};

namespace InteractionUtils {
    bool GetInteractionDataForIdle(
        const TESObjectREFR& arActorC,
        const TESIdleForm& arIdleForm,
        const BSFixedString& arDynamicAnimationName,
        BSScrapArray<InteractionUtils::InteractionData>& arIdleDataA
    )
    {
        bool result = false;
        BSScrapArray<BGSBehaviorRootData> rootDataA(16);
        BSScrapArray<CollectQualifyingIdlesHelperData> interactionIdleA(32);

        if (arActorC.GetBehaviorRootData(true, rootDataA)) {
            for (const auto& rootData : rootDataA) {
                interactionIdleA.Add(arIdleForm, rootData.str8, arDynamicAnimationName, rootData.subGraphId);
            }

            arIdleDataA.Reserve(interactionIdleA.size);
            result = CreateInteractionDataForIdles_BSScrapArray_CollectQualifyingIdlesHelperData(&interactionIdleA, &arIdleDataA);
        }

        return result;
    }
}
}   // namespace ns_InteractionUtils_GetInteractionDataForIdle

// @f4 0x140199fd0  shared/misc/BGSInteractionUtils.cpp:638
namespace ns_InteractionUtils_CollectCombatData_SubgraphIdentifier {
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayBase_SetAllocSize(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiOldCapacity, uint32_t auiNewCapacity, uint32_t auiItemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray()
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        BSTArrayBase_ctor(this);
    }
    BSScrapArray(uint32_t auiCount)
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        T* pItems = (T*)pBuffer;
        if (pItems)
        {
            if (size) { uint64_t i = size; do { pItems->~T(); ++pItems; } while (--i); }
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)pBuffer)[auiIndex]; }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, uiBufferSize, sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = &((T*)pBuffer)[uiIndex];
            new (pItem) T(arItem);
        }
    }

    void reserve(uint32_t auiCount)
    {
        if (auiCount > uiBufferSize)
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            BSTArrayBase_SetAllocSize(this, functor, uiBufferSize, auiCount, sizeof(T));
        }
    }
};

class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};



struct Unknown_SubGraphArray;
struct Unknown_RootArray;

bool CreateIdleRootArray(const TESRace& arRace, SEX aeSex, const Unknown_SubGraphArray& arSubGraphs, Unknown_RootArray& arRoots);

struct IdleRootData
{
    BSFixedString strRoot;
    BSFixedString strProject;
    void* pData;
    uint64_t uiFlags;
};

class AnimationEventDataFunctor_IAnimationEventDataForEachFunctor_dtor
{
public:
    virtual void Visit();
    ~AnimationEventDataFunctor_IAnimationEventDataForEachFunctor_dtor();
};


namespace AnimationEventLookupSingleton
{
    bool ForEachImportantEventData(const BSFixedString& arProject, IAnimationEventDataForEachFunctor& arFunctor);
}

namespace InteractionUtils
{
    struct InteractionCombatData
    {
        char pad00[0x28];
    };

    bool CollectCombatData(const TESRace& arRace, SEX aeSex, const SubgraphIdentifier& arIdentifierC, BSScrapArray<InteractionCombatData>& arCombatData);
}

struct InteractionCombatDataCollectFunctor : public IAnimationEventDataForEachFunctor
{
    InteractionCombatDataCollectFunctor(void* const& apData, BSScrapArray<InteractionUtils::InteractionCombatData>& arCombatData)
        : pData(apData), pCombatData(&arCombatData), bFound(false) {}
    virtual void Visit();

    void* pData;
    BSScrapArray<InteractionUtils::InteractionCombatData>* pCombatData;
    bool bFound;
};

// src: PC_PDB_2019 0x140199fd0
bool InteractionUtils::CollectCombatData(const TESRace& arRace, SEX aeSex, const SubgraphIdentifier& arIdentifierC, BSScrapArray<InteractionCombatData>& arCombatData)
{
    bool bResult = false;
    BSScrapArray<SubgraphIdentifier> subGraphIDA(16);
    BSScrapArray<IdleRootData> rootDataA(16);
    subGraphIDA.push_back(arIdentifierC);
    if (CreateIdleRootArray(arRace, aeSex, (const Unknown_SubGraphArray&)subGraphIDA, (Unknown_RootArray&)rootDataA))
    {
        arCombatData.reserve(arCombatData.size + 32);
        for (uint32_t i = 0; i < rootDataA.size; ++i)
        {
            IdleRootData& rData = rootDataA[i];
            InteractionCombatDataCollectFunctor collectFunctor(rData.pData, arCombatData);
            AnimationEventLookupSingleton::ForEachImportantEventData(rData.strProject, collectFunctor);
            bResult = collectFunctor.bFound || bResult;
        }
    }
    return bResult;
}
}   // namespace ns_InteractionUtils_CollectCombatData_SubgraphIdentifier

// @f4 0x1401a1e60  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_InteractionData {
extern void BSTArrayBase_dtor(BSTArrayBase*);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace AnimationSystemUtils {
    struct UtilsClipData;
}
extern void AnimationSystemUtils_UtilsClipData_dtor(AnimationSystemUtils::UtilsClipData*);
namespace AnimationSystemUtils {
    struct UtilsClipData {
        const ClipGeneratorData* pClipData;
        const BoundAnimationData* pAnimData;
        float playbackParameters[3];
        ~UtilsClipData() { AnimationSystemUtils_UtilsClipData_dtor(this); }
    };
}

class TESIdleForm;
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};
namespace InteractionUtils {
    struct InteractionData {
        BSTArray<AnimationSystemUtils::UtilsClipData, BSScrapArrayAllocator> clips;
        SubgraphIdentifier subgraph;
        BSFixedString event;
        const TESIdleForm* idle;
    };
}

template<class T, class Allocator>
// src: PC_PDB_2019 0x1401a1e60
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    T* item = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~T();
}

template void BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>::DestructItems(unsigned, unsigned);
}   // namespace ns_BSTArray_DestructItems_InteractionData
