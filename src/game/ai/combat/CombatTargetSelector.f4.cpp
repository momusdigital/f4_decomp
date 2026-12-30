// Functions of game/ai/combat/CombatTargetSelector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimer.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "BSFixedString.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "BSTSingletonImplicit.h"
#include "types/CombatTarget.h"
#include "types/CombatState.h"

// @f4 0x1410a2e50  game/ai/combat/CombatTargetSelector.cpp:251
namespace ns_CombatTargetSelectorStandard_SelectTarget {
class HandleManager;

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

    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    long uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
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

    T* m_pObject;
};

// Only the members this function needs.
class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown8;    // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class Actor : public TESForm, public BSHandleRefObject
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps out-of-line copies (0x140023740, 0x140023870 for Actor).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(pPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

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
        if (arProxy.hHandle.uiHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spPointer);
        pPointer = spPointer;
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

class CombatArea;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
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

// Scatter table types cut down to the two template arguments this layout needs (the real traits take more).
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
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>,
                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >
{
    BSTScatterTableEntry<Key, Value>* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;

extern float AITimer_fTimer;  // current AI time (guess)

class AITimer
{
public:
    float fStartTime;  // name inferred
    float fDuration;   // name inferred

    void Start(float afDuration)
    {
        fStartTime = AITimer_fTimer;
        fDuration = afDuration;
    }
    bool IsExpired() const { return AITimer_fTimer - fStartTime >= fDuration; }
};

class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;
    BSSpinLock Lock;
    unsigned int uiRegisteredEvents;
    unsigned int uiModifiedCount;
};

enum COMBAT_STANCE : unsigned int;

class CombatController : public CombatEventSource
{
public:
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
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject> > CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

extern SettingT<GameSettingCollection> fCombatTargetSelectorUpdateTime;
extern SettingT<GameSettingCollection> fCombatTargetSelectorSwitchedUpdateTime;

// Base of the combat objects (CombatObjectT<CombatObject, ...> in the symbols).
class CombatObject : public NiRefObject
{
};


class CombatTargetSelector : public CombatObject
{
public:
    static bool IsValidTarget(Actor* apAttacker, Actor* apTarget);

    virtual void UnknownVirtual10();   // placeholder, not used here
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void UnknownVirtual20();   // placeholder, not used here
    virtual void UnknownVirtual28();   // placeholder, not used here
    virtual BSPointerHandle<Actor> SelectTarget() = 0;

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(pCombatController->spCachedAttacker, pCombatController->hAttacker);
    }

    CombatController* pCombatController;   // +0x10 (name is a guess)
    BSPointerHandle<Actor> hTarget;        // +0x18 the selected target (name is a guess)
    uint32_t uiUnknown1C;                  // +0x1C meaning unknown (saved by SaveGame)
    uint64_t uiUnknown20;                  // +0x20 meaning unknown (saved by SaveGame)
};

class CombatTargetSelectorStandard : public CombatTargetSelector
{
public:
    virtual BSPointerHandle<Actor> SelectTarget();

protected:
    BSPointerHandle<Actor> FindBestTarget() const;

public:
    AITimer UpdateTimer;   // +0x28
};

// src: PC_PDB_2019 0x1410a2e50
BSPointerHandle<Actor> CombatTargetSelectorStandard::SelectTarget()
{
    CombatHandlePtr<Actor> spattacker(GetAttacker());
    CombatHandlePtr<Actor> sptarget(hTarget);
    if (!IsValidTarget(spattacker.pPointer, sptarget.pPointer))
        hTarget = BSUntypedPointerHandle_21_5_hNull;

    if (!hTarget.uiHandle || UpdateTimer.IsExpired())
    {
        BSPointerHandle<Actor> hbestTarget = FindBestTarget();
        UpdateTimer.Start(hbestTarget.uiHandle != hTarget.uiHandle ? fCombatTargetSelectorSwitchedUpdateTime.uValue.f
                                                                   : fCombatTargetSelectorUpdateTime.uValue.f);
        hTarget = hbestTarget;
    }
    return hTarget;
}
}   // namespace ns_CombatTargetSelectorStandard_SelectTarget

// @f4 0x1410a3160  game/ai/combat/CombatTargetSelector.cpp:282
namespace ns_CombatTargetSelectorStandard_FindBestTarget {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

// Only the members this function needs.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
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

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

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

    // The non-const form also clears the handle when the object is gone.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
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
            {
                ahHandle.iHandle = 0;
                arspObject = 0;
            }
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
    CombatHandlePtrProxy() : pPointer(0) {}
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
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

