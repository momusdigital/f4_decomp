// Functions of shared/animation/BGSSynchronizedAnimationManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include <new>
#include <xmmintrin.h>
#include "BaseFormComponent.h"
#include "BSTEventSource.h"
#include "shared/SubgraphIdentifier.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/ScrapHeap.h"

// @f4 0x140812a50  shared/animation/BGSSynchronizedAnimationManager.cpp:168
namespace ns_CharacterData_ctor_BGSSynchronizedAnimationManager {
extern uint32_t BSUntypedPointerHandle_21_5_hNull; // the invalid pointer handle value

extern const __m128 NiTransform_IDENTITY; // identity rotation, first row
extern const __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x; // identity rotation, second row
extern const __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x; // identity rotation, third row
extern const __m128 NiTransform_IDENTITY_m_Translate_x; // zero translation with unit scale

struct NiMatrix3
{
    __m128 entry[3];

    NiMatrix3()
    {
        _mm_store_ps(reinterpret_cast<float*>(&entry[0]), _mm_load_ps(reinterpret_cast<const float*>(&NiTransform_IDENTITY)));
        _mm_store_ps(reinterpret_cast<float*>(&entry[1]), _mm_load_ps(reinterpret_cast<const float*>(&NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x)));
        _mm_store_ps(reinterpret_cast<float*>(&entry[2]), _mm_load_ps(reinterpret_cast<const float*>(&NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x)));
    }
};

struct NiTransform
{
    NiMatrix3 m_Rotate; // 00
    union
    {
        struct
        {
            NiPoint3 m_Translate; // 30
            float m_fScale;       // 3c
        };
        __m128 m_TranslateScale;
    };

    NiTransform()
    {
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_TranslateScale), _mm_load_ps(reinterpret_cast<const float*>(&NiTransform_IDENTITY_m_Translate_x)));
    }
};

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

struct BSUntypedPointerHandle
{
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}

    uint32_t uiHandle;
};

extern BSFixedString BSFixedString_QEmptyString_empty; // shared empty string
extern uint32_t BSFixedString_QEmptyString_local_static_guard;      // initialization guard of the shared empty string
void atexit_BSFixedString_QEmptyString_empty();               // releases the shared empty string at exit
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator); // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* apArray);              // BSTArrayBase::BSTArrayBase

inline const BSFixedString& EmptyString()
{
    const uint32_t initialized = 1;
    if (!(BSFixedString_QEmptyString_local_static_guard & initialized))
    {
        BSFixedString_QEmptyString_local_static_guard |= initialized;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}


// A heap-allocated array: the allocator's block followed by the element count.
template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10
};

class CharacterData
{
public:
    CharacterData();

    NiTransform InitialMarkMS;                    // 000
    NiTransform CurrentOffsetMS;                  // 040
    NiTransform CurrentTransWS;                   // 080
    NiTransform UpdateDelta;                      // 0c0
    BSFixedString sEventName;                     // 100
    BSUntypedPointerHandle hRefr;                 // 108
    BSTArray<BSTEventSource<BSTransformDeltaEvent>*> DeltaTransformSourceA; // 110
    BSFixedString AnimationName;                  // 128
    float LastFrameZTranslation;                  // 130
    float LastFrameZDelta;                        // 134
    uint32_t uiStoredCollisionGroup;              // 138
    uint32_t CharacterStateType;                  // 13c
    bool bMarkComputed;                           // 140
    bool bLead;                                   // 141
    bool bAddedToScene;                           // 142
    bool bRemovedEarly;                           // 143
    bool bFlaggedForEarlyRemoval;                 // 144
    bool bForcedTo3rdPerson;                      // 145
};

// src: PC_PDB_2019 0x140812a50
CharacterData::CharacterData()
    : sEventName(EmptyString()),
      AnimationName(EmptyString()),
      LastFrameZTranslation(0.0f),
      LastFrameZDelta(0.0f),
      uiStoredCollisionGroup(0),
      CharacterStateType(0),
      bMarkComputed(false),
      bLead(false),
      bAddedToScene(false),
      bRemovedEarly(false),
      bFlaggedForEarlyRemoval(false),
      bForcedTo3rdPerson(false)
{
}
}   // namespace ns_CharacterData_ctor_BGSSynchronizedAnimationManager

// @f4 0x140813800  shared/animation/BGSSynchronizedAnimationManager.cpp:508
namespace ns_GetMatchingSyncEvent_SubgraphIdentifier_TESObjectREFR {
extern void BSFixedString_ctor(void *);

extern void BSFixedString_dtor(void *);

class BSFixedString {
public:
  const char *data;
  unsigned __int64 hashValue() const {
    return reinterpret_cast<unsigned __int64>(data);
  }
  bool equals(const BSFixedString &rhs) const { return data == rhs.data; }

public:
  BSFixedString() { BSFixedString_ctor(this); }

