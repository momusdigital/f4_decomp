// Functions of game/ai/ProcessLists in the original source (src: PDB 1.10.155).
#define BSSIMPLELIST_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSSimpleList.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include <new>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "MagicTarget.h"
#include "ActorState.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "BSTEventSource.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "TESObjectREFR.h"
#include "types/BGSStoryTeller.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSKeyword.h"
#include "types/TESTopic.h"
#include "types/TESTopicInfo.h"
#include "types/TESFaction.h"
#include "enums/DEFAULT_OBJECT.h"
#include "enums/DETECTION_PRIORITY.h"
#include "enums/DIALOGUE_TYPE.h"
#include "enums/FALLOUT_BEHAVIORS.h"
#include "enums/PLAYER_ACTION.h"

// @f4 0x140f058c0  game/ai/ProcessLists.cpp:5582
#pragma push_macro("BSSIMPLELIST_SPECIAL_MEMBERS")
namespace ns_ProcessLists_DisableExcessDeadActors {
#define BSSIMPLELIST_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &handle, NiPointer<Actor> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out = static_cast<Actor *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out->m_uiRefCount >> 11) != index) {
            handle.iBits = 0;
            out = 0;
        }
    } else
        out = 0;
    return out != 0;
}

typedef BSSimpleList<Actor *> ActorNode;
struct ActorLink : ActorNode {
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    explicit ActorLink(Actor *p) : ActorNode(p) {}
};
// The node destructor detaches each successor before releasing it.
// @f4-second-body 0x140f186a0
void BSSimpleList_Actor_dtor(ActorNode *head) {
    while (head->m_pkNext) {
        ActorNode *next = head->m_pkNext->m_pkNext;
        head->m_pkNext->m_pkNext = 0;
        ActorNode *node = head->m_pkNext;
        if (node) {
            BSSimpleList_Actor_dtor(node);
            MemoryManager::Instance().Deallocate(node, false);
        }
        head->m_pkNext = next;
    }
    head->m_item = 0;
}

class ActorList : public ActorNode {
  public:
    ActorList() : ActorNode(0) {}
    __forceinline void Clear() {
        while (m_pkNext) {
            ActorNode *node = m_pkNext;
            ActorNode *next = node->m_pkNext;
            node->m_pkNext = 0;
            BSSimpleList_Actor_dtor(node);
            MemoryManager::Instance().Deallocate(node, false);
            m_pkNext = next;
        }
        m_item = 0;
    }

    __forceinline void Append(Actor *p) {
        ActorNode *last = this;
        if (m_pkNext) {
            do {
                last = last->m_pkNext;
            } while (last->m_pkNext);
        }
        if (last->m_item) {
            last->m_pkNext = new ActorLink(p);
        } else
            last->m_item = p;
    }
};

class TESNPC {
  public:
    char header[0x70];
    unsigned actorFlags;
    char data[0x210 - 0x74];
    class BGSTerminal *pTerminal;
};
// The process level and fade state are both tested as full integers.
extern int Actor_GetProcessLevel(const Actor *);
extern int AIProcess_GetFadeState(const AIProcess *);
extern bool TESObjectREFR_GetQuestObject(const TESObjectREFR *);
extern bool TESObjectREFR_HasQuestObject(const TESObjectREFR *);
extern TESNPC *Actor_GetNPC(const Actor *);
extern bool ExtraDataList_HasExtra(const ExtraDataList *, unsigned char);
extern bool TESObjectREFR_GetEditorDead(const TESObjectREFR *);
extern float AIProcess_GetGreetingTimer(const AIProcess *);
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
extern BSSimpleList<ReferenceHandle> *TESObjectREFR_GetEnableStateChildList(TESObjectREFR *);
extern void TESForm_SetInGameFormFlags(TESForm *, unsigned short, bool);
extern void AIProcess_FadeAndDisable(AIProcess *, Actor *);
extern unsigned Main_iSceneIsComplex, iRemoveExcessDeadCount_uValue_str, iRemoveExcessDeadTotalActorCount_uValue_str, iRemoveExcessDeadComplexCount_uValue_str, iRemoveExcessDeadComplexTotalActorCount_uValue_str;
extern const float real_7f7fffff;
extern float fRemoveExcessDeadTime_uValue_str, fRemoveExcessDeadComplexTime_uValue_str;
// The iterator survives the actor lookup in its own stack slot.
struct IteratorBase {
    ~IteratorBase() {}
};
template <class T> struct ArrayIterator : IteratorBase {
    T *current;
    ArrayIterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    ArrayIterator &operator++() {
        ++current;
        return *this;
    }
    bool operator!=(const ArrayIterator &it) const { return current != it.current; }
};
template <class T> class HandleArray : public BSTArray<T, BSTArrayHeapAllocator> {
  public:
    __forceinline ArrayIterator<T> begin() const {
        T *p = 0;
        if (size)
            p = static_cast<T *>(data);
        return p;
    }
    __forceinline ArrayIterator<T> end() const { return !size ? 0 : static_cast<T *>(data) + size; }
};

