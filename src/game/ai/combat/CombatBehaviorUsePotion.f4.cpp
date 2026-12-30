// Functions of game/ai/combat/CombatBehaviorUsePotion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "AITimer.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "NiRefObject.h"
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "shared/CombatStaticBlackboardMemberArray.h"
#include "BSTEventSink.h"
#include "ActorState.h"
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"
#include "shared/CombatStaticBlackboard.h"
#include "shared/BGSSaveGameBuffer.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorContextMagic.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "shared/CombatBehaviorStack.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatObjectSharedSaveLoadManager.h"
#include "TESForm.h"

// @f4 0x1411d72b0  game/ai/combat/CombatBehaviorUsePotion.cpp:74
namespace ns_CombatBehaviorContextUsePotion_UsePotion {
class HandleManager;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class BGSKeyword;
class TBO_InstanceData;
class BGSLocation;
class AIProcess;
class CombatController;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;
};


template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                    // +00
    BSTArray<BSTEventSink<Event>*> pSinksA;              // +08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;   // +20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA; // +38
    signed char cNotifying;                              // +50
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const = 0;
};


// Virtual slots this function does not call are placeholders that only keep the vtable layout.
class TESFileArray;
class TESForm : public BaseFormComponent
{
public:
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();
    TESFileArray* SourceFiles;                // +08 a TESFileContainer (one pointer), not used here
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class TESObject : public TESForm
{
};

// Only the size matters here: the fields are not used.
class TESBoundObject : public TESObject
{
public:
    uint64_t uiUnknown20;  // meaning unknown (BoundData)
    uint64_t uiUnknown28;  // meaning unknown (BoundData)
    uint64_t uiUnknown30;  // meaning unknown (ObjectTemplate)
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown (PreviewTransform)
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown (SoundTagComponent)
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;  // meaning unknown (the name string)
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;

    BGSKeyword** pKeywordsA;     // +10
    unsigned int uiNumKeywords;  // +18
};

class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm
{
};

class AlchemyItem : public MagicItem
{
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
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
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual void UnknownVirtual460();
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void UnknownVirtual5E8();
    virtual void UnknownVirtual5F0();
    virtual void UnknownVirtual5F8();
    virtual void UnknownVirtual600();
    virtual void UnknownVirtual608();
    virtual void UnknownVirtual610();
    virtual void UnknownVirtual618();
    virtual void UnknownVirtual620();
    virtual void UnknownVirtual628();
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};



class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    virtual void UnknownVirtual630();
    virtual void UnknownVirtual638();
    virtual void UnknownVirtual640();
    virtual void UnknownVirtual648();
    virtual void UnknownVirtual650();
    virtual void UnknownVirtual658();
    virtual void UnknownVirtual660();
    virtual void UnknownVirtual668();
    virtual void UnknownVirtual670();
    virtual void UnknownVirtual678();
    virtual void UnknownVirtual680();
    virtual void UnknownVirtual688();
    virtual void UnknownVirtual690();
    virtual void UnknownVirtual698();
    virtual void UnknownVirtual6A0();
    virtual void UnknownVirtual6A8();
    virtual void UnknownVirtual6B0();
    virtual void UnknownVirtual6B8();
    virtual void UnknownVirtual6C0();
    virtual void UnknownVirtual6C8();
    virtual void UnknownVirtual6D0();
    virtual void UnknownVirtual6D8();
    virtual void UnknownVirtual6E0();
    virtual void UnknownVirtual6E8();
    virtual void UnknownVirtual6F0();
    virtual void UnknownVirtual6F8();
    virtual void UnknownVirtual700();
    virtual void UnknownVirtual708();
    virtual void UnknownVirtual710();
    virtual void UnknownVirtual718();
    virtual void UnknownVirtual720();
    virtual void UnknownVirtual728();
    virtual void UnknownVirtual730();
    virtual void UnknownVirtual738();
    virtual void UnknownVirtual740();
    virtual void UnknownVirtual748();
    virtual void UnknownVirtual750();
    virtual void UnknownVirtual758();
    virtual void UnknownVirtual760();
    virtual void UnknownVirtual768();
    virtual void UnknownVirtual770();
    virtual void UnknownVirtual778();
    virtual void UnknownVirtual780();
    virtual void UnknownVirtual788();
    virtual void UnknownVirtual790();
    virtual void UnknownVirtual798();
    virtual void UnknownVirtual7A0();
    virtual void UnknownVirtual7A8();
    virtual void UnknownVirtual7B0();
    virtual void UnknownVirtual7B8();
    virtual void UnknownVirtual7C0();
    virtual void UnknownVirtual7C8();
    virtual void UnknownVirtual7D0();
    virtual void UnknownVirtual7D8();
    virtual void UnknownVirtual7E0();
    virtual void UnknownVirtual7E8();
    virtual void UnknownVirtual7F0();
    virtual void UnknownVirtual7F8();
    virtual void UnknownVirtual800();
    virtual void UnknownVirtual808();
    virtual void UnknownVirtual810();
    virtual void UnknownVirtual818();
    virtual void UnknownVirtual820();
    virtual void UnknownVirtual828();
    virtual void UnknownVirtual830();
    virtual void UnknownVirtual838();
    virtual void UnknownVirtual840();
    virtual void UnknownVirtual848();
    virtual void UnknownVirtual850();
    virtual void UnknownVirtual858();
    virtual void UnknownVirtual860();
    virtual void UnknownVirtual868();
    virtual void UnknownVirtual870();
    virtual void UnknownVirtual878();
    virtual void UnknownVirtual880();
    virtual void UnknownVirtual888();
    virtual void UnknownVirtual890();
    virtual void UnknownVirtual898();
    virtual void UnknownVirtual8A0();
    virtual void UnknownVirtual8A8();
    virtual void UnknownVirtual8B0();
    virtual void UnknownVirtual8B8();
    virtual void UnknownVirtual8C0();
    virtual bool DrinkPotion(AlchemyItem* apPotion, unsigned int auiStackID);

