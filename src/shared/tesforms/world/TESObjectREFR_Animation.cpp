// Functions of shared/tesforms/world/TESObjectREFR_Animation in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <new>
#include <type_traits>
#include <stdint.h>
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <atomic>
#include <emmintrin.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PolymorphicObject.h"
#include "shared/SourceStruct.h"
#include "NiAVObject.h"
#include "BSTEventSource.h"
#include "BSHandleRefObject.h"
#include "shared/BSStaticStringT.h"
#include "TESObjectREFR.h"
#include "BSTEventSink.h"
#include "BSTArray_inst.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "NiObjectNET.h"
#include "shared/FixedString.h"
#include "fields/TESObjectREFR.h"
#include "types/ScrapHeap.h"
#include "types/NiSwitchNode.h"
#include "types/NiRTTI.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ExtraDataList.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/NiTextKeyExtraData.h"
#include "types/BIPOBJECT.h"
#include "types/ExtraAnimGraphManager.h"
#include "BSReadWriteLock.h"
#include "enums/BSContainer.h"

// @f4 0x140430510  shared/tesforms/world/TESObjectREFR_Animation.cpp:728
namespace ns_TESObjectREFR_PopulateGraphProjectsToLoad {
struct Localm128;
struct TESObjectREFR;
struct TESBoundObject;

struct Localm128
{
	char pad00[0x108];
	unsigned __int64 u108;
	unsigned int u110;
	char pad114[0xc];
};

struct TESObjectREFR
{
	char pad00[0x10];
	unsigned int iFormFlags;
	char pad14[0xcc];
	TESBoundObject* data_pObjectReference;
};

struct TESBoundObject
{
	char pad00[0x1a];
	unsigned char cFormType;
};

unsigned char TESObjectREFR_GetAnimationGraphPath(TESObjectREFR*, unsigned __int64, void*);
void BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add(unsigned __int64, void*);

unsigned char TESObjectREFR_PopulateGraphProjectsToLoad(TESObjectREFR* apThis, unsigned __int64 ap3D, unsigned __int64 arProjectFilenameA)
{
	Localm128 strpath;
	strpath.u108 = 0;
	strpath.u110 = 0;
	TESBoundObject* pe02 = apThis->data_pObjectReference;
	if (pe02)
	{
	if (pe02->cFormType != 0x2b)
	{
	if (!((unsigned char)(apThis->iFormFlags >> 0xe) & 1))
	{
	if (ap3D)
	{
	unsigned char animationGraphPath = TESObjectREFR_GetAnimationGraphPath(apThis, ap3D, &strpath);
	if ((unsigned char)animationGraphPath)
	{
	BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add(arProjectFilenameA, &strpath);
	return 1;
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_TESObjectREFR_PopulateGraphProjectsToLoad

// @f4 0x140430580  shared/tesforms/world/TESObjectREFR_Animation.cpp:1009
namespace ns_TESObjectREFR_SetupAnimationUpdateDataForReference {
struct BSAnimationUpdateData;
class TESObjectREFR;

struct BSAnimationUpdateData
{
	char pad00[0x1a];
	unsigned char bForceUpdate;
};

class TESObjectREFR
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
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
	virtual void V50();
	virtual void V51();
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
	virtual void V76();
	virtual void V77();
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
	virtual void V112();
	virtual void V113();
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
	virtual void V139();
	virtual void V140();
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
	virtual void GetBehaviorRootData();
	virtual void OnHeadInitialized();
	virtual void InitNonNPCAnimation();
	virtual void CheckAndFixSkinAndBoneOrder();
	virtual void ModifyAnimationUpdateData(BSAnimationUpdateData*);
public:
    BSAnimationUpdateData* SetupAnimationUpdateDataForReference(BSAnimationUpdateData& apArg1);
};

unsigned char TESObjectREFR_GetHasMandatoryAnimUpdate();

BSAnimationUpdateData* TESObjectREFR::SetupAnimationUpdateDataForReference(BSAnimationUpdateData& arUpdateData)
{
	unsigned char hasMandatoryAnimUpdate = TESObjectREFR_GetHasMandatoryAnimUpdate();
	arUpdateData.bForceUpdate = (unsigned char)hasMandatoryAnimUpdate;
	ModifyAnimationUpdateData(&arUpdateData);
	return &arUpdateData;
}
}   // namespace ns_TESObjectREFR_SetupAnimationUpdateDataForReference

// @f4 0x1404305c0  shared/tesforms/world/TESObjectREFR_Animation.cpp:813
// The part of the sub-object's vtable this function uses.  src: reasoned name
struct SubObject;

struct SubObjectVtable
{
    void* m_pUnused[0x10 / 8];
    void (*m_pRelease)(SubObject* aSelf);
};

// The sub-object the call is made on.  src: reasoned name
struct SubObject
{
    SubObjectVtable* m_pVtable;  // +0x00
};

// The holder of the sub-object.  src: reasoned name
struct SubHolder
{
    char pad0[0x18];
    SubObject m_sub;  // +0x18
};

// Releases the sub-object.  src: reasoned name
int TESObjectREFR_ProcessEvent_BSActiveGraphIfInactiveEvent(SubHolder* self)
{
    self->m_sub.m_pVtable->m_pRelease(&self->m_sub);
    return 0;
}

// @f4 0x1404305e0  shared/tesforms/world/TESObjectREFR_Animation.cpp:822
namespace ns_TESObjectREFR_ProcessEvent_BSAnimationGraphEvent {

class BSFixedString;
extern BSFixedString *BSFixedString_ctor(BSFixedString *) throw();
extern BSFixedString *BSFixedString_ctor_2(BSFixedString *, const BSFixedString &) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw() { BSFixedString_ctor(this); }
  BSFixedString(const BSFixedString &o) throw() { BSFixedString_ctor_2(this, o); }
  ~BSFixedString() throw() { BSFixedString_dtor(this); }
  unsigned int QLength() const throw();
  bool operator==(const BSFixedString &rhs) const { return data == rhs.data; }
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
  H handle;
  BSPointerHandle() throw();
};

enum BSEventNotifyControl { BSEventNotifyControl_Continue };
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &arEvtC, BSTEventSource<E> *apSource) = 0;
};

class TESObjectREFR;
struct BSAnimationGraphEvent {
  const TESObjectREFR *pHolder;
  BSFixedString tag;
  BSFixedString payload;
};
struct BSActiveGraphIfInactiveEvent;

struct BGSAnimSoundEvent {
  unsigned __int64 uiRefHandle;
  BSFixedString tag;
  BSFixedString sound;
  BSFixedString payload;
  BSPointerHandle<TESObjectREFR> hTarget;
  BGSAnimSoundEvent(const BSPointerHandle<TESObjectREFR> &ahRef, const BSFixedString &arTag, const BSFixedString &arPayload)
      : uiRefHandle(ahRef.handle.uiHandle), tag(arTag), payload(arPayload), hTarget(ahRef) {}
};

namespace BGSAnimSoundStateManager {
bool IsAnimSoundTag(const BSFixedString &arTag, unsigned int aPayloadLen) throw();
BSEventNotifyControl ProcessEvent(const BGSAnimSoundEvent &arEvtC) throw();
}

class BSUtilities {
public:
  static NiAVObject *GetObjectByName(NiAVObject *apScene, const BSFixedString &aName, bool bTestScenegraph, bool abDefer) throw();
};

namespace hknpMotionPropertiesId {
enum Preset { STATIC, DYNAMIC };
}
class TaskQueueInterface {
public:
  void QueueHavokMotionChange(NiAVObject *__restrict ap3D, hknpMotionPropertiesId::Preset aeType, bool abForce) throw();
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;

class BGSOpenCloseForm {
public:
  static bool IsOpenCloseEvent(const BSFixedString &arEvent, bool &arbOpen) throw();
  static bool IsOpenCloseForm(TESForm *apForm) throw();
  static void HandleAnimEnd(TESObjectREFR *apAnimRef, bool abOpen) throw();
};

extern BSFixedString FixedStrings_strGraphDeleting, FixedStrings_strObjectActivated, FixedStrings_strHavokDynamicEvent, FixedStrings_strCullBoneEvent;


class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent> {
public:
  char otherBases[0x78];
  class TESObjectCELL *pParentCell;
  struct {
    char anglesAndLocation[32];
    TESForm *pObjectReference;
  } data;

  virtual NiAVObject *Get3D() const throw();
  BSPointerHandle<TESObjectREFR> GetHandle() throw();
  void InitChildActivates(TESObjectREFR *apActionRef) throw();
  bool SetBoneCulled(const BSFixedString &arBoneNameC, bool abCull) throw();
  virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent &arEvtC, BSTEventSource<BSAnimationGraphEvent> *);

protected:
  void ReleaseAllAnimSounds() throw();
};

// src: PC_PDB_2019 0x1404305e0
BSEventNotifyControl TESObjectREFR::ProcessEvent(const BSAnimationGraphEvent &arEvtC, BSTEventSource<BSAnimationGraphEvent> *) {
  if (BGSAnimSoundStateManager::IsAnimSoundTag(arEvtC.tag, arEvtC.payload.QLength())) {
    BGSAnimSoundStateManager::ProcessEvent(BGSAnimSoundEvent(GetHandle(), arEvtC.tag, arEvtC.payload));
    return BSEventNotifyControl_Continue;
  }
  if (arEvtC.tag == FixedStrings_strGraphDeleting) {
    ReleaseAllAnimSounds();
    return BSEventNotifyControl_Continue;
  }
  if (arEvtC.tag == FixedStrings_strObjectActivated) {
    InitChildActivates(0);
    return BSEventNotifyControl_Continue;
  }
  if (arEvtC.tag == FixedStrings_strHavokDynamicEvent) {
    if (arEvtC.payload.QLength()) {
      BSFixedString nodeToGet(arEvtC.payload);
      NiAVObject *pNode = BSUtilities::GetObjectByName(TESObjectREFR::Get3D(), nodeToGet, true, true);
      if (pNode)
        TaskQueueInterface_pInstance->QueueHavokMotionChange(pNode, hknpMotionPropertiesId::DYNAMIC, true);
      return BSEventNotifyControl_Continue;
    }
  } else if (arEvtC.tag == FixedStrings_strCullBoneEvent && arEvtC.payload.QLength()) {
    SetBoneCulled(arEvtC.payload, true);
    return BSEventNotifyControl_Continue;
  } else {
    bool bopen = false;
    if (BGSOpenCloseForm::IsOpenCloseEvent(arEvtC.tag, bopen) && BGSOpenCloseForm::IsOpenCloseForm(data.pObjectReference))
      BGSOpenCloseForm::HandleAnimEnd(this, bopen);
  }
  return BSEventNotifyControl_Continue;
}
}   // namespace ns_TESObjectREFR_ProcessEvent_BSAnimationGraphEvent

// @f4 0x1404307e0  shared/tesforms/world/TESObjectREFR_Animation.cpp:962
namespace ns_TESObjectREFR_GetBehaviorRootNameOverrides {
class TESObjectREFR;

bool TESObjectREFR_GetBehaviorRootNameOverrides(const TESObjectREFR*)
{
    return false;
}
}   // namespace ns_TESObjectREFR_GetBehaviorRootNameOverrides

// @f4 0x1404307f0  shared/tesforms/world/TESObjectREFR_Animation.cpp:969
namespace ns_TESObjectREFR_GetBehaviorRootNameReplacement {
class TESObjectREFR;

bool TESObjectREFR_GetBehaviorRootNameReplacement(const TESObjectREFR*)
{
    return false;
}
}   // namespace ns_TESObjectREFR_GetBehaviorRootNameReplacement

// @f4 0x140430800  shared/tesforms/world/TESObjectREFR_Animation.cpp:979
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_GetBehaviorRootData {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


extern "C" void BSFixedString_ctor_char(BSFixedString*, const char*);
extern "C" void BSFixedString_ctor_2(BSFixedString*, const BSFixedString&);
extern "C" void BSFixedString_dtor(BSFixedString*);

// src: reasoned name for the scoped interned filename
class InternedBehaviorFilename
{
public:
    explicit InternedBehaviorFilename(const char* filename) throw()
    {
        BSFixedString_ctor_char(&value, filename);
    }

    explicit InternedBehaviorFilename(const BSFixedString& filename) throw()
    {
        BSFixedString_ctor_2(&value, filename);
    }

    ~InternedBehaviorFilename()
    {
        BSFixedString_dtor(&value);
    }

    BSFixedString value;
};


// src: PC_PDB_2019 array template and allocator base layout
template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    BSTArray() throw() {}

    void Destroy(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            pItem->~T();
    }

    ~BSTArray() throw()
    {
        if (this->data)
        {
            Destroy(0, this->size);
            this->Deallocate();
            this->size = 0;
        }
    }

    struct Iterator
    {
        T* pCur;
        Iterator(T* p) : pCur(p) {}
        bool operator!=(const Iterator& o) const { return pCur != o.pCur; }
        Iterator& operator++() { ++pCur; return *this; }
        T* operator->() const { return pCur; }
        T& operator*() const { return *pCur; }
    };

    Iterator begin()
    {
        return Iterator(this->size == 0 ? 0 : static_cast<T*>(this->data));
    }

    Iterator end()
    {
        return Iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size);
    }

    uint32_t AddUninitialized() throw()
    {
        return BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<AllocatorT>(this), this->QAllocSize(), sizeof(T));
    }

    template <class A0, class A1, class A2, class A3>
    uint32_t Add(const A0& ar0, const A1& ar1, const A2& ar2, A3 a3) throw()
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFFu)
        {
            T* pElem = static_cast<T*>(this->data) + uiIndex;
            if (pElem)
            {
                new (pElem) T(ar0, ar1, ar2, a3);
            }
        }
        return uiIndex;
    }
};