    // Looks the object up from a bare handle (the game builds these from CombatTarget entries, see
    // BSTArray::Add<CombatTarget*, CombatHandlePtr<Actor> >; this constructor form is a guess).
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spPointer);
        pPointer = spPointer;
    }

    operator T*() const { return pPointer; }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

class CombatController;
class CombatArea;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t uiIndex) { return static_cast<T*>(this->data)[uiIndex]; }
};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key Key;
    Value Value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table types cut down to the two template arguments this layout needs (the real traits take more).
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
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>,
                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >
{
    BSTScatterTableEntry<Key, Value>* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;


class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;
    BSSpinLock Lock;
    unsigned int uiRegisteredEvents;
    unsigned int uiModifiedCount;
};

enum COMBAT_STANCE : unsigned int;

// One entry of CombatGroup::TargetArray (0xD0 bytes); only the handle is used here.
class CombatTarget
{
public:
    BSPointerHandle<Actor> hTarget;  // +00 (name is a guess)
    unsigned int uiUnknown04;        // meaning unknown
    uint64_t uiUnknown08;            // meaning unknown
    uint64_t uiUnknown10;            // meaning unknown
    uint64_t uiUnknown18;            // meaning unknown
    uint64_t uiUnknown20;            // meaning unknown
    uint64_t uiUnknown28;            // meaning unknown
    uint64_t uiUnknown30;            // meaning unknown
    uint64_t uiUnknown38;            // meaning unknown
    uint64_t uiUnknown40;            // meaning unknown
    uint64_t uiUnknown48;            // meaning unknown
    uint64_t uiUnknown50;            // meaning unknown
    uint64_t uiUnknown58;            // meaning unknown
    uint64_t uiUnknown60;            // meaning unknown
    uint64_t uiUnknown68;            // meaning unknown
    uint64_t uiUnknown70;            // meaning unknown
    uint64_t uiUnknown78;            // meaning unknown
    uint64_t uiUnknown80;            // meaning unknown
    uint64_t uiUnknown88;            // meaning unknown
    uint64_t uiUnknown90;            // meaning unknown
    uint64_t uiUnknown98;            // meaning unknown
    uint64_t uiUnknownA0;            // meaning unknown
    uint64_t uiUnknownA8;            // meaning unknown
    uint64_t uiUnknownB0;            // meaning unknown
    uint64_t uiUnknownB8;            // meaning unknown
    uint64_t uiUnknownC0;            // meaning unknown
    uint64_t uiUnknownC8;            // meaning unknown
};

// Only the members this function needs (names from the symbols).
class CombatGroup
{
public:
    unsigned int uiGroupID;              // +00
    unsigned int uiGroupNum;             // +04
    BSTArray<CombatTarget> TargetArray;  // +08
};

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    CombatGroup* pCombatGroup;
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
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject> > CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

// Built once per search; the constructor fills it from the attacker and its combat state.
// Layout from the constructor; the member names are not known.
class CombatTargetSelectorData
{
public:
    CombatTargetSelectorData(Actor* apAttacker, CombatController* apCombatController);

    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
};


class CombatObjectBase : public NiRefObject
{
};

class CombatTargetSelector : public CombatObjectBase
{
public:
    enum PRIORITY : int {};

    // Slots not used here are placeholders (only SaveGame and SelectTarget are named in the symbols).
    virtual void UnknownVirtual10();
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual BSPointerHandle<Actor> SelectTarget() = 0;
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();

    static bool IsValidTarget(Actor* apAttacker, Actor* apTarget);

    CombatController* pCombatController;  // +10
    BSPointerHandle<Actor> hTarget;       // +18 the selected target (name is a guess)
    PRIORITY ePriority;                   // +1C
    uint32_t uiUnknown20;                 // meaning unknown
};

class CombatTargetSelectorStandard : public CombatTargetSelector
{
public:
    virtual BSPointerHandle<Actor> SelectTarget();

protected:
    virtual float CalculateTargetScore(Actor* apAttacker, const CombatTarget* apTarget,
                                       const CombatTargetSelectorData& arData) const;

    BSPointerHandle<Actor> FindBestTarget() const;

    AITimer UpdateTimer;  // +28
};