    unsigned int m_uFlags;          // +2D0 an NiTFlags<unsigned int, Actor>
    float fUpdateTargetTimer;       // +2D4 guess
    NiPoint3 EditorLocCoord;        // +2D8 guess
    NiPoint3 EditorLocRot;          // +2E4 guess
    TESForm* pEditorLocForm;        // +2F0
    BGSLocation* pEditorLocation;   // +2F8
    AIProcess* pCurrentProcess;     // +300
};

enum DEFAULT_OBJECT
{
    DEFAULT_OBJECT_ACTION_USE_POTION = 0x2B  // name is a guess
};

class AIProcess
{
public:
    bool FindSpecialIdletoPlay(Actor& arActor, DEFAULT_OBJECT aeAction, TESBoundObject* apObject, TESObjectREFR* apTarget);
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
struct CombatFlagsT
{
    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        unsigned int uiStackPosition;   // name inferred
    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatObjectBase : public NiRefObject
{
};

// The bases between CombatObjectBase and CombatFormObject hold nothing this function uses.
class CombatFormObject : public CombatObjectBase
{
};

class CombatInventoryItemMagic;

// Slots before NotifyStartCast are placeholders that only keep the vtable layout.
class CombatMagicCaster : public CombatFormObject
{
public:
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void NotifyStartCast(const CombatController* apCombatController);

protected:
    NiPointer<CombatInventoryItemMagic> spMagicItem;  // +10
    MagicItem* pMagic;                                // +18
};

// Only the members this function needs (field names are guesses).
class CombatBehaviorContextMagic
{
public:
    uint64_t uiUnknown00;                    // +00 static blackboard base, meaning unknown
    MagicItem* pMagicItem;                   // +08 set from the inventory item in the constructor
    NiPointer<CombatMagicCaster> spCaster;   // +10 set from the inventory item in the constructor
    uint64_t uiUnknown18;                    // +18 meaning unknown
};

class CombatBehaviorContextUsePotion : public CombatBehaviorContextMagic
{
public:
    bool UsePotion() const;

    AlchemyItem* pPotion;  // +20
};

extern BGSKeyword* PlayAnimOnActivateKeyword_pForm;  // a keyword the potion is checked for (not bound in the map)

// src: PC_PDB_2019 0x1411d72b0
bool CombatBehaviorContextUsePotion::UsePotion() const
{
    bool bUsed = true;
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    Actor* pActor = spattacker.pPointer;
    if (!pPotion->HasKeyword(PlayAnimOnActivateKeyword_pForm, 0)
        || !pActor->pCurrentProcess->FindSpecialIdletoPlay(*pActor, DEFAULT_OBJECT_ACTION_USE_POTION, pPotion, 0))
        bUsed = pActor->DrinkPotion(pPotion, 0);
    if (bUsed)
        spCaster->NotifyStartCast(CombatBehaviorController_pCurrentThread->pController->pCombatController);
    return bUsed;
}
}   // namespace ns_CombatBehaviorContextUsePotion_UsePotion

// @f4 0x1411d7fa0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextUsePotion {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? (stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = (buffer + size);
        size = newSize;
        *slot = value;
    }

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
// src: RTTI (class key)

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase> ContextBlackboard;


// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextMagic...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic(); }
};

// The context CombatBehaviorContextUsePotion behaviors run in.  src: RTTI (name); layout src: reasoned (40 bytes)
class CombatBehaviorContextUsePotion {
public:
    CombatBehaviorContextUsePotion() { CombatBehaviorContextMagic_ctor_CombatBehaviorMagic(); }

    // CombatBehaviorContextMagic::CombatBehaviorContextMagic(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorContextUsePotion* CombatBehaviorContextMagic_ctor_CombatBehaviorMagic();

    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    uint8_t data[40];
};