// src: PC_PDB_2019 array specialization
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() throw() {}
};

struct SubgraphIdentifier;
extern "C" SubgraphIdentifier* SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier* apThis);

// src: PC_PDB_2019 type in CreateID
struct SubgraphIdentifier
{
    SubgraphIdentifier() throw()
    {
        SubgraphIdentifier_ctor_BSSubGraphDataTypes(this);
    }

    uint64_t uiIdentifier;
};

// src: PC_PDB_2019 element type and constructor
struct BGSBehaviorRootData
{
    BGSBehaviorRootData(
        const BSFixedString& arBehaviorFilename,
        const BSFixedString& arRootBehaviorFilename,
        const SubgraphIdentifier& arIdentifier,
        bool abSubgraph) throw()
        : kBehaviorFilename(arBehaviorFilename)
        , kRootBehaviorFilename(arRootBehaviorFilename)
        , kIdentifier(arIdentifier)
        , bSubgraph(abSubgraph)
    {
    }

    InternedBehaviorFilename kBehaviorFilename;
    InternedBehaviorFilename kRootBehaviorFilename;
    SubgraphIdentifier kIdentifier;
    bool bSubgraph;
};

namespace BSSubBehaviorUtils
{
    bool CreateID(const char* apProjectFilename, SubgraphIdentifier& arIdentifier) throw(); // Q14: Nonthrowing path lookup.
}

namespace FilePathUtilities
{
    bool SplitPath(
        const char* apFullPath,
        BSStaticStringT<260>& arPath,
        BSStaticStringT<260>& arFilename) throw(); // Q14: Nonthrowing path lookup.
}

namespace AnimationSystemUtils
{
    bool GetRootBehaviorFilenameFromProject(
        const char* apProjectPath,
        const char* apProjectFilename,
        BSStaticStringT<260>& arBehaviorFilename) throw(); // Q14: Nonthrowing path lookup.
}

// src: RTTI class and PC_PDB_2019 virtual declarations
// The intervening declarations preserve the virtual slots used here.
class TESObjectREFR : public TESForm
{
public:
    virtual void Predestroy();
    virtual void RefSlot75();
    virtual void RefSlot76();
    virtual void RefSlot77();
    virtual void RefSlot78();
    virtual void RefSlot79();
    virtual void RefSlot80();
    virtual void RefSlot81();
    virtual void RefSlot82();
    virtual void RefSlot83();
    virtual void RefSlot84();
    virtual void RefSlot85();
    virtual void RefSlot86();
    virtual void RefSlot87();
    virtual void RefSlot88();
    virtual void RefSlot89();
    virtual void RefSlot90();
    virtual void RefSlot91();
    virtual void RefSlot92();
    virtual void RefSlot93();
    virtual void RefSlot94();
    virtual void RefSlot95();
    virtual void RefSlot96();
    virtual void RefSlot97();
    virtual void RefSlot98();
    virtual void RefSlot99();
    virtual void RefSlot100();
    virtual void RefSlot101();
    virtual void RefSlot102();
    virtual void RefSlot103();
    virtual void RefSlot104();
    virtual void RefSlot105();
    virtual void RefSlot106();
    virtual void RefSlot107();
    virtual void RefSlot108();
    virtual void RefSlot109();
    virtual void RefSlot110();
    virtual void RefSlot111();
    virtual void RefSlot112();
    virtual void RefSlot113();
    virtual void RefSlot114();
    virtual void RefSlot115();
    virtual void RefSlot116();
    virtual void RefSlot117();
    virtual void RefSlot118();
    virtual void RefSlot119();
    virtual void RefSlot120();
    virtual void RefSlot121();
    virtual void RefSlot122();
    virtual void RefSlot123();
    virtual void RefSlot124();
    virtual void RefSlot125();
    virtual void RefSlot126();
    virtual void RefSlot127();
    virtual void RefSlot128();
    virtual void RefSlot129();
    virtual void RefSlot130();
    virtual void RefSlot131();
    virtual void RefSlot132();
    virtual void RefSlot133();
    virtual void RefSlot134();
    virtual void RefSlot135();
    virtual void RefSlot136();
    virtual void RefSlot137();
    virtual void RefSlot138();
    virtual void RefSlot139();
    virtual NiAVObject* Get3D() const throw(); // Q14: Nonthrowing graph lookup.
    virtual void RefSlot141();
    virtual void RefSlot142();
    virtual bool PopulateGraphProjectsToLoad(
        const NiAVObject* apRoot3D,
        BSScrapArray<BSStaticStringT<260> >& arProjects) const throw(); // Q14: Nonthrowing graph lookup.
    virtual void RefSlot144();
    virtual void RefSlot145();
    virtual void RefSlot146();
    virtual void RefSlot147();
    virtual void RefSlot148();
    virtual void RefSlot149();
    virtual void RefSlot150();
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA) const;
};

// src: PC_PDB_2019 0x140430800
bool TESObjectREFR::GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA) const
{
    bool bResult = false;
    typedef BSScrapArray<BSStaticStringT<260> > ProjectArray;
    // Q14: Manage the project array lifetime explicitly.
    std::aligned_storage<sizeof(ProjectArray), __alignof(ProjectArray)>::type projectStorage;
    ProjectArray& projectFilenameA = *new (&projectStorage) ProjectArray;
    if (PopulateGraphProjectsToLoad(Get3D(), projectFilenameA))
    {
        bool bSubgraph = false;
        BSScrapArray<BSStaticStringT<260> >::Iterator pIter = projectFilenameA.begin();
        BSScrapArray<BSStaticStringT<260> >::Iterator pEnd = projectFilenameA.end();
        for (; pIter != pEnd; ++pIter)
        {
            SubgraphIdentifier identifier;
            BSStaticStringT<260> projectPath;
            BSStaticStringT<260> projectFilename;
            BSStaticStringT<260> behaviorFilename;
            if (BSSubBehaviorUtils::CreateID(pIter->c_str(), identifier) &&
                FilePathUtilities::SplitPath(pIter->c_str(), projectPath, projectFilename) &&
                AnimationSystemUtils::GetRootBehaviorFilenameFromProject(
                    projectPath.c_str(),
                    projectFilename.c_str(),
                    behaviorFilename))
            {
                InternedBehaviorFilename behaviorFilenameFixedString(behaviorFilename.c_str());
                arBehaviorRootA.Add(
                    behaviorFilenameFixedString.value,
                    behaviorFilenameFixedString.value,
                    identifier,
                    bSubgraph);
            }
            bSubgraph = true;
        }
        bResult = true;
    }
    projectFilenameA.~ProjectArray();
    return bResult;
}
}   // namespace ns_TESObjectREFR_GetBehaviorRootData
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140430ad0  shared/tesforms/world/TESObjectREFR_Animation.cpp:89
// Does nothing (an empty override or callback).
void TESObjectREFR_OnHeadInitialized()
{
}

// @f4 0x140430ee0  shared/tesforms/world/TESObjectREFR_Animation.cpp:152
namespace ns_TESObjectREFR_InitKFAnimation {
extern "C" void TESObjectREFR_SetLightState(void* self, void* a, uint32_t b);

struct TESObjectREFR {
    uint8_t unk00[0xe0];
    uint8_t* data_pObjectReference;
};

extern "C" void TESObjectREFR_InitKFAnimation(TESObjectREFR* self, void* arNodeForAnim)
{
    uint8_t* p = self->data_pObjectReference;
    if (p[0x1a] == 0x2b) {
        uint8_t v = p[0x2cf];
        if (static_cast<uint8_t>(v - 0xa) <= 1) {
            TESObjectREFR_SetLightState(self, arNodeForAnim, 0);
        }
    }
    void** vt = *reinterpret_cast<void***>(self);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(vt[0x4c8 / 8]);
    fn(self, arNodeForAnim);
}
}   // namespace ns_TESObjectREFR_InitKFAnimation