// src: PC_PDB_2019 0x1410a3160
BSPointerHandle<Actor> CombatTargetSelectorStandard::FindBestTarget() const
{
    CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
    BSPointerHandle<Actor> hBestTarget = BSUntypedPointerHandle_21_5_hNull;
    CombatGroup* pGroup = pCombatController->pCombatGroup;
    uint32_t uiCount = pGroup->TargetArray.size;
    if (uiCount)
    {
        if (uiCount > 1)
        {
            float fBestScore = -3.402823466e+38f;
            CombatTargetSelectorData data(spattacker, pCombatController);
            for (uint32_t i = 0; i < uiCount; ++i)
            {
                const CombatTarget* pTarget = &pGroup->TargetArray[i];
                float fScore = CalculateTargetScore(spattacker, pTarget, data);
                if (fScore > fBestScore)
                {
                    hBestTarget = pTarget->hTarget;
                    fBestScore = fScore;
                }
            }
        }
        else
        {
            const CombatTarget& rTarget = pGroup->TargetArray[0];
            if (CombatTargetSelector::IsValidTarget(spattacker, CombatHandlePtr<Actor>(rTarget.hTarget)))
                hBestTarget = rTarget.hTarget;
        }
    }
    return hBestTarget;
}
}   // namespace ns_CombatTargetSelectorStandard_FindBestTarget

// @f4 0x1410a40e0  game/ai/combat/CombatTargetSelector.cpp:662
namespace ns_CombatTargetSelectorRandom_ctor {
extern long NiRefObject_ms_uiObjects;

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    long m_uiRefCount;
};

class CombatObject : public NiRefObject
{
};

class CombatTargetSelector;

class CombatController
{
public:
    void AddTargetSelector(CombatTargetSelector* apTargetSelector);
};

class ActorHandle
{
public:
    ActorHandle() : uiHandle(0) {}

    unsigned int uiHandle;
};

class SelectorFlags
{
public:
    SelectorFlags(unsigned int auiFlags) : uiFlags(auiFlags) {}

    unsigned int uiFlags;
};

class CombatTargetSelector : public CombatObject
{
public:
    enum PRIORITY
    {
        PRIORITY_NORMAL = 0
    };

    CombatTargetSelector(CombatController* apCombatController, PRIORITY aePriority)
        : pCombatController(apCombatController), ePriority(aePriority), Flags(1)
    {
        pCombatController->AddTargetSelector(this);
    }
    virtual ~CombatTargetSelector();

    CombatController* pCombatController;   // 10
    ActorHandle hTarget;                   // 18
    PRIORITY ePriority;                    // 1c
    SelectorFlags Flags;                   // 20
};

class AITimer
{
public:
    AITimer() : fStartTime(-3.402823466e+38f), fTargetTime(-3.402823466e+38f) {}

    float fStartTime;
    float fTargetTime;
};

class CombatTargetSelectorRandom : public CombatTargetSelector
{
public:
    CombatTargetSelectorRandom(CombatController* apCombatController, PRIORITY aePriority, float aChance, float aInterval);
    virtual ~CombatTargetSelectorRandom();

    AITimer UpdateTimer;   // 28
    float Chance;          // 30
    float Interval;        // 34
};

// src: PC_PDB_2019 0x1410a40e0
CombatTargetSelectorRandom::CombatTargetSelectorRandom(CombatController* apCombatController, CombatTargetSelector::PRIORITY aePriority, float aChance, float aInterval)
    : CombatTargetSelector(apCombatController, aePriority)
{
    float fChance = aChance > 0.01f ? aChance : 0.01f;
    Chance = fChance >= 1.0f ? 1.0f : fChance;
    Interval = aInterval > 0.03f ? aInterval : 0.03f;
}
}   // namespace ns_CombatTargetSelectorRandom_ctor