// Makes room for a CombatBehaviorContextUsePotion and its blackboard data on top of the stack (rounded up to 4 bytes), constructs it there
// and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextUsePotion>()
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = size + ((dataSize + sizeof(CombatBehaviorContextUsePotion) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorContextUsePotion();
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextUsePotion

// @f4 0x1411d87b0  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextUsePotion_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
// src: RTTI (class key)

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase> ContextBlackboard;


// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextMagic...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic(); }
};

// The context CombatBehaviorContextUsePotion behaviors run in.  src: RTTI (name); layout src: reasoned (40 bytes)
class CombatBehaviorContextUsePotion {
public:
    CombatBehaviorContextUsePotion() { CombatBehaviorContextMagic_ctor_CombatBehaviorMagic(); }

    // CombatBehaviorContextMagic::CombatBehaviorContextMagic(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorContextUsePotion* CombatBehaviorContextMagic_ctor_CombatBehaviorMagic();

    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    uint8_t data[40];
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void Enter(CombatBehaviorThread* thread);

    // Saves the thread's context and makes the newest stack object the context. The context starts; unless that
    // changed the thread's node, it updates once and the thread enters the first child.  src: modding community
    // (Buffout 4 PDB)
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
    {
        thread->stack.Push(thread->context);
        CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
        thread->context = newContext;
        void* node = thread->activeNode;
        Context* context = object.Get<Context>();
        context->Enter();
        if (node == thread->activeNode) {
            context->Update();
            if (thread->state != 1) {
                thread->CombatBehaviorThread_Descend_uint(0);
            }
        }
    }
};

// Makes the context object (and room for its blackboard) on top of the thread's stack, then enters the context.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorContextUsePotion) + 3) & ~3u);
    thread->stack.CombatBehaviorStack_CheckBuffer(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorContextUsePotion();
    EnterContext(thread, object);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextUsePotion_Enter

// @f4 0x1411d8b40  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextUsePotion {




class CombatRefBase {
public:
    virtual ~CombatRefBase();
    virtual void DeleteThis();
    volatile long uiRefCount;
};

class CombatObject : public CombatRefBase {};
class CombatSharedObject : public CombatRefBase {};

template <class ObjT, class MgrT, class SaveT, class LoadT>
class CombatObjectT {
public:
    static ObjT* Load(LoadT* apBuffer);
};

template <class T>
class CombatSmartPtr {
public:
    T* pObj;
    __forceinline CombatSmartPtr() : pObj(0) {}
    __forceinline void Set(T* apNew) {
        T* pOld = pObj;
        if (pOld != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->uiRefCount);
            }
            pObj = apNew;
            if (pOld) {
                if (_InterlockedDecrement(&pOld->uiRefCount) == 0) {
                    pOld->DeleteThis();
                }
            }
        }
    }
};

struct SingletonArray_141164350 { uint64_t aBase[3]; uint32_t uiDataSize; };
SingletonArray_141164350* GetSingletonArray_141164350();
class AlchemyItem : public TESForm {};
class CombatBehaviorContextMagic {
public:
    uint64_t aMagic[4];
    CombatBehaviorContextMagic();
    void LoadGame(BGSLoadFormBuffer* apBuffer);
};
class CombatBehaviorContextUsePotion : public CombatBehaviorContextMagic {
public:
    AlchemyItem* pPotion;
    __forceinline CombatBehaviorContextUsePotion() : CombatBehaviorContextMagic() {}
    __forceinline void LoadGame(BGSLoadFormBuffer* apBuffer) {
        CombatBehaviorContextMagic::LoadGame(apBuffer);
        uint32_t uiFormID = 0;
        apBuffer->LoadFormID(uiFormID);
        pPotion = dynamic_cast<AlchemyItem*>(TESForm::GetFormByNumericID(uiFormID));
    }
};


class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        uint32_t uiFrameIndex;
        __forceinline ObjectPtr(CombatBehaviorThread* apThread, uint32_t auiFrameIndex)
            : pThread(apThread), uiFrameIndex(auiFrameIndex) {}
        __forceinline void CopyFrom(const ObjectPtr& arOther) {
            *reinterpret_cast<uint64_t*>(this) = *reinterpret_cast<const uint64_t*>(&arOther);
            *(reinterpret_cast<uint64_t*>(this) + 1) = *(reinterpret_cast<const uint64_t*>(&arOther) + 1);
        }
    };

    CombatBehaviorStack Stack;
    uint64_t aStackFrameStorage[33];
    uint32_t uiStackFrameCount;
    uint32_t uiStackFramePad;
    uint64_t uiStackPosition;
    ObjectPtr ContextPtr;
};

template <class CtxT>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

// src: PC_PDB_2019 0x1411d8b40
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray_141164350()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(0x25) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextUsePotion();
    reinterpret_cast<CombatBehaviorContextUsePotion*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextUsePotion
