// src/f4staging/f4blk_140580000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"

// @f4 0x14058e330
namespace f4m_14058e330 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};

class BGSScene;

// src: PC_PDB_2019 (BGSSceneAction; 0x20 bytes)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11();
    // src: reasoned name (starts the action again for its scene)
    virtual void RestartAction(BGSScene* apScene);     // 12

    // src: PC_PDB_2019 0x140597910
    bool GetInPhaseRange(unsigned int auiPhase);

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    bool bActive : 1;               // 14
    bool bActionComplete : 1;       // 14
    unsigned int iUniqueID : 30;    // 18
};

// src: PC_PDB_2019 (BSTArrayIterator<T>: the element pointer)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator begin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data));
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size);
    }
};

class BGSScenePhase;

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0)
class BGSScene : public TESForm
{
public:
    void RestartActiveActionForAlias(unsigned int auiID);
protected:
    // src: PC_PDB_2019 0x14058fca0
    void AddorRemoveSceneOnActors(bool abAdd);
public:
    uint64_t unk20;                                                         // 20  IKeywordFormBase
    uint32_t m_uFlags;                                                      // 28
    BSTArray<BGSScenePhase*, BSTArrayHeapAllocator> PhasesA;                // 30
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorsA;                  // 48
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorFlagsA;              // 60
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorProgressionFlagsA;   // 78
    BSTArray<BGSSceneAction*, BSTArrayHeapAllocator> ActionsA;              // 90
    TESQuest* pParentQuest;                                                 // a8
    BGSScene* pTemplateScene;                                               // b0
    unsigned int uiFlags;                                                   // b8
    void* pRepeatConditions;                                                // c0  RepeatConditions (TESCondition)
    unsigned int iSpeakerID;                                                // c8
    unsigned int iCurrentActivePhase;                                       // cc
};

// src: PC_PDB_2019 0x14058e330
void BGSScene::RestartActiveActionForAlias(unsigned int auiID)
{
    // Look up the reference that fills the alias in the scene's quest.
    // Q14: the lookup goes through LookupRefByHandle into a second holder; one holder handed straight to
    // GetSmartPointer saves other registers and lays the frame out differently.
    BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(pParentQuest->GetAliasedRef(auiID)));
    if (spref) {
        // Put the scene back on its actors.
        AddorRemoveSceneOnActors(true);
        // Q14: the active phase is read once into a local; read in the loop it is loaded again after every call.
        unsigned int uiPhase = iCurrentActivePhase;
        // Restart every action of this alias that is running or belongs to the active phase.
        BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::iterator it = ActionsA.begin();
        BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::iterator itEnd = ActionsA.end();
        for (; it != itEnd; ++it) {
            // Q14: the element is reached through a const reference to the iterator; dereferencing the iterator
            // directly keeps it in a register, where the game keeps it on the stack and computes the end apart.
            const BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::iterator& itCurrent = it;
            BGSSceneAction* pAction = *itCurrent;
            // Q14: the alias is compared as auiID == iActorID; the other order swaps the operands of the compare.
            if (pAction && (pAction->bActive || pAction->GetInPhaseRange(uiPhase)) && auiID == pAction->iActorID) {
                pAction->RestartAction(this);
                pAction->bActionComplete = false;
            }
        }
        // Clear scene flag 2.
        m_uFlags &= ~2u;
    }
}
}   // namespace f4m_14058e330

// @f4 0x14058e930
namespace f4m_14058e930 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiCount);
    bool LoadFormID(unsigned int& arFormID);
};
class BGSLoadFormData {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void Unused008(), Unused010(), Unused018(), Unused020(), Unused028(), Unused030();
    virtual void Unused038(), Unused040(), Unused048(), Unused050(), Unused058(), Unused060();
    virtual void Unused068(), Unused070(), Unused078(), Unused080(), Unused088();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void Unused098(), Unused0A0(), Unused0A8(), Unused0B0(), Unused0B8(), Unused0C0();
    virtual void Unused0C8(), Unused0D0(), Unused0D8(), Unused0E0(), Unused0E8(), Unused0F0();
    virtual void Unused0F8(), Unused100(), Unused108(), Unused110(), Unused118(), Unused120();
    virtual void Unused128(), Unused130(), Unused138(), Unused140(), Unused148(), Unused150();
    virtual void Unused158(), Unused160(), Unused168(), Unused170(), Unused178(), Unused180();
    virtual void Unused188(), Unused190(), Unused198(), Unused1A0(), Unused1A8(), Unused1B0();
    virtual void Unused1B8(), Unused1C0(), Unused1C8(), Unused1D0(), Unused1D8(), Unused1E0();
    virtual void Unused1E8(), Unused1F0(), Unused1F8(), Unused200(), Unused208(), Unused210();
    virtual void Unused218(), Unused220(), Unused228(), Unused230(), Unused238(), Unused240();
    virtual void Unused248();
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

template<class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };
template <class T>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

