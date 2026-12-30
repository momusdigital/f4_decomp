// Functions of game/ai/combat/CombatArea in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <float.h>
#include "AITimer.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include <new>
#include "Actor.h"
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/HandleManager.h"
#include "BSFixedString.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatTarget.h"
#include "shared/CombatMember.h"
#include "shared/CombatPtr.h"
#include "shared/HandlePolicy.h"
#include "shared/CombatBlackboardKey.h"

// @f4 0x140ffb880  game/ai/combat/CombatArea.cpp:208
namespace ns_CombatAreaShape_SetupPathingRequest {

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
    // Q14: the copy constructor is written out; with the implicit one the saved registers are stored through rsp
    // instead of r11 and the function comes out 2 bytes longer.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d864d0
    float GetRadius() const;
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    // Takes over the reference the pointer already holds.
    explicit BSScopedHandleRef(T* apObject) { this->m_pObject = apObject; }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t Map_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t Map_pTable;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t pCombatGroup;                     // 40
    uint64_t pCombatState;                     // 48
    uint64_t pCombatInventory;                     // 50
    uint64_t pCombatBlackboard;                     // 58
    uint64_t pBehaviorController;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t hTarget_iBits;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t pCurrentCombatStyle;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t AimControllerArray_pBuffer;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t pActiveAimController;                     // b0
    uint64_t pCurrentAimController;                     // b8
    uint64_t ViewControllerArray_pBuffer;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t pActiveViewController;                     // d8
    uint64_t CombatAreaArray_pBuffer;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t pActiveCombatArea;                     // f8
    uint64_t TargetSelectorArray_pBuffer;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t spDefaultTargetSelector_m_pObject;                    // 118
    uint64_t pActiveTargetSelector;                    // 120
    uint64_t CombatObjectArray_pBuffer;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t BehaviorTreeMap_pTerminator;                    // 158
    uint64_t unk160;                    // 160
    uint64_t BehaviorTreeMap_pTable;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

class CombatPathingRequest;

// src: PC_PDB_2019 (CombatMathUtilities::GenericShape)
namespace CombatMathUtilities
{
class GenericShape
{
public:
    uint64_t unk0;                      // 0
};
}

// src: PC_PDB_2019 (BSPathingRequest)
// src: reasoned layout (the point the path starts from at 10)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    uint64_t unk8;                      // 8
    NiPoint3 kStart;                    // 10
};

// src: PC_PDB_2019 (CombatPathingRequest: its BSPathingRequest base is at 0)
class CombatPathingRequest : public BSPathingRequest
{
public:
    // src: PC_PDB_2019 0x1411edee0
    void AddSearchArea(const CombatMathUtilities::GenericShape& arShape, unsigned short ausID, bool abFlag);
};

// src: PC_PDB_2019 (CombatArea)
// src: reasoned layout (virtual slots 1 to 6, 8 and 9 are not used here; its combat controller at 10)
class CombatArea
{
public:
    virtual ~CombatArea();                                                      // 00
    virtual void DeleteThis();                                                       // 08
    virtual void GetObjectType();                                                       // 10
    virtual void SaveGame();                                                       // 18
    virtual void LoadGame();                                                       // 20
    virtual void Unk28();                                                       // 28
    virtual void Unk30();                                                       // 30
    // src: PC_PDB_2019 0x140ffb550 (CombatAreaShape::CheckLocation)
    virtual bool CheckLocation(const NiPoint3& arLocation, float afRadius) const;   // 38
    virtual void CheckStraightLine();                                                       // 40
    virtual void GetWorldLocation();                                                       // 48
    virtual void SetupPathingRequest(CombatPathingRequest* apRequest) const;    // 50

    uint64_t unk8;                      // 08
    CombatController* pCombatController;    // 10
    uint64_t pOwner;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
};

// src: PC_PDB_2019 (CombatAreaShape: its CombatArea base is at 0)
class CombatAreaShape : public CombatArea
{
public:
    virtual void SetupPathingRequest(CombatPathingRequest* apRequest) const;

    CombatMathUtilities::GenericShape Shape;    // 30
};

// src: PC_PDB_2019 (usCombatAreaShapeIDConst: the shape id of combat areas)
extern const unsigned short usCombatAreaShapeIDConst;

// src: PC_PDB_2019 0x140ffb880
void CombatAreaShape::SetupPathingRequest(CombatPathingRequest* apRequest) const
{
    // Look up the attacker of the combat controller this area belongs to.
    CombatHandlePtrProxy<Actor> attacker(pCombatController->GetAttacker());
    // Q14: the holder takes over the looked-up pointer as a plain pointer; built from attacker.spObject as a whole
    // the zeroing of the pointer slot is addressed through rsp instead of r11 and the function is 1 byte longer.
    BSScopedHandleRef<Actor> spattacker(attacker.spObject.m_pObject);
    // Q14: the radius is kept in a local; passed straight into the call the area's virtual table is read before
    // GetRadius and kept in a saved register (10 bytes longer).
    float fRadius = attacker.GetPointer()->GetRadius();
    // Let the path search this area when the start point fits in it with the attacker's radius.
    if (CheckLocation(apRequest->kStart, fRadius))
        apRequest->AddSearchArea(Shape, usCombatAreaShapeIDConst, true);
}
}   // namespace ns_CombatAreaShape_SetupPathingRequest

// @f4 0x140ffbac0  game/ai/combat/CombatArea.cpp:228
namespace ns_CombatAreaShape_SetShape {
class HandleManager;


// Only the members this function needs.
class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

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
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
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

    unsigned int iHandle;  // guess

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    operator bool() const { return iHandle != 0; }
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
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // an empty handle (guess)

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
// An actor known either by a cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                 // +00
    BSPointerHandle<T> hObject; // +08

    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject)
    {
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>, 16 bytes; member names are guesses)
// The object of a CombatHandlePtrProxy; a reference is held only when it was looked up through the handle.
template <class T>
class CombatHandlePtr
{
public:
    NiPointer<T> spObject;  // +00
    T* pObject;             // +08

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
};

class CombatArea;
class CombatController;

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


class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates;  // name and value type inferred
    BSSpinLock Lock;            // name inferred
    unsigned int uiUnknown38;  // meaning unknown
    unsigned int uiUnknown3C;  // meaning unknown
protected:
    template <class Event>
    bool NotifyInternal(Event& arEvent);
public:
    template <class Event>
    void Notify(const Event& arEvent) { NotifyInternal(arEvent); }  // name inferred (public wrapper)
};

class CombatAreaChangedEvent
{
public:
    CombatAreaChangedEvent(Actor* apAttacker) : pAttacker(apAttacker) {}
    Actor* pAttacker;  // name inferred from the event construction
};

enum COMBAT_STANCE : unsigned int;

