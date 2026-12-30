#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <new>
#include "shared/HandleManager.h"

// src: PC_PDB_2019 (NiPointer<Actor>, the one member); the special members are the engine's usual intrusive
// reference counting, written out here.
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
};

// One entry of the handle manager's table. src: reasoned from GetSmartPointer.
struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle manager's entry table


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740 (name and parameters). Body reasoned from that function: it resolves a handle
    // to a counted pointer and clears a handle that has gone stale. It is defined here, not only declared,
    // because the caller below is compiled differently when the compiler can see what it does with the two
    // references it is handed; at this size it stays out of line, as in the game.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.iBits;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
            {
                if ((static_cast<uint32_t>(arSmartPointer.m_pObject->m_uiRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arHandle.iBits = 0;
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// src: PC_PDB_2019 (name); a counted pointer kept next to the plain one, looked up from a handle.
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahObject, spObject);
        pObject = spObject;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// The engine's scrap-heap array. src: PC_PDB_2019 (BSScrapArray is BSTArray over BSScrapArrayAllocator); the
// members are the array template's usual ones, written out for this element type's use here.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve)
    {
        this->InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
    }

    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->QAllocSize(), sizeof(T));
    }

    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// Virtual slot 256 of Actor. src: reasoned from 0x141026a60.
inline void StopCombat(Actor* apActor)
{
    typedef void (*StopCombatFunction)(Actor*);
    (*reinterpret_cast<StopCombatFunction* const*>(apActor))[256](apActor);
}

// src: PC_PDB_2019 (name, size 0x18); the handle comes first.
class CombatMember
{
public:
    ActorHandle hActor;
    char unknown04[0x14];
};

// src: PC_PDB_2019 (members up to the member array, at their offsets)
class CombatGroup
{
public:
    void StopCombat();

    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    char TargetArray[0x18];
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
};

// src: PC_PDB_2019 0x141026a60
void CombatGroup::StopCombat()
{
    // The members are copied first, since stopping one actor's combat can change the member array.
    BSScrapArray<ActorHandle> tempMemberArray(MemberArray.size);
    for (uint32_t uiIndex = 0; uiIndex < MemberArray.size; ++uiIndex)
    {
        tempMemberArray.Add(ActorHandle(static_cast<const CombatMember*>(MemberArray.QBuffer())[uiIndex].hActor));
    }
    for (uint32_t uiIndex = 0; uiIndex < tempMemberArray.size; ++uiIndex)
    {
        CombatHandlePtr<Actor> spmember(tempMemberArray[uiIndex]);
        if (spmember)
        {
            ::StopCombat(spmember);
        }
    }
}