// Layout not modelled (48 bytes).
struct OBJ_REFR
{
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;   // meaning unknown
};
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

class BGSScene;
class TESObjectREFR;
class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;   // the null reference handle

// Bases and members from the 2019 symbols.
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase,
    public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Placeholders for the TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void Unused250(), Unused258(), Unused260(), Unused268(), Unused270(), Unused278();
    virtual void Unused280(), Unused288(), Unused290(), Unused298(), Unused2A0(), Unused2A8();
    virtual void Unused2B0(), Unused2B8(), Unused2C0(), Unused2C8(), Unused2D0(), Unused2D8();
    virtual BGSScene* UnknownVirtual2E0() const;   // returns the reference's current scene

    // Inline here; the game keeps an out-of-line copy (0x140411410).
    BSPointerHandle<TESObjectREFR> GetHandle()
    {
        if (this && !(uiRefCount & 0x3ff))
            return DAT_1438cce04;
        return RefManager::CreateHandle(this);
    }

    TESObjectCELL* pParentCell;   // +0xB8
    OBJ_REFR data;   // +0xC0
    LOADED_REF_DATA* pLoadedData;   // +0xF0
    BGSInventoryList* pInventoryList;   // +0xF8
    uint64_t uiUnknown100;
    unsigned short usRefScale;   // +0x108
    unsigned char eModelState;   // +0x10A
    bool bPredestroyed;   // +0x10B
    uint32_t uiUnknown10C;
};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

// Inline in the engine header; the game keeps an out-of-line copy of it per type.
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
{
    typedef BSUntypedPointerHandle<21, 5> Handle;
    uint32_t uiHandle = ahHandle.uiHandle;
    if (uiHandle)
    {
        uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
        uint32_t uiAge = uiHandle & Handle::AGE_MASK;
        HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        aspObject = static_cast<T*>(rEntry.pObject);
        // The handle index is kept in the upper bits of the object's reference count.
        if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
            || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
        {
            aspObject = 0;
        }
    }
    else
    {
        aspObject = 0;
    }
    return aspObject != 0;
}

template<class T, class Owner> struct NiTFlags
{
    T flags; // name is a guess
};

enum SCENE_ACTION_TYPE {};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void Unused08(), Unused10(), Unused18(), Unused20(), Unused28(), Unused30(), Unused38();
    virtual SCENE_ACTION_TYPE UnknownVirtual40() const = 0;   // returns the action's type
    virtual void Unused48(), Unused50();
    virtual void LoadGame(BGSScene* apScene, BGSLoadFormBuffer* apLoadGameBuffer);
    static BGSSceneAction* CreateAction(SCENE_ACTION_TYPE aeType);
};

class BGSScenePhase
{
public:
    BGSScenePhase();
    ~BGSScenePhase();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class TESQuest;
class TESCondition { public: void* pHead; /* name is a guess */ };

class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiTFlags<unsigned int, BGSScene> m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned int uiFlags;
    TESCondition RepeatConditions;
    unsigned int iSpeakerID;
    unsigned int iCurrentActivePhase;
    unsigned int iStartPhase;
    float fRandomSceneTimer;
    float fMaxREFDistanceCenter;
    BSPointerHandle<TESObjectREFR> hTargetRef;
    bool bShouldNotRotateToTrack;
};

class MenuOpenCloseEvent;
struct PositionPlayerEvent;
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};
class BSInputEnableLayer;

