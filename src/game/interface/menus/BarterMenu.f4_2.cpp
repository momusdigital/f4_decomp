// Functions of game/interface/menus/BarterMenu in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSIntToType.h"
#include "Actor.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "BSFixedString.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSInputEventUser.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BSAnimationGraphEvent.h"
#include "BSTEventSource.h"

// @f4 0x140afb3f0  game/interface/menus/BarterMenu.cpp:496
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BarterMenu_DoItemTransfer {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class ButtonEvent;
class ExtraAliasInstanceArray;
class ExtraDataList;
class HandleManager;
class InventoryUserUIInterfaceEntry;
class NiAVObject;
class TESBoundObject;
class TESObjectREFR;
class UIMessage;
struct BSActiveGraphIfInactiveEvent;
struct InvInterfaceStateChangeEvent;
struct MenuOpenCloseEvent;
template <class T> class NiRect;
namespace BGSInventoryListEvent { struct Event; }
namespace BSStringPool { class Entry; }
enum MENU_RENDER_CONTEXT {};
enum UI_MESSAGE_RESULTS {};

void* operator new(size_t auiSize);


namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        protected:
            enum ValueTypeControl { VTC_ManagedBit = 0x40, VTC_TypeMask = 0x8f };
            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* apValue, void* apData);
                bool SetMember(void* apData, const char* apName, const Value& arVal, bool abDisplayObject);
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiNumArgs, bool abDisplayObject);
            };
        public:
            enum ValueType { VT_Undefined = 0x00, VT_Boolean = 0x02, VT_DisplayObject = 0x0a };
            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(bool abVal) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = abVal; }
            ~Value() { if (IsManagedValue()) ReleaseManagedValue(); Type = VT_Undefined; }
            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            __forceinline bool SetMember(const char* apName, const Value& arVal) const { return pObjectInterface->SetMember(mValue.pData, apName, arVal, IsDisplayObject()); }
            __forceinline bool Invoke(const char* apName, Value* apResult = 0, const Value* apArgs = 0, unsigned __int64 auiNumArgs = 0) { return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiNumArgs, IsDisplayObject()); }
        protected:
            ObjectInterface* pObjectInterface;
            // src: PDB 1.10.155 (the member union of the script value)
            union ValueUnion { long IValue; unsigned long UIValue; double NValue; bool BValue; const char* pString; const char** pStringManaged; const wchar_t* pStringW; void* pData; };
            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;
            __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
            void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); pObjectInterface = 0; }
        };
        class Movie;
        class FunctionHandler { public: struct Params { Value* pRetVal; Movie* pMovie; Value* pThis; Value* pArgsWithThisRef; Value* pArgs; unsigned int ArgCount; void* pUserData; }; };
    }
}

namespace BSContainer { enum ForEachResult { Stop = 0, Continue = 1, SkipChildren = 2 }; }
namespace BSCRC32 { void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiInit); }

// src: PDB 1.10.155 (function templates CRC: the four-byte form and the one that picks it by size)
namespace BSCRC32
{
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *&aData, aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}
namespace GamePlayFormulas { void SetBarterSelling(bool abSelling); }
namespace UIUtils { void PlayMenuSound(const BGSSoundDescriptorForm* apSound, bool abForce); }
// src: PDB 1.10.155 (class BGSPickupPutdownSounds: the static pickup and putdown sound getters)
class BGSPickupPutdownSounds
{
public:
    static BGSSoundDescriptorForm* GetPickupSound(TESForm* apForm, bool abDefault);
    static BGSSoundDescriptorForm* GetPutdownSound(TESForm* apForm, bool abDefault);
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

struct BSPointerHandleEntryStandIn
{
    unsigned int uiFlags;
    BSHandleRefObject* pObject;
};
extern BSPointerHandleEntryStandIn BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (class template BSPointerHandleManagerInterface: the static GetSmartPointer)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            unsigned int uiIndex = aHandle.iBits & 0x1fffff;
            unsigned int uiAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleEntryStandIn& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiFlags & 0x4000000) || (rEntry.uiFlags & 0x3e00000) != uiAge ||
                (spSmartPointerOut->m_uiRefCount >> 11) != uiIndex)
            {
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

template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        TInterface::GetSmartPointer(arHandle, *this);
    }
};



struct BarterStackTransferVisit;
struct BarterZeroQuantityPred;
struct EntryStackFilterVisit;

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer() + size); }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
    BSContainer::ForEachResult ForEach(const BarterStackTransferVisit& arFunctor) const;
};

// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, Initialize, QAllocSize and QBuffer, with the bodies of the game's own copies)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    // src: PDB 1.10.155 (the buffer union of the allocator core)
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    // src: PDB 1.10.155 (the extended buffer union over the allocator core)
    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the base and the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T, template <class> class RefCountPolicy> class BSTSmartPointer { public: T* pPtr; };
class TESBoundObject : public TESForm { public: uint8_t unknown020[0x48]; };
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    uint8_t unknown060[0x60];
    OBJ_REFR data;
    uint8_t unknown0f0[0x20];
};

class BGSInventoryItem
{
public:
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };
    TESBoundObject* QObject() const { return pObject; }
    BSContainer::ForEachResult ForEachStack(const EntryStackFilterVisit& arFunctor) const;
    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

namespace InventoryInterface
{
    class Handle
    {
    public:
        operator const unsigned int&() const { return uiID; }
        bool operator==(const Handle& arOther) const { return uiID == arOther.uiID; }
        unsigned int uiID;
    };
}

class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& aruiHandle) const;
};
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern unsigned int BSTScatterTableKernel_deadbeef_uint_int;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// (Its use: inner real-stack match inside RealStackEntryVisit)
struct RealStackMatchVisit
{
    RealStackMatchVisit(const InventoryUserUIInterfaceEntry*& apSource, bool& abFound, const InventoryUserUIInterfaceEntry& arEnt)
        : psourceEntry(apSource), foundRealStack(abFound), arEntry(arEnt) {}
    const InventoryUserUIInterfaceEntry*& psourceEntry;
    bool& foundRealStack;
    const InventoryUserUIInterfaceEntry& arEntry;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// (Its use: InventoryUserUIInterfaceEntry::ForEachEntryStack's stack-matching wrapper)
struct EntryStackFilterVisit
{
    EntryStackFilterVisit(const InventoryUserUIInterfaceEntry* apEnt, unsigned int& auiOur, unsigned int& auiItem, const RealStackMatchVisit& arFunc)
        : pEntry(apEnt), uiOurStackID(auiOur), uiItemStackID(auiItem), arFunctor(arFunc) {}
    const InventoryUserUIInterfaceEntry* pEntry;
    unsigned int& uiOurStackID;
    unsigned int& uiItemStackID;
    const RealStackMatchVisit& arFunctor;
};

class InventoryUserUIInterfaceEntry
{
public:
    unsigned int QStackID(unsigned int auiIndex) const { return usStackIndexA[auiIndex]; }
    void ForEachEntryStack(const RealStackMatchVisit& arFunctor) const
    {
        const BGSInventoryItem* pItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(hInvHandle);
        if (pItem)
        {
            unsigned int uiOurStackID = 0;
            unsigned int uiItemStackID = 0;
            pItem->ForEachStack(EntryStackFilterVisit(this, uiOurStackID, uiItemStackID, arFunctor));
        }
    }
    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};


class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class TFunctor>
    void ForEachEntry(const TFunctor& arForEachFunc)
    {
        for (BSTArrayIterator<InventoryUserUIInterfaceEntry> iter = StackedEntriesA.begin(),
                 iterEnd = StackedEntriesA.end();
             iter != iterEnd; ++iter)
        {
            if (bEntriesInvalid) break;
            if (arForEachFunc(*iter) == BSContainer::Stop) break;
        }
    }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;
    bool bEntriesInvalid;
};

class BarterMenuTentativeInventoryUIInterface : public InventoryUserUIInterface {};

struct BSTScatterTableDefaultKVStorage {};
// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup> struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& arKey) const { return BSCRC32::CRC(arKey, 0); }
};
template <class TLookup, class TStored, class TKVStorage>
struct BSTScatterTableEntry
{
    TLookup Key;
    TStored Value;
    BSTScatterTableEntry* pNext;
};
template <class TEntry> struct BSTScatterTableHeapAllocator {};
template <class TLookup, class TStored, class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor {};
    struct AlwaysMatchExtractValueFunctor
    {
        AlwaysMatchExtractValueFunctor(ValueType& arOut) : rOut(arOut) {}
        ValueType& rOut;
    };

    BSTScatterTableKernel()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<EntryType*>(&BSTScatterTableKernel_deadbeef_uint_int)) {}

    unsigned int QSize() const { return uiSize - uiFree; }

    const EntryType* FindEntry(const EntryType* apTable, unsigned int auiHash, const KeyType& arKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = apTable + (auiHash & (uiSize - 1));
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TPrevFunc>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TPrevFunc& arPreviousValueHandler);

    template <class TCondFunc>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TCondFunc& arFunctor);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public BSTScatterTableHeapAllocator<typename TTraits::EntryType>
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator() : pCurr(0), pEnd(0) {}
        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pCurr = apTable;
                pEnd = apTable + auiSize;
                while (IsEmptySlot()) ++pCurr;
            }
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& arOther) : pCurr(arOther.pCurr), pEnd(arOther.pEnd) {}
        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        const ConstIterator& operator++()
        {
            do { ++pCurr; } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }
        EntryType* pCurr;
        const EntryType* pEnd;
    };

    struct Iterator : public ConstIterator
    {
        Iterator() {}
        Iterator(EntryType* apTable, unsigned int auiSize) : ConstIterator(apTable, auiSize) {}
        Iterator(EntryType* apCurr, const EntryType* apEnd) : ConstIterator(apCurr, apEnd) {}
        EntryType* operator->() const { return this->pCurr; }
        const Iterator& operator++()
        {
            ConstIterator::operator++();
            return *this;
        }
    };

    BSTScatterTableBase() : pTable(0) {}
    unsigned int QSize() const { return KernelType::QSize(); }
    bool GetAt(const KeyType& arKey, ValueType& arOut) const
    {
        unsigned int uiHash = this->Hash(arKey);
        const EntryType* pEntry = this->FindEntry(pTable, uiHash, arKey);
        bool bFound = (pEntry != 0);
        if (bFound) arOut = pEntry->Value;
        return bFound;
    }
    bool SetAt(const KeyType& arKey, const ValueType& arValue)
    {
        unsigned int uiHash = this->Hash(arKey);
        typename KernelType::NoOpPreviousValueFunctor noOp;
        while (!KernelType::SetAt(pTable, uiHash, arKey, arValue, noOp))
        {
            Rehash();
        }
        return true;
    }
    bool RemoveAt(const KeyType& arKey, ValueType& arOut)
    {
        unsigned int uiHash = this->Hash(arKey);
        typename KernelType::AlwaysMatchExtractValueFunctor extract(arOut);
        return KernelType::ConditionalRemoveAt(pTable, uiHash, arKey, extract);
    }
    Iterator begin() { return Iterator(pTable, this->uiSize); }
    Iterator end() { return Iterator(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0); }
    void ConditionalRemoveImpl(const BarterZeroQuantityPred& arFunctor);
protected:
    ~BSTScatterTableBase();
private:
    void Rehash();
public:
    EntryType* pTable;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// (Its use: the empty-stack removal predicate of StackQuantityMap's conditional remove. Its call operator is written in view because the carried helper below inlines it.)
struct BarterZeroQuantityPred { bool operator()(unsigned int, int aiVal) const { return aiVal == 0; } };

// src: PDB 1.10.155 (the game's BSTScatterTableBase conditional-remove helper over the lambda, ConditionalRemoveImpl; its game copy is 0x140affe20, where this body is proven equal)

