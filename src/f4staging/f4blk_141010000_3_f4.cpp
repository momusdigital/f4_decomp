// src/f4staging/f4blk_141010000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x141013370
namespace f4m_141013370 {
// src: PC_PDB_2019 0x141013370

class HandleManager;
class CombatCoverLocation;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
    long uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject) {
            pObject->DecRefCount();
        }
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspPointer);
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    bool SetGraphVariable(const BSFixedString& arName, float afValue);
};

class TESForm
{
public:
    virtual ~TESForm();
    char pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad30[0x48 - 0x30];
    IAnimationGraphManagerHolder kGraphHolder;
};

class Actor : public TESObjectREFR
{
public:
    bool IsAnimationDriven() const;
};

struct bhkCollisionQueryResultHandle
{
    void* pQuery;
};

struct bhkCollisionQueryHit
{
    char pad00[0x20];
    float fHitFraction;
};

struct bhkCollisionQueryResult
{
    bhkCollisionQueryResult() : pHits(0), uiNumHits(0), uiFlags(7) {}
    unsigned int GetHitCount() const;
    bhkCollisionQueryHit* pHits;
    uint32_t uiNumHits;
    uint32_t uiFlags;
};

class bhkCollisionQueryRequest;

namespace bhkCollisionQuery
{
    enum ResultsState
    {
        RS_PENDING,
        RS_DONE,
        RS_FAILED
    };
    ResultsState GetResults(const bhkCollisionQueryResultHandle& arHandle, bhkCollisionQueryResult& arResult, bhkCollisionQueryRequest* apRequest);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[auiIndex]; }
    struct iterator
    {
        iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }
        T* pItem;
    };
    iterator begin()
    {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(Allocator::data);
    }
    iterator end()
    {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(Allocator::data) + size;
    }
    template <class F>
    void ForEach(F& arFunctor)
    {
        ForEachFrom(begin(), arFunctor);
    }
    template <class F>
    void ForEachFrom(iterator&& aFirst, F& arFunctor)
    {
        iterator itEnd = end();
        for (; aFirst != itEnd; ++aFirst) {
            arFunctor(*aFirst);
        }
    }
    void clear()
    {
        if (Allocator::data) {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

typedef BSTTuple<bhkCollisionQueryResultHandle, float> QueryEntry;

struct MatchHeight
{
    MatchHeight() {}
    bool operator()(const QueryEntry& arEntry, const float& arfHeight) const { return arEntry.second == arfHeight; }
};

struct MaxHeightFunctor
{
    void operator()(QueryEntry& arEntry)
    {
        float f = arEntry.second; rfMax = rfMax > f ? rfMax : f;
    }
    float& rfMax;
};

// Find<BSTTuple<bhkCollisionQueryResultHandle,float>,lambda,BSTArrayHeapAllocator,float>
__declspec(noalias) unsigned int FUN_141015300(const BSTArray<QueryEntry>& arArray, const float& arKey, unsigned int auiStart, const MatchHeight& arFunctor);

extern SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHeight;
extern SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryDistance;
extern SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryResultOffset;
extern "C" BSFixedString DAT_1458d5488;
extern "C" BSFixedString DAT_1458d5490;

class CombatPath
{
public:
    void Resume();
    void RemovePathController(class CombatPathController* apController);
    char pad00[0x10];
    BSPointerHandle<Actor> hActor;
};

class CombatPathController
{
public:
    virtual ~CombatPathController();
    virtual void Update(CombatPath* apPath);
    char pad08[0x10];
};

class CombatMantlePathController : public CombatPathController
{
public:
    virtual void Update(CombatPath* apPath);
    BSTArray<QueryEntry> CollisionQueryArray;
    NiPointer<CombatCoverLocation> spCoverLocation;
};

template <class T> struct CombatHandlePtr { NiPointer<T> sp; T* pPtr; };
void CombatMantlePathController::Update(CombatPath* apPath)
{
    CombatHandlePtr<Actor> spactor;
    BSPointerHandle<Actor> hActor(apPath->hActor);
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor.sp);
    spactor.pPtr = spactor.sp;
    Actor* pActor = spactor.pPtr;
    if (!pActor) {
        return;
    }
    if (!pActor->IsAnimationDriven()) {
        apPath->Resume();
        apPath->RemovePathController(this);
    } else if (CollisionQueryArray.size) {
        bool bAllDone = true;
        for (uint32_t i = 0; i < CollisionQueryArray.size; ++i) {
            if (CollisionQueryArray[i].second < 0.0f) {
                bhkCollisionQueryResult result;
                bhkCollisionQuery::ResultsState eState = bhkCollisionQuery::GetResults(CollisionQueryArray[i].first, result, 0);
                float fHeight;
                if (eState == bhkCollisionQuery::RS_DONE && result.GetHitCount()) {
                    float fValue = fCombatCoverMantleCollisionQueryHeight.uValue.f - fCombatCoverMantleCollisionQueryDistance.uValue.f * result.pHits->fHitFraction;
                    fHeight = fValue > 0.0f ? fValue : 0.0f;
                } else if (eState == bhkCollisionQuery::RS_FAILED) {
                    fHeight = -1.0f;
                } else {
                    fHeight = 0.0f;
                }
                CollisionQueryArray[i].second = fHeight;
                bAllDone = bAllDone && !(CollisionQueryArray[i].second < 0.0f);
            }
        }
        if (bAllDone) {
            float fmaxHeight = 0.0f;
            MaxHeightFunctor findMax = { fmaxHeight };
            CollisionQueryArray.ForEach(findMax);
            if (fmaxHeight > 0.0f) {
                MatchHeight matcher;
                float fMax = fmaxHeight;
                unsigned int uiIndex = FUN_141015300(CollisionQueryArray, fmaxHeight, 0, matcher);
                if (uiIndex < 0xFFFFFFFF) {
                    float fIndex = (float)uiIndex * fCombatCoverMantleCollisionQueryResultOffset.uValue.f;
                    pActor->kGraphHolder.SetGraphVariable(DAT_1458d5488, fMax);
                    pActor->kGraphHolder.SetGraphVariable(DAT_1458d5490, fIndex);
                }
            }
            CollisionQueryArray.clear();
        }
    }
}
}   // namespace f4m_141013370