class MenuTopicManager : public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    // Field names reasoned from the MenuTopicManager methods in the symbol map.
    BSPointerHandle<TESObjectREFR> hSpeaker;
    BSPointerHandle<TESObjectREFR> hLastSpeaker;
    BSInputEnableLayer* pInputLayer;
    float fLookTimer;
    float fOutofDialogueMenuTimer;
    float uiUnknown30; // meaning unknown
    float uiUnknown34; // meaning unknown
    float uiUnknown38; // meaning unknown
    NiPoint3 CenterPoint;
    unsigned uiUnknown48; // meaning unknown
    bool uiUnknown4C; // meaning unknown
    bool uiUnknown4D; // meaning unknown
};
extern MenuTopicManager* DAT_1458ceb30; // MenuTopicManager::pinstanceS

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};
class ActorState
{
public:
    virtual ~ActorState();
    uint64_t uiUnknown08;   // meaning unknown
};
class IPostAnimationChannelUpdateFunctor { public: virtual ~IPostAnimationChannelUpdateFunctor(); };
class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { struct PerkValueChangedEvent; struct PerkEntryUpdatedEvent; }
struct ActorCPMEvent;
class BGSLocation; class AIProcess; class ActorMover; class BGSKeyword; class TESPackage; class CombatController;
class TESFaction; class BGSDialogueBranch; class ActorMagicCaster; class MagicItem; class CastPowerItem; class TESRace;
class Perks;
struct Modifiers { float fModifiers[3]; };
struct AITimeStamp { float fTimeStamp; };

// Bases and members from the 2019 symbols; members of types this file does not model are unknowns.
class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
    public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;   // +0x2D0
    float fUpdateTargetTimer;   // +0x2D4
    NiPoint3 EditorLocCoord;   // +0x2D8
    NiPoint3 EditorLocRot;   // +0x2E4
    TESForm* pEditorLocForm;   // +0x2F0
    BGSLocation* pEditorLocation;   // +0x2F8
    AIProcess* pCurrentProcess;   // +0x300
    ActorMover* pActorMover;   // +0x308
    BGSKeyword* pSpeakingAnimArchType;   // +0x310
    uint64_t uiUnknown318;
    TESPackage* pInitialPackage;   // +0x320
    CombatController* pCombatController;   // +0x328
    TESFaction* pVendorFaction;   // +0x330
    uint64_t uiUnknown338;
    uint64_t uiUnknown340;
    uint64_t uiUnknown348;
    uint64_t uiUnknown350;
    uint64_t uiUnknown358;
    uint64_t uiUnknown360;
    uint64_t uiUnknown368;
    BGSDialogueBranch* pExclusiveBranch;   // +0x370
    uint32_t uiUnknown378;
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget;   // +0x37C
    BSPointerHandle<Actor> hCurrentCombatTarget;   // +0x380
    BSPointerHandle<Actor> hMyKiller;   // +0x384
    float fCheckMyDeadBodyTimer;   // +0x388
    float fVoiceTimer;   // +0x38C
    float fVoiceLengthTotal;   // +0x390
    float fUnderWaterTimer;   // +0x394
    int iThiefCrimeStamp;   // +0x398
    int iActionValue;   // +0x39C
    float fTimeronAction;   // +0x3A0
    AITimeStamp fCalculateVendorFactionTimer;   // +0x3A4
    unsigned int iIntimidateBribeDayStamp;   // +0x3A8
    float fEquippedWeight;   // +0x3AC
    uint64_t uiUnknown3B0;
    uint64_t uiUnknown3B8;
    uint64_t uiUnknown3C0;
    ActorMagicCaster* pMagicCastersA[4];   // +0x3C8
    MagicItem* pSelectedSpell[4];   // +0x3E8
    CastPowerItem* pCastPowerItems;   // +0x408
    TESForm* pSelectedPower;   // +0x410
    TESRace* pRace;   // +0x418
    Perks* pPerks;   // +0x420
    uint64_t uiUnknown428;
    uint64_t uiUnknown430;
    uint32_t uiUnknown438;
    unsigned int uiFlags;   // +0x43C
    unsigned int uiMoreFlags;   // +0x440
    Modifiers HealthModifiers;   // +0x444
    Modifiers ActionPointsModifiers;   // +0x450
    Modifiers StaminaModifiers;   // +0x45C
    Modifiers RadsModifiers;   // +0x468
    float fLastUpdate;   // +0x474
    unsigned int iLastSeenTime;   // +0x478
    float fArmorRating;   // +0x47C
    float fArmorBaseFactorSum;   // +0x480
    unsigned int nVisFlags : 4;   // +0x484
    bool bRaceSwitchPending : 1;   // +0x488
    char cSoundCallBackSet;   // +0x489
    bool bTrespassing;   // +0x48A
    uint8_t ucUnknown48B;
    uint32_t uiUnknown48C;
};