template <class TTraits>
void BSTScatterTableBase<TTraits>::ConditionalRemoveImpl(const BarterZeroQuantityPred& arFunctor)
{
    ConstIterator iter(pTable, this->uiSize);
    ConstIterator iterEnd(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0);
    while (iter != iterEnd)
    {
        EntryType* pCurr = iter.pCurr;
        if (arFunctor(pCurr->Key, pCurr->Value))
        {
            EntryType* pNext = pCurr->pNext;
            if (pNext)
            {
                EntryType* pFree;
                if (pNext == this->pTerminator)
                {
                    unsigned int uiHash = this->Hash(pCurr->Key);
                    EntryType* pEntry = pTable + (uiHash & (this->uiSize - 1));
                    if (pEntry != pCurr)
                    {
                        while (pEntry->pNext != pCurr) pEntry = pEntry->pNext;
                        pEntry->pNext = this->pTerminator;
                    }
                    pFree = pCurr;
                    ++iter.pCurr;
                }
                else
                {
                    pCurr->Key = pNext->Key;
                    pCurr->Value = pNext->Value;
                    pCurr->pNext = pNext->pNext;
                    if (pNext < pCurr) ++iter.pCurr;
                    pFree = pNext;
                }
                pFree->pNext = 0;
                ++this->uiFree;
            }
            while (iter.IsEmptySlot()) ++iter.pCurr;
        }
        else
        {
            ++iter;
        }
    }
}
template <class TLookup, class TStored, class TKVStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> > {};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8> {};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and the members this unit uses; ConditionalRemove is its member template over the functor)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType::Iterator Iterator;
    unsigned int QSize() const { return TTraits::TableType::QSize(); }
    bool GetAt(const typename TTraits::KeyType& arKey, typename TTraits::ValueType& arOut) const { return TTraits::TableType::GetAt(arKey, arOut); }
    bool SetAt(const typename TTraits::KeyType& arKey, const typename TTraits::ValueType& arValue) { return TTraits::TableType::SetAt(arKey, arValue); }
    bool RemoveAt(const typename TTraits::KeyType& arKey, typename TTraits::ValueType& arOut) { return TTraits::TableType::RemoveAt(arKey, arOut); }
    Iterator begin() { return TTraits::TableType::begin(); }
    Iterator end() { return TTraits::TableType::end(); }

    template <class TFunc>
    void ConditionalRemove(const TFunc& arFunctor) { TTraits::TableType::ConditionalRemoveImpl(arFunctor); }
};

template <class TLookup, class TStored, template <class, class> class TTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > > {};

class SWFToCodeFunctionHandler { public: virtual ~SWFToCodeFunctionHandler(); virtual void Call(const Scaleform::GFx::FunctionHandler::Params&); virtual void MapCodeObjectFunctions(); uint8_t unknown008[0x8]; };
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage&);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT, const BSFixedString&) const;
    virtual void SetIsTopButtonBar(bool);
    virtual void OnMenuStackChanged(const BSFixedString&, bool);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent*);
    virtual bool OnButtonEventRelease(const BSFixedString&);
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString&);
    virtual void SetViewportRect(const NiRect<float>&);
    Scaleform::GFx::Value MenuObj;
    uint8_t unknown040[0x30];
};
class GameMenuBase : public IMenu { private: virtual void unknown098(); public: uint8_t unknown070[0x70]; };
// src: PDB 1.10.155 (class ContainerMenuBase: bases, virtual slots and members; the static GetPlayerOwnsItem)
class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent>, public BSTEventSink<MenuOpenCloseEvent>
{
public:
    virtual void ConfirmInvestment();
    virtual void DoItemTransfer(unsigned int, unsigned int, bool) = 0;
    virtual bool GetDisplayBarterValues() const;
    virtual bool GetCanEquipItem(int, bool);
    virtual bool GetIsItemEquipped(int, bool);
    virtual void ToggleItemEquipped(int, bool);
    virtual unsigned int GetItemValue(int, bool);
    virtual const InventoryUserUIInterfaceEntry* GetInventoryItemByListIndex(bool, unsigned int);
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, const InventoryUserUIInterfaceEntry&, Scaleform::GFx::Value&) = 0;
    virtual void SetMenuSuppressed(bool);
    virtual void UpdateEncumbranceAndCaps(bool, int);
    virtual void UpdateItemPickpocketInfo(int, bool, int);
    virtual void UpdateList(bool) = 0;
protected:
    // src: PDB 1.10.155 (the static player-ownership test)
    static bool GetPlayerOwnsItem(const BGSInventoryItem& arItem);
    bool ClampItemAmountByWeight(const BGSInventoryItem& arItem, unsigned int auiStackID, unsigned int auiAmount, unsigned int& aruiClampedAmount, bool abFromContainer) const;