class ProcessLists {
  public:
    char backgroundState[0x1c];
    float fRemoveExcessDeadTimer;
    char processSettings[0x40 - 0x20];
    HandleArray<ActorHandle> HighActorHandleArray;
    void DisableExcessDeadActors(float);
};
static inline bool HasFlag(unsigned flags, unsigned bit) { return (flags >> bit) & 1; }

static inline bool HasChildren(Actor *actor) {
    if (!TESObjectREFR_GetEnableStateChildList(actor))
        return false;
    BSSimpleList<ReferenceHandle> *children = TESObjectREFR_GetEnableStateChildList(actor);
    return !(children->m_pkNext == 0 && children->m_item.iBits == 0);
}

static inline void Disable(Actor *actor) {
    TESForm_SetInGameFormFlags(actor, 8, true);
    AIProcess_FadeAndDisable(actor->pCurrentProcess, actor);
}

static __forceinline void DisableSelectedActors(unsigned numDead, ActorList &deadActors, bool aggressive,
                                                unsigned maxDead) {
    if (aggressive) {
        for (ActorNode *n = &deadActors; n && (n->m_pkNext || n->m_item) && numDead >= maxDead;
             n = n->m_pkNext) {
            if (n->m_item) {
                Disable(n->m_item);
                --numDead;
            }
        }
    } else {
        Actor *oldest = 0;
        float minTimer = real_7f7fffff;
        for (ActorNode *n = &deadActors; n && (n->m_pkNext || n->m_item); n = n->m_pkNext) {
            Actor *actor = n->m_item;
            if (actor && (!oldest || AIProcess_GetGreetingTimer(actor->pCurrentProcess) < minTimer)) {
                oldest = actor;
                minTimer = AIProcess_GetGreetingTimer(actor->pCurrentProcess);
            }
        }
        if (oldest)
            Disable(oldest);
    }
}

// src: PC_PDB_2019 0x140f058c0
void ProcessLists::DisableExcessDeadActors(float afDeltaTime) {
    fRemoveExcessDeadTimer -= afDeltaTime;
    if (fRemoveExcessDeadTimer > 0)
        return;
    unsigned numDead = 0, numActors = 0;
    ActorList deadActors;

    for (auto hactor : HighActorHandleArray) {
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hactor, spactor);
        Actor *actor = spactor;

        if (actor && !HasFlag(actor->iFormFlags, 21)) {
            ++numActors;
            if (actor->nLifeState == 2) {
                AIProcess *process = actor->pCurrentProcess;
                if (process && Actor_GetProcessLevel(actor) == 0 && AIProcess_GetFadeState(process) == 0 &&
                    !TESObjectREFR_GetQuestObject(actor) && !TESObjectREFR_HasQuestObject(actor) &&
                    !HasFlag(Actor_GetNPC(actor)->actorFlags, 5) &&
                    !ExtraDataList_HasExtra(actor->spExtraList.pPtr, 0x88) && !TESObjectREFR_GetEditorDead(actor) &&
                    AIProcess_GetGreetingTimer(process) < 0 && !Actor_GetNPC(actor)->pTerminal && !HasChildren(actor)) {
                    ++numDead;
                    deadActors.Append(actor);
                }
            }
        }
    }
    bool aggressive = Main_iSceneIsComplex != 0;
    if (numActors < 25)
        aggressive = false;
    fRemoveExcessDeadTimer = aggressive ? fRemoveExcessDeadComplexTime_uValue_str : fRemoveExcessDeadTime_uValue_str;
    unsigned maxDead = aggressive ? iRemoveExcessDeadComplexCount_uValue_str : iRemoveExcessDeadCount_uValue_str;
    unsigned maxActors = iRemoveExcessDeadTotalActorCount_uValue_str;
    if (aggressive)
        maxActors = iRemoveExcessDeadComplexTotalActorCount_uValue_str;
    // Both exits clear the chain before destroying the head.
    if (numDead < maxDead || numActors < maxActors) {
        deadActors.Clear();
        BSSimpleList_Actor_dtor(&deadActors);
        return;
    }
    DisableSelectedActors(numDead, deadActors, aggressive, maxDead);
    deadActors.Clear();
    BSSimpleList_Actor_dtor(&deadActors);
}
}   // namespace ns_ProcessLists_DisableExcessDeadActors
#pragma pop_macro("BSSIMPLELIST_SPECIAL_MEMBERS")

// @f4 0x140f08160  game/ai/ProcessLists.cpp:3395
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_ProcessLists_GetActorRefInHigh_TESFaction {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class PlayerCharacter;
class TESActorBase;
class TESObjectCELL;
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
    struct Event;
}
namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}




template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->data); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->data + size); }
};


template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: noalias models /GL+/LTCG knowledge that GetSmartPointer does not modify unrelated locals
    __declspec(noalias) static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arSmartPointerOut);
};

class TESBoundAnimObject
{
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
};

class TESActorBaseData
{
public:
    char GetFactionRank(const TESFaction* apFactionC, bool abPC) const;
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData
{
public:
};

enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NORMAL = 3
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight) const;

    virtual void vfunc_074();
    virtual void vfunc_075();
    virtual void vfunc_076();
    virtual void vfunc_077();
    virtual void vfunc_078();
    virtual void vfunc_079();
    virtual void vfunc_080();
    virtual void vfunc_081();
    virtual void vfunc_082();
    virtual void vfunc_083();
    virtual void vfunc_084();
    virtual void vfunc_085();
    virtual void vfunc_086();
    virtual void vfunc_087();
    virtual void vfunc_088();
    virtual void vfunc_089();
    virtual void vfunc_090();
    virtual void vfunc_091();
    virtual void vfunc_092();
    virtual void vfunc_093();
    virtual void vfunc_094();
    virtual void vfunc_095();
    virtual void vfunc_096();
    virtual void vfunc_097();
    virtual void vfunc_098();
    virtual void vfunc_099();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115();
    virtual void vfunc_116();
    virtual void vfunc_117();
    virtual void vfunc_118();
    virtual void vfunc_119();
    virtual void vfunc_120();
    virtual void vfunc_121();
    virtual void vfunc_122();
    virtual void vfunc_123();
    virtual void vfunc_124();
    virtual void vfunc_125();
    virtual void vfunc_126();
    virtual void vfunc_127();
    virtual void vfunc_128();
    virtual void vfunc_129();
    virtual void vfunc_130();
    virtual void vfunc_131();
    virtual void vfunc_132();
    virtual void vfunc_133();
    virtual void vfunc_134();
    virtual void vfunc_135();
    virtual void vfunc_136();
    virtual void vfunc_137();
    virtual void vfunc_138();
    virtual void vfunc_139();
    virtual void vfunc_140();
    virtual void vfunc_141();
    virtual void vfunc_142();
    virtual void vfunc_143();
    virtual void vfunc_144();
    virtual void vfunc_145();
    virtual void vfunc_146();
    virtual void vfunc_147();
    virtual void vfunc_148();
    virtual void vfunc_149();
    virtual void vfunc_150();
    virtual void vfunc_151();
    virtual void vfunc_152();
    virtual void vfunc_153();
    virtual void vfunc_154();
    virtual void vfunc_155();
    virtual void vfunc_156();
    virtual void vfunc_157();
    virtual void vfunc_158();
    virtual void vfunc_159();
    virtual void vfunc_160();
    virtual void vfunc_161();
    virtual void vfunc_162();
    virtual void vfunc_163();
    virtual void vfunc_164();
    virtual void vfunc_165();
    virtual void vfunc_166();
    virtual void vfunc_167();
    virtual void vfunc_168();
    virtual void vfunc_169();
    virtual void vfunc_170();
    virtual void vfunc_171();
    virtual void vfunc_172();
    virtual void vfunc_173();
    virtual void vfunc_174();
    virtual void vfunc_175();
    virtual void vfunc_176();
    virtual void vfunc_177();
    virtual void vfunc_178();
    virtual void vfunc_179();
    virtual void vfunc_180();
    virtual void vfunc_181();
    virtual void vfunc_182();
    virtual void vfunc_183();
    virtual void vfunc_184();
    virtual void vfunc_185();
    virtual void vfunc_186();
    virtual void vfunc_187();
    virtual void vfunc_188();
    virtual void vfunc_189();
    virtual void vfunc_190();
    virtual void vfunc_191();

    TESObjectCELL* pParentCell;
    uint64_t data0;
    uint64_t data1;
    uint64_t data2;
    uint64_t data3;
    uint64_t data4;
    uint64_t data5;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    TESActorBase* GetActorBase() const;
    int RequestDetectionLevel(Actor* apTarget, DETECTION_PRIORITY aePriority);

    virtual bool IsDead(bool abNotEssential) const;
};