template <class Key, class Value> class BSTDefaultScatterTable;
// Layout not modelled (48 bytes).
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;   // meaning unknown
};
// Layout not modelled (32 bytes).
template <class Key, class Value>
class NiTMap
{
public:
    virtual ~NiTMap();
    uint64_t uiUnknown08, uiUnknown10, uiUnknown18;   // meaning unknown
};
// Layout not modelled (24 bytes).
template <class T>
class BSTValueEventSource
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10;   // meaning unknown
};
// Layout not modelled (44 bytes).
struct PlayerCoverData
{
    uint32_t uiUnknown00, uiUnknown04, uiUnknown08, uiUnknown0C, uiUnknown10, uiUnknown14;   // meaning unknown
    uint32_t uiUnknown18, uiUnknown1C, uiUnknown20, uiUnknown24, uiUnknown28;   // meaning unknown
};
// Layout not modelled (96 bytes).
struct PLAYER_TARGET_LOC
{
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;   // meaning unknown
};
enum PLAYER_ACTION {};
enum DEFAULT_OBJECT {};
class MenuModeChangeEvent; class UserEventEnabledEvent; class OtherEventEnabledEvent; class TESHitEvent;
class IMovementPlayerControlsFilter { public: virtual ~IMovementPlayerControlsFilter(); };
class BGSActorCellEvent; class BGSActorDeathEvent; class PickRefUpdateEvent;
class TESQuestStageItem; class BGSInstancedQuestObjective; class TESQuest; class QuestTargetArray;
struct CrimeGoldStruct; struct StolenItemValueStruct; struct FriendshipFactionsStruct; struct SayOnceTimeStampStruct;
class Projectile; class TESImageSpaceModifier; class ImageSpaceModifierInstanceForm; class TESWorldSpace;
class BSPathingSolution; class DialoguePackage; class ImageSpaceModifierInstanceDOF; class NiAVObject; class BGSNote;
class NiNode; class TeleportPath; class TESClass; class AlchemyItem; class BSLight; class NiLight; class CombatGroup;
class EquippedItem; class PlayerCommandTypeEvent; class PlayerAutoAimActorEvent;