class CombatController : public CombatEventSource
{
public:
    // name inferred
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

class CombatArea : public NiRefObject
{
public:
    CombatController* pCombatController;  // name inferred
    TESForm* pForm;                       // name inferred
    AITimer Timer;                        // name inferred
    unsigned uiUnknown28;       // meaning unknown
    unsigned char uiUnknown2C;  // meaning unknown
    unsigned char uiUnknown2D;  // meaning unknown
};

namespace CombatMathUtilities
{
    class GenericShape
    {
    public:
        unsigned char pBuffer[160];  // real pdb field: raw shape storage, read through the per-type shape functions
    };
}

class CombatAreaShape : public CombatArea
{
protected:
    CombatMathUtilities::GenericShape Shape;
    void SetShape(const CombatMathUtilities::GenericShape& arShape);
};

// src: PC_PDB_2019 0x140ffbac0
void CombatAreaShape::SetShape(const CombatMathUtilities::GenericShape& arShape)
{
    Shape = arShape;

    if (pCombatController && pCombatController->pActiveCombatArea == this)
    {
        pCombatController->Notify(CombatAreaChangedEvent(CombatHandlePtr<Actor>(
            pCombatController->GetAttacker())));
    }
}
}   // namespace ns_CombatAreaShape_SetShape

// @f4 0x140ffbc10  game/ai/combat/CombatArea.cpp:239
namespace ns_CombatAreaShape_SetShapeLocation {
class HandleManager;


// Only the members this function needs.
class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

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
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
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

    unsigned int iHandle;  // guess

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    operator bool() const { return iHandle != 0; }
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
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // an empty handle (guess)

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
// An actor known either by a cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                 // +00
    BSPointerHandle<T> hObject; // +08

    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject)
    {
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>, 16 bytes; member names are guesses)
// The object of a CombatHandlePtrProxy; a reference is held only when it was looked up through the handle.
template <class T>
class CombatHandlePtr
{
public:
    NiPointer<T> spObject;  // +00
    T* pObject;             // +08

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
};

class NiPoint3;
class CombatArea;
class CombatController;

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


class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates;  // name and value type inferred
    BSSpinLock Lock;            // name inferred
    unsigned int uiUnknown38;  // meaning unknown
    unsigned int uiUnknown3C;  // meaning unknown
protected:
    template <class Event>
    bool NotifyInternal(Event& arEvent);
public:
    template <class Event>
    void Notify(const Event& arEvent) { NotifyInternal(arEvent); }  // name inferred (public wrapper)
};

class CombatAreaChangedEvent
{
public:
    CombatAreaChangedEvent(Actor* apAttacker) : pAttacker(apAttacker) {}
    Actor* pAttacker;  // name inferred from the event construction
};

enum COMBAT_STANCE : unsigned int;

class CombatController : public CombatEventSource
{
public:
    // name inferred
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

class CombatArea : public NiRefObject
{
public:
    CombatController* pCombatController;  // name inferred
    TESForm* pForm;                       // name inferred
    AITimer Timer;                        // name inferred
    unsigned uiUnknown28;       // meaning unknown
    unsigned char uiUnknown2C;  // meaning unknown
    unsigned char uiUnknown2D;  // meaning unknown
};

namespace CombatMathUtilities
{
    class GenericShape
    {
    public:
        void SetLocation(const NiPoint3& arLocation);  // name inferred
        unsigned short uiShapeID;    // name inferred
        unsigned char uiShapeType;   // name inferred
    };
}

// Per shape type, a row of eight operation functions; entry 2 sets the location (guess from this use).
typedef void (*ShapeSetLocationFunc)(CombatMathUtilities::GenericShape&, const NiPoint3&);
extern ShapeSetLocationFunc (*CombatMathUtilities_pShapeDataArray)[8];

inline void CombatMathUtilities::GenericShape::SetLocation(const NiPoint3& arLocation)
{
    if (uiShapeType < 0xff)
        CombatMathUtilities_pShapeDataArray[uiShapeType][2](*this, arLocation);
}

class CombatAreaShape : public CombatArea
{
protected:
    CombatMathUtilities::GenericShape Shape;
    void SetShapeLocation(const NiPoint3& arShapeLocation);
};

// src: PC_PDB_2019 0x140ffbc10
void CombatAreaShape::SetShapeLocation(const NiPoint3& arShapeLocation)
{
    Shape.SetLocation(arShapeLocation);

    if (pCombatController && pCombatController->pActiveCombatArea == this)
    {
        pCombatController->Notify(CombatAreaChangedEvent(CombatHandlePtr<Actor>(
            pCombatController->GetAttacker())));
    }
}
}   // namespace ns_CombatAreaShape_SetShapeLocation

// @f4 0x140ffbcf0  game/ai/combat/CombatArea.cpp:310
namespace ns_CombatAreaReference_ctor {
class TESObjectREFR;
class TESForm {
public:
    void** vtable;
    TESObjectREFR* AsReference() {
        typedef TESObjectREFR* (*GetReference)(TESForm*);
        return reinterpret_cast<GetReference>(vtable[0x198/8])(this);
    }
};
class TESObjectREFR {
public:
    TESForm* GetSpace() const;
    unsigned char formState[0x28];
    unsigned int handleFlags;
};
class CombatController;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern float AITimer_fTimer;
template<int IndexBits,int AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}
    BSUntypedPointerHandle(unsigned int v) : value(v) {}
    unsigned int value;
};
template<class T,class Base=BSUntypedPointerHandle<21,5> > class BSPointerHandle;
template<class T,class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T*);
};
template<class T,class Base> class BSPointerHandle : public Base {
public:
    BSPointerHandle() {}
    BSPointerHandle(unsigned int value) : Base(value) {}
    BSPointerHandle(const BSPointerHandle& other) : Base(other.value) {}
    static unsigned int ResolveValue(T* ref) {
        if (!ref || (ref->handleFlags & 0x3ff)) {
            BSPointerHandle handle = BSPointerHandleManagerInterface<T,HandleManager>::CreateHandle(ref);
            return handle.value;
        }
        return BSUntypedPointerHandle_21_5_hNull;
    }
    BSPointerHandle(T* ref) : Base(ResolveValue(ref)) {}
    BSPointerHandle& operator=(const BSPointerHandle& other) { value=other.value; return *this; }
};
struct AITimer {
    AITimer() : fStartTime(-FLT_MAX),fTargetTime(-FLT_MAX) {}
    void Start(float duration) { fStartTime=AITimer_fTimer; fTargetTime=duration; }
    float fStartTime,fTargetTime;
};
namespace CombatMathUtilities { class GenericShape { public: unsigned char pBuffer[160]; }; }
class CombatAreaShape {
public:
    CombatAreaShape(CombatController*,TESForm*,const CombatMathUtilities::GenericShape&);
    virtual ~CombatAreaShape();
    uint64_t referenceState;
    CombatController* controller;
    TESForm* owner;
    AITimer UpdateTimer;
    int priority;
    bool enabled,active;
    CombatMathUtilities::GenericShape Shape;
    TESForm* space;
};
class CombatAreaReference : public CombatAreaShape {
public:
    CombatAreaReference(CombatController*,TESForm*,const CombatMathUtilities::GenericShape&);
    virtual ~CombatAreaReference();
    BSPointerHandle<TESObjectREFR> hRef;
    AITimer UpdateRefTimer;
};
inline TESForm* ReferenceSpace(TESForm* form) {
    return form && form->AsReference() ? reinterpret_cast<TESObjectREFR*>(form)->GetSpace() : form;
}
// src: PC_PDB_2019 0x140ffbcf0
CombatAreaReference::CombatAreaReference(CombatController* apCombatController,TESForm* apForm,const CombatMathUtilities::GenericShape& arShape)
    : CombatAreaShape(apCombatController,ReferenceSpace(apForm),arShape)
{
    hRef = apForm ? BSPointerHandle<TESObjectREFR>(apForm->AsReference()) : BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle_21_5_hNull);
    UpdateTimer.Start(0.25f);
}
}   // namespace ns_CombatAreaReference_ctor

// @f4 0x140ffca60  game/ai/combat/CombatArea.cpp:521
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_CombatAreaHoldPosition_ctor_CombatController {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

struct BlackboardReadGuard {
  BSReadWriteLock *lock;
  explicit BlackboardReadGuard(BSReadWriteLock *p) : lock(p) { lock->LockForRead(); }
  ~BlackboardReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};

class CombatBlackboard {
public:
  unsigned char Map[0x30];
  CombatBehaviorStack Stack;
  BSReadWriteLock Lock;
};

class CombatCluster;
class CombatGroupDetectionListener;

class CombatGroup {
public:
  unsigned uiGroupID, uiGroupNum;
  BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
  BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
  NiPointer<CombatGroupDetectionListener> spDetectionListener;
  BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;
  AITimer CombatStrengthTimer, UpdateTimer, CombatMusicUpdateTimer, StealthPointUpdateTimer;
  CombatBlackboard *pCombatBlackboard;
};

class CombatEventSource {
  unsigned char Map[0x30];
  BSSpinLock Lock;
  unsigned uiRegisteredEvents, uiModifiedCount;
};

class CombatController : public CombatEventSource {
public:
  CombatGroup *pCombatGroup;
};
namespace CombatMathUtilities {
class GenericShape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
  char shapeData[156];
  GenericShape() : ucType(255) {}
};
} // namespace CombatMathUtilities
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
extern unsigned BSUntypedPointerHandle_21_5_hNull, hPlayer_2;
extern float AITimer_fTimer;
class CombatObjectBase : public NiRefObject {
public:
  virtual ~CombatObjectBase();
};

class CombatObject : public CombatObjectBase {};

class CombatArea : public CombatObject {
public:
  virtual ~CombatArea();

  CombatController *pCombatController;
  TESForm *pOwner;
  AITimer UpdateTimer;
  unsigned ePriority;
  bool bEnabled, bActive;
};

class CombatAreaShape : public CombatArea {
public:
  virtual ~CombatAreaShape();
  CombatMathUtilities::GenericShape Shape;
  TESForm *pSpace;
  CombatAreaShape(CombatController *, TESForm *, const CombatMathUtilities::GenericShape &);
};

class CombatAreaReference : public CombatAreaShape {
public:
  RefHandle hRef;
  AITimer UpdateRefTimer;
  virtual ~CombatAreaReference();
  __forceinline CombatAreaReference(CombatController *controller)
      : CombatAreaShape(controller, 0, CombatMathUtilities::GenericShape()), hRef() {
    UpdateRefTimer.fStartTime = -FLT_MAX;
    UpdateRefTimer.fTargetTime = -FLT_MAX;
    hRef.iBits = BSUntypedPointerHandle_21_5_hNull;
    const float now = AITimer_fTimer;
    float &startTime = UpdateTimer.fStartTime;
    UpdateTimer.fTargetTime = 0.25f;
    startTime = now;
  }
};

class CombatAreaHoldPosition : public CombatAreaReference {
public:
  class Area {
  public:
    CombatMathUtilities::GenericShape Shape;
    TESForm *pSpace;
    RefHandle hRef;
    Area(const CombatMathUtilities::GenericShape &shape, TESForm *space, RefHandle ref)
        : Shape(shape), pSpace(space), hRef(ref) {}
    Area(const Area &);
  };
  enum HOLD_AREA { FirstArea, SecondArea, ThirdArea };
  struct HoldEntry {
    HOLD_AREA kind;
    Area area;
    HoldEntry(HOLD_AREA type, const CombatMathUtilities::GenericShape &shape, TESForm *space, RefHandle ref)
        : kind(type), area(shape, space, ref) {}
    HoldEntry(HOLD_AREA type, const Area &source) : kind(type), area(source) {}
  };
  typedef BSTArray<HoldEntry, BSTArrayHeapAllocator> AreaArray;
  static __forceinline HoldEntry &Back(AreaArray &array) {
    return static_cast<HoldEntry *>(array.data)[array.size - 1];
  }
  static __forceinline unsigned Append(AreaArray &array, const HoldEntry &copy) {
    const HOLD_AREA kind = copy.kind;
    unsigned index = array.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array),
                                            array.capacity, sizeof(HoldEntry));
    HoldEntry *dest = static_cast<HoldEntry *>(array.data) + index;
    new (dest) HoldEntry(kind, copy.area);
    return index;
  }
  AreaArray HoldAreaArray;
  AITimer InvalidateAreaTimer;
  int iActiveAreaIndex;

protected:
  void SetActiveArea(int);
  long EligibleIndex(int kind, unsigned index);

public:
  virtual ~CombatAreaHoldPosition();
  CombatAreaHoldPosition(CombatController *, Area *const);
};

extern char CombatAreaInvalidatedAreaSetKey;
extern unsigned CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID, CombatEventT_CombatActorKilledEvent_uiEventID, CombatEventT_CombatGroupMergedEvent_uiEventID;
// The lookup passes the key by address and forwards the returned set directly to the membership test.
extern void *CombatBlackboard_Get_TESObjectREFR(const CombatBlackboard *board, void *key);
extern bool BSTSetBase_GetIsElement_TESObjectREFR(void *set, const RefHandle &handle);

class CombatDelegateBase {
public:
  CombatPtr pObjectPtr;
  void (*pFunction)();
};

extern void CombatPtr_ctor(CombatDelegateBase *, CombatAreaHoldPosition *);
// Only the event callback addresses are stored here.
extern void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatHoldPositionAreaInvalidatedEvent(), CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatActorKilledEvent(), CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatGroupMergedEvent();
extern void CombatEventSource_Register(CombatEventSource *, unsigned, const CombatDelegateBase &);

__forceinline long CombatAreaHoldPosition::EligibleIndex(int kind, unsigned index) {
  if (kind == ThirdArea) {
    HoldEntry &last = Back(HoldAreaArray);
    CombatBlackboard *board = pCombatController->pCombatGroup->pCombatBlackboard;
    bool excluded;
    {
      BlackboardReadGuard guard(&board->Lock);
      void *set = CombatBlackboard_Get_TESObjectREFR(board, &CombatAreaInvalidatedAreaSetKey);
      excluded = set && BSTSetBase_GetIsElement_TESObjectREFR(set, last.area.hRef);
    }
    if (excluded)
      return -1;
  }
  return index;
}