class PlayerCharacter : public Actor
{
public:
};

extern NiPointer<PlayerCharacter> pPlayer;
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

class ProcessLists
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandleArray;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorRefInHigh(
        TESFaction* apFaction, bool abDetection, bool abClosetoPlayer);
};

// src: PC_PDB_2019 0x140f08160
BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ProcessLists::GetActorRefInHigh(
    TESFaction* apFaction, bool abDetection, bool abClosetoPlayer)
{
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hResult = BSUntypedPointerHandle_21_5_hNull;
    for (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor : HighActorHandleArray)
    {
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        if (spactor && !spactor->IsDead(false) && spactor->nLifeState != 3)
        {
            if (spactor->GetActorBase()->GetFactionRank(apFaction, spactor == pPlayer) > -1)
            {
                if (!abDetection || spactor->RequestDetectionLevel(pPlayer, DETECTION_PRIORITY_NORMAL) > 0)
                {
                    if (!abClosetoPlayer)
                    {
                        hResult = hactor;
                        break;
                    }
                    if (spactor->GetDistanceSqFromReference(pPlayer, false, false, true) < 100000000.0f)
                    {
                        hResult = hactor;
                        break;
                    }
                }
            }
        }
    }
    return hResult;
}
}   // namespace ns_ProcessLists_GetActorRefInHigh_TESFaction
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140f0eb90  game/ai/ProcessLists.cpp:3637
namespace ns_ProcessLists_DistanceListCompareFn {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};




// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

extern "C" TESObjectREFR* pPlayer_2;    // the player

// src: PC_PDB_2019 (ProcessLists)
class ProcessLists
{
public:
    static int DistanceListCompareFn(const BSPointerHandle<Actor>& ahCompare1,
        const BSPointerHandle<Actor>& ahCompare2);
};