public:
    uint8_t unknown0f0[0xb0];
    InventoryUserUIInterface PlayerInv;
    InventoryUserUIInterface ContainerInv;
    uint8_t unknown2a0[0x188];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainerRef;
    uint8_t unknown42c[0x4];
};

class BarterMenu : public ContainerMenuBase
{
public:
    struct ItemBarterData
    {
        ItemBarterData() : CapsOwedByPlayer(0) {}
        // src: PDB 1.10.155 (the static deleting destructor over the memory manager)
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
        BSTHashMap<unsigned int, int, BSTDefaultScatterTable> StackQuantityMap;
        unsigned int CapsOwedByPlayer;
    };
private:
    virtual void DoItemTransfer(unsigned int auiItemIndex, unsigned int auiAmount, bool abFromContainer);
    unsigned int GetInvestableCaps() const;
    void UpdateBarterPropertiesOnList(const InventoryInterface::Handle& arHandle, const ItemBarterData* apData);
public:
    BSTHashMap<const InventoryInterface::Handle, ItemBarterData*, BSTDefaultScatterTable> BarteredItems;
    uint8_t unknown460[0x18];
    BarterMenuTentativeInventoryUIInterface PlayerTentativeInv;
    BarterMenuTentativeInventoryUIInterface ContainerTentativeInv;
    bool ConfirmingTrade;
    uint8_t unknown579[0x7];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// (Its use: tentative-entry lookup in BarterMenu::DoItemTransfer)
struct TentativeCheckVisit
{
    TentativeCheckVisit(bool& abTentative, const InventoryUserUIInterfaceEntry*& apSource)
        : isTentative(abTentative), psourceEntry(apSource) {}
    bool& isTentative;
    const InventoryUserUIInterfaceEntry*& psourceEntry;
    BSContainer::ForEachResult operator()(const InventoryUserUIInterfaceEntry& arEntry) const
    {
        isTentative = (&arEntry == psourceEntry);
        return isTentative ? BSContainer::Stop : BSContainer::Continue;
    }
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// (Its use: real-inventory entry scan when transferring a tentative item)
struct RealStackEntryVisit
{
    RealStackEntryVisit(const BGSInventoryItem*& apItem, const InventoryUserUIInterfaceEntry*& apSource, bool& abFound)
        : pitem(apItem), psourceEntry(apSource), foundRealStack(abFound) {}
    const BGSInventoryItem*& pitem;
    const InventoryUserUIInterfaceEntry*& psourceEntry;
    bool& foundRealStack;
    BSContainer::ForEachResult operator()(const InventoryUserUIInterfaceEntry& arEntry) const
    {
        if (BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arEntry.hInvHandle) == pitem)
        {
            arEntry.ForEachEntryStack(RealStackMatchVisit(psourceEntry, foundRealStack, arEntry));
        }
        return foundRealStack ? BSContainer::Stop : BSContainer::Continue;
    }
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// (Its use: per-stack barter transfer visitor passed to ForEach)
struct BarterStackTransferVisit
{
    BarterStackTransferVisit(
        const BGSInventoryItem*& apItem,
        BarterMenu::ItemBarterData*& apBarterData,
        bool& abTentative,
        unsigned int& auiClamped,
        int& aiTotal,
        bool& abFromCont,
        BarterMenu* apMenu,
        bool& abRealOwner,
        TESBoundObject*& apObj,
        bool& abUpdPlayer,
        bool& abUpdCont,
        NiPointer<TESObjectREFR>& aspDrop,
        ExtraAliasInstanceArray*& apAlias)
        : pitem(apItem), pbarterData(apBarterData), isTentative(abTentative), clampedAmount(auiClamped),
          itotalCount(aiTotal), abFromContainer(abFromCont), pMenu(apMenu), realOwnerIsPlayer(abRealOwner),
          pobj(apObj), updatedTentativePlayerItems(abUpdPlayer), updatedTentativeContainerItems(abUpdCont),
          spdroppedItem(aspDrop), paliasextra(apAlias) {}
    const BGSInventoryItem*& pitem;
    BarterMenu::ItemBarterData*& pbarterData;
    bool& isTentative;
    unsigned int& clampedAmount;
    int& itotalCount;
    bool& abFromContainer;
    BarterMenu* pMenu;
    bool& realOwnerIsPlayer;
    TESBoundObject*& pobj;
    bool& updatedTentativePlayerItems;
    bool& updatedTentativeContainerItems;
    NiPointer<TESObjectREFR>& spdroppedItem;
    ExtraAliasInstanceArray*& paliasextra;
};

void BarterMenu::DoItemTransfer(unsigned int auiItemIndex, unsigned int auiAmount, bool abFromContainer)
{
    if (ConfirmingTrade) return;

    const InventoryUserUIInterfaceEntry* psourceEntry = GetInventoryItemByListIndex(abFromContainer, auiItemIndex);
    if (!psourceEntry) return;

    const BGSInventoryItem* pitem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(psourceEntry->hInvHandle);
    if (!pitem) return;

    bool isTentative = false;
    if (abFromContainer)
    {
        ContainerTentativeInv.ForEachEntry(TentativeCheckVisit(isTentative, psourceEntry));
    }
    else
    {
        PlayerTentativeInv.ForEachEntry(TentativeCheckVisit(isTentative, psourceEntry));
    }

    if (isTentative == true)
    {
        bool foundRealStack = false;
        (abFromContainer ? PlayerInv : ContainerInv).ForEachEntry(RealStackEntryVisit(pitem, psourceEntry, foundRealStack));
    }

    unsigned int clampedAmount = auiAmount;
    ClampItemAmountByWeight(*pitem, psourceEntry->QStackID(0), auiAmount, clampedAmount, abFromContainer);

    ItemBarterData* pbarterData = 0;
    if (!BarteredItems.GetAt(psourceEntry->hInvHandle, pbarterData) || !pbarterData)
    {
        pbarterData = new ItemBarterData();
    }

    bool realOwnerIsPlayer = GetPlayerOwnsItem(*pitem);
    GamePlayFormulas::SetBarterSelling(realOwnerIsPlayer);

    TESBoundObject* pobj = pitem ? pitem->QObject() : 0;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcontainer(hContainerRef);

    if (pobj && spcontainer)
    {
        NiPointer<TESObjectREFR> spdroppedItem;
        ExtraAliasInstanceArray* paliasextra = 0;
        int itotalCount = 0;
        bool updatedTentativePlayerItems = false;
        bool updatedTentativeContainerItems = false;

        psourceEntry->usStackIndexA.ForEach(BarterStackTransferVisit(
            pitem, pbarterData, isTentative, clampedAmount, itotalCount, abFromContainer, this,
            realOwnerIsPlayer, pobj, updatedTentativePlayerItems, updatedTentativeContainerItems,
            spdroppedItem, paliasextra));

        pbarterData->StackQuantityMap.ConditionalRemove(BarterZeroQuantityPred());

        bool bRemoveBarterData = false;
        if (pbarterData->StackQuantityMap.QSize() == 0)
        {
            bRemoveBarterData = true;
        }
        else
        {
            BarteredItems.SetAt(psourceEntry->hInvHandle, pbarterData);
        }

        if (updatedTentativeContainerItems) UpdateList(true);
        if (updatedTentativePlayerItems) UpdateList(false);

        for (BSTHashMap<const InventoryInterface::Handle, ItemBarterData*, BSTDefaultScatterTable>::Iterator iter = BarteredItems.begin(),
                 iterEnd = BarteredItems.end();
             iter != iterEnd; ++iter)
        {
            UpdateBarterPropertiesOnList(iter->Key, iter->Value);
        }

        MenuObj.Invoke("InvalidateLists");

        if (bRemoveBarterData)
        {
            BarteredItems.RemoveAt(psourceEntry->hInvHandle, pbarterData);
            delete pbarterData;
            pbarterData = 0;
        }

        UpdateEncumbranceAndCaps(false, 0);
        UpdateEncumbranceAndCaps(true, 0);

        MenuObj.SetMember("canInvest", Scaleform::GFx::Value(GetInvestableCaps() != 0));

        BGSSoundDescriptorForm* pSound = abFromContainer
            ? BGSPickupPutdownSounds::GetPickupSound(pobj, true)
            : BGSPickupPutdownSounds::GetPutdownSound(pobj, true);
        UIUtils::PlayMenuSound(pSound, true);
    }
}
}   // namespace ns_BarterMenu_DoItemTransfer
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