// @f4 0x140430f40  shared/tesforms/world/TESObjectREFR_Animation.cpp:875
namespace ns_TESObjectREFR_UpdateWeaponAnimations {
class TESObjectREFR;
// Iterator state handed to the per-element worker.
struct UpdateAnimationBIPObjectVisitor { void* value; };

// Element of the fixed array at +0x10 (stride 0x58); opaque here.
struct Element { char data[0x58]; };

// Owner of the array of 0x2c elements starting at offset 0x10.
struct Container { char pad[0x10]; Element arr[0x2c]; };

// Stores the iterator's initial value and returns the iterator.
UpdateAnimationBIPObjectVisitor* UpdateAnimationBIPObjectVisitor_ctor(UpdateAnimationBIPObjectVisitor* it, void* value);

// Runs the worker over one element; returns whether iteration should continue.
bool UpdateAnimationBIPObjectVisitor_operator_call(UpdateAnimationBIPObjectVisitor* it, int* index, Element* element);

bool TESObjectREFR_UpdateWeaponAnimations(TESObjectREFR* unused, Container** pp, void* arUpdateData)
{
    if (*pp != 0)
    {
        UpdateAnimationBIPObjectVisitor bipVisitor;
        UpdateAnimationBIPObjectVisitor_ctor(&bipVisitor, arUpdateData);

        Container* c = *pp;
        bool alive = true;
        unsigned int i = 0;
        while (alive)
        {
            int index = (int)i;
            alive = UpdateAnimationBIPObjectVisitor_operator_call(&bipVisitor, &index, &c->arr[i]);
            ++i;
            if (i < 0x2c)
                continue;
            break;
        }
    }
    return true;
}
}   // namespace ns_TESObjectREFR_UpdateWeaponAnimations

// @f4 0x140430fb0  shared/tesforms/world/TESObjectREFR_Animation.cpp:864
namespace ns_TESObjectREFR_ReleaseAllAnimSounds {

struct TESObjectREFR
{
    uint64_t unk00;
    void ReleaseAllAnimSounds();
};

struct Node
{
    uint32_t code;
};

struct Out
{
    uint64_t unk00;
};

struct BGSAnimSoundEvent
{
    uint64_t uiHolderIDC;
    BSFixedString TagC;
    BSFixedString PayloadC;
    BSFixedString SoundName;
    uint32_t hOwner;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern uint8_t atexit_BSFixedString_QEmptyString_empty;

void BSFixedString_ctor_char(BSFixedString* str, const char* text);
void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);
void BSFixedString_dtor(BSFixedString* str);
void atexit_atonexit(void* target);
Node* TESObjectREFR_GetHandle(TESObjectREFR* context, Out* out);
BSFixedString* BGSAnimSoundStateManager_QReleaseAllTag();
void BSFixedString_ctor(BSFixedString* out);
void BGSAnimSoundStateManager_ProcessEvent(BGSAnimSoundEvent* payload);

void TESObjectREFR::ReleaseAllAnimSounds()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }

    Out out;
    Node* node = TESObjectREFR_GetHandle(this, &out);
    BSFixedString* source = BGSAnimSoundStateManager_QReleaseAllTag();

    BGSAnimSoundEvent evt;
    evt.uiHolderIDC = node->code;
    BSFixedString_ctor_2(&evt.TagC, source);
    BSFixedString_ctor(&evt.PayloadC);
    BSFixedString_ctor_2(&evt.SoundName, &BSFixedString_QEmptyString_empty);
    evt.hOwner = node->code;
    BGSAnimSoundStateManager_ProcessEvent(&evt);
    BSFixedString_dtor(&evt.SoundName);
    BSFixedString_dtor(&evt.PayloadC);
    BSFixedString_dtor(&evt.TagC);
}
}   // namespace ns_TESObjectREFR_ReleaseAllAnimSounds

// @f4 0x140431070  shared/tesforms/world/TESObjectREFR_Animation.cpp:744
namespace ns_TESObjectREFR_PopulateGraphNodesToTarget {
// Vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>.  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];


// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArray<NiAVObject *,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct NodeArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// TESObjectREFR::Get3D  // src: PDB 1.10.155
NiAVObject* TESObjectREFR_Get3D(TESObjectREFR* apReference);

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor,
                       uint32_t auiCapacity, uint32_t auiItemSize);

// TESObjectREFR::PopulateGraphNodesToTarget  // src: PDB 1.10.155
bool TESObjectREFR_PopulateGraphNodesToTarget(char* thisSubobject, NodeArray* arNodesToAnimate)
{
    NiAVObject* p3D = TESObjectREFR_Get3D((TESObjectREFR*)(thisSubobject - 0x48));
    if (p3D != nullptr)
    {
        ScrapAllocatorFunctor functor;
        functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.pAllocator = &arNodesToAnimate->allocator;
        uint32_t index = BSTArrayBase_AddUninitialized(&arNodesToAnimate->base, &functor,
                                       arNodesToAnimate->allocator.uiAllocSize, 8u);
        if (index != 0xFFFFFFFFu)
        {
            NiAVObject** dest = (NiAVObject**)arNodesToAnimate->allocator.pBuffer + index;
            if (dest != nullptr)
                *dest = p3D;
        }
        return true;
    }
    return false;
}
}   // namespace ns_TESObjectREFR_PopulateGraphNodesToTarget

// @f4 0x1404310f0  shared/tesforms/world/TESObjectREFR_Animation.cpp:760
namespace ns_TESObjectREFR_ConstructAnimationGraph {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct BShkbAnimationGraph
{
    virtual ~BShkbAnimationGraph() throw();
    long uiRefCount;      // 0x8
};

BShkbAnimationGraph* BShkbAnimationGraph_ctor(void* memory, void* source, int arg) throw();

bool TESObjectREFR_ConstructAnimationGraph(char* self, BShkbAnimationGraph** aspAnimGraph)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x3d0, 0x10, true);
    BShkbAnimationGraph* obj = memory ? BShkbAnimationGraph_ctor(memory, self - 0x48, 0) : 0;
    BShkbAnimationGraph* old = *aspAnimGraph;
    if (obj != old)
    {
        if (obj)
            _InterlockedIncrement(&obj->uiRefCount);
        *aspAnimGraph = obj;
        if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
            delete old;
    }
    return *aspAnimGraph != 0;
}
}   // namespace ns_TESObjectREFR_ConstructAnimationGraph

// @f4 0x1404311a0  shared/tesforms/world/TESObjectREFR_Animation.cpp:768
namespace ns_TESObjectREFR_PostChangeAnimationManager {
extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB;
extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
void BGSFootIkRaycastInterfaceDB_ReleaseFootIKData(uint64_t, uint64_t);
uint64_t TESObjectREFR_GetHandle(uint64_t, uint64_t);
void BGSSynchronizedAnimationManager_RemoveScenesContainingReference(uint64_t, uint64_t);
void BSAnimationGraphManager_ForEachAnimationGraph_lambda_89ccc007(uint64_t, uint64_t);
void BGSFootIkRaycastInterfaceDB_RegisterFootIKData(uint64_t, uint64_t);

void TESObjectREFR_PostChangeAnimationManager(int64_t self,int64_t *arspNewAnimGraphMgr,int64_t *arspOldAnimGraphMgr)

{

  uint64_t value1;

  uint64_t handle;

  int64_t lStackX_10;

  if (*arspNewAnimGraphMgr == 0) {

    BGSFootIkRaycastInterfaceDB_ReleaseFootIKData((uint64_t)(BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB),(uint64_t)(arspOldAnimGraphMgr));

    value1 = BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;

    handle = TESObjectREFR_GetHandle((uint64_t)(self + -0x48),(uint64_t)(&lStackX_10));

    BGSSynchronizedAnimationManager_RemoveScenesContainingReference((uint64_t)(value1),(uint64_t)(handle));

    if (*arspOldAnimGraphMgr != 0) {

      lStackX_10 = self + -0x48;

      BSAnimationGraphManager_ForEachAnimationGraph_lambda_89ccc007((uint64_t)(*arspOldAnimGraphMgr),(uint64_t)(&lStackX_10));

      return;

    }

  }

  else {

    BGSFootIkRaycastInterfaceDB_RegisterFootIKData((uint64_t)(BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB),(uint64_t)(self + -0x48));

  }

  return;

}
}   // namespace ns_TESObjectREFR_PostChangeAnimationManager

// @f4 0x140431300  shared/tesforms/world/TESObjectREFR_Animation.cpp:646
namespace ns_TESObjectREFR_ModifyInitialAnimationStateImpl {
// Global state whose flag word at 0x360 carries a "suspended" bit (bit 1).
struct GameState
{
    uint8_t pad000[0x360];
    uint32_t flags;  // 0x360

    bool Suspended() const { return (flags >> 1) & 1; }
};

extern GameState* pSaveLoadGame;

// The reference's leading bases (0x48 bytes).
class ReferenceBase
{
public:
    virtual ~ReferenceBase();

    uint8_t pad08[0x40];
};

// Secondary base receiving update notifications.
class UpdateListener
{
public:
    virtual ~UpdateListener();
    virtual void Unk01();
    virtual void Unk02();
    virtual void ModifyInitialAnimationStateImpl();
};

class TESObjectREFR;

bool TESForm_IsCreated(TESObjectREFR* ref);
bool Workshop_IsWorkshopItem(TESObjectREFR* ref);
bool PowerUtils_ItemCanBePowered(TESObjectREFR* ref);
bool PowerUtils_ItemGeneratesPower(TESObjectREFR* ref);
bool Workshop_IsOnPowerGrid(TESObjectREFR* ref);
bool Workshop_IsPowered(TESObjectREFR* ref);
void PowerUtils_SetInitialState_bool(TESObjectREFR* ref, bool value);
void PowerUtils_SetInitialState_Workshop(TESObjectREFR* ref);

// Reference to a placed object.  src: RTTI
class TESObjectREFR : public ReferenceBase, public UpdateListener
{
public:
    virtual void ModifyInitialAnimationStateImpl();
};

// Update notification: refreshes the reference's state unless the game is suspended or the reference is gone.
void TESObjectREFR::ModifyInitialAnimationStateImpl()
{
    if (pSaveLoadGame->Suspended())
        return;
    if (TESForm_IsCreated(this) || !Workshop_IsWorkshopItem(this))
        return;
    if (PowerUtils_ItemCanBePowered(this) || PowerUtils_ItemGeneratesPower(this))
    {
        if (!PowerUtils_ItemGeneratesPower(this) && Workshop_IsOnPowerGrid(this))
        {
            bool value = Workshop_IsPowered(this);
            if (value)
                PowerUtils_SetInitialState_bool(this, value);
        }
        else
        {
            PowerUtils_SetInitialState_Workshop(this);
        }
    }
}
}   // namespace ns_TESObjectREFR_ModifyInitialAnimationStateImpl