// Bases and members from the 2019 symbols up to +0xCEC; the symbols leave out the members after it.
class PlayerCharacter : public Actor, public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<MenuModeChangeEvent>, public BSTEventSink<UserEventEnabledEvent>,
    public BSTEventSink<OtherEventEnabledEvent>, public BSTEventSink<TESHitEvent>,
    public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>, public IMovementPlayerControlsFilter,
    public BSTEventSource<BGSActorCellEvent>, public BSTEventSource<BGSActorDeathEvent>,
    public BSTEventSource<PositionPlayerEvent>, public BSTEventSource<PickRefUpdateEvent>
{
public:
    // 12 bytes; the player's constructor sets each entry to -1.0, the null handle and 16 (names unknown).
    struct PlayerActionObject
    {
        float fUnknown00;   // meaning unknown
        uint32_t uiUnknown04;   // meaning unknown
        uint32_t uiUnknown08;   // meaning unknown
    };
    enum GrabbingType {};

    BSSpinLock ActorToDisplayOnHUDLock;   // +0x628
    BSSpinLock QuestTargetLock;   // +0x630
    BSTHashMap<const TESFaction*, CrimeGoldStruct> CrimeGoldMap;   // +0x638
    BSTHashMap<const TESFaction*, StolenItemValueStruct> StolenItemValueMap;   // +0x668
    PlayerCoverData CoverData;   // +0x698
    BSPointerHandle<TESObjectREFR> hCommandWaitMarker;   // +0x6C4
    BSTHashMap<const TESFaction*, FriendshipFactionsStruct> FactionOwnerFriendsMap;   // +0x6C8
    uint64_t uiUnknown6F8;
    uint64_t uiUnknown700;
    uint64_t uiUnknown708;
    uint64_t uiUnknown710;
    uint64_t uiUnknown718;
    NiPoint3 BulletAutoAim;   // +0x720
    NiPoint3 CachedVelocity;   // +0x72C
    BSTArray<BSPointerHandle<TESObjectREFR> > CurrentMapMarkers;   // +0x738
    uint64_t uiUnknown750;
    uint64_t uiUnknown758;
    uint64_t uiUnknown760;
    BSTArray<BSPointerHandle<Projectile> > RunesCast;   // +0x768
    BSTArray<TESImageSpaceModifier*> pAnimationImageSpaceModifierA;   // +0x780
    BSTArray<ImageSpaceModifierInstanceForm*> pAnimationImageSpaceInstanceA;   // +0x798
    uint64_t uiUnknown7B0;
    uint64_t uiUnknown7B8;
    uint64_t uiUnknown7C0;
    BSSimpleList<TESQuestStageItem*> listQuestLog;   // +0x7C8
    BSTArray<BGSInstancedQuestObjective> listObjectives;   // +0x7D8
    BSTHashMap<TESQuest*, QuestTargetArray*> QuestTargets;   // +0x7F0
    BSTHashMap<unsigned int, SayOnceTimeStampStruct> CurrentSayOnceInfosMap;   // +0x820
    BSTHashMap<unsigned int, SayOnceTimeStampStruct> CurrentSpeechRepeatMap;   // +0x850
    BSSimpleList<BSPointerHandle<TESObjectREFR> > DroppedRefList;   // +0x880
    NiTMap<unsigned int, unsigned char> RandomDoorSpaceMap;   // +0x890
    TESWorldSpace* pCachedWorldspace;   // +0x8B0
    NiPoint3 ExteriorPosition;   // +0x8B8
    uint32_t uiUnknown8C4;
    uint64_t uiUnknown8C8;
    uint64_t uiUnknown8D0;
    uint64_t uiUnknown8D8;
    uint64_t uiUnknown8E0;
    PLAYER_TARGET_LOC kQueuedTargetLoc;   // +0x8E8
    PLAYER_TARGET_LOC QueuedFlightLoc;   // +0x948
    uint64_t uiUnknown9A8;
    uint64_t uiUnknown9B0;
    uint64_t uiUnknown9B8;
    BSPathingSolution* pFlightMountPathingSolution;   // +0x9C0
    const TESObjectCELL* pFlightMountPreloadCell;   // +0x9C8
    BSSoundHandle MagicFailureSound;   // +0x9D0
    BSTArray<unsigned int> RumorTopicInfoList;   // +0x9D8
    unsigned int TestChallangeInfoID;   // +0x9F0
    uint32_t uiUnknown9F4;
    DialoguePackage* pClosestConversation;   // +0x9F8
    DialoguePackage* pAIConversationRunning;   // +0xA00
    int iNumberofStealWarnings;   // +0xA08
    float fStealWarningTimer;   // +0xA0C
    int iNumberofPickpocketWarnings;   // +0xA10
    float fPickPocketWarningTimer;   // +0xA14
    AITimeStamp WarnToLeaveTimeStamp;   // +0xA18
    AITimeStamp UsingTeleportDoorTimeStamp;   // +0xA1C
    NiPointer<ImageSpaceModifierInstanceDOF> spIronsightsDOFInstance;   // +0xA20
    TESFaction* pCurrentPrisonFaction;   // +0xA28
    unsigned int iJailSentence;   // +0xA30
    uint32_t uiUnknownA34;
    NiPointer<NiAVObject> spAutoAimDebugSphere;   // +0xA38
    BGSNote* pCurrHolotape;   // +0xA40
    BSSoundHandle soundHand;   // +0xA48
    int iVampireFeedDetection;   // +0xA50
    unsigned int uiMapMarkerIterator;   // +0xA54
    BSPointerHandle<TESObjectREFR> hForceActivateRef;   // +0xA58
    BSPointerHandle<TESObjectREFR> hLoopingActivateRef;   // +0xA5C
    unsigned int uiDialogueCameraLastSceneID;   // +0xA60
    PlayerActionObject PlayerActionObjectsA[15];   // +0xA64
    PLAYER_ACTION eMostRecentAction;   // +0xB18
    BSPointerHandle<Actor> hActorDoingPlayerCommand;   // +0xB1C
    BSTValueEventSource<PlayerCommandTypeEvent> PlayerCurrentCommandType;   // +0xB20
    uint64_t uiUnknownB38;
    uint64_t uiUnknownB40;
    uint64_t uiUnknownB48;
    NiPoint3 GrabUserRotation;   // +0xB50
    BSPointerHandle<TESObjectREFR> hGrabbedObject;   // +0xB5C
    float fGrabObjectWeight;   // +0xB60
    float fGrabDistance;   // +0xB64
    unsigned int uiSecondsToSleepPerUpdate;   // +0xB68
    unsigned int uiSleepSeconds;   // +0xB6C
    uint64_t uiUnknownB70;
    NiPointer<NiNode> sp1stPerson3D;   // +0xB78
    NiAVObject* p1stPersonTorso;   // +0xB80
    NiAVObject* p1stPersonEye;   // +0xB88
    float fEyeHeight;   // +0xB90
    float fGreetTimer;   // +0xB94
    float fEncumberedTimer;   // +0xB98
    float fPowerAttackTimer;   // +0xB9C
    float fAutoReloadTimer;   // +0xBA0
    float fPivotToFaceCamera;   // +0xBA4
    int ihourstosleep;   // +0xBA8
    int iAmountStolenSold;   // +0xBAC
    unsigned int uiValueStolen;   // +0xBB0
    BSPointerHandle<Actor> hLastRiddenMount;   // +0xBB4
    BSPointerHandle<Actor> hLightTarget;   // +0xBB8
    float fSortActorDistanceTimer;   // +0xBBC
    float fSitHeadingDelta;   // +0xBC0
    BSPointerHandle<TESObjectREFR> hPlayerMapMarker;   // +0xBC4
    TeleportPath* pPlayerMarkerPath;   // +0xBC8
    unsigned int uiSkillTrainingsThisLevel;   // +0xBD0
    uint32_t uiUnknownBD4;
    TESClass* pDefaultClass;   // +0xBD8
    unsigned int pCrimeCounts[7];   // +0xBE0
    uint32_t uiUnknownBFC;
    AlchemyItem* pPendingPoison;   // +0xC00
    uint64_t iLastPlayingTimeUpdate;   // +0xC08
    uint64_t iTotalPlayingTime;   // +0xC10
    unsigned int iCharacterSeed;   // +0xC18
    uint32_t uiUnknownC1C;
    TESForm* pLastKnownGoodLocation;   // +0xC20
    NiPointer<BSLight> sp1stPersonLight;   // +0xC28
    NiPointer<BSLight> sp3rdPersonLight;   // +0xC30
    NiPointer<BSLight> spPipboyLight;   // +0xC38
    NiPointer<NiLight> spNiPipboyLight;   // +0xC40
    float fDropAngleMod;   // +0xC48
    float fLastDropAngleMod;   // +0xC4C
    BSTValueEventSource<PlayerAutoAimActorEvent> hAutoAimActor;   // +0xC50
    BSPointerHandle<TESObjectREFR> hHomingTarget;   // +0xC68
    float fHomingTargetTimer;   // +0xC6C
    NiPointer<NiAVObject> spTargeted3D;   // +0xC70
    CombatGroup* pCombatGroup;   // +0xC78
    BSTArray<BSPointerHandle<Actor> > ActorsToDisplayOnTheHUDArray;   // +0xC80
    BSTArray<EquippedItem> LastOneHandItemArray;   // +0xC98
    unsigned int iTeammateCount;   // +0xCB0
    float fCombatTimer;   // +0xCB4
    float fYieldTimer;   // +0xCB8
    float fChaseTimer;   // +0xCBC
    float fDrawSheatheSafetyTimer;   // +0xCC0
    unsigned int uiActiveCombatantCount;   // +0xCC4
    BGSLocation* pCurrentLocation;   // +0xCC8
    AITimeStamp fCachedVelocityTimeStamp;   // +0xCD0
    float fTelekinesisDistance;   // +0xCD4
    float fCommandTimer;   // +0xCD8
    float fDialogueCameraChangeRate;   // +0xCDC
    float fFireWeaponEventTimer;   // +0xCE0
    DEFAULT_OBJECT aeAnimationObjectAction;   // +0xCE4
    GrabbingType eGrabType;   // +0xCE8
    BSPointerHandle<Actor> hAssumedIdentity;   // +0xCEC
    bool bIsAMurderer;   // +0xCF0 (name reasoned: SetIsAMurderer sets it)
    uint8_t ucUnknownCF1;
    uint16_t usUnknownCF2;
    uint32_t uiUnknownCF4;
    uint64_t uiUnknownCF8;
    uint64_t uiUnknownD00;
    uint64_t uiUnknownD08;
    uint64_t uiUnknownD10;
    uint64_t uiUnknownD18;
    uint64_t uiUnknownD20;
    uint64_t uiUnknownD28;
    uint64_t uiUnknownD30;
    uint64_t uiUnknownD38;
    uint64_t uiUnknownD40;
    float fVATSCriticalCharge;   // +0xD48 (name reasoned: SetVATSCriticalCharge stores it)
    unsigned int uiVATSCriticalCount;   // +0xD4C (name reasoned: SetVATSCriticalCount stores it)
    uint64_t uiUnknownD50;
    uint64_t uiUnknownD58;
    uint64_t uiUnknownD60;
    uint64_t uiUnknownD68;
    uint64_t uiUnknownD70;
    uint64_t uiUnknownD78;
    uint64_t uiUnknownD80;
    uint64_t uiUnknownD88;
    BSPointerHandle<TESObjectREFR> hLastUsedPowerArmor;   // +0xD90 (name reasoned: SetLastUsedPowerArmor and RemoveLastUsedPowerArmor store it)
    uint32_t uiUnknownD94;
    uint64_t uiUnknownD98;
    uint64_t uiUnknownDA0;
    uint64_t uiUnknownDA8;
    uint64_t uiUnknownDB0;
    uint64_t uiUnknownDB8;
    uint64_t uiUnknownDC0;
    uint64_t uiUnknownDC8;
    uint64_t uiUnknownDD0;
    uint64_t uiUnknownDD8;
    uint64_t uiUnknownDE0;
    uint64_t uiUnknownDE8;
    uint64_t uiUnknownDF0;
    uint64_t uiUnknownDF8;
    uint8_t ucUnknownE00;   // +0xE00 flag bits (meaning unknown)
};
extern PlayerCharacter* DAT_145aa4388;   // the player