// src: PC_PDB_2019 0x140ffca60
CombatAreaHoldPosition::CombatAreaHoldPosition(CombatController *apCombatController,
                                               Area *const arHoldAreaArray)
    : CombatAreaReference(apCombatController) {
  InvalidateAreaTimer.fStartTime = -FLT_MAX;
  InvalidateAreaTimer.fTargetTime = -FLT_MAX;
  iActiveAreaIndex = -1;
  long active = -1;
  for (int kind = 0; kind < 3; ++kind) {
    const Area &area = arHoldAreaArray[kind];
    if (!area.pSpace)
      continue;
    const unsigned index =
        Append(HoldAreaArray, HoldEntry(static_cast<HOLD_AREA>(kind), area.Shape, area.pSpace, area.hRef));
    const long eligible = EligibleIndex(kind, index);
    active = active > eligible ? active : eligible;
  }
  ePriority = arHoldAreaArray[0].hRef.iBits == hPlayer_2 ? 5 : 3;
  SetActiveArea(static_cast<int>(active));
  {
    CombatDelegateBase delegate;
    CombatPtr_ctor(&delegate, this);
    delegate.pFunction = CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatHoldPositionAreaInvalidatedEvent;
    CombatEventSource_Register(pCombatController, CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID, delegate);
    CombatPtr_ctor(&delegate, this);
    delegate.pFunction = CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatActorKilledEvent;
    CombatEventSource_Register(pCombatController, CombatEventT_CombatActorKilledEvent_uiEventID, delegate);
    CombatPtr_ctor(&delegate, this);
    delegate.pFunction = CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatGroupMergedEvent;
    CombatEventSource_Register(pCombatController, CombatEventT_CombatGroupMergedEvent_uiEventID, delegate);
  }
}
}   // namespace ns_CombatAreaHoldPosition_ctor_CombatController
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140ffceb0  game/ai/combat/CombatArea.cpp:556
namespace ns_CombatAreaHoldPosition_Update {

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
    // Q14: the copy constructor is written out; with the implicit one the chosen handle is copied through eax
    // instead of ecx.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};


// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    // Takes over the reference the pointer already holds.
    explicit BSScopedHandleRef(T* apObject) { this->m_pObject = apObject; }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    // Q14: only the lookup is written here; with pObject also set in both branches the proxy's second member
    // is stored and the function is 12 bytes longer.
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle)
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
    }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: PC_PDB_2019 0x14089e260
    bool IsFleeing() const;

    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t Map_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t Map_pTable;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t pCombatGroup;                     // 40
    uint64_t pCombatState;                     // 48
    uint64_t pCombatInventory;                     // 50
    uint64_t pCombatBlackboard;                     // 58
    uint64_t pBehaviorController;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t hTarget_iBits;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t pCurrentCombatStyle;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t AimControllerArray_pBuffer;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t pActiveAimController;                     // b0
    uint64_t pCurrentAimController;                     // b8
    uint64_t ViewControllerArray_pBuffer;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t pActiveViewController;                     // d8
    uint64_t CombatAreaArray_pBuffer;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t pActiveCombatArea;                     // f8
    uint64_t TargetSelectorArray_pBuffer;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t spDefaultTargetSelector_m_pObject;                    // 118
    uint64_t pActiveTargetSelector;                    // 120
    uint64_t CombatObjectArray_pBuffer;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t BehaviorTreeMap_pTerminator;                    // 158
    uint64_t unk160;                    // 160
    uint64_t BehaviorTreeMap_pTable;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: reasoned name (the current time of the AI clock)
extern float AITimer_fTimer;

// src: PC_PDB_2019 (AITimer)
// src: reasoned layout (the time it was started at 0, how long it runs at 4)
class AITimer
{
public:
    // src: reasoned name (starts the timer now for the given time)
    void Start(float afTime)
    {
        fStart = AITimer_fTimer;
        fTarget = afTime;
    }

    float fStart;                       // 00
    float fTarget;                      // 04
};

// src: PC_PDB_2019 (CombatArea)
// src: reasoned layout (its combat controller at 10)
class CombatArea
{
public:
    virtual ~CombatArea();

    uint64_t unk08;                     // 08
    CombatController* pCombatController;    // 10
    uint64_t pOwner;                     // 18
};

// src: PC_PDB_2019 (CombatAreaReference: its CombatArea base is at 0)
// src: reasoned layout (an update timer at 20, a state at 28, an active flag at 2c)
class CombatAreaReference : public CombatArea
{
public:
    // src: PC_PDB_2019 0x140ffbdf0
    virtual void Update();

    AITimer UpdateTimer;                // 20
    int iState;                         // 28
    bool bActive;                       // 2c
};

// src: PC_PDB_2019 (CombatAreaHoldPosition: its CombatAreaReference base is at 0)
class CombatAreaHoldPosition : public CombatAreaReference
{
public:
    virtual void Update();

protected:
    // src: PC_PDB_2019 0x140ffd4e0
    bool CheckActiveAreaValid();
    // src: PC_PDB_2019 0x140ffd850
    void InvalidateActiveArea();
};

// src: reasoned name (how long until the next update of the area)
extern float fCombatAreaHoldPositionUpdateTime_uValue_str;

// src: PC_PDB_2019 0x140ffceb0
void CombatAreaHoldPosition::Update()
{
    CombatAreaReference::Update();
    // Only areas in the first states keep checking their hold area.
    if (iState < 5) {
        // Look up the attacker of the combat controller this area belongs to and hold it for the update.
        // Q14: the holder takes the pointer straight from the temporary proxy; with the proxy in a named local
        // the saved registers for this and the attacker are exchanged.
        BSScopedHandleRef<Actor> spattacker(pCombatController->GetAttacker().spObject.m_pObject);
        // A fleeing attacker gives up the hold area; otherwise drop areas until the active one is valid.
        if (pCombatController->IsFleeing())
            bActive = false;
        else {
            while (bActive && !CheckActiveAreaValid())
                InvalidateActiveArea();
        }
    }
    // Restart the update timer.
    UpdateTimer.Start(fCombatAreaHoldPositionUpdateTime_uValue_str);
}
}   // namespace ns_CombatAreaHoldPosition_Update

// @f4 0x140ffd4e0  game/ai/combat/CombatArea.cpp:592
namespace ns_CombatAreaHoldPosition_CheckActiveAreaValid {

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class TESForm
{
public:
	virtual ~TESForm();
	uint8_t pad08[0x18];
};

class TESWorldSpace;

// A position and the worldspace it is in (returned by value).
class BGSWorldLocation
{
public:
	NiPoint3 Location;          // 00
	TESWorldSpace* pWorldSpace; // 10
};

class TESObjectREFR : public TESForm
{
public:
	BGSWorldLocation GetWorldLocation() const;
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
};


template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	// Inline in the engine header; the game keeps one out-of-line copy of it (0x140023870).
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
	CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
		: pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

	T* pObject;                 // 00
	BSPointerHandle<T> hObject; // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
	CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
	{
		if (arProxy.hObject)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
			pObject = spObject;
		}
		else
			pObject = arProxy.pObject;
	}

	NiPointer<T> spObject;      // 00
	T* pObject;                 // 08
};

// A time stamp of the AI clock; FLT_MAX below zero when not set.
class AITimeStamp
{
public:
	bool IsSet() const { return fTime > -FLT_MAX; }  // name guessed

	float fTime;  // 00
};

extern float AITimer_fTimer;  // the current AI time

// A start time and a duration.
class AITimer
{
public:
	float GetElapsedTime() const { return AITimer_fTimer - fStartTime; }
	bool IsStarted() const { return fDuration > -FLT_MAX; }
	bool IsExpired() const { return GetElapsedTime() >= fDuration; }
	void Start(float afDuration)
	{
		fStartTime = AITimer_fTimer;
		fDuration = afDuration;
	}
	void Reset()
	{
		fStartTime = -FLT_MAX;
		fDuration = -FLT_MAX;
	}

	float fStartTime;  // 00
	float fDuration;   // 04
};

class CombatState
{
public:
	float GetUnreachableTargetDistance(Actor* apTarget) const;
	AITimeStamp GetUnknownTimeStamp() const { return UnknownTimeStamp; }  // name guessed

	uint8_t pad00[0x27];
	bool bUnknown27;               // 27 name guessed
	uint8_t pad28[0x5c - 0x28];
	AITimeStamp UnknownTimeStamp;  // 5C name guessed
};

class CombatInventory
{
public:
	uint8_t pad00[0x1cc];
	float fUnknown1CC;  // 1CC name guessed (a range)
};

class CombatController
{
public:
	CombatHandlePtrProxy<Actor> GetAttacker() const
	{
		return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker);
	}

	CombatHandlePtrProxy<Actor> GetTarget() const
	{
		return CombatHandlePtrProxy<Actor>(pCachedTarget, hTarget);
	}

	CombatState* GetCombatState() const { return pCombatState; }

	uint8_t pad00[0x48];
	CombatState* pCombatState;          // 48
	CombatInventory* pCombatInventory;  // 50
	uint8_t pad58[0x68 - 0x58];
	BSPointerHandle<Actor> hAttacker;   // 68
	BSPointerHandle<Actor> hTarget;     // 6C
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;             // 178
	Actor* pCachedTarget;               // 180
};

// CombatUtilities::CalculateAttackRange (its decorated name is not in the symbol map)
float CombatUtilities_CalculateAttackRange(const Actor* apActor, const Actor* apTarget);

extern const float fCombatRangedDistance_uValue_str;  // fCombatRangedDistance
extern const float fCombatAreaHoldPositionAttackRangeBufferDistance_uValue_str;  // fCombatAreaHoldPositionAttackRangeBufferDistance
extern const float fCombatAreaHoldPreferredPositionInvalidateBufferTime_uValue_str;  // fCombatAreaHoldPreferredPositionInvalidateBufferTime

class CombatAreaHoldPosition
{
public:
	enum HOLD_AREA
	{
		kHoldArea1 = 1,  // name guessed
		kHoldArea2 = 2   // name guessed
	};

	struct Area
	{
		HOLD_AREA eArea;           // 00
		uint8_t pad04[0xb8 - 4];
	};

	virtual ~CombatAreaHoldPosition();
	virtual void DeleteThis();
	virtual void GetObjectType();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void Virtual05();
	virtual bool IsLocationInArea(const BGSWorldLocation& arLocation, float afBuffer);  // name guessed

protected:
	bool CheckActiveAreaValid();
	float CalculateInvalidateAreaTime();

public:

	uint64_t uiUnknown08;
	CombatController* pCombatController;  // 10
	uint8_t pad18[0xe8 - 0x18];
	Area* pAreas;                         // E8
	uint8_t padF0[0x100 - 0xf0];
	AITimer InvalidateTimer;              // 100 name guessed
	uint32_t iActiveArea;                 // 108
};

// src: PC_PDB_2019 0x140ffd4e0
bool CombatAreaHoldPosition::CheckActiveAreaValid()
{
	bool bValid = true;
	CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
	CombatHandlePtr<Actor> sptarget(pCombatController->GetTarget());
	if (pAreas[iActiveArea].eArea != kHoldArea2 && pCombatController->pCombatInventory->fUnknown1CC < fCombatRangedDistance_uValue_str
		&& (!IsLocationInArea(sptarget.pObject->GetWorldLocation(), 0.0f)
			|| pCombatController->GetCombatState()->GetUnreachableTargetDistance(0) > 0.0f)
		&& CombatUtilities_CalculateAttackRange(sptarget.pObject, 0) > fCombatAreaHoldPositionAttackRangeBufferDistance_uValue_str + pCombatController->pCombatInventory->fUnknown1CC)
	{
		bValid = false;
	}
	else if (pAreas[iActiveArea].eArea == kHoldArea2)
	{
		if (pCombatController->pCombatState->GetUnknownTimeStamp().IsSet() || pCombatController->pCombatState->bUnknown27)
			bValid = false;
	}
	else if (pAreas[iActiveArea].eArea == kHoldArea1)
	{
		float fTime = CalculateInvalidateAreaTime();
		if (fTime >= 0.0f)
		{
			if (!InvalidateTimer.IsStarted())
			{
				InvalidateTimer.Start(fTime);
			}
			else
			{
				if (!(fTime >= InvalidateTimer.fDuration))
				{
					float fMinimum = InvalidateTimer.GetElapsedTime() + fCombatAreaHoldPreferredPositionInvalidateBufferTime_uValue_str;
					fTime = fTime > fMinimum ? fTime : fMinimum;
					fTime = fTime >= InvalidateTimer.fDuration ? InvalidateTimer.fDuration : fTime;
				}
				InvalidateTimer.fDuration = fTime;
				bValid = !InvalidateTimer.IsExpired();
			}
		}
		else if (!(-FLT_MAX >= InvalidateTimer.fDuration))
		{
			InvalidateTimer.Reset();
		}
	}
	return bValid;
}
}   // namespace ns_CombatAreaHoldPosition_CheckActiveAreaValid

// @f4 0x140ffd850  game/ai/combat/CombatArea.cpp:664
namespace ns_CombatAreaHoldPosition_InvalidateActiveArea {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
struct ReferenceHandle {
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> handle;
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *actor, const ActorHandle &ref) : direct(actor) {
    handle.iBits = (actor ? BSUntypedPointerHandle_21_5_hNull : ref).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held;
    } else
      actor = source.direct;
  }
};
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);
inline size_t Hash(const unsigned &key) {
  unsigned hash;
  BSCRC32_GenerateCRC_2(hash, key, 0);
  return hash;
}
struct HandleEntry {
  ReferenceHandle key;
  HandleEntry *next;
};
struct HandleStorage {
  typedef HandleEntry Entry;
  void Add(const ReferenceHandle &);
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};
struct HandleSet : HandlePolicy, HandleStorage {
  __forceinline void Insert(const ReferenceHandle &k) { Add(k); }
};
// Rehash receives the storage base immediately after the policy.
extern void BSTScatterTableBase_Rehash_PipboyMapData(HandleStorage *self);

