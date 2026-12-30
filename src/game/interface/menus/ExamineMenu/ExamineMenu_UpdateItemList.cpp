#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "Scaleform_GFx_Value.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/BSTArrayIteratorBase.h"
#include "types/BGSInventoryItem.h"

extern TESObjectREFR* pPlayer_2;

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }

    NiPointer(const NiPointer& ptr) : m_pObject(ptr.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }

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
            T* pOld = m_pObject;
            if (apObject)
            {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct HandleEntry
{
    uint32_t iHandleEntryBits;
    uint32_t pad04;
    NiPointer<BSHandleRefObject> spPointer;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& spSmartPointerOut)
    {
        const uint32_t iBits = aHandle.iBits;
        const uint32_t iIndex = iBits & 0x1fffff;
        if (iBits != 0)
        {
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!(rEntry.iHandleEntryBits & 0x4000000) ||
                (rEntry.iHandleEntryBits & 0x3e00000) != (iBits & 0x3e00000) ||
                !spSmartPointerOut.m_pObject ||
                (static_cast<BSHandleRefObject*>(spSmartPointerOut.m_pObject)->GetRefCount() >> 11) != iIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut.m_pObject != 0;
    }
};



template <class T>
struct ArrayIter : public BSTArrayIteratorBase
{
    ArrayIter(T* p) : ptr(p) {}
    ArrayIter& operator++() { ++ptr; return *this; }
    bool operator!=(const ArrayIter& rhs) const { return ptr != rhs.ptr; }
    T& operator*() const { return *ptr; }
    T* ptr;
};

template <class T>
class OwnedHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~OwnedHeapArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    ArrayIter<T> begin()
    {
        T* p = 0;
        if (size)
        {
            p = static_cast<T*>(data);
        }
        return ArrayIter<T>(p);
    }

    ArrayIter<T> end()
    {
        T* p = 0;
        if (!size)
        {
            p = 0;
        }
        else
        {
            p = static_cast<T*>(data) + size;
        }
        return ArrayIter<T>(p);
    }
};

template <class T>
class OwnedScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    OwnedScrapArray()
    {
        BSTArrayBase_ctor(this);
    }

    ~OwnedScrapArray()
    {
        if (QBuffer())
        {
            T* elems = static_cast<T*>(QBuffer());
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i)
            {
                elems[i].~T();
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void Reserve(uint32_t count)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, count, sizeof(T));
    }

    uint32_t AddUninitializedItem()
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        return AddUninitialized(functor, QAllocSize(), sizeof(T));
    }
};

template <class T>
struct SimpleIter
{
    SimpleIter(T* p) : ptr(p) {}
    SimpleIter& operator++() { ++ptr; return *this; }
    bool operator!=(const SimpleIter& rhs) const { return ptr != rhs.ptr; }
    T& operator*() const { return *ptr; }
    T* ptr;
};

template <class T>
class SimpleHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    SimpleIter<T> begin()
    {
        T* p = 0;
        if (size)
        {
            p = static_cast<T*>(data);
        }
        return SimpleIter<T>(p);
    }

    SimpleIter<T> end()
    {
        T* p = 0;
        if (size)
        {
            p = static_cast<T*>(data) + size;
        }
        return SimpleIter<T>(p);
    }
};

class BGSInventoryList
{
public:
    uint8_t unk00[0x58];
    SimpleHeapArray<BGSInventoryItem> kItems;
    uint8_t unk70[0x08];
    BSReadWriteLock rwLock;
};

struct InventoryEntry
{
    uint8_t unk00[0x20];
};

namespace InventoryUserUIUtils
{
    class ItemChangeComparator
    {
    public:
        ItemChangeComparator();
        OwnedHeapArray<uint64_t> kEntries;
        uint8_t unk18[0x80];
        bool bFlag98;
    };
}

class InventoryUserUIInterface
{
public:
    void ClearEntries();

    uint8_t unk00[0x58];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    uint8_t unk5c[0x04];
    OwnedHeapArray<InventoryEntry> kEntries;
    bool bStop;
};

class WorkbenchMenuBase
{
public:
    virtual ~WorkbenchMenuBase();
    uint8_t unk08[0xd8];
    NiPointer<TESObjectREFR> spWorkbenchRef;
    uint8_t unke8[0x258];
};