// src: PC_PDB_2019 0x14058e930
void BGSScene::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&iCurrentActivePhase, 4, 4);

    unsigned int uisize = 0;
    apLoadGameBuffer->LoadDataEndian(&uisize, 4, 4);
    bool flags = uisize != ActionsA.size;
    for (unsigned int i = 0; i < uisize; ++i) {
        unsigned int uiloadtype = 0;
        apLoadGameBuffer->LoadDataEndian(&uiloadtype, 4, 4);
        SCENE_ACTION_TYPE eType = (SCENE_ACTION_TYPE)uiloadtype;
        if (!flags && i < ActionsA.size)
            flags = eType != ActionsA[i]->UnknownVirtual40();
        if (flags) {
            BGSSceneAction* pAction = BGSSceneAction::CreateAction(eType);
            pAction->LoadGame(this, apLoadGameBuffer);
            delete pAction;
        } else {
            ActionsA[i]->LoadGame(this, apLoadGameBuffer);
        }
    }
    if (flags)
        iCurrentActivePhase = (unsigned int)-1;

    apLoadGameBuffer->LoadDataEndian(&uisize, 4, 4);
    for (unsigned int i = 0; i < uisize; ++i) {
        if (i < PhasesA.size) {
            PhasesA[i]->LoadGame(apLoadGameBuffer);
        } else {
            BGSScenePhase phase;
            phase.LoadGame(apLoadGameBuffer);
            iCurrentActivePhase = (unsigned int)-1;
        }
    }

    unsigned int uiSceneFlags = 0;
    apLoadGameBuffer->LoadDataEndian(&uiSceneFlags, 4, 4);
    m_uFlags.flags = uiSceneFlags;
    apLoadGameBuffer->LoadDataEndian(&iSpeakerID, 4, 4);

    unsigned int uiTargetID = 0;
    apLoadGameBuffer->LoadFormID(uiTargetID);
    TESObjectREFR* pTarget = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uiTargetID));
    hTargetRef = pTarget->GetHandle();
    apLoadGameBuffer->LoadDataEndian(&bShouldNotRotateToTrack, 1, 1);

    // Scene flag bit 6 comes from the template scene when there is one.
    bool bSceneFlag6;
    if (pTemplateScene)
        bSceneFlag6 = static_cast<bool>((pTemplateScene->uiFlags >> 6) & 1);
    else
        bSceneFlag6 = static_cast<bool>((uiFlags >> 6) & 1);
    if (bSceneFlag6) {
        bool bFlag6;   // the game reads the flag again before it clears bit 9
        if (pTemplateScene)
            bFlag6 = static_cast<bool>((pTemplateScene->uiFlags >> 6) & 1);
        else
            bFlag6 = static_cast<bool>((uiFlags >> 6) & 1);
        m_uFlags.flags &= ~0x200u;
        if (!bFlag6) {
            NiPointer<TESObjectREFR> spspeaker;
            RefManager::GetSmartPointer(BSPointerHandle<TESObjectREFR>(DAT_1458ceb30->hSpeaker), spspeaker);
            if (spspeaker && spspeaker->UnknownVirtual2E0() == this)
                DAT_1458ceb30->uiUnknown4D = true;
            DAT_145aa4388->ucUnknownE00 &= ~0x40;
        }
    }
}
}   // namespace f4m_14058e930