static __forceinline bool InsertHandle(HandleStorage &table, HandleEntry *cells, size_t hash,
                                       const ReferenceHandle &key) {
  if (!cells)
    return false;
  HandleEntry *home = cells + (hash & (table.capacity - 1));
  if (!home->next) {
    HandleEntry *next = table.sentinel;
    new (&home->key) ReferenceHandle(key);
    home->next = next;
    --table.freeCount;
    return true;
  }
  HandleEntry *p = home;
  do {
    if (p->key.handle == key.handle)
      return true;
    p = p->next;
  } while (p != table.sentinel);
  const unsigned mask = table.capacity - 1;
  HandleEntry *slot = 0;
  unsigned freeEntries = table.freeCount;
  if (!freeEntries)
    return false;
  do {
    table.lastFree = (table.lastFree - 1) & mask;
    HandleEntry *entry = cells + table.lastFree;
    if (!entry->next)
      slot = entry;
  } while (!slot);
  table.freeCount = freeEntries - 1;
  HandleEntry *prev = cells + (Hash(home->key.handle.iBits) & (table.capacity - 1));
  if (home == prev) {
    HandleEntry *next = home->next;
    new (&slot->key) ReferenceHandle(key);
    slot->next = next;
    home->next = slot;
  } else {
    while (prev->next != home)
      prev = prev->next;
    memcpy_s(slot, sizeof(HandleEntry), home, sizeof(HandleEntry));
    prev->next = slot;
    HandleEntry *next = table.sentinel;
    new (&home->key) ReferenceHandle(key);
    home->next = next;
  }
  return true;
}

__forceinline void HandleStorage::Add(const ReferenceHandle &key) {
  size_t hash = Hash(key.handle.iBits);
  while (!InsertHandle(*this, entries, hash, key))
    BSTScatterTableBase_Rehash_PipboyMapData(this);
}
struct ScopedRelease {
  BSSpinLock *lock;
  explicit ScopedRelease(BSSpinLock &held)
      : lock(held.owningThread == GetCurrentThreadId() ? &held : 0) {
    if (lock)
      lock->Unlock();
  }
  ~ScopedRelease() {
    if (lock)
      lock->Lock();
  }
};
struct ScopedWrite {
  BSReadWriteLock *lock;
  explicit ScopedWrite(BSReadWriteLock &rw) : lock(&rw) { lock->LockForWrite(); }
  ~ScopedWrite() {
    if (lock)
      lock->UnlockWrite();
  }
};
class CombatBlackboard {
public:
  char MapAndStack[64];
  BSReadWriteLock Lock;
};
class CombatGroup {
public:
  char groupState[120];
  CombatBlackboard *pCombatBlackboard;
};
class CombatHoldPositionAreaInvalidatedEvent;
class CombatController {
public:
  template <class Event> void NotifyGroupMembers(const Event &, Actor *);
  char eventSource[48];
  BSSpinLock Lock;
  char eventState[8];
  CombatGroup *pCombatGroup;
  char controllers[32];
  ActorHandle hAttacker;
  char combatState[268];
  Actor *spCachedAttacker;
};
class CombatHoldPositionAreaInvalidatedEvent {
public:
  CombatHoldPositionAreaInvalidatedEvent(Actor *actor, const ReferenceHandle &ref, unsigned area)
      : attacker(actor), hRef(ref), type(area) {}
  Actor *attacker;
  ReferenceHandle hRef;
  unsigned type;
};
class CombatAreaHoldPosition {
public:
  struct Area {
    char Shape[160];
    void *pSpace;
    ReferenceHandle hRef;
  };
  struct HoldArea {
    unsigned type;
    Area area;
  };
  char baseState[16];
  CombatController *pCombatController;
  char shapeAndRef[208];
  BSTArray<HoldArea, BSTArrayHeapAllocator> HoldAreaArray;
  AITimer InvalidateAreaTimer;
  int iActiveAreaIndex;

protected:
  const HoldArea &ActiveArea() const {
    return static_cast<HoldArea *>(HoldAreaArray.data)[static_cast<unsigned>(iActiveAreaIndex)];
  }
  void SetActiveArea(int);
  void InvalidateActiveArea();
};
extern void CombatGroup_NotifyMembers_CombatHoldPositionAreaInvalidatedEvent(const CombatGroup *, const CombatHoldPositionAreaInvalidatedEvent &, Actor *);
extern CombatBlackboardKey<HandleSet> CombatAreaInvalidatedAreaSetKey;
// The blackboard takes the address of its set key and returns the handle set by reference.
extern HandleSet &CombatBlackboard_GetData_TESObjectREFR(CombatBlackboard *, const CombatBlackboardKey<HandleSet> &);

template <class Event>
inline void CombatController::NotifyGroupMembers(const Event &event, Actor *ignore) {
  ScopedRelease release(Lock);
  CombatGroup_NotifyMembers_CombatHoldPositionAreaInvalidatedEvent(this->pCombatGroup, event, ignore);
}
// src: PC_PDB_2019 0x140ffd850
void CombatAreaHoldPosition::InvalidateActiveArea() {
  ReferenceHandle hinvalidateAreaRef(ActiveArea().area.hRef);
  const unsigned type = ActiveArea().type;
  SetActiveArea(iActiveAreaIndex - 1);
  if (!type)
    return;

  ActorHandle hAttacker(pCombatController->hAttacker);
  ActorRef spattacker(ActorSource(pCombatController->spCachedAttacker, hAttacker));
  CombatHoldPositionAreaInvalidatedEvent event(spattacker.actor, hinvalidateAreaRef, type);
  pCombatController->NotifyGroupMembers(event, spattacker.actor);
  if (type == 2) {
    CombatBlackboard *blackboard = pCombatController->pCombatGroup->pCombatBlackboard;
    ScopedWrite guard(blackboard->Lock);
    CombatBlackboard_GetData_TESObjectREFR(blackboard, CombatAreaInvalidatedAreaSetKey).Insert(hinvalidateAreaRef);
  }
}
}   // namespace ns_CombatAreaHoldPosition_InvalidateActiveArea

