#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "types/BGSKeyword.h"

// src: PC_PDB_2019 0x140b1b950 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                void ObjectAddRef(Value* apValue, void* apData);
                void ObjectRelease(Value* apValue, void* apData);
                bool GetMember(void* apData, const char* apName, Value* apValue, bool abDisplayObject) const;
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_Boolean = 0x02,
                VT_Int = 0x03,
                VT_DisplayObject = 0x0a
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}

            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            long GetInt() const { return mValue.IValue; }

            bool GetMember(const char* name, Value* pval) const
            {
                return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
            }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };
    }
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (the pair of members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst first;
    TSecond second;
};

// src: PDB 1.10.155 (the pointer member and the conversion)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (the handle template and the inventory interface's handle type)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

namespace InventoryInterface
{
    typedef BSUntypedPointerHandle<21, 5> Handle;
}



// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: begin, end and the element access)
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (members, the accessor)
template <class T, int Count>
class BSTSmallArray
{
public:
    T& operator[](unsigned int auiIndex)
    {
        return (uiHeapOrLocal & 0x80000000) ? local[auiIndex] : pHeap[auiIndex];
    }

    unsigned int uiHeapOrLocal;
    union
    {
        T* pHeap;
        T local[Count];
    };
};

// src: PDB 1.10.155 (the intrusive smart pointer over its reference-count policy)
template <class T, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    T* pObject;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class, the nested stack, the stack accessor and the scratch item)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t unknown000[0x30];
    };

    const Stack* GetStackAt(unsigned int auiIndex) const;
    static BGSInventoryItem& GetScratchItem();

    class TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};


// src: PDB 1.10.155 (the two static lock calls)
template <class T>
struct BSReadWriteLockReadPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PDB 1.10.155 (base, members)
class BGSInventoryList
{
public:
    uint8_t unknown000[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
    float fCachedWeight;
    BSUntypedPointerHandle<21, 5> hOwner;
    BSReadWriteLock RWLock;
};

// src: PDB 1.10.155 (class, the member function the code calls)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& auiHandle) const;
};

// src: PDB 1.10.155 (members)
class InventoryUserUIInterfaceEntry
{
public:
    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
    uint8_t unknown018[0x8];
};

// src: PDB 1.10.155 (members, ForEachEntry)
class InventoryUserUIInterface
{
public:
    uint8_t unknown000[0x58];
    BSUntypedPointerHandle<21, 5> hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;
    bool bEntriesInvalid;
};

// src: PDB 1.10.155 (the members of the singleton the code reads)
class TESDataHandler
{
public:
    uint8_t unknown000[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> pFormArrayA[159];
    uint8_t unknownF50[0xD0];
};

class TESContainer;

// src: PDB 1.10.155 (base, size)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

// src: PDB 1.10.155 (base, the inventory list, the container accessor)
class TESObjectREFR : public TESForm
{
public:
    // src: PDB 1.10.155 (TESObjectREFR::HasContainer; the shared map does not name it)
    TESContainer* HasContainer();

    uint8_t unknown020[0xD8];
    BGSInventoryList* pInventoryList;  // 0xF8
};

// src: PDB 1.10.155 (base, members)
class WorkbenchMenuBase : public TESForm
{
public:
    struct ModChoiceData
    {
        uint8_t unknown000[0x38];
        ~ModChoiceData();
    };

    uint8_t unknown020[0xC0];
    NiPointer<TESObjectREFR> spSharedContainerRef;
    uint8_t unknown0E8[0x1E8];
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;
    uint8_t unknown2E8[0x58];
};

// src: PC_PDB_2019 0x140b1b950; src: PDB 1.10.155 (base, members)
class ExamineMenu : public WorkbenchMenuBase
{
protected:
    virtual void BuildPossibleModList(TESBoundObject* apObj);
    int GetSelectedIndex() const;
    void SortModChoiceArray();

public:

    uint8_t unknown340[0x30];
    InventoryUserUIInterface InvInterface;
    uint8_t unknown3F0[0x50];
    BSTArray<BSTTuple<class NiAVObject*, const BGSKeyword*>, BSTArrayHeapAllocator> SlotObjects;
    uint8_t unknown458[0x8];
    unsigned int uiSlotObjectIndex;
    uint8_t unknown464[0xA4];
    Scaleform::GFx::Value ModSlotList;
    uint8_t unknown528[0x70];
    const BGSMod::Attachment::Mod* pNullMod;
};

// The forEachRecipe lambda of this function, written out as the closure the compiler generates (its
// captures and its call operator), because only placeholder names bind for the call. Each member is a
// pointer standing for the original's reference to the captured local of the same name.
// src: PDB 1.10.155 (the closure's members and call operator; its own name is the compiler's)
class ForEachRecipeClosure
{
public:
    // src: PDB 1.10.155 (the lambda's call operator; the shared map does not name it)
    BSContainer::ForEachResult ExamineMenu_lambda_86f9aa59_operator_call(TESForm* apForm) const;

    const BGSKeyword** pkeyword;
    TESBoundObject** apObj;
    const BGSInventoryItem** pitem;
    InventoryUserUIInterfaceEntry* rcurrEntry;
    const BGSInventoryItem::Stack** pstack;
    ExamineMenu* __this;

    ForEachRecipeClosure(const BGSKeyword** apKeyword, TESBoundObject** apapObj, const BGSInventoryItem** apItem,
                         InventoryUserUIInterfaceEntry* apEntry, const BGSInventoryItem::Stack** apStack, ExamineMenu* apMenu)
        : pkeyword(apKeyword), apObj(apapObj), pitem(apItem), rcurrEntry(apEntry), pstack(apStack), __this(apMenu)
    {
    }
};

// The inner lambda of forEachInvItem, written out as the closure the compiler generates (its
// captures and its call operator), because only placeholder names bind for the call. Our stand-in: the
// names of its members are ours (they are the ones its caller hands in).
class ForEachFormClosure
{
public:
    // src: PDB 1.10.155 (the lambda's call operator; the shared map does not name it)
    BSContainer::ForEachResult ExamineMenu_lambda_b6ecc8c1_operator_call(TESForm* apForm) const;

    BGSInventoryItem* pItem;
    const BGSKeyword** ppKeyword;
    TESBoundObject** ppapObj;
    const BGSInventoryItem::Stack** ppStack;
    ExamineMenu** ppMenu;

    ForEachFormClosure(BGSInventoryItem* apItem, const BGSKeyword** apKeyword, TESBoundObject** apapObj,
                       const BGSInventoryItem::Stack** apStack, ExamineMenu** apMenu)
        : pItem(apItem), ppKeyword(apKeyword), ppapObj(apapObj), ppStack(apStack), ppMenu(apMenu)
    {
    }
};

// src: PDB 1.10.155 (base)
class TESContainer : public TESForm
{
public:
    // src: PDB 1.10.155 (TESContainer::ForEachContainerObject; the shared map does not name this instance)
    void ForEachContainerObject(const class ForEachContainerObjectClosure& arFunc);
};

// The lambda TESObjectREFR::ForEachInventoryItem passes to ForEachContainerObject, written out as the
// closure the compiler generates (its captures), because only placeholder names bind for the call. Our
// stand-in: the names of its members are ours.
class ForEachContainerObjectClosure
{
public:
    BGSInventoryItem* pItem;
    class ForEachInvItemClosure* pForEachInvItem;