// @f4 0x1404313b0  shared/tesforms/world/TESObjectREFR_Animation.cpp:709
namespace ns_TESObjectREFR_SetAnimationGraphManagerImpl {
struct AnimationGraphManager;
struct ExtraData;

struct GraphManagerPointer
{
    AnimationGraphManager* manager;
};


struct ExtraDataList
{
    uint64_t listState;
    struct Records
    {
        ExtraData* head;
        ExtraData** tailLink;
        uint8_t* typePresence;
    } records;
    BSReadWriteLock lock;
};

struct TESObjectREFR
{
    void* vtable;
    uintptr_t referenceData08;
    uintptr_t referenceData10;
    uintptr_t referenceData18;
    uintptr_t referenceData20;
    uintptr_t referenceData28;
    uintptr_t referenceData30;
    uintptr_t referenceData38;
    uintptr_t referenceData40;
    uintptr_t referenceData48;
    uintptr_t referenceData50;
    uintptr_t referenceData58;
    uintptr_t referenceData60;
    uintptr_t referenceData68;
    uintptr_t referenceData70;
    uintptr_t referenceData78;
    uintptr_t referenceData80;
    uintptr_t referenceData88;
    uintptr_t referenceData90;
    uintptr_t referenceData98;
    uintptr_t referenceDataA0;
    uintptr_t referenceDataA8;
    uintptr_t referenceDataB0;
    ExtraDataList* pParentCell;
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
bool BaseExtraList_RemoveExtra_uchar(ExtraDataList::Records* records, uint8_t type);
ExtraAnimGraphManager* ExtraDataList_SetAnimationGraphManager(ExtraDataList* extras, const GraphManagerPointer& manager);

struct ExtraDataWriteAccess
{
    BSReadWriteLock* lock;

    void Enter(BSReadWriteLock& target)
    {
        lock = &target;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

bool TESObjectREFR_SetAnimationGraphManagerImpl(TESObjectREFR* holder, const GraphManagerPointer& arspAnimGraphMgr)
{
    if (!arspAnimGraphMgr.manager)
    {
        ExtraDataList* extras = holder->pParentCell;
        ExtraDataWriteAccess access;
        access.Enter(extras->lock);
        BaseExtraList_RemoveExtra_uchar(&extras->records, 0x10);
        access.Leave();
        return true;
    }

    return ExtraDataList_SetAnimationGraphManager(holder->pParentCell, arspAnimGraphMgr) != 0;
}
}   // namespace ns_TESObjectREFR_SetAnimationGraphManagerImpl

// @f4 0x140431420  shared/tesforms/world/TESObjectREFR_Animation.cpp:684
void ExtraDataList_GetAnimationGraphManager(void *object);

bool TESObjectREFR_GetAnimationGraphManagerImpl(void *object, void *const *value) {
  void *nested = *reinterpret_cast<void **>(static_cast<char *>(object) + 0xb8);
  ExtraDataList_GetAnimationGraphManager(nested);
  return *value != nullptr;
}

// @f4 0x140431450  shared/tesforms/world/TESObjectREFR_Animation.cpp:693
namespace ns_TESObjectREFR_SetupAnimEventSinks {
struct BShkbAnimationGraph
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x57];
    unsigned char m68; // +0x68
};

struct SmartPtr
{
    BShkbAnimationGraph* m0; // +0x0
};

struct TESObjectREFR
{
    bool TESObjectREFR_SetupAnimEventSinks(SmartPtr* apArg2);
};

void BSTEventSource_BSActiveGraphIfInactiveEvent_RegisterSink(void*, void*);
void BSTEventSource_BSAnimationGraphEvent_RegisterSink(void*, void*);

__forceinline static bool Setup(TESObjectREFR* self, SmartPtr* apArg2)
{
    BShkbAnimationGraph* graph = apArg2->m0;
    if (graph)
    {
        void* sink1 = self - 0x48;
        void* sink2 = 0;
        BSTEventSource_BSActiveGraphIfInactiveEvent_RegisterSink(&graph->m10, sink1 ? self - 0x18 : sink2);
        BSTEventSource_BSAnimationGraphEvent_RegisterSink(&apArg2->m0->m68, sink1 ? self - 0x10 : sink2);
        return true;
    }
    return false;
}

bool TESObjectREFR::TESObjectREFR_SetupAnimEventSinks(SmartPtr* arspAnimGraph)
{
    return Setup(this, arspAnimGraph);
}
}   // namespace ns_TESObjectREFR_SetupAnimEventSinks

// @f4 0x1404314e0  shared/tesforms/world/TESObjectREFR_Animation.cpp:1002
// Does nothing (an empty override or callback).
void TESObjectREFR_DoFailedToLoadGraph()
{
}

// @f4 0x1404314f0  shared/tesforms/world/TESObjectREFR_Animation.cpp:886
// Does nothing (an empty override or callback).
void TESObjectREFR_ModifyAnimationUpdateData()
{
}

// @f4 0x140431500  shared/tesforms/world/TESObjectREFR_Animation.cpp:937
namespace ns_TESObjectREFR_ShouldSaveAnimationOnUnloading {
// ShouldSaveAnimationOnUnloading: TESObjectREFR, virtual function slot 156. Queries three state flags and
// reports true when the first is set without the second, or when the third is set.

class TESObjectREFR
{
public:
    virtual void Unk_00();

    bool ShouldSaveAnimationOnUnloading();
    void GetAnimationSaveDetails(bool* a_first, bool* a_second, bool* a_third);
};

bool TESObjectREFR::ShouldSaveAnimationOnUnloading()
{
    bool bhasGraph = false;
    bool bisUsedFurniture = false;
    bool bsaveControllers = false;
    GetAnimationSaveDetails(&bhasGraph, &bisUsedFurniture, &bsaveControllers);
    return (bhasGraph && !bisUsedFurniture) || bsaveControllers;
}
}   // namespace ns_TESObjectREFR_ShouldSaveAnimationOnUnloading

// @f4 0x140431550  shared/tesforms/world/TESObjectREFR_Animation.cpp:947
void GetAnimationSaveDetails(uint64_t, uint64_t, uint64_t, uint64_t);

uint8_t TESObjectREFR_ShouldSaveAnimationOnSaving(int64_t self)

{

  char acStackX_10 [8];

  char acStackX_18 [8];

  char acStackX_20 [8];

  acStackX_10[0] = '\0';

  acStackX_18[0] = '\0';

  acStackX_20[0] = '\0';

  GetAnimationSaveDetails((uint64_t)(self),(uint64_t)(acStackX_10),(uint64_t)(acStackX_18),(uint64_t)(acStackX_20));

  if (((acStackX_10[0] == '\0') ||

      ((acStackX_18[0] != '\0' &&

       ((*(int64_t *)&((fields::TESObjectREFR *)self)->pParentCell == 0 ||

        (*(char *)(*(int64_t *)&((fields::TESObjectREFR *)self)->pParentCell + 0x44) != '\b')))))) && (acStackX_20[0] == '\0'))

  {

    return static_cast<uint8_t>(0);

  }

  return static_cast<uint8_t>(1);

}

// @f4 0x1404315c0  shared/tesforms/world/TESObjectREFR_Animation.cpp:955
namespace ns_TESObjectREFR_ShouldPerformRevert {
class TESObjectREFR;

bool TESObjectREFR_ShouldPerformRevert(const TESObjectREFR*)
{
    return true;
}
}   // namespace ns_TESObjectREFR_ShouldPerformRevert

// @f4 0x1404315d0  shared/tesforms/world/TESObjectREFR_Animation.cpp:796
namespace ns_TESObjectREFR_GetAnimationGraphPath {
// Checks whether a reference's base object is one of a few kinds, looks up a string for it and, when the lookup
// succeeds, hands the string to a second call; returns whether the lookup succeeded.

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

struct TESBoundObject
{
    char    unknown_00[0x1a];
    uint8_t cFormType;                   // 0x1a
};

struct TESObjectREFR
{
    char        unknown_00[0xe0];
    TESBoundObject* data_pObjectReference;               // 0xe0
    bool GetAnimationGraphPath(void* a, void* b);
};

void BSFixedString_ctor(BSFixedString* str) throw();
void* TESObjectREFR_GetModel(TESObjectREFR* ref) throw();
bool AnimationSystemUtils_RetrieveBehaviorGraphDataFrom3D(void* a, void* b, BSFixedString* str) throw();
const char* BSFixedString_QString(BSFixedString* str) throw();
void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void* dest, const char* text, uint32_t flags) throw();

bool TESObjectREFR::GetAnimationGraphPath(void* ar3D, void* arstrPath)
{
    bool matches;
    TESBoundObject* base = data_pObjectReference;
    uint32_t t;
    if (base && (t = base->cFormType, t == 27 || t == 31 || t == 32 || t == 38 || t == 51 || t == 52))
        matches = true;
    else
        matches = false;
    void* projectPath[1];
    BSFixedString* str = (BSFixedString*)projectPath;
    BSFixedString_ctor(str);
    bool result = false;
    void* target = matches ? TESObjectREFR_GetModel(this) : 0;
    if (AnimationSystemUtils_RetrieveBehaviorGraphDataFrom3D(ar3D, target, str))
    {
        result = true;
        BSStringT_char_260_FixedLengthMemoryManagementPol_Set(arstrPath, BSFixedString_QString(str), 0);
    }
    str->~BSFixedString();
    return result;
}
}   // namespace ns_TESObjectREFR_GetAnimationGraphPath

// @f4 0x140431710  shared/tesforms/world/TESObjectREFR_Animation.cpp:558
namespace ns_TESObjectREFR_UpdateAnimation_float {
class TESObjectREFR;
class TESObjectCELL {
public:
    static void QueueAnimatedRefOperation(TESObjectREFR* reference, bool add);
};

class NiNode;
class BSFadeNode;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
};

class NiAVObject : public NiObject {
public:
    bool IsFadeNode() const { return (flags >> 14) & 1; }
    BSFadeNode* GetFadeNode() { return IsFadeNode() ? AsFadeNode() : nullptr; }
    void RequestTransformUpdate() { flags |= kForceUpdate; }

private:
    enum : uint64_t { kForceUpdate = 0x2000000 };
    uint8_t precedingFlags[0xf8];
    uint64_t flags;
};

class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {};


class BSAnimationGraphManager;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
};

class ExtraAnimGraphManager : public BSExtraData {
public:
    enum { kType = 0x10 };

    BSTSmartPointer<BSAnimationGraphManager> manager;
    float timeUntilInactiveCheck;
    bool removeFromAnimatedRefs;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(unsigned char type);
};

class LOADED_REF_DATA {
public:
    bool IsInAnimatedRefs() const { return flags.inAnimatedRefs; }
    bool IsQueuedForRemoval() const { return flags.queuedForRemoval; }
    void MarkQueuedForRemoval() { flags.queuedForRemoval = 1; }

private:
    struct Flags {
        uint16_t precedingFlags : 9;
        uint16_t queuedForRemoval : 1;
        uint16_t inAnimatedRefs : 1;
    };
    uint8_t precedingFlags[0x20];
    Flags flags;
};

class TESForm {
public:
    virtual ~TESForm();
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsDisabled() const { return (formFlags >> 11) & 1; }

private:
    uint8_t sourceFiles[8];
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class BGSInventoryList;
class TESObjectREFR : public TESForm {
public:
    virtual void UpdateAnimation(float deltaTime);
    virtual NiAVObject* Get3D() const;
    void UpdateAnimation_Controllers(float deltaTime);
    void UpdateAnimation_GraphManager(float deltaTime);
    void UpdateChildMarkerPositions();

private:
    bool IsAnimationGraphInactive();

    struct ReferenceDispatch {
        const void* precedingEntries[140];
        NiAVObject* (*get3D)(const TESObjectREFR*);
    };

    NiAVObject* GetCurrent3D() const {
        return (*reinterpret_cast<const ReferenceDispatch* const*>(this))->get3D(this);
    }