// @f4 0x140ffdb30  game/ai/combat/CombatArea.cpp:639
namespace ns_CombatAreaHoldPosition_CalculateInvalidateAreaTime {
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
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  char refState[0xa0];
  NiPoint3 position;
  float GetHealthPercentage() const;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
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
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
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
class AITimeStamp {
public:
  float fTimeStamp;
  AITimeStamp(const AITimeStamp &other) { *this = other; }
  float GetTime() const { return fTimeStamp; }
  bool operator>=(const AITimeStamp &r) const {
    return GetTime() >= r.GetTime();
  }
};
struct CombatState {
  char base[0x28];
  bool bTargetObstructed;
  char stateData[0x1f];
  AITimeStamp fTargetLastSeenTimeStamp;
  AITimeStamp GetTargetLastSeenTime() const { return fTargetLastSeenTimeStamp; }
};
struct CombatInventory {
  char state[0x1b0];
  float fMaxRange;
  char ranges[40];
  float fDetectionRange;
};
class Actor;
class CombatGroup {
public:
  bool GetTargetKnown(Actor *) const;
  bool GetTargetHostile(Actor *) const;
  float GetTargetLastSuspectedTime(Actor *) const;
};
class CombatBehaviorController;
class CombatController {
public:
  bool IsSearching() const;
  char behaviorState[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  class CombatBlackboard *pCombatBlackboard;
  CombatBehaviorController* behavior;
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatUtilities {
public:
  static float CalculateAccurateAttackRange(Actor &, TESObjectREFR *);
};
class CombatAIFormulas {
public:
  static float Interpolate(float, float, float);
};
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &) const;
};
extern const CombatBlackboardKey<AITimeStamp> FindAttackLocationFailedTimeStampKey;
extern const float fCombatAreaHoldPreferredPositionInvalidateHealthPercent_uValue_str, fCombatAreaHoldPreferredPositionInvalidateHealthPercentTime_uValue_str, fCombatAreaHoldPreferredPositionInvalidateUnobstructedTime_uValue_str, fCombatAreaHoldPreferredPositionInvalidateSuspectedThreshold_uValue_str,
    fCombatAreaHoldPreferredPositionInvalidateSuspectedTime_uValue_str, fCombatAreaHoldPreferredPositionInvalidateAttackRangeMin_uValue_str, fCombatAreaHoldPreferredPositionInvalidateAttackRangeMax_uValue_str, fCombatAreaHoldPreferredPositionInvalidateTime_uValue_str;
class CombatAreaHoldPosition {
public:
  virtual void Slot0();
  virtual void DeleteThis();
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void CheckStraightLine();
  virtual void GetWorldLocation();
  virtual void SetupPathingRequest();
  virtual float CalculateDistance(const NiPoint3 &) const;
  void *owner;
  CombatController *pCombatController;
  CombatController *GetController() const { return pCombatController; }
  CombatGroup *GetGroup() const { return GetController()->pCombatGroup; }
  CombatState *GetState() const { return GetController()->pCombatState; }
  CombatBlackboard *GetBlackboard() const {
    return GetController()->pCombatBlackboard;
  }
  CombatInventory *GetInventory() const {
    return GetController()->pCombatInventory;
  }
  bool IsLastSeenSince(const AITimeStamp &stamp) const {
    return GetState()->GetTargetLastSeenTime() >= stamp;
  }

protected:
  float CalculateInvalidateAreaTime();
};
// src: PC_PDB_2019 0x140ffdb30
float CombatAreaHoldPosition::CalculateInvalidateAreaTime() {
  float result = -FLT_MAX;
  CombatController *controller = GetController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));
  Actor *attacker = spattacker.actor;
  controller = GetController();
  ActorRef sptarget(ActorSource(controller->spCachedTarget,
                                ActorHandle(controller->hTarget)));
  Actor *target = sptarget.actor;
  if (GetGroup()->GetTargetHostile(target)) {
    float distance = CalculateDistance(target->position);
    float range =
        CombatUtilities::CalculateAccurateAttackRange(*attacker, target);
    CombatInventory *combat = GetInventory();
    float detectionRange = combat->fDetectionRange;
    float maxRange = combat->fMaxRange;
    float threshold = maxRange;
    if (maxRange >= detectionRange)
      threshold = detectionRange;
    if (!(range >= threshold))
      threshold = range;

    if (distance > threshold || GetController()->IsSearching() ||
        !GetGroup()->GetTargetKnown(target) ||
        !IsLastSeenSince(GetBlackboard()->GetValue(FindAttackLocationFailedTimeStampKey))) {
      float lastSuspectedTime = GetGroup()->GetTargetLastSuspectedTime(target);
      float healthThreshold = fCombatAreaHoldPreferredPositionInvalidateHealthPercent_uValue_str;
      float health = attacker->GetHealthPercentage();
      float suspectedTimeLimit = fCombatAreaHoldPreferredPositionInvalidateSuspectedThreshold_uValue_str;
      if (!(health >= healthThreshold))
        result = fCombatAreaHoldPreferredPositionInvalidateHealthPercentTime_uValue_str;
      else if (!GetState()->bTargetObstructed)
        result = fCombatAreaHoldPreferredPositionInvalidateUnobstructedTime_uValue_str;
      else if (!(lastSuspectedTime >= suspectedTimeLimit))
        result = fCombatAreaHoldPreferredPositionInvalidateSuspectedTime_uValue_str;
      else
        result = fCombatAreaHoldPreferredPositionInvalidateTime_uValue_str;
      float interpolatedLimit =
          distance > range && !(lastSuspectedTime >= suspectedTimeLimit)
              ? CombatAIFormulas::Interpolate(range / distance, fCombatAreaHoldPreferredPositionInvalidateAttackRangeMin_uValue_str,
                                              fCombatAreaHoldPreferredPositionInvalidateAttackRangeMax_uValue_str)
              : FLT_MAX;
      if (result >= interpolatedLimit)
        result = interpolatedLimit;
    }
  }
  return result;
}
}   // namespace ns_CombatAreaHoldPosition_CalculateInvalidateAreaTime

// @f4 0x140ffe210  game/ai/combat/CombatBlackboard.inl:403
namespace ns_CombatArea_lambda_7ac1b119_operator_call {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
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

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor), 0x14000ac90 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x14000ab60 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// The save-game writer.  src: f4decomp_symbols.json (BGSSaveGameBuffer::SaveFormID)
class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);

    // Saves the form ID of the handle's object.  src: f4decomp_symbols.json (BGSSaveGameBuffer::SaveFormID<T,H>)
    template <class T, class H>
    void SaveFormID(BSPointerHandle<T, H> ahHandle, unsigned int auiFlags)
    {
        NiPointer<T> spObject;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        SaveFormID(spObject, auiFlags);
    }
};

namespace CombatBlackboardUtilities {

// Saves one blackboard value.  src: f4decomp_symbols.json (CombatBlackboardUtilities::SaveObject<T>)
template <class T>
void SaveObject(BGSSaveGameBuffer* apSaveGameBuffer, T& arObject)
{
    apSaveGameBuffer->SaveFormID(arObject, 0);
}

}

// The captures of the lambda: the save-game buffer, by reference.
struct Unknown_Lambda {
    // Saves one reference.
    BSContainer::ForEachResult CombatArea_lambda_7ac1b119_operator_call(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& data) const;

    BGSSaveGameBuffer*& rpBuffer;
};

// src: PC_PDB_2019 0x140ffe210 (a lambda's operator())
BSContainer::ForEachResult Unknown_Lambda::CombatArea_lambda_7ac1b119_operator_call(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& data) const
{
    CombatBlackboardUtilities::SaveObject(rpBuffer, data);
    return BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace ns_CombatArea_lambda_7ac1b119_operator_call

// @f4 0x140ffe890  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_7ac1b119 {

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
    BSPointerHandle() {}
    // Q14: a written copy constructor; with the implicit one the handle is not stored to its own stack copy and the
    // function comes out shorter.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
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
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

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

// src: reasoned name (looks a reference up by a copy of its handle; the pointer comes back holding one reference)
// Q14: the handle is taken by value; taken by reference, the second copy of the handle is not made and the pointer
// slot is zeroed later.
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    // src: PC_PDB_2019 0x140d09aa0
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
};

