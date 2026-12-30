// The lambda of TESQuestTarget::UpdateTargetArray that deletes a stale target entry: when the entry has no
// path message queue and its reference is not one of the quest's aliased references, it marks the entry for
// deletion; otherwise it asks the target's conditions (with the smart pointer as the action reference) and
// marks the entry for deletion only when the conditions fail.
// The lambda of this function, written out as the closure the compiler generates (its captures and its call
// operator), because the checker binds only placeholders.

#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <intrin.h>
#include <new>
#include "shared/BGSPackageDataList.h"
#include "types/BGSKeyword.h"
#include "types/BGSStoryEvent.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager (declared only here).

// src: PC_PDB_2019 0x1405fbc00 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

class HandleManager;
class TESConditionItem;
class TESObjectREFR;
class TESQuestTarget;
struct ConditionCheckParams;

// src: PDB 1.10.155 (enumeration, the enumerators)
enum PATHING_MESSAGE_TYPE
{
    PMT_UNDEF = -1,
    PMT_OK = 0,
    PMT_ERROR = 1
};

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// BSHandleRefObject: shared header BSHandleRefObject.h (via TESObjectREFR.h).

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release); the bodies as the game's own
// copies of the reference instance have them
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() throw() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (class template, base, the constructors and assignments; a private stand-in because the shared header declares no constructors)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(unsigned int aiVal) : Handle()
    {
        this->iBits = aiVal;
    }

    const BSPointerHandle& operator=(const Handle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }
    const BSPointerHandle& operator=(const BSPointerHandle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }
    const BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the bodies as the game's own copies
// of the 21 / 5 instance have them
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;          // 00
        NiPointer<BSHandleRefObject> spPointer;  // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameter); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (0x14000ab60): the handle's entry gives the object,
// kept only while the entry is in use, of the handle's age, and still names that entry; a stale handle is cleared
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->BSHandleRefObject::GetRefCount() >> 11) != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignments, the conversion and the dereference, GetPtr)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    BSTSmartPointer(BSTSmartPointer&& arOther) : pPtr(arOther.pPtr) { arOther.pPtr = 0; }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOldPtr = pPtr;
        if (arOther.pPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(arOther.pPtr);
            pPtr = arOther.pPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(BSTSmartPointer&& arOther)
    {
        T* pOldPtr = pPtr;
        if (arOther.pPtr != pOldPtr)
        {
            pPtr = arOther.pPtr;
            arOther.pPtr = 0;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* GetPtr() const { return pPtr; }
    operator T*() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }
    bool operator==(T* apPtr) const { return pPtr == apPtr; }
    bool operator!=(T* apPtr) const { return pPtr != apPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (base, members, the size, 0x38)
class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    ~BSActorPathingMessageQueue() throw() {}

    uint8_t unknown004[0x34];
};

struct ParentSpaceNode;
struct TeleportLink;

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, members at their offsets, the size, 0x50)
class TeleportPath
{
public:
    TeleportPath(const TeleportPath& aPath);
    TeleportPath();
    ~TeleportPath();
    TeleportPath& operator=(const TeleportPath& aPath);

    uint8_t unknown00[0x50];
};

// src: PDB 1.10.155 (base, the member, IsTrue with its parameter aParamData)
class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& aParamData) const;

    TESConditionItem* pHead;
};

// src: PDB 1.10.155 (the members, the constructor, the size, 0x38)
class TESQuestTarget
{
public:
    struct REF_DATA
    {
        REF_DATA();

        TeleportPath _TeleportPath;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hReference;
        BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spPathMessageQueue;
        bool ForceRebuildQueued;
    };

    unsigned char cFlags;
    TESCondition objConditions;
    unsigned int uiTargetAlias;
    BGSKeyword* pKeyword;
    BSTArray<REF_DATA*, BSTArrayHeapAllocator> TargetA;
};

// TESObjectREFR: shared header TESObjectREFR.h.

// src: PDB 1.10.155 (the member IsAliasedRef with its parameters, the size, 0x2f0)
class TESQuest
{
public:
    bool IsAliasedRef(unsigned int auiAliasID, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;

    uint8_t unknown000[0x2f0];
};

class Actor;
namespace BGSMod { namespace Template
{
    class Item;
}}

// src: PDB 1.10.155 (members, the constructors and copy assignment, the size, 0x68)
struct ConditionCheckParams
{
    ConditionCheckParams(TESObjectREFR* apActionRef);
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apScopeForm);
    ConditionCheckParams();

    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    BGSMod::Template::Item* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    unsigned int uiExtraFormCount;
    bool bOutDispFailure;
};

// The lambda of TESQuestTarget::UpdateTargetArray, written out as the closure the compiler generates (its captures and its
// call operator), because the checker binds only placeholders. Its call operator is the target, defined outside below.
// src: PDB 1.10.155 (the lambda type: the captured members in order)
struct lambda_8420aa5de5113fd768680bc6d98bfd44
{
    const TESQuest& arQuest;
    ConditionCheckParams* apCheckParams;
    TESQuestTarget* __this;

    BSContainer::ForEachResult operator()(TESQuestTarget::REF_DATA* apData, bool& abShouldDelete) const;
};

void* BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue* apQueue, unsigned int auiFlags);

// src: PC_PDB_2019 0x1405fbc00
BSContainer::ForEachResult lambda_8420aa5de5113fd768680bc6d98bfd44::operator()(TESQuestTarget::REF_DATA* apData, bool& abShouldDelete) const
{
    if (apData && apData->spPathMessageQueue.pPtr)
    {
        return BSContainer::Continue;
    }

    if (!apData || !arQuest.IsAliasedRef(__this->uiTargetAlias, apData->hReference))
    {
        abShouldDelete = true;
    }
    else
    {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(apData->hReference, spref);
        if (apCheckParams)
        {
            apCheckParams->pActionRef = spref;
            abShouldDelete = __this->objConditions.pHead != 0 && !__this->objConditions.IsTrue(*apCheckParams);
            apCheckParams->pActionRef = 0;
        }
    }

    if (abShouldDelete && apData)
    {
        BSActorPathingMessageQueue* pQueue = apData->spPathMessageQueue.pPtr;
        if (pQueue && pQueue->DecRef() == 0)
            BSActorPathingMessageQueue_scalar_deleting_dtor(pQueue, 1);
        apData->_TeleportPath.~TeleportPath();
        MemoryManager::Instance().Deallocate(apData, false);
    }
    return BSContainer::Continue;
}