    uint8_t precedingLoadedData[0xd0];
    LOADED_REF_DATA* loadedData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
};

// src: PC_PDB_2019 0x140431710
void TESObjectREFR::UpdateAnimation(float afDelta) {
    if (IsDeleted() || IsDisabled()) {
        return;
    }
    if (TESObjectREFR::Get3D()) {
        UpdateAnimation_Controllers(afDelta);
    }
    UpdateAnimation_GraphManager(afDelta);
    UpdateChildMarkerPositions();

    const bool animated = loadedData ? loadedData->IsInAnimatedRefs() : false;
    if (animated && !loadedData->IsQueuedForRemoval()) {
        ExtraAnimGraphManager* extra = static_cast<ExtraAnimGraphManager*>(extraList->GetByType(ExtraAnimGraphManager::kType));
        if (extra) {
            if (extra->removeFromAnimatedRefs) {
                TESObjectCELL::QueueAnimatedRefOperation(this, false);
                if (loadedData) {
                    loadedData->MarkQueuedForRemoval();
                }
                extra->removeFromAnimatedRefs = false;
            } else {
                extra->timeUntilInactiveCheck -= afDelta;
                if (!(extra->timeUntilInactiveCheck >= 0.0f)) {
                    if (IsAnimationGraphInactive()) {
                        extra->removeFromAnimatedRefs = true;
                        extra->timeUntilInactiveCheck = 0.0f;
                        NiAVObject* object = GetCurrent3D();
                        if (object) {
                            if (BSFadeNode* fadeNode = object->GetFadeNode()) {
                                fadeNode->RequestTransformUpdate();
                            }
                        }
                    } else {
                        extra->timeUntilInactiveCheck = 2.0f;
                    }
                }
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_UpdateAnimation_float

// @f4 0x140431890  shared/tesforms/world/TESObjectREFR_Animation.cpp:672
struct Actor;
extern ActorValueOwner* BSTSingletonSDMBase_pinstanceS_VATS;
extern float appTimer_fDelta;
float VATS_GetUpdateMult(ActorValueOwner* owner, Actor* actor);

struct ActorDispatch {
    typedef void (*ApplyScaledValue)(Actor*, float);

    ApplyScaledValue ScaledValueHandler() const
    {
        return reinterpret_cast<const ApplyScaledValue*>(this)[159];
    }
};

struct Actor {
    const ActorDispatch* dispatch;
    void TESObjectREFR_UpdateAnimation();
};

void Actor::TESObjectREFR_UpdateAnimation()
{
    float scale = appTimer_fDelta;
    float value = VATS_GetUpdateMult(BSTSingletonSDMBase_pinstanceS_VATS, this);
    return dispatch->ScaledValueHandler()(this, value * scale);
}

// @f4 0x140431b60  shared/tesforms/world/TESObjectREFR_Animation.cpp:1016
namespace ns_BGSBehaviorRootData_ctor_TESObjectREFR_Animation {
// Initialises a fixed string to the empty string.  src: traced callee
extern "C" void BSFixedString_ctor(void* pString);
// Initialises a smart pointer to null.  src: traced callee
extern "C" void SubgraphIdentifier_ctor_BSSubGraphDataTypes(void* pPointer);

// The object with two fixed strings, a pointer and a flag.  src: reasoned name
struct BGSBehaviorRootData {
    uint8_t m_kField00[0x08];   // +0x00
    uint8_t m_kField08[0x08];   // +0x08
    uint8_t m_kField10[0x08];   // +0x10
    uint8_t bFirstPerson;        // +0x18
};

// Constructs the object's members.  src: reasoned name
BGSBehaviorRootData* BGSBehaviorRootData_ctor_TESObjectREFR_Animation(BGSBehaviorRootData* self)
{
    BSFixedString_ctor(self->m_kField00);
    BSFixedString_ctor(self->m_kField08);
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(self->m_kField10);

    self->bFirstPerson = 0;

    return self;
}
}   // namespace ns_BGSBehaviorRootData_ctor_TESObjectREFR_Animation

// @f4 0x140431ba0  shared/tesforms/world/TESObjectREFR_Animation.cpp:1021
namespace ns_BGSBehaviorRootData_ctor_TESObjectREFR_Animation_2 {
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct BGSBehaviorRootData {
    uint64_t IdleManagerRootToUse;
    uint64_t BehaviorRootFilename;
    uint64_t Identifier;
    uint8_t bFirstPerson;
};

extern "C" BGSBehaviorRootData* BGSBehaviorRootData_ctor_TESObjectREFR_Animation_2(BGSBehaviorRootData* self, BGSBehaviorRootData* arCopy)
{
    BSFixedString_ctor_2(self, arCopy);
    BSFixedString_ctor_2(&self->BehaviorRootFilename, &arCopy->BehaviorRootFilename);
    self->Identifier = arCopy->Identifier;
    self->bFirstPerson = arCopy->bFirstPerson;
    return self;
}
}   // namespace ns_BGSBehaviorRootData_ctor_TESObjectREFR_Animation_2

// @f4 0x140431bf0  shared/tesforms/world/TESObjectREFR_Animation.cpp:1029
namespace ns_BGSBehaviorRootData_ctor_BSFixedString {
extern "C" void BSFixedString_ctor_2(void* self, void* src);

struct BGSBehaviorRootData {
    uint64_t IdleManagerRootToUse;
    uint64_t BehaviorRootFilename;
    uint64_t Identifier;
    uint8_t bFirstPerson;
};

extern "C" BGSBehaviorRootData* BGSBehaviorRootData_ctor_BSFixedString(BGSBehaviorRootData* self, void* arIdleManagerRootToUse, void* arBehaviorRootFilename, uint64_t* arIdentifier, bool abFirstC)
{
    BSFixedString_ctor_2(self, arIdleManagerRootToUse);
    BSFixedString_ctor_2(reinterpret_cast<uint8_t*>(self) + 8, arBehaviorRootFilename);
    self->Identifier = *arIdentifier;
    self->bFirstPerson = abFirstC;
    return self;
}
}   // namespace ns_BGSBehaviorRootData_ctor_BSFixedString

// @f4 0x140431c90  shared/tesforms/world/TESObjectREFR_Animation.cpp:207
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t, uint64_t);

uint64_t TESObjectREFR_Animation_lambda_12e39f4b_operator_call(uint64_t *self,int64_t *apBone)

{

  if ((*apBone != 0) && (*apBone != *(int64_t *)*self)) {

    (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)self[1] + 0x1f8)))((uint64_t)(self[1]), (uint64_t)(*(uint32_t *)self[2]))

    ;

    (*reinterpret_cast<const StoredCallback2*>((*(int64_t *)self[1] + 0x1d0)))((uint64_t)(self[1]), (uint64_t)(*(uint64_t *)*self), (uint64_t)(0))

    ;

    *(uint8_t *)self[3] = 1;

    return 0;

  }

  return 1;

}

// @f4 0x140432170  shared/tesforms/world/TESObjectREFR_Animation.cpp:540
namespace ns_TESObjectREFR_Animation_lambda_d895dbed_operator_call {
extern "C" void* InactiveGraphCheckVisitor_vftable;
extern "C" void BShkbAnimationGraph_VisitGraph(void* self, void* visitor);
extern "C" void BSAnimGraphVisit_BShkbVisitor_dtor(void* self);

struct Visitor {
    void* vtable;
    void* visited;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" uint32_t TESObjectREFR_Animation_lambda_d895dbed_operator_call(void** self, void* arhkbAnimationGraph)
{
    Visitor visitor;
    visitor.vtable = &InactiveGraphCheckVisitor_vftable;
    visitor.visited = nullptr;
    visitor.unk10 = 1;
    visitor.unk18 = 1;
    BShkbAnimationGraph_VisitGraph(arhkbAnimationGraph, &visitor);
    uint8_t* p = static_cast<uint8_t*>(*self);
    *p = *p & visitor.unk18;
    uint32_t result = *static_cast<uint8_t*>(*self) != 0 ? 1U : 0U;
    BSAnimGraphVisit_BShkbVisitor_dtor(&visitor);
    return result;
}
}   // namespace ns_TESObjectREFR_Animation_lambda_d895dbed_operator_call

// @f4 0x1404321f0  shared/tesforms/world/TESObjectREFR_Animation.cpp:775
namespace ns_TESObjectREFR_Animation_lambda_89ccc007_operator_call {
extern "C" void BSTEventSource_BSActiveGraphIfInactiveEvent_UnregisterSink(void* self, void* a);
extern "C" void BSTEventSource_BSAnimationGraphEvent_UnregisterSink(void* self, void* a);

struct Cls {
    uint8_t unk00[0x30];
    uint8_t unk30[8];
    uint8_t unk38[0x30];
};

extern "C" int TESObjectREFR_Animation_lambda_89ccc007_operator_call(Cls* self, void** aspGraph)
{
    void* rcx = *aspGraph;
    if (rcx != nullptr) {
        Cls* rax = *reinterpret_cast<Cls**>(self);
        void* rdx;
        if (rax != nullptr) {
            rdx = rax->unk30;
        } else {
            rdx = nullptr;
        }
        BSTEventSource_BSActiveGraphIfInactiveEvent_UnregisterSink(reinterpret_cast<uint8_t*>(rcx) + 0x10, rdx);
        Cls* rax2 = *reinterpret_cast<Cls**>(self);
        void* rbx;
        if (rax2 != nullptr) {
            rbx = rax2->unk38;
        } else {
            rbx = nullptr;
        }
        void* rcx2 = *aspGraph;
        BSTEventSource_BSAnimationGraphEvent_UnregisterSink(reinterpret_cast<uint8_t*>(rcx2) + 0x68, rbx);
        void* rcx3 = *aspGraph;
        void** vtbl = *reinterpret_cast<void***>(rcx3);
        reinterpret_cast<void(*)(void*)>(vtbl[0x14])(rcx3);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_Animation_lambda_89ccc007_operator_call

// @f4 0x140432270  shared/tesforms/world/TESObjectREFR_Animation.cpp:895
namespace ns_GetAnimationSaveDetails {
class TESObjectREFR;
class TESBoundObject;
class TESFile;
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
struct Event;
}
namespace ActorValueEvents
{
struct ActorValueChangedEvent;
}


class DoorTeleportData
{
public:
    TESObjectREFR* linkedDoor;  // src: reasoned name, destination reference
};


struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* object;
};


// src: reasoned name, form layout and virtual dispatch for the reference's 3D root
class TESForm
{
public:
    typedef NiAVObject* (*Get3DEntry)(const TESObjectREFR*);

    Get3DEntry const* vtable;
    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: PC_PDB_2019, reference base offsets and member layout
class TESObjectREFR
{
public:
    bool IsFurniture() const;  // src: PC_PDB_2019 0x14047c9a0
    bool HasUsedMarker() const;  // src: PC_PDB_2019 0x14047bbd0
    DoorTeleportData* GetTeleport() const;  // src: PC_PDB_2019 0x14047fc20

    NiAVObject* Get3D() const
    {
        // The form's primary virtual table supplies the reference's 3D root.
        enum { Get3DSlot = 140 };
        return form.vtable[Get3DSlot](this);
    }

    TESForm form;
    BSHandleRefObject handleRefObject;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<BSAnimationGraphEvent> animationGraphSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventoryListSink;
    IAnimationGraphManagerHolder animationGraphHolder;
    IKeywordFormBase keywordForm;
    ActorValueOwner actorValueOwner;
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> actorValueEvents;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

class NiControllerManager;

// src: modding community, Gamebryo controller sequence layout
class NiControllerSequence : public NiRefObject
{
public:
    struct ControlledBlock;
    struct IDTag;

    enum CycleType : uint32_t { Loop, Reverse, Clamp };
    enum State : uint32_t { Inactive };

    BSFixedString name;
    unsigned int arraySize;
    unsigned int arrayGrowBy;
    ControlledBlock* controlledBlocks;
    IDTag* idTags;
    float weight;
    NiTextKeyExtraData* textKeys;
    CycleType cycleType;
    float frequency;
    float beginKeyTime;
    float endKeyTime;
    float lastTime;
    float weightedLastTime;
    float lastScaledTime;
    NiControllerManager* owner;
    State state;
};

// src: modding community, Gamebryo time controller layout
class NiTimeController : public NiObject
{
public:
    enum { ActiveBit = 3 };
    unsigned short flags;
    float frequency;
    float phase;
    float lowKeyTime;
    float highKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    float lastScaledTime;
    NiObjectNET* target;
    NiTimeController* next;
};

// src: modding community, Gamebryo object array layout
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* entries;
    unsigned short capacity;
    unsigned short size;
    unsigned short count;
    unsigned short growBy;
};

class NiControllerManager : public NiTimeController
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* object);  // src: PC_PDB_2019 0x141c0f840

    NiTObjectArray<NiControllerSequence*> sequences;  // src: reasoned name, controller sequences indexed for saving
};

// src: reasoned name, excluded sequence names referenced by the comparisons
extern "C" const char* animGroupInfo;
extern "C" const char* animGroupInfo_2_pName;

static_assert(sizeof(TESObjectREFR) == 0x110, "Reference layout");
static_assert(sizeof(TESForm) == 0x20, "Form layout");
static_assert(sizeof(BSTEventSource<ActorValueEvents::ActorValueChangedEvent>) == 0x58, "Event source layout");
static_assert(sizeof(OBJ_REFR) == 0x30, "Reference placement layout");
static_assert(offsetof(TESObjectREFR, animationGraphHolder) == 0x48, "Animation graph holder offset");
static_assert(offsetof(TESObjectREFR, spExtraList) == 0x100, "Extra list offset");
static_assert(offsetof(NiControllerSequence, state) == 0x68, "Controller sequence state offset");
static_assert(offsetof(NiControllerManager, sequences) == 0x48, "Controller sequence array offset");

namespace
{

// src: PC_PDB_2019 0x140432270
void GetAnimationSaveDetails(const TESObjectREFR& arRefr, bool& arbHasGraph, bool& arbIsUsedFurniture,
    bool& arbShouldSaveControllers)
{
    arbHasGraph = arRefr.animationGraphHolder.HasAnimationGraphManager();
    arbIsUsedFurniture = arRefr.IsFurniture() && arRefr.HasUsedMarker();
    arbShouldSaveControllers = false;

    if (!arbHasGraph && (!arRefr.GetTeleport() || arRefr.GetTeleport()->linkedDoor))
    {
        if (!arRefr.spExtraList.object->GetLastFinishedSequence())
        {
            // Q14: Keep the count branches and extract the active flag before testing it.
            unsigned int count;
            const NiControllerManager* manager = NiControllerManager::GetNiControllerManager(arRefr.Get3D());
            if (manager)
            {
                const unsigned char shiftedFlags = static_cast<unsigned char>(manager->flags >> NiTimeController::ActiveBit);
                count = (shiftedFlags & 1) != 0 ? manager->sequences.size : 0;
            }
            else
            {
                count = 0;
            }
            for (unsigned int index = 0; index < count && !arbShouldSaveControllers; ++index)
            {
                const NiControllerSequence* sequence = manager->sequences.entries[index];
                if (sequence && sequence->state != NiControllerSequence::Inactive)
                {
                    const BSFixedString& name = sequence->name;
                    const char* sequenceName = name.QString();
                    if (_stricmp(sequenceName, animGroupInfo) != 0)
                    {
                        sequenceName = name.QString();
                        if (_stricmp(sequenceName, animGroupInfo_2_pName) != 0)
                            arbShouldSaveControllers = true;
                    }
                }
            }
        }
        else
        {
            arbShouldSaveControllers = true;
        }
    }
}

}
}   // namespace ns_GetAnimationSaveDetails

// @f4 0x1404323d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectREFR_Animation_lambda_bf65c19c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectREFR_Animation_lambda_bf65c19c_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectREFR_Animation_lambda_bf65c19c_operator_call

// @f4 0x140432450  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectREFR_Animation_lambda_c5b81a7e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectREFR_Animation_lambda_c5b81a7e_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectREFR_Animation_lambda_c5b81a7e_operator_call

// @f4 0x1404324d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectREFR_Animation_lambda_f4fade95_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectREFR_Animation_lambda_f4fade95_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectREFR_Animation_lambda_f4fade95_operator_call

// @f4 0x140432560  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_Animation_lambda_d6d81cc1_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESObjectREFR_Animation_lambda_d6d81cc1_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectREFR_Animation_lambda_d6d81cc1_operator_call

// @f4 0x1404325b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_Animation_lambda_d6d81cc1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectREFR_Animation_lambda_d6d81cc1_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESObjectREFR_Animation_lambda_d6d81cc1_helper_func_cdecl

// @f4 0x140432630  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_Animation_lambda_3a911663_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectREFR_Animation_lambda_3a911663_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectREFR_Animation_lambda_3a911663_operator_call

// @f4 0x140432650  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_Animation_lambda_3a911663_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESObjectREFR_Animation_lambda_3a911663_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectREFR_Animation_lambda_3a911663_helper_func_cdecl

// @f4 0x1404326a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectREFR_Animation_lambda_0c23e58a_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESObjectREFR_Animation_lambda_0c23e58a_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectREFR_Animation_lambda_0c23e58a_operator_call

// @f4 0x1404326f0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectREFR_Animation_lambda_0c23e58a_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140432860  bscore/bstarrayalg.h:197
namespace ns_Find_BSActiveGraphIfInactiveEvent_ArrayEqualFunctor {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTEventSink<BSActiveGraphIfInactiveEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSActiveGraphIfInactiveEventEqualFunctor {
    bool operator()(const BSTEventSinkBSActiveGraphIfInactiveEvent* a, const BSTEventSinkBSActiveGraphIfInactiveEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BSActiveGraphIfInactiveEvent_ArrayEqualFunctor(BSTEventSinkBSActiveGraphIfInactiveEventPtrArray& arArray, BSTEventSinkBSActiveGraphIfInactiveEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkBSActiveGraphIfInactiveEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSActiveGraphIfInactiveEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSActiveGraphIfInactiveEvent_ArrayEqualFunctor

// @f4 0x1404328b0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSActiveGraphIfInactiveEvent {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BSActiveGraphIfInactiveEvent(BSTEventSinkBSActiveGraphIfInactiveEventPtrArray& arArray, BSTEventSinkBSActiveGraphIfInactiveEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSActiveGraphIfInactiveEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSActiveGraphIfInactiveEvent

// @f4 0x140432900  bscore/BSTArray.h:712
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_12e39f4b {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct NiNode;
struct Object6;
struct Object7;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_12e39f4b(Object3* apArg2);
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
    NiNode* m8; // +0x8
    Object6* m10; // +0x10
    Object7* m18; // +0x18
};

struct Object4
{
    void* m0; // +0x0
};

struct NiNode
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(void*, int);
    virtual void InsertChildAt();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63(int);
};

struct Object6
{
    int m0; // +0x0
};

struct Object7
{
    unsigned char m0; // +0x0
};


int Object::BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_12e39f4b(Object3* functor)
{
    int ret_p2;
    int value3;
    Object2* cur;
    void* value5;
    void* value;
    if (this->m10 == 0)
    {
        value = 0;
    }
    else
    {
        value = this->m0;
    }
    void* value2;
    if (this->m10 == 0)
    {
        value2 = 0;
    }
    else
    {
        value2 = (uint8_t*)this->m0 + ((unsigned __int64)(unsigned int)this->m10) * 8;
    }
    if (value != value2)
    {
        value3 = this->m10;
        cur = (Object2*)value;
        do
        {
            if (!(cur->m0 == 0 || cur->m0 == functor->m0->m0))
            {
                goto L_54;
            }
            cur = (Object2*)((uint8_t*)cur + 0x8);
        } while (((void*)(cur)) != value2);
    }
    { ret_p2 = 1; goto exit_p2; }
    L_54: ;
    functor->m8->vf63(functor->m10->m0);
    functor->m8->AttachChild(functor->m0->m0, 0);
    value5 = functor->m18;
    (&functor->m18->m0)[0] = 1;
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_12e39f4b

// @f4 0x140432990  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_d895dbed {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int TESObjectREFR_Animation_lambda_d895dbed_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_lambda_d895dbed
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_lambda_d895dbed(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_lambda_d895dbed
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_lambda_d895dbed(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct BSAnimationGraphManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* spGraphA_ExtendedBuffer_Core_Buffer;       // 48: inline storage or heap pointer
    uint32_t spGraphA_iSize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_lambda_d895dbed(BSAnimationGraphManager* owner, void** arFunctor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_lambda_d895dbed save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_lambda_d895dbed guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->spGraphA_iSize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->spGraphA_ExtendedBuffer_Core_Buffer : (void**)owner->spGraphA_ExtendedBuffer_Core_Buffer;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = TESObjectREFR_Animation_lambda_d895dbed_operator_call(*arFunctor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_d895dbed

// @f4 0x140432d00  shared/misc/BipedAnim.h:189
namespace ns_BipedAnim_ForEachBipedObject_UpdateAnimationBIPObjectVisitor {

struct BipedAnim {
    char pad[0x10];
    BIPOBJECT items[0x2c];
    bool ForEachBipedObject(void* dest);
};

bool UpdateAnimationBIPObjectVisitor_operator_call(void* dest, uint32_t* index, BIPOBJECT* item);

bool BipedAnim::ForEachBipedObject(void* visitor)
{
    bool ok = true;
    uint32_t i = 0;
    do {
        if (!ok)
            break;
        uint32_t index = i;
        ok = UpdateAnimationBIPObjectVisitor_operator_call(visitor, &index, &items[i]);
        ++i;
    } while (i < 0x2c);
    return ok;
}
}   // namespace ns_BipedAnim_ForEachBipedObject_UpdateAnimationBIPObjectVisitor

// @f4 0x140432d70  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSActiveGraphIfInactiveEvent_ArrayEqualFunctor {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTEventSink<BSActiveGraphIfInactiveEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSActiveGraphIfInactiveEventEqualFunctor {
    bool operator()(const BSTEventSinkBSActiveGraphIfInactiveEvent* a, const BSTEventSinkBSActiveGraphIfInactiveEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BSActiveGraphIfInactiveEvent_ArrayEqualFunctor(BSTEventSinkBSActiveGraphIfInactiveEventPtrArray& arArray, BSTEventSinkBSActiveGraphIfInactiveEvent*& arValue, BSTEventSinkBSActiveGraphIfInactiveEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSActiveGraphIfInactiveEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSActiveGraphIfInactiveEvent_ArrayEqualFunctor

// @f4 0x140432dd0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSActiveGraphIfInactiveEvent {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BSActiveGraphIfInactiveEvent(BSTEventSinkBSActiveGraphIfInactiveEventPtrArray& arArray, BSTEventSinkBSActiveGraphIfInactiveEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSActiveGraphIfInactiveEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSActiveGraphIfInactiveEvent

// @f4 0x140432e50  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSStaticStringT_260_ctor_TESObjectREFR_Animation {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSStaticStringT_260_ctor_TESObjectREFR_Animation();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSStaticStringT_260_ctor_TESObjectREFR_Animation()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSStaticStringT_260_ctor_TESObjectREFR_Animation

// @f4 0x140432e80  bscore/bsstring.h:961
namespace ns_BSStaticStringT_260_ctor_TESObjectREFR_Animation {
extern "C" void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void* self, const char* name, uint32_t flags);
extern "C" const char str_empty;

extern "C" void* BSStaticStringT_260_ctor_TESObjectREFR_Animation(void* self, void* arRhs)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p + 0x108) = 0;
    *reinterpret_cast<uint32_t*>(p + 0x110) = 0;
    const char* name = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(arRhs) + 0x108);
    if (name == nullptr) {
        name = &str_empty;
    }
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(self, name, 0);
    return self;
}
}   // namespace ns_BSStaticStringT_260_ctor_TESObjectREFR_Animation

// @f4 0x140432ec0  bscore/bsstring.h:660
namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_ctor_TESObjectREFR_Animation {
extern "C" void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void* self, const char* name, uint32_t flags);
extern "C" const char str_empty;

extern "C" void* BSStringT_char_260_FixedLengthMemoryManagementPol_ctor_TESObjectREFR_Animation(void* self, void* arString)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p + 0x108) = 0;
    *reinterpret_cast<uint32_t*>(p + 0x110) = 0;
    const char* name = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(arString) + 0x108);
    if (name == nullptr) {
        name = &str_empty;
    }
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(self, name, 0);
    return self;
}
}   // namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_ctor_TESObjectREFR_Animation

// @f4 0x140432f00  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_ctor_TESObjectREFR_Animation {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_ctor_TESObjectREFR_Animation();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_ctor_TESObjectREFR_Animation()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_ctor_TESObjectREFR_Animation

// @f4 0x140432fa0  shared/events/BGSAnimSoundEvent.h:29
namespace ns_BGSAnimSoundEvent_ctor {

struct BGSAnimSoundEvent
{
    uint64_t uiHolderIDC;
    FixedString name;
    FixedString description;
    FixedString label;
    uint32_t hOwner;
};

FixedString* BSFixedString_ctor_2(FixedString* destination, const FixedString& source);
FixedString* BSFixedString_ctor(FixedString* destination);

BGSAnimSoundEvent* BGSAnimSoundEvent_ctor(BGSAnimSoundEvent* entry, const FixedString& arAction, const FixedString& arSoundName,
                          const uint32_t& ahOwner)
{
    entry->uiHolderIDC = ahOwner;
    BSFixedString_ctor_2(&entry->name, arAction);
    BSFixedString_ctor(&entry->description);
    BSFixedString_ctor_2(&entry->label, arSoundName);
    entry->hOwner = ahOwner;
    return entry;
}
}   // namespace ns_BGSAnimSoundEvent_ctor

// @f4 0x1404330c0
namespace ns_BGSAnimSoundEvent_dtor {
uint64_t BSFixedString_dtor(uint64_t);

uint64_t BGSAnimSoundEvent_dtor(uint64_t self)
{
    BSFixedString_dtor((self + 0x18));
    BSFixedString_dtor(self + 0x10);
    return BSFixedString_dtor(self + 0x8);
}
}   // namespace ns_BGSAnimSoundEvent_dtor

// @f4 0x1404331b0  shared/animation/animationsystemutils_visitor.h:28
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_d895dbed_operator_call {
struct Info
{
    void* type;                 // 0x00
};

extern void* BShkbAnimationGraph_GraphTypeName;

Info* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int TESObjectREFR_Animation_lambda_d895dbed_operator_call(void* context, void* object, Info* info);

// Visitor step: objects whose info has type BShkbAnimationGraph_GraphTypeName are handled by TESObjectREFR_Animation_lambda_d895dbed_operator_call; the walk continues otherwise.
int AnimationSystemUtils_VisithkbGraphFunctor_lambda_d895dbed_operator_call(void** context, void** aspGraph)
{
    int result = 1;
    if (*aspGraph) {
        Info* info = BShkbAnimationGraph_GetGraphTypeImpl(*aspGraph);
        if (info->type == BShkbAnimationGraph_GraphTypeName)
            result = TESObjectREFR_Animation_lambda_d895dbed_operator_call(*context, *aspGraph, info);
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_d895dbed_operator_call

// @f4 0x140433210  shared/tesforms/world/TESObjectREFR_Animation.cpp:1119
namespace ns_LoadBipedObjectsFunctor_operator_call {
uint64_t IAnimationGraphManagerHolder_LoadAnimationGraphManager_BSTSmartPointer(uint64_t, uint64_t);
class BSAnimationGraphManager {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class IAnimationGraphManagerHolder {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t GetAnimationGraphManagerImpl(uint64_t) = 0;
};

uint8_t LoadBipedObjectsFunctor_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arObjectToLoad)
{
    uint64_t outputValue1;
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arObjectToLoad + 0x40);
    outputValue1 = 0;
    if (!(value91 == 0)) {
        const uint64_t value271 = *reinterpret_cast<const uint64_t*>(value91);
        reinterpret_cast<IAnimationGraphManagerHolder*>(value91)->GetAnimationGraphManagerImpl(reinterpret_cast<uintptr_t>(&outputValue1));
    }
    const uint64_t value381 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult461 = IAnimationGraphManagerHolder_LoadAnimationGraphManager_BSTSmartPointer(value381, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value511 = outputValue1;
    if (!(value511 == 0)) {
        const uint32_t atomicValue641 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value511 + 0x8)->fetch_add((static_cast<uint32_t>(callResult461) | 0xffffffffu)));
        if (!((atomicValue641 - 1) != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value511);
            reinterpret_cast<BSAnimationGraphManager*>(value511)->Invoke(1);
        }
    }
    return 1;
}
}   // namespace ns_LoadBipedObjectsFunctor_operator_call

// @f4 0x140433270  shared/tesforms/world/TESObjectREFR_Animation.cpp:1051
namespace ns_SaveBipedObjectsFunctor_operator_call {
uint64_t IAnimationGraphManagerHolder_SaveAnimationGraphManager_BSTSmartPointer(uint64_t, uint64_t, uint8_t);
class BSAnimationGraphManager {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class IAnimationGraphManagerHolder {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t GetAnimationGraphManagerImpl(uint64_t) = 0;
};

uint8_t SaveBipedObjectsFunctor_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arObjectToSave)
{
    uint64_t outputValue1;
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arObjectToSave + 0x40);
    outputValue1 = 0;
    if (!(value91 == 0)) {
        const uint64_t value271 = *reinterpret_cast<const uint64_t*>(value91);
        reinterpret_cast<IAnimationGraphManagerHolder*>(value91)->GetAnimationGraphManagerImpl(reinterpret_cast<uintptr_t>(&outputValue1));
    }
    const uint64_t value381 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult491 = IAnimationGraphManagerHolder_SaveAnimationGraphManager_BSTSmartPointer(value381, reinterpret_cast<uintptr_t>(&outputValue1), 1);
    const uint64_t value541 = outputValue1;
    if (!(value541 == 0)) {
        const uint32_t atomicValue671 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value541 + 0x8)->fetch_add((static_cast<uint32_t>(callResult491) | 0xffffffffu)));
        if (!((atomicValue671 - 1) != 0)) {
            const uint64_t value761 = *reinterpret_cast<const uint64_t*>(value541);
            reinterpret_cast<BSAnimationGraphManager*>(value541)->Invoke(1);
        }
    }
    return 1;
}
}   // namespace ns_SaveBipedObjectsFunctor_operator_call

// @f4 0x1404332d0
namespace ns_AnimationStreamLoadGame_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void AnimationStreamLoadGame_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* AnimationStreamLoadGame_scalar_deleting_dtor(void* object, uint32_t flags)
{
    AnimationStreamLoadGame_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AnimationStreamLoadGame_scalar_deleting_dtor

// @f4 0x140433330
namespace ns_AnimationStreamSaveGame_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void AnimationStreamSaveGame_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* AnimationStreamSaveGame_scalar_deleting_dtor(void* object, uint32_t flags)
{
    AnimationStreamSaveGame_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AnimationStreamSaveGame_scalar_deleting_dtor

// @f4 0x140433390
namespace ns_BSAnimGraphVisit_BShkbVisitor_scalar_deleting_dtor {
struct BShkbVisitor;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSAnimGraphVisit_BShkbVisitor_dtor(BShkbVisitor* visitor);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

BShkbVisitor* BSAnimGraphVisit_BShkbVisitor_scalar_deleting_dtor(BShkbVisitor* visitor, uint32_t deletionFlags)
{
    BSAnimGraphVisit_BShkbVisitor_dtor(visitor);
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, visitor, false);
    }
    return visitor;
}
}   // namespace ns_BSAnimGraphVisit_BShkbVisitor_scalar_deleting_dtor

// @f4 0x1404333f0
namespace ns_IAnimationStreamRead_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IAnimationStreamRead_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IAnimationStreamRead_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IAnimationStreamRead_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_IAnimationStreamRead_scalar_deleting_dtor

// @f4 0x140433440
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IAnimationStreamWrite_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IAnimationStreamWrite_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IAnimationStreamWrite_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

// @f4 0x140433490
namespace ns_InactiveGraphCheckVisitor_scalar_deleting_dtor {
struct BShkbVisitor;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSAnimGraphVisit_BShkbVisitor_dtor(BShkbVisitor* visitor);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

BShkbVisitor* InactiveGraphCheckVisitor_scalar_deleting_dtor(BShkbVisitor* visitor, uint32_t deletionFlags)
{
    BSAnimGraphVisit_BShkbVisitor_dtor(visitor);
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, visitor, false);
    }
    return visitor;
}
}   // namespace ns_InactiveGraphCheckVisitor_scalar_deleting_dtor

// @f4 0x140433550  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern const char str_empty;

extern uint32_t BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void* pDst, const char* pStr, uint32_t uArg3);

struct BSTArrayAllocatorFunctor {
    void* vftable;
    void* m_pArray;
};

struct Elem {
    uint8_t m_o0[0x108];
    const char* m_o108;
    uint32_t m_o110;
    uint8_t m_o114[0x4];
};

struct Array {
    uint8_t m_o0[0x8];
    void* m_o8;
    uint32_t m_o10;
    uint8_t m_o14[0x4];
    uint8_t m_o18[0x8];
};

uint32_t BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add(Array* pThis, const Elem* aValue) {
    BSTArrayAllocatorFunctor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.m_pArray = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o18, &functor, pThis->m_o10, 0x118);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if (idx != 0xFFFFFFFFu) {
        Elem* pElem = reinterpret_cast<Elem*>(
            reinterpret_cast<uint8_t*>(pThis->m_o8) + static_cast<size_t>(idx) * 0x118);
        if (pElem != nullptr) {
            pElem->m_o108 = nullptr;
            pElem->m_o110 = 0;
            const char* pStr = aValue->m_o108 != nullptr ? aValue->m_o108 : &str_empty;
            BSStringT_char_260_FixedLengthMemoryManagementPol_Set(pElem, pStr, 0);
        }
    }

    return idx;
}
}   // namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add