// @f4 0x1410a4490  game/ai/combat/CombatTargetSelector.cpp:688
namespace ns_CombatTargetSelectorRandom_PickRandomTarget {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char transformState[0x10];
  union {
    __m128 position;
    NiPoint3 location;
  };
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &other) : ptr(other.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  operator T *() const { return ptr; }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatTarget {
public:
  ActorHandle hTarget;
  char targetState[0xd0 - 4];
};
template <class T> class BSTArray {
public:
  T *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
  T &operator[](unsigned i) { return data[i]; }
};
class CombatGroup {
public:
  void *vptr;
  BSTArray<CombatTarget> targets;
};
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char handleState[0x68 - 0x48];
  ActorHandle hAttacker, hTarget;
  char cacheState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
};
template <class T> class CombatHandlePtr {
public:
  NiPointer<T> spReference;
  T *pObject;
  CombatHandlePtr(ActorHandle ahHandle) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spReference);
    pObject = spReference.ptr;
  }
  operator T *() const { return pObject; }
};
namespace BSRandom {
int Int(int aMin, int aMax);
}
class CombatTargetSelector {
public:
  virtual ~CombatTargetSelector();
  static bool IsValidTarget(Actor *apAttacker, Actor *apTarget);
  void *pOwner;
  CombatController *pCombatController;
  ActorHandle hTarget;
  char selectorState[0x10 - 4];
};
class CombatTargetSelectorRandom : public CombatTargetSelector {
public:
  AITimer UpdateTimer;
  float Chance;
  float Interval;

private:
  ActorHandle PickRandomTarget() const;
};
// src: PC_PDB_2019 0x1410a4490
ActorHandle CombatTargetSelectorRandom::PickRandomTarget() const {
  ActorRef spattacker(ActorSource(pCombatController->spCachedAttacker,
                                  pCombatController->hAttacker));
  ActorHandle target(hTarget);
  CombatGroup *pgroup = pCombatController->pCombatGroup;
  unsigned count = pgroup->targets.size;
  unsigned tries = count > 4 ? 4 : count;
  for (unsigned i = 0; i < tries; ++i) {
    CombatTarget *ptarget = &pgroup->targets[BSRandom::Int(0, count)];
    if (IsValidTarget(spattacker.actor, CombatHandlePtr<Actor>(ptarget->hTarget))) {
      target = ptarget->hTarget;
      break;
    }
  }
  return target;
}
}   // namespace ns_CombatTargetSelectorRandom_PickRandomTarget

// @f4 0x1410a5040  game/ai/combat/CombatTargetSelector.cpp:201
namespace ns_CombatTargetSelectorData_ctor {

class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& akInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& akInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& akInfo);
};

class TESObjectREFR_Sink30 { public: virtual ~TESObjectREFR_Sink30(); };
class TESObjectREFR_Sink38 { public: virtual ~TESObjectREFR_Sink38(); };
class TESObjectREFR_Sink40 { public: virtual ~TESObjectREFR_Sink40(); };
class TESObjectREFR_Holder48 { public: virtual ~TESObjectREFR_Holder48(); };
class TESObjectREFR_Keyword50 { public: virtual ~TESObjectREFR_Keyword50(); };

class TESWorldSpace;
extern const NiPoint3 NiPoint3_ZERO;

static __forceinline void Assign(NiPoint3& d, const NiPoint3& s) { d.x = s.x; d.y = s.y; d.z = s.z; }
class BGSWorldLocation
{
public:
    BGSWorldLocation()
    {
        kLocation.x = NiPoint3_ZERO.x;
        kLocation.y = NiPoint3_ZERO.y;
        kLocation.z = NiPoint3_ZERO.z;
        pWorldSpace = 0;
    }
    BGSWorldLocation& operator=(const BGSWorldLocation& arLocation)
    {
        Assign(kLocation, arLocation.kLocation);
        pWorldSpace = arLocation.pWorldSpace;
        return *this;
    }

    NiPoint3 kLocation;          // 0x00
    TESWorldSpace* pWorldSpace;  // 0x10
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public TESObjectREFR_Sink30, public TESObjectREFR_Sink38,
    public TESObjectREFR_Sink40, public TESObjectREFR_Holder48, public TESObjectREFR_Keyword50, public ActorValueOwner
{
public:
    BGSWorldLocation GetWorldLocation() const;
};

enum ACTOR_INTELLIGENCE_LEVEL { };

class Actor : public TESObjectREFR
{
public:
    unsigned short GetLevel() const;
    bool CanMove() const;
    ACTOR_INTELLIGENCE_LEVEL GetIntelligenceLevel() const;
    float GetDamagePerSecond(Actor* apTarget);
};


template<unsigned int A, unsigned int B> class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template<class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& a) { this->uiHandle = a.uiHandle; }
    operator bool() const { return this->uiHandle != 0; }
};


template<class T, class M> class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspPointer);
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// A pointer that is either the cached object or, while nothing is cached, the object behind a handle.
template<class T> class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

// Holds the object of a CombatHandlePtrProxy for as long as it lives.
template<class T> class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr;
        }
        else
        {
            pPtr = arProxy.pPtr;
        }
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};


class CombatGroup
{
public:
    CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> ahActor);
};


class CombatInventory
{
public:
    unsigned char pad_0000[0x1b4];
    float fOptimalRange;                  // 0x1b4
    unsigned char pad_01b8[0x14];
    float fMaximumOffensiveRange;         // 0x1cc
    float fOptimalOffensiveRange;         // 0x1d0
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget); }

    unsigned char pad_0000[0x40];
    CombatGroup* pCombatGroup;            // 0x40
    CombatState* pCombatState;            // 0x48
    CombatInventory* pCombatInventory;    // 0x50
    unsigned char pad_0058[0x10];
    BSPointerHandle<Actor> hAttacker;     // 0x68
    BSPointerHandle<Actor> hTarget;       // 0x6c
    unsigned char pad_0070[0x108];
    NiPointer<Actor> spCachedAttacker;    // 0x178
    NiPointer<Actor> spCachedTarget;      // 0x180
};