// @f4 0x141013e10
namespace f4m_141013e10 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESBoundObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObjectToGet, int aiCount, bool abDefaultProcessingOnly,
                     bool abFromScript, bool abLooping);
};

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class BGSOpenCloseForm
{
public:
    enum OPEN_STATE
    {
        OPEN_STATE_NONE = 0,
        OPEN_STATE_OPEN = 1,
        OPEN_STATE_OPENING = 2,
        OPEN_STATE_CLOSED = 3,
        OPEN_STATE_CLOSING = 4
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

class PathingDoor
{
public:
    BSPointerHandle<TESObjectREFR> QDoor() const;
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// The walk over a path's doors in CombatCoverUtilities.cpp is a lambda that captures by reference the result flag and
// the actor opening the doors: a closed door is activated, and the walk goes on while every door is open, opening or
// was opened.
struct OpenPathDoorsLambda
{
    BSContainer::ForEachResult operator()(const BSTSmartPointer<PathingDoor>& arspDoor) const;

    bool& rbOpen;
    TESObjectREFR*& rpActor;
};

// src: PC_PDB_2019 0x141013e10
BSContainer::ForEachResult OpenPathDoorsLambda::operator()(const BSTSmartPointer<PathingDoor>& arspDoor) const
{
    NiPointer<TESObjectREFR> spdoor = GetReference(arspDoor->QDoor());
    BGSOpenCloseForm::OPEN_STATE eState = BGSOpenCloseForm::GetOpenState(spdoor);
    rbOpen = eState == BGSOpenCloseForm::OPEN_STATE_CLOSED ? spdoor->ActivateRef(rpActor, 0, 1, false, false, false)
                                                         : eState != BGSOpenCloseForm::OPEN_STATE_CLOSING;
    return rbOpen ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_141013e10