// src: PC_PDB_2019 0x140f0eb90
// Orders two actors by their distance to the player: -1 when the first is closer, 1 when it is farther, 0 when they
// are as far or either actor no longer exists.
int ProcessLists::DistanceListCompareFn(const BSPointerHandle<Actor>& ahCompare1,
    const BSPointerHandle<Actor>& ahCompare2)
{
    // Look both actors up by their handles.
    // Q14: each lookup goes through an inline helper whose result is copied into a holder that keeps the pointer as
    // a member. A holder handed straight to GetSmartPointer reads both actors from the stack after every call, and
    // a holder derived from the pointer keeps the first actor in a saved register where the game reads it again
    // from its stack slot after releasing the second.
    BSScopedHandleRef<Actor> spact1(LookupActorByHandle(ahCompare1));
    BSScopedHandleRef<Actor> spact2(LookupActorByHandle(ahCompare2));

    // Compare their squared distances to the player.
    int iResult = 0;
    if (spact1 && spact2)
    {
        float fDist1 = spact1->GetDistanceSqFromReference(pPlayer_2, false, false, true);
        float fDist2 = spact2->GetDistanceSqFromReference(pPlayer_2, false, false, true);
        if (fDist1 < fDist2)
            iResult = -1;
        else
            iResult = fDist1 > fDist2;
    }
    return iResult;
}
}   // namespace ns_ProcessLists_DistanceListCompareFn

// @f4 0x140f11a30  game/ai/ProcessLists.cpp:5735
namespace ns_CommentOnPlayerAction {
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  T *m_pObject;
};

// The caller passes a separate copy of each handle by address.
template <class T> class ActionHandle : public BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> {
public:
  ActionHandle() { this->iBits = 0; }
  ActionHandle(const ActionHandle &other) { this->iBits = other.iBits; }
};
typedef ActionHandle<Actor> ActorHandle;
typedef ActionHandle<TESObjectREFR> ObjectRefHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The lookup reads a const handle and writes an owning pointer.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}
// The nearby actor lookup also clears stale handles in the array.
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

struct ActorMethods {
  void (*formMethods[0x4e])();
  bool (*IsTalking)(Actor *);
  void (*actorMethods[0xc0 - 0x4f])();
  bool (*IsDead)(Actor *, bool);
  void (*stateMethods[0xfe - 0xc1])();
  bool (*IsInCombat)(Actor *);
};
struct StateMethods {
  void (*other[36])();
  int (*DoGetSitSleepState)(ActorState *);
};

static inline const ActorMethods &Methods(Actor *actor) {
  return **reinterpret_cast<const ActorMethods *const *>(actor);
}
static inline int SitSleep(ActorState *state) {
  return (*reinterpret_cast<const StateMethods *const *>(state))->DoGetSitSleepState(state);
}
class PlayerCharacter : public Actor {};
// The view caster returns a handle in caller storage.
class ViewCasterBase {
public:
  ObjectRefHandle QActivatePickRef() const;
};
extern PlayerCharacter *pPlayer_2;
extern ViewCasterBase *BSTSingletonSDMBase_pinstanceS_ViewCaster;
extern BGSStoryTeller *BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern float fCommentOnPlayerKnockingThings_uValue_str, fTriggerAvoidPlayerDistance_uValue_str, fCommentOnPlayerActionsTimer_uValue_str;
extern unsigned ActorRelativeToPlayer_uiFront, ActorRelativeToPlayer_uiCount[];
struct NearbyActor {
  ActorHandle handle;
  float distanceSquared;
};
extern NearbyActor ActorRelativeToPlayer_ActorsA[][64];
enum PLAYER_ACTION : int { kNoAction = 0 };
class TESIdleForm;
// Priorities, behaviors, idle IDs and dialogue codes pass as 32-bit integers.
extern bool AIProcess_GetGreetingFlag(AIProcess const *self);
extern int Actor_RequestDetectionLevel(Actor *self, Actor *apTarget, int aePriority);
extern bool Actor_ShouldSkipFallOutBehavior(Actor *self, int aeFalloutType);
extern float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR const *self, class TESObjectREFR const *apRef,
                           bool abDisabled, bool abSameSpace, bool abDiffZHeight);
extern bool TESObjectREFR_IsAnOwner(TESObjectREFR const *self, const Actor *apTestOwner, bool abUseFaction,
                          bool abRequiresOwner);