class ExamineMenu : public WorkbenchMenuBase
{
public:
    uint8_t unk340[0x30];
    InventoryUserUIInterface InvInterface;
    uint8_t unk3f0[0x98];
    Scaleform::GFx::Value ItemList;
    uint8_t unk4a8[0x368];

protected:
    virtual void UpdateItemList(int aiIndexToSelect);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PlayerRefHandle;

void TESObjectREFR_GetHandle(TESObjectREFR* ref, PlayerRefHandle* out);
int ExamineMenu_lambda_0f881832_operator_call(void* context, const BGSInventoryItem* entry);
int ExamineMenu_lambda_543015b2_operator_call(void* context, const InventoryEntry* entry);

bool Scaleform_GFx_Value_ObjectInterface_GetMember(Scaleform::GFx::Value::ObjectInterface* iface, void* data, const char* name, Scaleform::GFx::Value* value, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_RemoveElements(Scaleform::GFx::Value::ObjectInterface* iface, void* data, uint32_t first, int count);
bool Scaleform_GFx_Value_ObjectInterface_Invoke(Scaleform::GFx::Value::ObjectInterface* iface, void* data, Scaleform::GFx::Value* result, const char* name, const Scaleform::GFx::Value* args, uint64_t numArgs, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Scaleform::GFx::Value::ObjectInterface* iface, Scaleform::GFx::Value* value, void* data);

struct SorterContext
{
    ExamineMenu** menu;
    InventoryUserUIInterface* ui;
    InventoryUserUIUtils::ItemChangeComparator* sorter;
};

struct ItemLambdaContext
{
    ExamineMenu* menu;
    int* aiIndexToSelect;
    int* icount;
    Scaleform::GFx::Value* newItemObj;
    PlayerRefHandle* hplayerRef;
    OwnedScrapArray<NiPointer<TESObjectREFR> >* itemListArray;
    Scaleform::GFx::Value* entryListVal;
};

template <class T>
struct BSReadWriteLockReadPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct ScopedGFxValue : Scaleform::GFx::Value
{
    ScopedGFxValue()
    {
        pObjectInterface = 0;
        Type = VT_Undefined;
    }

    ~ScopedGFxValue()
    {
        bool isManaged = ((static_cast<uint32_t>(Type) & VTC_ManagedBit) >> 6) != 0;
        if (isManaged)
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }

    bool IsDisplayObject() const
    {
        return (Type & VTC_TypeMask) == VT_DisplayObject;
    }

    bool GetMember(const char* name, Scaleform::GFx::Value* pVal) const
    {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, mValue.pData, name, pVal, IsDisplayObject());
    }

    bool RemoveElements(uint32_t idx, int count = -1)
    {
        return Scaleform_GFx_Value_ObjectInterface_RemoveElements(pObjectInterface, mValue.pData, idx, count);
    }

    bool Invoke(const char* name, Scaleform::GFx::Value* pResult = 0, const Scaleform::GFx::Value* pArgs = 0, uint64_t numArgs = 0)
    {
        return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue.pData, pResult, name, pArgs, numArgs, IsDisplayObject());
    }
};

// src: PC_PDB_2019 0x140b1f0d0
void ExamineMenu::UpdateItemList(int aiIndexToSelect)
{
    PlayerRefHandle hplayerRef;
    TESObjectREFR_GetHandle(pPlayer_2, &hplayerRef);

    ScopedGFxValue entryListVal;
    ScopedGFxValue newItemObj;
    int icount = 0;
    int iselectedIndex = aiIndexToSelect;

    reinterpret_cast<ScopedGFxValue&>(ItemList).GetMember("entryList", &entryListVal);
    entryListVal.RemoveElements(0, -1);

    InventoryUserUIUtils::ItemChangeComparator sorter;
    InventoryUserUIInterface* pInv = &InvInterface;
    sorter.bFlag98 = false;

    ExamineMenu* pThis = this;
    pInv->ClearEntries();

    {
        NiPointer<TESObjectREFR> containerToEvalA;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pInv->hTarget, containerToEvalA);
        if (containerToEvalA)
        {
            BGSInventoryList* pInvList = containerToEvalA->pInventoryList;
            if (pInvList)
            {
                SorterContext ctx = { &pThis, pInv, &sorter };
                BSAutoLock<BSReadWriteLock, BSReadWriteLockReadPolicy> lock(pInvList->rwLock);
                for (BGSInventoryItem& entry : pInvList->kItems)
                {
                    if (ExamineMenu_lambda_0f881832_operator_call(&ctx, &entry) != 1)
                        break;
                }
            }
        }
    }

    pInv->bStop = false;
    OwnedScrapArray<NiPointer<TESObjectREFR> > itemListArray;
    itemListArray.Reserve(1);
    uint32_t idx = itemListArray.AddUninitializedItem();
    if (idx != 0xffffffff)
    {
        NiPointer<TESObjectREFR>* pSlot = static_cast<NiPointer<TESObjectREFR>*>(itemListArray.QBuffer()) + idx;
        if (pSlot)
        {
            pSlot->m_pObject = spWorkbenchRef.m_pObject;
            TESObjectREFR* ref = spWorkbenchRef.m_pObject;
            if (ref)
            {
                ref->IncRefCount();
            }
            pSlot->m_pObject = ref;
        }
    }

    ItemLambdaContext itemCtx = { this, &iselectedIndex, &icount, &newItemObj, &hplayerRef, &itemListArray, &entryListVal };
    for (InventoryEntry& entry : pInv->kEntries)
    {
        if (pInv->bStop)
            break;
        if (!ExamineMenu_lambda_543015b2_operator_call(&itemCtx, &entry))
            break;
    }

    reinterpret_cast<ScopedGFxValue&>(ItemList).Invoke("RefreshList");
}