class CombatUtilities
{
public:
    static bool IsActorUsingMelee(Actor* apActor);
};

class ActorValue
{
public:
    unsigned char pad_0000[0xd8];
    ActorValueInfo* pHealth;   // 0xd8
};


extern Actor* TESObjectREFR_pPlayerRefr;
extern SettingT<GameSettingCollection> fCombatTargetSelectorOptimalRangeMult;
extern SettingT<GameSettingCollection> fCombatTargetSelectorOptimalRangeOffset;
extern SettingT<GameSettingCollection> iCombatTargetSelectorFocusTargetMinLevel;

class CombatTargetSelectorData
{
public:
    CombatTargetSelectorData(Actor* apAttacker, CombatController* apCombatController);

    BGSWorldLocation AttackerWorldLocation;     // 0x00
    float fOptimalRange;                        // 0x18
    float fAttackerOptimalOffensiveRange;       // 0x1c
    float fAttackerMaximumOffensiveRange;       // 0x20
    unsigned int uiCurrentTargetAttackerCount;  // 0x24
    bool bAttackerUsingMelee;                   // 0x28
    bool bAttackerCanMove;                      // 0x29
    bool bAttackerFocused;                      // 0x2a
};

__forceinline bool IsHighEnoughLevel(Actor* apTarget)
{
    int iMinLevel = iCombatTargetSelectorFocusTargetMinLevel.uValue.i;
    return apTarget->GetLevel() >= iMinLevel;
}

__forceinline bool OutdamagesHealth(Actor* apTarget, Actor* apAttacker)
{
    ActorValueInfo* pHealth = BSTSingletonImplicit<ActorValue>::QInstance().pHealth;
    return apTarget->GetDamagePerSecond(apAttacker) > apAttacker->GetBaseActorValue(*pHealth);
}

// src: PC_PDB_2019 0x1410a5040
// Gathers what the target selector needs to know about the attacker.
CombatTargetSelectorData::CombatTargetSelectorData(Actor* apAttacker, CombatController* apCombatController)
{
    AttackerWorldLocation = apAttacker->GetWorldLocation();
    fAttackerOptimalOffensiveRange = apCombatController->pCombatInventory->fOptimalOffensiveRange;
    fAttackerMaximumOffensiveRange = apCombatController->pCombatInventory->fMaximumOffensiveRange;
    fOptimalRange = fCombatTargetSelectorOptimalRangeMult.uValue.f * apCombatController->pCombatInventory->fOptimalRange
        + fCombatTargetSelectorOptimalRangeOffset.uValue.f;
    bAttackerUsingMelee = CombatUtilities::IsActorUsingMelee(apAttacker);
    bAttackerCanMove = apAttacker->CanMove();
    CombatTarget* pTarget = apCombatController->pCombatGroup->GetCombatTargetForActor(apCombatController->hTarget);
    uiCurrentTargetAttackerCount = pTarget ? pTarget->usAttackerCount : 0;

    CombatHandlePtr<Actor> sptarget(apCombatController->GetTarget());
    bAttackerFocused = sptarget && sptarget != TESObjectREFR_pPlayerRefr && IsHighEnoughLevel(sptarget)
        && apCombatController->pCombatState->CheckTargetEngaged() && apAttacker->GetIntelligenceLevel() >= 2
        && OutdamagesHealth(sptarget, apAttacker);
}
}   // namespace ns_CombatTargetSelectorData_ctor

// @f4 0x142abae40  game/ai/combat/CombatTargetSelector.cpp:88
namespace ns_init_bEncounterZoneTargetRestrict {
// src: PC_PDB_2019 0x142abae40: bEncounterZoneTargetRestrict. One definition, two functions: its dynamic initializer 0x142abae40 and its atexit
// destructor 0x142beae80.
SettingT<INISettingCollection> bEncounterZoneTargetRestrict("bEncounterZoneTargetRestrict:Combat", true);
}   // namespace ns_init_bEncounterZoneTargetRestrict

// @f4 0x142beae80
// src: PC_PDB_2019 0x142abae40: bEncounterZoneTargetRestrict. One definition, two functions: its dynamic initializer 0x142abae40 and its atexit
// destructor 0x142beae80.
SettingT<INISettingCollection> bEncounterZoneTargetRestrict("bEncounterZoneTargetRestrict:Combat", true);