extern bool Actor_RequestLOS(Actor *self, Actor *apTarget, int aePriority);
extern bool Actor_IsRunningRunOnce(Actor *self);
extern bool Actor_GetMoving(Actor const *self);
extern bool Actor_InitiateAvoidPackage(Actor *self, TESObjectREFR *apAvoidRef, float afTimer);
extern void AIProcess_SetPlayerActionReactionType(AIProcess *self, PLAYER_ACTION aeAction);
extern void AIProcess_SetPickNewIdle(AIProcess *self, bool abNew);
extern bool AIProcess_SetupSpecialIdle(AIProcess *self, Actor &arActor, int aeDefaultAction, TESIdleForm *apIdle,
                          bool abTestConditions, TESObjectREFR *apTargetOverride);
extern void PlayerCharacter_RemovePlayerAction(PlayerCharacter *self, PLAYER_ACTION aeAction,
                          TESObjectREFR *apActObject);
extern TESTopicInfo *BGSStoryTeller_GetRunningQuestTopicInfo(BGSStoryTeller *self, int aeType, int aeSubtype,
                                   TESObjectREFR *apActor, TESObjectREFR *apTarget,
                                   TESTopic *apPrevTopic, BGSDialogueBranch *apBranch,
                                   BGSKeyword *apKeyword);
extern bool Actor_StartGreetingPlayer(Actor *self, TESTopicInfo *apTopicInfo, bool abActivated);

// The predicate receives a copy of the handle by address.
extern bool CheckCanComment(ActorHandle);
extern const float real_481c4000;

static inline bool GetFlag(const Actor *actor, unsigned bit) { return (actor->uiFlags >> bit) & 1; }
struct PickedReference : NiPointer<TESObjectREFR> {
  explicit PickedReference(const ObjectRefHandle &handle) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this); }
};
static inline unsigned CollectNearby(ActorHandle *out, unsigned capacity, float maxDistanceSquared,
                                     bool (*filter)(ActorHandle)) {
  unsigned list = ActorRelativeToPlayer_uiFront;
  NearbyActor *actor = ActorRelativeToPlayer_ActorsA[list];
  unsigned limit = ActorRelativeToPlayer_uiCount[list] < capacity ? ActorRelativeToPlayer_uiCount[list] : capacity;
  unsigned count = 0;
  while (limit--) {
    if (!(actor->distanceSquared < maxDistanceSquared))
      break;
    if (!filter || filter(actor->handle))
      out[count++] = actor->handle;
    ++actor;
  }
  return count;
}