// @f4 0x140433660  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSActiveGraphIfInactiveEvent {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSActiveGraphIfInactiveEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSActiveGraphIfInactiveEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSActiveGraphIfInactiveEvent

// @f4 0x140433740  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_RegisterSink {
struct Listener;
struct ListenerArray
{
    Listener** entries;
    uint32_t capacity;
    uint32_t count;
    uint32_t size;

    uint32_t Find(Listener* listener) const
    {
        uint32_t found = uint32_t(-1);
        for (uint32_t index = 0; index < size && found == uint32_t(-1); ++index)
            if (entries[index] == listener)
                found = index;
        return found;
    }
};

struct AllocatorFunctor
{
    const void* virtualTable;
    ListenerArray* array;
};

struct BSSpinLock
{
    uint32_t OwningThread;
    volatile long depth;

    void Release(uint32_t noOwner)
    {
        const long previous = depth;
        const long remaining = previous - 1;
        if (remaining == 0)
        {
            OwningThread = noOwner;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, noOwner, previous);
        }
        else
            _InterlockedDecrement(&depth);
    }
};

struct EventSource
{
    BSSpinLock lock;
    ListenerArray listeners;
    ListenerArray pendingAdditions;
    ListenerArray pendingRemovals;
    uint8_t dispatching;
};

extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t delay);
void BSTArrayBase_MoveItems(uint32_t* size, Listener** entries, uint32_t index, uint32_t moveFrom,
                   uint32_t moveCount, uint32_t stride);
uint32_t BSTArrayBase_AddUninitialized(uint32_t* size, AllocatorFunctor* allocator, uint32_t capacity, uint32_t stride);

__forceinline void AddListener(ListenerArray& listeners, Listener* listener)
{
    if (listeners.Find(listener) == uint32_t(-1))
    {
        AllocatorFunctor allocator;
        allocator.array = &listeners;
        allocator.virtualTable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        const uint32_t index = BSTArrayBase_AddUninitialized(&listeners.size, &allocator, listeners.capacity, sizeof(Listener*));
        if (index != uint32_t(-1))
        {
            Listener** slot = &listeners.entries[index];
            if (slot)
                *slot = listener;
        }
    }
}

void BSTEventSource_BSActiveGraphIfInactiveEvent_RegisterSink(EventSource* source, Listener* pSink)
{
    if (pSink)
    {
        BSSpinLock_Lock(&source->lock, 0);
        const uint32_t noOwner = 0;
        if (source->dispatching > noOwner)
            AddListener(source->pendingAdditions, pSink);
        else
            AddListener(source->listeners, pSink);

        ListenerArray& removals = source->pendingRemovals;
        uint32_t index = uint32_t(-1);
        uint32_t candidate = 0;
        if (removals.size != 0)
        {
            size_t offset = 0;
            do
            {
                if (index != uint32_t(-1))
                    break;
                const char* storage = reinterpret_cast<const char*>(removals.entries);
                if (*reinterpret_cast<Listener* const*>(storage + offset) == pSink)
                    index = candidate;
                ++candidate;
                offset += sizeof(Listener*);
            } while (candidate < removals.size);
        }
        if (index != uint32_t(-1))
        {
            const uint32_t following = removals.size - index - 1;
            const uint32_t moveCount = following < 1 ? following : 1;
            BSTArrayBase_MoveItems(&removals.size, removals.entries, index, removals.size - moveCount, moveCount, sizeof(Listener*));
            --removals.size;
        }
        source->lock.Release(noOwner);
    }
}
}   // namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_RegisterSink

// @f4 0x140433af0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSActiveGraphIfInactiveEvent {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_BSActiveGraphIfInactiveEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBSActiveGraphIfInactiveEventPtrArray::BSTArray_RemoveFast_BSActiveGraphIfInactiveEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkBSActiveGraphIfInactiveEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSActiveGraphIfInactiveEvent

// @f4 0x140433ed0  shared/tesforms/world/TESObjectREFR_Animation.cpp:406
// src: PC_PDB_2019 0x140433ed0

class hkbNode
{
public:
    unsigned char unk00[0x42];
    unsigned char m_cloneState;
    unsigned char m_type;
    unsigned char unk44[0x7A];
    unsigned char m_byteBE;
    unsigned char unkBF;
};

class InactiveGraphCheckVisitor
{
public:
    void* mVtable;
    unsigned char unk08[0x10];
    bool m_bInactive;
};

namespace BSAnimGraphVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kSkip = 1
    };
}

BSAnimGraphVisit::BSVisitControl InactiveGraphCheckVisitor_Visit(InactiveGraphCheckVisitor* self, hkbNode* apNode)
{
    if (apNode)
    {
        unsigned char ucType = apNode->m_type;
        if ((unsigned char)(ucType - 0x30) <= 0xf)
        {
            self->m_bInactive = false;
        }
        else
        {
            int iType = ucType;
            switch (iType)
            {
            case 0xf:
                self->m_bInactive = false;
                break;
            case 4:
                self->m_bInactive = apNode->m_byteBE == 2;
                break;
            }
        }
    }
    return self->m_bInactive ? BSAnimGraphVisit::kContinue : BSAnimGraphVisit::kSkip;
}

// @f4 0x140433f20  bscore/BSTArray.inl:286

extern "C" uint64_t* BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_begin(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}

// @f4 0x140433f40  bscore/BSTArray.inl:308
// BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_end: end() of an array of 0x118-byte entries (null when empty).

struct Entry118
{
    unsigned char data[0x118];
};

struct Entry118Iterator
{
    Entry118* ptr;
};

struct Entry118Array
{
    Entry118Iterator BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_end() const;

    void* unk00;
    Entry118* data;
    unsigned char pad10[0x8];
    unsigned int size;
};

Entry118Iterator Entry118Array::BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_end() const
{
    Entry118Iterator it;
    unsigned int count = size;
    if (!count) {
        it.ptr = 0;
        return it;
    }
    it.ptr = data + count;
    return it;
}

// @f4 0x140433f70  Havok/behavior/behavior/node/hkbNode.inl:35
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
    uint8_t unk42;
    uint8_t unk43;
};

unsigned int hkbNode_getType(UnkObject* self) {
    return self->unk43;
}

// @f4 0x140433f80  Havok/behavior/behavior/node/hkbNode.inl:51
// Reasoned: whether the type byte at 0x43 is in 0x30..0x3F.
struct hkbNode_isTransitionEffect_Object
{
    bool hkbNode_isTransitionEffect() const;

    uint8_t unk00[0x43];
    uint8_t type; // 0x43
};

bool hkbNode_isTransitionEffect_Object::hkbNode_isTransitionEffect() const
{
    return type >= 0x30 && type <= 0x3F;
}

// @f4 0x1429ce060  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Animation {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Animation();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Animation() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Animation);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Animation

// @f4 0x1429ce090  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectREFR_Animation()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429ce0a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_Animation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_Animation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_Animation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_Animation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_Animation

// @f4 0x1429ce0b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR_Animation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR_Animation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR_Animation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR_Animation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR_Animation

// @f4 0x1429ce0c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_Animation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_Animation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_Animation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_Animation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_Animation

// @f4 0x1429ce0d0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR_Animation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR_Animation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR_Animation);
}

// @f4 0x1429ce0e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR_Animation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR_Animation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR_Animation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR_Animation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR_Animation

// @f4 0x1429ce0f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_Animation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_Animation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_Animation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_Animation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_Animation

// @f4 0x1429ce100  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESObjectREFR_Animation[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectREFR_Animation()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESObjectREFR_Animation, 0);
}

// @f4 0x1429ce170  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectREFR_Animation {
extern float fHk2BSScaleSC_TESObjectREFR_Animation;
extern float fBS2HkScaleSC_TESObjectREFR_Animation;

float init_bhkConvert_fBS2HkScaleSC_TESObjectREFR_Animation()
{
    fBS2HkScaleSC_TESObjectREFR_Animation = 1.0f / fHk2BSScaleSC_TESObjectREFR_Animation;
    return 1.0f / fHk2BSScaleSC_TESObjectREFR_Animation;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectREFR_Animation

// @f4 0x1429ce190  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectREFR_Animation {
extern "C" float fBS2HkScaleSC_TESObjectREFR_Animation;
extern "C" float vBS2HkScaleSC_TESObjectREFR_Animation;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESObjectREFR_Animation;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESObjectREFR_Animation;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESObjectREFR_Animation()
{
    float v = fBS2HkScaleSC_TESObjectREFR_Animation;
    vBS2HkScaleSC_TESObjectREFR_Animation = v;
    vBS2HkScaleSC_m128_f32_1_TESObjectREFR_Animation = v;
    vBS2HkScaleSC_m128_f32_2_TESObjectREFR_Animation = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectREFR_Animation

// @f4 0x1429ce1c0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectREFR_Animation {
extern "C" float fHk2BSScaleSC_TESObjectREFR_Animation;
extern "C" float vHk2BSScaleSC_TESObjectREFR_Animation;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESObjectREFR_Animation;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESObjectREFR_Animation;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESObjectREFR_Animation()
{
    float v = fHk2BSScaleSC_TESObjectREFR_Animation;
    vHk2BSScaleSC_TESObjectREFR_Animation = v;
    vHk2BSScaleSC_m128_f32_1_TESObjectREFR_Animation = v;
    vHk2BSScaleSC_m128_f32_2_TESObjectREFR_Animation = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectREFR_Animation

// @f4 0x142b6a340
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b6a3a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR_Animation()
{
}

// @f4 0x142b6a3b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR_Animation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR_Animation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR_Animation

// @f4 0x142b6a3c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_Animation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_Animation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR_Animation

// @f4 0x142b6a3d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR_Animation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR_Animation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR_Animation

// @f4 0x142b6a3e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR_Animation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR_Animation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR_Animation

// @f4 0x142b6a3f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_Animation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_Animation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectREFR_Animation