// @f4 0x14058ed90
namespace f4m_14058ed90 {
class HandleManager;
class BGSScene;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: reasoned names (the virtual function this function calls, by slot)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c();
    virtual void Virtual4d(); virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50();
    virtual void Virtual51(); virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54();
    virtual void Virtual55(); virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58();
    virtual void Virtual59(); virtual void Virtual5a(); virtual void Virtual5b();
    virtual BGSScene* GetCurrentScene() const;          // 5c
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest;

// src: PC_PDB_2019 (MenuTopicManager)
// src: reasoned layout (the speaker handle at 14, the walk-away flag at 4d)
class MenuTopicManager
{
public:
    uint64_t unk00;                                 // 00
    uint64_t unk08;                                 // 08
    uint32_t unk10;                                 // 10
    // src: reasoned name (the reference the player is in dialogue with)
    BSPointerHandle<TESObjectREFR> GetSpeaker() const { return hSpeaker; }

    BSPointerHandle<TESObjectREFR> hSpeaker;        // 14
    uint64_t unk18;                                 // 18
    uint64_t unk20;                                 // 20
    uint64_t unk28;                                 // 28
    uint64_t unk30;                                 // 30
    uint64_t unk38;                                 // 38
    uint64_t unk40;                                 // 40
    uint32_t unk48;                                 // 48
    uint8_t unk4c;                                  // 4c
    bool bPlayerWalkedAway;                         // 4d
};

// src: PC_PDB_2019 (PlayerCharacter)
// src: reasoned layout (a byte of state flags at e00; bit 6 is cleared once the player may walk away from a scene)
class PlayerCharacter
{
public:
    uint8_t& GetStateFlagsE00()
    {
        return *(reinterpret_cast<uint8_t*>(this) + 0xe00);
    }
};

extern MenuTopicManager* DAT_1458ceb30;             // MenuTopicManager::pinstanceS
extern PlayerCharacter* DAT_145aa4388;

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0)
class BGSScene : public TESForm
{
public:
    void SetPlayerWalkAway(bool abFlag);