// src: PC_PDB_2019 (<lambda_7ac1b1199dc419738dd9bbac4837f23e>, a lambda of Game/AI/Combat/CombatArea.cpp)
// src: reasoned name (the closure type: it saves the form ID of the reference behind each handle into the save
// buffer it captured by reference)
struct lambda_7ac1b1199dc419738dd9bbac4837f23e
{
    BGSSaveGameBuffer*& rpBuffer;

    void operator()(BSPointerHandle<TESObjectREFR> ahRef) const
    {
        // Q14: the save buffer is read into a local before the lookup; read at the call, it is loaded after the
        // lookup and the function comes out shorter.
        BGSSaveGameBuffer* pBuffer = rpBuffer;
        // Look the reference up; the holder drops the reference after its form ID is saved.
        // Q14: the looked-up pointer is copied into a second holder that owns the release; one holder handed
        // straight to the lookup is read back from the stack after the save.
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(ahRef));
        pBuffer->SaveFormID(spref, 0);
    }
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key,Value,BSTSetKeyValuePolicy>: the key at 0, the chain link at 08)
// src: modding-community layout (a slot is free while its chain link is empty)
template <class Key, class Value, class KeyValuePolicy>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    BSTScatterTableEntry* pNext;    // 08
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key,Value,KeyValuePolicy,HashPolicy,Allocator,8>)
template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, KeyValuePolicy> EntryType;
};

// src: PC_PDB_2019 (BSTScatterTableBase<Traits>; 0x28 bytes, the entries at 20)
// src: modding-community layout (the BSTScatterTableKernel members)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType EntryType;

    // src: reasoned name (walks the used slots; it stops at the end of the slot array)
    struct const_iterator
    {
        const_iterator(EntryType* apEntry, EntryType* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

        const EntryType& operator*() const { return *pEntry; }
        const_iterator& operator++()
        {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

        EntryType* pEntry;
        EntryType* pEnd;
    };

    // src: reasoned name (the first used slot, or no slot when the table has no slot array)
    const_iterator begin() const
    {
        const_iterator it(0, 0);
        if (pTable) {
            it.pEnd = pTable + uiCapacity;
            it.pEntry = pTable;
            // Q14: the search for the first used slot stops through a found flag; the plain
            // 'while (entry < end && entry is free) ++entry;' is compiled with its test moved to the bottom.
            bool bFound = false;
            while (!bFound && it.pEntry < it.pEnd) {
                if (it.pEntry->pNext)
                    bFound = true;
                else
                    ++it.pEntry;
            }
        }
        return it;
    }

    // src: reasoned name (one past the last slot, or no slot when the table has no slot array)
    const_iterator end() const
    {
        EntryType* pEnd = pTable ? pTable + uiCapacity : 0;
        return const_iterator(pEnd, pEnd);
    }

    template <class F>
    void ForEachImpl(const F& aFunctor) const;

    uint32_t uiPad00;           // 00
    uint32_t uiCapacity;        // 04  number of slots
    uint32_t uiFree;            // 08  number of free slots
    uint32_t uiLastFree;        // 0c
    void* pSentinel;            // 10
    void* pAllocatorPad;        // 18
    EntryType* pTable;          // 20
};

// src: PC_PDB_2019 (BSTSetTraits<Key,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator>)
template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
};

// src: PC_PDB_2019 (BSTSetBase<Traits>)
template <class Traits>
class BSTSetBase
{
public:
    // src: PC_PDB_2019 (BSTSetBase<...>::SetForEachConstShimFunctor<F>: hands the key of each slot to the functor)
    template <class F>
    struct SetForEachConstShimFunctor
    {
        const F& rFunctor;

        template <class Entry>
        void operator()(const Entry& arEntry) const { rFunctor(arEntry.key); }
    };
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableBase<BSTScatterTableTraits<RefHandle, RefHandle, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<RefHandle>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<RefHandle, RefHandle, BSTSetKeyValuePolicy> >, 8> > RefHandleTable;
typedef BSTSetBase<BSTSetTraits<RefHandle, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > RefHandleSet;

// src: PC_PDB_2019 0x140ffe890
// Calls the functor for every used slot of the table.
template <class Traits>
template <class F>
void BSTScatterTableBase<Traits>::ForEachImpl(const F& aFunctor) const
{
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        aFunctor(*it);
}

typedef RefHandleSet::SetForEachConstShimFunctor<lambda_7ac1b1199dc419738dd9bbac4837f23e> SaveRefShimFunctor;

template void RefHandleTable::ForEachImpl<SaveRefShimFunctor>(const SaveRefShimFunctor& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_7ac1b119

// @f4 0x140ffedb0  game/ai/combat/CombatEvent.inl:140
namespace ns_CombatEventSource_IsRegistered_CombatHoldPositionAreaInvalidatedEvent {
// CombatEventSource_IsRegistered_CombatHoldPositionAreaInvalidatedEvent: under the object's spin lock, looks up the entry for the key in CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID and, when there is
// one, returns what IsInArray_CombatDelegateBase says for its value and the argument; false otherwise. The shared BSSpinLock (scoped
// lock and unlock after CommonLibF4's BSAutoLock); BSTScatterTable after CommonLibF4; the object, the table and the
// value are private stand-ins.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // CalculateCRC32_32 (src: F4SE 0.6.23 GameUtilities.cpp)

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class Value;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint8_t unknown004[4];
        Value* value;
        Entry* next;
    };

    bool GetAt(const uint32_t& key, Value*& value)
    {
        uint32_t hash = HashKey(key);
        Entry* found = 0;
        if (entries)
        {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result)
            value = found->value;
        return result;
    }

    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    Entry* sentinel;
    uint8_t unknown018[8];
    Entry* entries;
};

class Argument;

extern uint32_t CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID;

bool IsInArray_CombatDelegateBase(Value* value, Argument* argument);

struct CombatEventSource
{
    bool CombatEventSource_IsRegistered_CombatHoldPositionAreaInvalidatedEvent(Argument* argument);

    uint8_t unknown000[8];
    ScatterTable table;
    BSSpinLock lock;
};

bool CombatEventSource::CombatEventSource_IsRegistered_CombatHoldPositionAreaInvalidatedEvent(Argument* arDelegate)
{
    AutoLock guard(lock);
    bool result = false;
    uint32_t key = CombatEventT_CombatHoldPositionAreaInvalidatedEvent_uiEventID;
    Value* value;
    if (table.GetAt(key, value))
        result = IsInArray_CombatDelegateBase(value, arDelegate);
    return result;
}
}   // namespace ns_CombatEventSource_IsRegistered_CombatHoldPositionAreaInvalidatedEvent