  ~BSFixedString() { BSFixedString_dtor(this); }
};

struct SubgraphIdentifier {
  unsigned __int64 identifier;
  unsigned __int64 hashValue() const { return identifier; }
  bool equals(const SubgraphIdentifier &rhs) const {
    return identifier == rhs.identifier;
  }
};

struct NiTransform;
extern const NiTransform NiTransform_IDENTITY;
struct NiTransform {
  NiMatrix3 rotation;
  NiPoint3 translate;
  float scale;
  NiTransform(const NiTransform &other)
      : rotation(other.rotation), scale(1.0f) {
    _mm_store_ps(&translate.x, _mm_load_ps(&other.translate.x));
  }
};

struct SceneEventData {
  NiTransform transform;
  unsigned uiLinkCRC;
  BSFixedString BehaviorGraphName;

  SceneEventData() : transform(NiTransform_IDENTITY), uiLinkCRC(0) {}
};

extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
template <class K, class V> struct EventMap {
  struct Node {
    K key;
    V value;
    Node *next;
  };
  unsigned flags, capacity, freeCount, freeIndex;
  Node *sentinel;
  void *allocator;
  Node *entries;
  bool get(const K &key, V &out) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, key.hashValue(), 0);
    Node *found = 0;
    if (entries) {
      Node *n = &entries[hash & (capacity - 1)];
      if (n && n->next) {
        do {
          if (n->key.equals(key)) {
            found = n;
            break;
          }
          n = n->next;
        } while (n && n != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }
};
struct SyncData {
  char arena[0x40];
  EventMap<BSFixedString, SceneEventData *> events;
};
extern EventMap<SubgraphIdentifier, SyncData *> SyncAnimData_at_8;
inline EventMap<SubgraphIdentifier, SyncData *> *GetSyncDataTable() {
  return &SyncAnimData_at_8;
}
struct GraphInfo {
  BSFixedString graph, name;
  SubgraphIdentifier id;
  unsigned __int64 flags;
};
class BSScrapArrayAllocator {
public:
  ScrapHeap* heap;
  GraphInfo *data;
  unsigned capacity;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
struct GraphArray : BSScrapArrayAllocator, BSTArrayBase {
  GraphArray() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f(this);
    BSTArrayBase_InitialReserve(this, f, 5, sizeof(GraphInfo));
  }
  ~GraphArray() {
    if (data) {
      GraphInfo *p = data;
      unsigned n = size;
      if (n) {
        size_t remaining = n;
        do {
          p->~GraphInfo();
          ++p;
        } while (--remaining);
      }
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
class TESObjectREFR {
public:
  struct Methods {
    void *preceding[151];
    void (*graphs)(const TESObjectREFR *, unsigned, GraphArray &);
  };
  Methods *methods;
};
extern bool GetMatchingSyncEvent_SubgraphIdentifier_BGSSynchronizedAnimationManager(const SubgraphIdentifier &, SceneEventData &,
                          BSFixedString &);
extern void *BGSSynchronizedAnimationManager_SceneEventData_operator_assign(SceneEventData *, const SceneEventData *);
// src: PC_PDB_2019 0x140813800
bool GetMatchingSyncEvent(const SubgraphIdentifier &arGraphIdentifier,
                          const TESObjectREFR *apTargetRef,
                          const BSFixedString &arEventName,
                          BSFixedString &arFoundEvent) {
  bool result = false;
  SceneEventData eventData;
  SyncData *sync;
  SceneEventData *event;
  EventMap<SubgraphIdentifier, SyncData *> *table = GetSyncDataTable();
  if (table && table->get(arGraphIdentifier, sync) &&
      sync->events.get(arEventName, event)) {
    BGSSynchronizedAnimationManager_SceneEventData_operator_assign(&eventData, event);
    bool matched = false;
    GraphArray behaviorRootA;
    apTargetRef->methods->graphs(apTargetRef, 0, behaviorRootA);
    for (unsigned i = 0; i < behaviorRootA.size && !matched; ++i)
      matched = GetMatchingSyncEvent_SubgraphIdentifier_BGSSynchronizedAnimationManager(behaviorRootA.data[i].id, eventData, arFoundEvent);
    result = true;
  }
  return result;
}
}   // namespace ns_GetMatchingSyncEvent_SubgraphIdentifier_TESObjectREFR

// @f4 0x140813a70  shared/animation/BGSSynchronizedAnimationManager.cpp:530
namespace ns_GetMatchingSyncEvent_TESObjectREFR {
// The engine's thread-local memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Selects a memory context for the current thread and restores the previous one on scope exit.  src: reasoned name
struct AllocatorContext {
    AllocatorContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~AllocatorContext() { etMemContextS = saved; }

    uint32_t saved;
};

// src: RTTI (class name)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};


// src: PC_PDB_2019 0x140431bf0 (constructor arguments)
struct BGSBehaviorRootData {
    BSFixedString behaviorGraph;
    BSFixedString rootName;
    SubgraphIdentifier identifier;
    bool firstPerson;
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base);

// The engine's dynamic array.  src: RTTI (class key)
template <class T, class Allocator>
class BSTArray {
public:
    explicit BSTArray(uint32_t reserveCount)
    {
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, reserveCount, sizeof(T));
    }

    ~BSTArray()
    {
        T* items = (T*)allocator.data;
        if (items) {
            uint32_t count = base.size;
            if (count) {
                uint64_t remaining = count;
                do {
                    items->~T();
                    ++items;
                } while (--remaining);
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    T* GetData() { return (T*)allocator.data; }

    Allocator allocator;
    BSTArrayBase base;
};

// src: RTTI (class name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t reserveCount) : BSTArray<T, BSScrapArrayAllocator>(reserveCount) {}
};

// src: RTTI (class name)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void Unk32();
    virtual void Unk33();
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
    virtual void Unk4C();
    virtual void Unk4D();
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
    virtual void Unk70();
    virtual void Unk71();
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
    virtual void Unk8B();
    virtual void Unk8C();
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
    // src: PC_PDB_2019 0x140430800
    virtual bool GetBehaviorRootData(bool firstPersonOnly, BSScrapArray<BGSBehaviorRootData>& rootData) const;
};

// src: PC_PDB_2019 0x140813800
bool GetMatchingSyncEvent(const SubgraphIdentifier& subgraph, const TESObjectREFR* partner, const BSFixedString& eventName, BSFixedString& matchingEvent);

// src: PC_PDB_2019 0x140813a70
bool GetMatchingSyncEvent(const TESObjectREFR* apRef, const BSFixedString& arEventName, const TESObjectREFR* apTargetRef, BSFixedString& arFoundEvent)
{
    AllocatorContext context(0x73);
    bool found = false;
    if (apRef && apTargetRef) {
        BSScrapArray<BGSBehaviorRootData> behaviorRootA(5);
        apRef->GetBehaviorRootData(false, behaviorRootA);
        for (uint32_t i = 0; i < behaviorRootA.base.size && !found; ++i) {
            found = GetMatchingSyncEvent(behaviorRootA.GetData()[i].identifier, apTargetRef, arEventName, arFoundEvent);
        }
    }
    return found;
}
}   // namespace ns_GetMatchingSyncEvent_TESObjectREFR

// @f4 0x140814b60  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_CharacterData {
class BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString*, const BSFixedString&);
class BSFixedString {
    const char* data;
public:
    BSFixedString(const BSFixedString& rhs) { BSFixedString_ctor_2(this, rhs); }
};

struct TransformSources;
extern void BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_BGSSynchronizedAnimationManager(TransformSources*, const TransformSources&);
struct TransformSources : BSTArrayHeapAllocator, BSTArrayBase {
    TransformSources(const TransformSources& rhs) { BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_BGSSynchronizedAnimationManager(this, rhs); }
};

struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];
    NiPoint4() {}
    NiPoint4(const NiPoint4& v) { _mm_store_ps(m_pt, _mm_load_ps(v.m_pt)); }
    NiPoint4& operator=(const NiPoint4& v) {
        _mm_store_ps(m_pt, _mm_load_ps(v.m_pt));
        return *this;
    }
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
    NiMatrix3(const NiMatrix3& other) {
        m_pEntry[0] = other.m_pEntry[0];
        m_pEntry[1] = other.m_pEntry[1];
        m_pEntry[2] = other.m_pEntry[2];
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    union {
        __m128 translationAndScale;
        struct { float x, y, z, m_fScale; };
    };
    NiTransform(const NiTransform& other) : m_Rotate(other.m_Rotate), m_fScale(1.0f) {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
    }
};

struct CharacterData {
    NiTransform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
    BSFixedString sEventName;
    unsigned hRefr;
    TransformSources DeltaTransformSourceA;
    BSFixedString AnimationName;
    float LastFrameZTranslation, LastFrameZDelta;
    unsigned uiStoredCollisionGroup, CharacterStateType;
    bool bMarkComputed, bLead, bAddedToScene, bRemovedEarly, bFlaggedForEarlyRemoval, bForcedTo3rdPerson;
};

template<int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
};

template<int Alignment> class BSTAlignedHeapArrayAllocator<Alignment>::Allocator {
protected:
    void* data;
    unsigned capacity;
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned, unsigned, Arg);
};

template<> template<>
// src: PC_PDB_2019 0x140814b60
void BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const CharacterData&>(
    unsigned aiStartIndex, unsigned aiCount, const CharacterData& aP0) {
    CharacterData* next = static_cast<CharacterData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CharacterData(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_CharacterData