    // src: reasoned name (scene flag 40: the scene does not let the player walk away; a scene made from a
    // template takes the flag from the template)
    // Q14: the flag is read through a per-scene getter in each arm; picking the flags word with ?: and testing
    // the bit once compiles the test as a single bit test instead of a mask followed by a test.
    bool GetFlag40() const
    {
        return pTemplateScene ? pTemplateScene->GetOwnFlag40() : GetOwnFlag40();
    }

    // src: reasoned name (scene flag 40 of this scene itself)
    bool GetOwnFlag40() const
    {
        return (uiFlags >> 6) & 1;
    }

    uint64_t unk20;             // 20
    uint32_t m_uFlags;          // 28
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t unk78;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t unk90;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    TESQuest* pParentQuest;     // a8
    BGSScene* pTemplateScene;   // b0
    uint32_t uiFlags;           // b8
};

// src: PC_PDB_2019 0x14058ed90
void BGSScene::SetPlayerWalkAway(bool abFlag)
{
    if (!GetFlag40()) {
        // Set or clear the walk-away flag of the scene.
        if (abFlag)
            m_uFlags |= 0x200;
        else
            m_uFlags &= ~0x200u;
        // Look up the reference the player is talking to; if it is acting in this scene, note that the player
        // walked away from it.
        // Q14: the topic manager is read into a local for the lookup; read inside the call expression the handle
        // is loaded before the pointer slot is cleared.
        MenuTopicManager* pManager = DAT_1458ceb30;
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(pManager->GetSpeaker()));
        if (spref && spref->GetCurrentScene() == this)
            DAT_1458ceb30->bPlayerWalkedAway = true;
        DAT_145aa4388->GetStateFlagsE00() &= ~0x40;
    } else {
        // A scene the player may not walk away from never keeps the walk-away flag.
        m_uFlags &= ~0x200u;
    }
}
}   // namespace f4m_14058ed90