    ForEachContainerObjectClosure(BGSInventoryItem* apItem, class ForEachInvItemClosure* apForEachInvItem)
        : pItem(apItem), pForEachInvItem(apForEachInvItem)
    {
    }
};

// The forEachInvItem lambda of this function, written out as the closure the compiler generates (its captures),
// because its address is taken and passed on. Each member is a pointer standing for the original's reference to
// the captured local of the same name.
// src: PDB 1.10.155 (the closure's members; its own name is the compiler's)
class ForEachInvItemClosure
{
public:
    const BGSKeyword** pkeyword;
    TESBoundObject** apObj;
    const BGSInventoryItem::Stack** pstack;
    ExamineMenu* __this;
};

// src: PDB 1.10.155 (the singleton's static instance pointer; the shared map does not name it)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
// src: PDB 1.10.155 (the inventory interface's static instance pointer; the shared map does not name it)
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
// src: PDB 1.10.155 (InventoryUserUIInterface::INVALID_ENTRY; the shared map does not name it)
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

// src: PC_PDB_2019 0x140b1b950
void ExamineMenu::BuildPossibleModList(TESBoundObject* apObj)
{
    if (ModChoiceArray.QBuffer())
    {
        if (ModChoiceArray.size)
        {
            unsigned __int64 uiCount = ModChoiceArray.size;  // Q14: kept for the bytes with pChoiceData; 925 B with the pair (exact), 941 B as a counted index loop (the PDB lists no such local)
            WorkbenchMenuBase::ModChoiceData* pChoiceData = static_cast<WorkbenchMenuBase::ModChoiceData*>(ModChoiceArray.QBuffer());  // Q14: the element pointer of the same loop; 925 B with the pair (exact), 941 B without
            do
            {
                pChoiceData->~ModChoiceData();
                ++pChoiceData;
            } while (--uiCount);
        }
        ModChoiceArray.Deallocate();
        ModChoiceArray.size = 0;
    }

    pNullMod = 0;

    Scaleform::GFx::Value currentSlotObjectIndex;
    if (ModSlotList.GetMember("selectedIndex", &currentSlotObjectIndex) && currentSlotObjectIndex.GetType() == Scaleform::GFx::Value::VT_Int)
    {
        const int iIndex = static_cast<int>(currentSlotObjectIndex.GetInt());
        uiSlotObjectIndex = iIndex >= 0 ? static_cast<unsigned int>(iIndex) : 0;
    }

    const BGSKeyword* pkeyword = uiSlotObjectIndex < SlotObjects.size ? SlotObjects[uiSlotObjectIndex].second : 0;

    const int iSelectedIndex = GetSelectedIndex();
    InventoryUserUIInterfaceEntry* pentry;
    if (!InvInterface.bEntriesInvalid && iSelectedIndex >= 0 &&
        static_cast<unsigned int>(iSelectedIndex) < InvInterface.StackedEntriesA.size)
        pentry = &InvInterface.StackedEntriesA[iSelectedIndex];
    else
        pentry = &InventoryUserUIInterface_INVALID_ENTRY;

    const BGSInventoryItem* pitem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(pentry->hInvHandle.iBits);

    const BGSInventoryItem::Stack* pstack = pitem ? pitem->GetStackAt(pentry->usStackIndexA[0]) : 0;

    ForEachInvItemClosure forEachInvItem;

    {
        ForEachRecipeClosure forEachRecipe(&pkeyword, &apObj, &pitem, pentry, &pstack, this);
        forEachInvItem.pkeyword = &pkeyword;
        forEachInvItem.apObj = &apObj;
        forEachInvItem.pstack = &pstack;
        forEachInvItem.__this = this;
        if (!pstack)
        {
            SortModChoiceArray();
            return;
        }
        for (TESForm* pForm : BSTSingletonSDMBase_pinstanceS_TESDataHandler->pFormArrayA[143])
        {
            if (pForm && forEachRecipe.ExamineMenu_lambda_86f9aa59_operator_call(pForm) == BSContainer::Stop)
                break;
        }
    }

    if (BGSInventoryList* pInventoryList = spSharedContainerRef.m_pObject->pInventoryList)
    {
        BSAutoLock<BSReadWriteLock, BSReadWriteLockReadPolicy> autoLock(pInventoryList->RWLock);  // Q14: the scoped read lock, kept for the bytes; 925 B with it (exact), 920 B with a manual lock and unlock (the PDB lists no such local)
        for (BGSInventoryItem& arItem : pInventoryList->DataA)
        {
            if (arItem.pObject && arItem.pObject->cFormType == 0x23)
            {
                ForEachFormClosure forEachForm(&arItem, forEachInvItem.pkeyword, forEachInvItem.apObj, forEachInvItem.pstack, &forEachInvItem.__this);
                for (TESForm* pForm : BSTSingletonSDMBase_pinstanceS_TESDataHandler->pFormArrayA[144])
                {
                    if (pForm && forEachForm.ExamineMenu_lambda_b6ecc8c1_operator_call(pForm) == BSContainer::Stop)
                        break;
                }
            }
        }
    }
    else if (TESContainer* pContainer = spSharedContainerRef.m_pObject->HasContainer())
    {
        BGSInventoryItem& rScratch = BGSInventoryItem::GetScratchItem();
        ForEachContainerObjectClosure forEachContainerObject(&rScratch, &forEachInvItem);
        pContainer->ForEachContainerObject(forEachContainerObject);
    }

    SortModChoiceArray();
}