// src: PC_PDB_2019 0x140f11a30
void CommentOnPlayerAction(PLAYER_ACTION eAction, TESObjectREFR *apObject,
                           float &fPlayerActionCommentTimer, float fPlayerKnockObjectCommentTimer) {
  if (eAction == kNoAction)
    return;
  int subtype = 0;
  Actor *speaker = 0;
  ActorHandle combat;
  combat.iBits = pPlayer_2->hCurrentCombatTarget.iBits;
  NiPointer<Actor> spcombatTarget;
  BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(combat, spcombatTarget);
  const PickedReference sppickref(BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef());
  if (eAction == PLAYER_ACTION_IRON_SIGHTS) {
    subtype = 109;
    if (sppickref.m_pObject) {
      speaker =
          sppickref.m_pObject->cFormType == 65 ? static_cast<Actor *>(sppickref.m_pObject) : 0;
      if (!speaker || SitSleep(speaker) == 7 || !GetFlag(speaker, 13) ||
          (Methods(speaker).IsTalking(speaker) && AIProcess_GetGreetingFlag(speaker->pCurrentProcess) &&
           Actor_RequestDetectionLevel(speaker, pPlayer_2, DETECTION_PRIORITY_NORMAL) <= 0) ||
          Actor_ShouldSkipFallOutBehavior(speaker, FALLOUT_BEHAVIORS_REACTION_TO_PLAYER_ACTIONS) ||
          TESObjectREFR_GetDistanceSqFromReference(speaker, pPlayer_2, false, false, true) > real_481c4000 ||
          Methods(speaker).IsDead(speaker, false) || Methods(speaker).IsInCombat(speaker))
        speaker = 0;
    }
  } else if (!apObject || sppickref.m_pObject == apObject || eAction == PLAYER_ACTION_KNOCKING_OVER_OBJECTS) {
    ActorHandle closeToPlayerA[10];
    unsigned count = CollectNearby(closeToPlayerA, 10, 122500.f, CheckCanComment);
    for (unsigned i = 0; i < count; ++i) {
      NiPointer<Actor> spact;
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(closeToPlayerA[i], spact);
      Actor *actor = spact.m_pObject;
      if (!actor)
        continue;
      float distanceSquared = TESObjectREFR_GetDistanceSqFromReference(actor, pPlayer_2, false, false, true);
      if (fPlayerActionCommentTimer <= 0 && !speaker) {
        if (eAction == PLAYER_ACTION_Z_KEY_OBJECT || eAction == PLAYER_ACTION_KNOCKING_OVER_OBJECTS) {
          if (apObject && TESObjectREFR_IsAnOwner(apObject, actor, true, false) &&
              fPlayerKnockObjectCommentTimer <= 0) {
            fPlayerKnockObjectCommentTimer = fCommentOnPlayerKnockingThings_uValue_str;
            speaker = actor;
          }
        } else
          speaker = actor;
        switch (eAction) {
        case PLAYER_ACTION_SWING_MELEE_WEAPON: subtype = 89; break;
        case PLAYER_ACTION_SHOOT_BOW: subtype = 90; break;
        case PLAYER_ACTION_Z_KEY_OBJECT: subtype = 91; break;
        case PLAYER_ACTION_JUMPING: subtype = 92; break;
        case PLAYER_ACTION_KNOCKING_OVER_OBJECTS: subtype = 93; break;
        case PLAYER_ACTION_DESTROY_OBJECT: subtype = 94; break;
        case PLAYER_ACTION_STAND_ON_TABLE_CHAIR: subtype = 95; break;
        case PLAYER_ACTION_LOCKED_OBJECT: subtype = 96; break;
        case PLAYER_ACTION_PICKPOCKET: subtype = 97; break;
        case PLAYER_ACTION_CAST_PROJECTILE_SPELL: subtype = 101; break;
        case PLAYER_ACTION_CAST_SELF_SPELL: subtype = 102; break;
        case PLAYER_ACTION_SHOUT: subtype = 103; break;
        }
        switch (eAction) {
        case PLAYER_ACTION_SWING_MELEE_WEAPON:
        case PLAYER_ACTION_CAST_PROJECTILE_SPELL:
        case PLAYER_ACTION_SHOOT_BOW:
          if (distanceSquared < fTriggerAvoidPlayerDistance_uValue_str * fTriggerAvoidPlayerDistance_uValue_str &&
              Actor_RequestLOS(actor, pPlayer_2, DETECTION_PRIORITY_NORMAL) && !Actor_IsRunningRunOnce(actor) &&
              (!Actor_GetMoving(actor) || Actor_InitiateAvoidPackage(actor, pPlayer_2, 1.f))) {
            AIProcess *process = actor->pCurrentProcess;
            AIProcess_SetPlayerActionReactionType(process, eAction);
            AIProcess_SetPickNewIdle(process, true);
            AIProcess_SetupSpecialIdle(process, *actor, DO_ACTION_IDLE, 0, true, 0);
            AIProcess_SetPlayerActionReactionType(process, kNoAction);
          }
          break;
        }
      }
    }
  }
  if (fPlayerActionCommentTimer <= 0 && eAction == PLAYER_ACTION_SWING_MELEE_WEAPON)
    PlayerCharacter_RemovePlayerAction(pPlayer_2, eAction, 0);
  if (speaker) {
    TESTopicInfo *info = BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, DT_MISCELLANEOUS, subtype, speaker, pPlayer_2, 0, 0, 0);
    if (info)
      Actor_StartGreetingPlayer(speaker, info, false);
    fPlayerActionCommentTimer = fCommentOnPlayerActionsTimer_uValue_str;
  }
}
}   // namespace ns_CommentOnPlayerAction
