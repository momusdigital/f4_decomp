#include "f4_common.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"
#include <intrin.h>
#include "TESObjectREFR.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140e605f0 (function name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases and layouts of the
// stand-in types; untouched ranges are gaps named by their offset)

class TESBoundObject;

// src: PDB 1.10.155 (base class, member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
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
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 0x140080790 (the destructor); src: PDB 1.10.155 (base; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ~ExtraDataList();

    uint8_t unknown004[0x24];
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the dereference,
// getPtr, the comparison with a pointer and the conversion, Acquire and Release)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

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

    T* pPtr;
};

// src: PDB 1.10.155 (enumeration)
enum ACQUIRE_TYPE
{
    ACQUIRE_TYPE_NONE = -1,
    ACQUIRE_TYPE_ALREADY_HELD = 0,
    ACQUIRE_TYPE_NOOWNED_GROUND = 1,
    ACQUIRE_TYPE_NOOWNED_CONTAINER = 2,
    ACQUIRE_TYPE_BUY_NPC = 3,
    ACQUIRE_TYPE_STEALGROUND = 4,
    ACQUIRE_TYPE_PICKPOCKET = 5,
    ACQUIRE_TYPE_KILL = 6,
    ACQUIRE_TYPE_COUNT = 7
};

// src: PDB 1.10.155 (class, members; the size, 0x28)
struct ObjectstoAcquire
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 00
    TESBoundObject* pObject;                                                // 08
    int iamount;                                                            // 10
    int iWantValue;                                                         // 14
    BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;   // 18
    ACQUIRE_TYPE eType;                                                     // 20
    bool bSteal;                                                            // 24
    bool bKill;                                                             // 25
    uint8_t unknown026[0x2];
};

// src: PDB 1.10.155 (class template with its members, Remove and RemoveHead with their parameters)
template <class T>
class BSSimpleList
{
public:
    typedef void (*DeallocateFunction)(BSSimpleList* apNode, void* apArgument);

    ~BSSimpleList() { RemoveAll(0, 0); }

    bool IsEmpty() const { return !m_pkNext && !m_item; }
    void RemoveAll(DeallocateFunction apDeallocateFn, void* apArg);
    void Remove(const T& item, DeallocateFunction apDeallocateFn, void* apArg)
    {
        if (IsEmpty())
            return;
        BSSimpleList* pNode = this;
        BSSimpleList* pPrevious = this;
        while (pNode && pNode->m_item != item)
        {
            pPrevious = pNode;
            pNode = pNode->m_pkNext;
        }
        if (pNode)
        {
            if (pNode == this)
            {
                if (m_pkNext)
                {
                    BSSimpleList* pSecond = m_pkNext;
                    m_pkNext = pSecond->m_pkNext;
                    m_item = pSecond->m_item;
                    pSecond->m_pkNext = 0;
                    if (apDeallocateFn)
                        apDeallocateFn(pSecond, apArg);
                    else
                        delete pSecond;
                }
                else
                {
                    m_item = T();
                }
            }
            else
            {
                pPrevious->m_pkNext = pNode->m_pkNext;
                pNode->m_pkNext = 0;
                if (apDeallocateFn)
                    apDeallocateFn(pNode, apArg);
                else
                    delete pNode;
            }
        }
    }

    void RemoveHead(DeallocateFunction apDeallocateFn, void* apArg)
    {
        BSSimpleList* pSecond = m_pkNext;
        if (pSecond)
        {
            m_pkNext = pSecond->m_pkNext;
            m_item = pSecond->m_item;
            pSecond->m_pkNext = 0;
            if (apDeallocateFn)
                apDeallocateFn(pSecond, apArg);
            else
                delete pSecond;
        }
        else
        {
            m_item = T();
        }
    }

    T m_item;                  // 00
    BSSimpleList* m_pkNext;    // 08
};

// src: PDB 1.10.155 (class, the method, members at their offsets; the size, 0xe8, gaps named by their offset)
class AIProcess
{
public:
    void ClearData();

    uint8_t unknown000[0x68];
    BSSimpleList<ObjectstoAcquire*> ObjectList;          // 68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 78
    ObjectstoAcquire* pAcquireObject;                    // 88
    ObjectstoAcquire* pSavedAcquireObject;               // 90
    uint8_t unknown098[0x50];
};

// src: PC_PDB_2019 0x140e605f0
void AIProcess::ClearData()
{
    if (pAcquireObject)
    {
        if (pSavedAcquireObject == pAcquireObject)
            pSavedAcquireObject = 0;
        delete pAcquireObject;
        pAcquireObject = 0;
    }
    if (pSavedAcquireObject)
    {
        delete pSavedAcquireObject;
        pSavedAcquireObject = 0;
    }

    while (!ObjectList.IsEmpty())
    {
        ObjectstoAcquire* pItem = ObjectList.m_item;
        if (pItem)
        {
            ObjectList.Remove(pItem, 0, 0);
            delete pItem;
        }
    }

    while (GenericLocationsList.m_pkNext)
    {
        BSSimpleList<TESObjectREFR*>* pNext = GenericLocationsList.m_pkNext->m_pkNext;
        GenericLocationsList.m_pkNext->m_pkNext = 0;
        delete GenericLocationsList.m_pkNext;
        GenericLocationsList.m_pkNext = pNext;
    }
    GenericLocationsList.m_item = 0;
}
