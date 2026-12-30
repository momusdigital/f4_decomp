#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSPINLOCK_INLINE_LOCK
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSTArray_inst.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_IVirtualMachine.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/ScrapHeap.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x14274a990 (function name, parameters and the locals)
// src: PDB 1.10.155 (class, struct, member and template names; layouts of the stand-in types; untouched ranges are gaps)

struct MemoryContextScope
{
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS) { etMemContextS = c; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };
}

// src: PC_PDB_2019 (class name)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, unsigned char* apBuffer) const;    // 0x20

    // src: PC_PDB_2019 0x140444740, 0x1413c74c0 bssystem/bsstorage.h:177-186
    // Q14: The three Read buffers in LoadSuspendQueue are eight-byte aligned.
    // Read into a temporary so a failed read leaves the destination unchanged.
    template <class T>
    BSStorageDefs::ErrorCode Read(T& arkValue) const
    {
        __declspec(align(8)) unsigned char ucbytes[sizeof(T)];
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), ucbytes);
        if (eResult == BSStorageDefs::kSuccess)
            memcpy(&arkValue, ucbytes, sizeof(T));
        return eResult;
    }
};

// src: PDB 1.10.155 (Acquire and Release): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }

    // src: PC_PDB_2019 0x1413485b0, 0x1426ee8b0
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor and the assignments)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefCountPolicy<T>::Acquire(arOther.pPtr);
    }
    ~BSTSmartPointer() { ReleaseRef(); }

    void ReleaseRef()
    {
        T* p = pPtr;
        RefCountPolicy<T>::Release(p);
    }

    // src: PC_PDB_2019 0x14275d2c0
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* pNew = aRhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                RefCountPolicy<T>::Acquire(pNew);
            pPtr = pNew;
            RefCountPolicy<T>::Release(pOld);
        }
        return *this;
    }

    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            RefCountPolicy<T>::Release(pOld);
        }
    }

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 0x141b107a0
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicyT
{
    unsigned int Hash(const TLookup& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        return uiCRC;
    }
};

template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : public TKVStorage<TLookup, TStored>
{
    // src: PC_PDB_2019 0x14275ba40 (the entry's destructor clears the link; the storage's members release after)
    __forceinline ~BSTScatterTableEntry() { pNext = 0; }

    const TLookup& QKey() const { return TKVStorage<TLookup, TStored>::Key; }
    const TStored& QValue() const { return TKVStorage<TLookup, TStored>::Value; }

    BSTScatterTableEntry* pNext;
};


template <class TLookup, class TStored, template <class, class> class TKVStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, HashToIndex, GetAt and ConditionalRemoveAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;
    typedef typename TTraits::LookupType LookupType;
    typedef typename TTraits::StoredType StoredType;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    // src: PC_PDB_2019 (bscore/bstscattertable.h: HashToEntry 0x142767420, QTerminatorAddr)
    EntryType* HashToEntry(EntryType* apTable, unsigned int auiHashValue) const { return apTable + HashToIndex(auiHashValue); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const { return apTable + HashToIndex(auiHashValue); }
    EntryType* QTerminatorAddr() const { return pTerminator; }

    // src: PC_PDB_2019 0x142764b40 (BSTScatterTableKernel::GetAt, the entry lookup)
    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const LookupType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != QTerminatorAddr());
            }
        }
        return pFound;
    }

    // src: PC_PDB_2019 0x1427527a0 (BSTScatterTableKernel::GetAt<TValue>)
    template <class TValue>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const LookupType& aKey, TValue& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        bool bFound = (pEntry != 0);
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table)
template <class TTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::LookupType LookupType;
    typedef typename TTraits::StoredType StoredType;
    typedef typename TTraits::EntryType EntryType;

    EntryType* pTable;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>,
                                      TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicyT,
                                      BSTScatterTableHeapAllocator, 8>
{
};

template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases)
template <class TTraits>
class BSTHashMapBase : public TTraits, public TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

};

template <class TLookup, class TStored, class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable> >
{
};




// src: PDB 1.10.155 (class template BSTObjectArena: the base, the members, Page, Iterator, PageEnd, Reserve, Add, Begin and End)
template <class T, class TAllocator, unsigned int PageCapacity>
class BSTObjectArena : protected TAllocator
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * PageCapacity];
        Page* pNext;
    };

    struct Iterator
    {
        T* pCurrPos;
        Page* pCurrPage;

        Iterator() {}
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }

        Iterator& operator++()
        {
            ++pCurrPos;
            if (reinterpret_cast<const char*>(pCurrPos) >= PageEnd(pCurrPage))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = reinterpret_cast<T*>(pCurrPage->cBuffer);
            }
            return *this;
        }

        T& operator*() { return *pCurrPos; }
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    static const char* PageEnd(const Page* apPage) { return reinterpret_cast<const char*>(&apPage->pNext); }

private:
    // src: PC_PDB_2019 0x1416fbf60
    void* Reserve()
    {
        if (!pCurr || pCurrAddPos == PageEnd(pCurr))
        {
            Page* pPage;
            if (pAvail)
            {
                pPage = pAvail;
                pAvail = pAvail->pNext;
            }
            else
            {
                pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
            }
            if (pPage)
            {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
            }
            pCurr = pPage;
            pCurrAddPos = reinterpret_cast<char*>(pPage);
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<char*>(pPage);
        }

        ++Size;
        char* pSpace = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        return pSpace;
    }

public:
    // src: PC_PDB_2019 0x142761e40 (BSTObjectArena<unsigned int,...>::Add(unsigned int&&), bscore/bstobjectarena.h:185-188)
    unsigned int Add(T&& amValue)
    {
        new (Reserve()) T(static_cast<T&&>(amValue));
        return Size - 1;
    }

    unsigned int QSize() const { return Size; }

    Iterator Begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? End() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : (T*)0, pHead);
    }

    // src: PDB 1.10.155 (BSTObjectArena::begin and ::end, the range-for pair over Begin and End)
    Iterator begin() const { return Begin(); }
    Iterator end() const { return End(); }

    Iterator End() const
    {
        T* pPos = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr)
        {
            const char* apEnd = PageEnd(pCurr);
            if (reinterpret_cast<const char*>(pPos) >= apEnd)
            {
                Page* apNext = pCurr->pNext;
                if (apNext)
                    pPos = reinterpret_cast<T*>(apNext->cBuffer);
            }
        }
        return Iterator(pPos, 0);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PDB 1.10.155 (class template BSTCommonStaticMessageQueue: the virtual destructor and the push)
template <class T, unsigned int SIZE>
class BSTCommonStaticMessageQueue
{
public:
    virtual ~BSTCommonStaticMessageQueue();
    virtual bool AddMessage(const T& arMessage);   // slot 1
};

namespace BSScript
{
    class Stack;

    // src: PDB 1.10.155 (the size, 0x30)
    class Object
    {
        friend class Internal::VirtualMachine;

    private:
        void UnlockForRunning(Stack* apStack);
    };

    // src: PDB 1.10.155 (members VarType and uiValue, the size, 0x10)
    class Variable
    {
    public:
        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;

        unsigned __int64 VarType;
        unsigned __int64 uiValue;
    };

    // src: PDB 1.10.155 (members at their offsets, the size, 0x40)
    class StackFrame
    {
    public:
        Stack& rkParent;
        StackFrame* pPreviousFrame;
        char cPad10[0x28 - 0x10];
        Variable kSelf;
    };

    // src: PDB 1.10.155 (base, members at their offsets)
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        ~Stack();
        bool PopFrame();

        char cPad004[0x60 - 0x4];
        StackFrame* pTop;          // 60
        char cPad068[0x80 - 0x68];
        unsigned int uiStackID;    // 80

        // src: PC_PDB_2019 (BSScript::Stack::QStackID)
        unsigned int QStackID() const { return uiStackID; }
        // src: PC_PDB_2019 (BSScript::Stack::QTopFrame)
        StackFrame* QTopFrame() const { return pTop; }
    };

    class IVMObjectBindInterface
    {
    public:
        virtual ~IVMObjectBindInterface();
    };

    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void GetSize() const;
        virtual void GetPosition() const;
        virtual void Seek() const;
        virtual void Unk04() const;
        virtual void Unk05() const;
        virtual void Unk06() const;
        virtual void Unk07() const;
        virtual void Unk08() const;
        virtual void Unk09() const;
        virtual void Unk10() const;
        virtual void Unk11() const;
        virtual void Unk12() const;
        virtual void Unk13() const;
        virtual void Unk14() const;
        virtual void Unk15() const;
        virtual void Unk16() const;
        virtual void Unk17() const;
        virtual bool GetStackByID(unsigned int auiStackID, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& arStack) const;   // slot 18 (+0x90)
    };

    class IVMDebugInterface
    {
    public:
        virtual ~IVMDebugInterface();
    };

    namespace Internal
    {
        class IFuncCallQuery : public BSIntrusiveRefCounted
        {
        public:
            virtual ~IFuncCallQuery();

            static bool ReadQuery(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoad, IVirtualMachine& akVM,
                                  bool& arbValid, BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount>& arQuery);
        };

        // src: PDB 1.10.155 (members, the size, 0x10)
        struct SuspendedStack
        {
            bool ReadStack(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoad, IVirtualMachine& akVM, bool& arbValid);

            BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStack;                   // 00
            BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> spFuncCallQuery;  // 08
        };

        // src: PC_PDB_2019 0x142730a50
        // @f4-second-body 0x142730a50
        bool SuspendedStack::ReadStack(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoad, IVirtualMachine& akVM, bool& arbValid)
        {
            unsigned int uiStackID = 0;
            bool bResult = akStorage.Read(uiStackID) == BSStorageDefs::kSuccess;
            arbValid = akSaveLoad.GetStackByID(uiStackID, spStack) && spStack.pPtr && arbValid;
            bool bHasQuery = false;
            bResult = bResult && akStorage.Read(bHasQuery) == BSStorageDefs::kSuccess;
            if (bResult && bHasQuery)
                bResult = IFuncCallQuery::ReadQuery(akStorage, akSaveLoad, akVM, arbValid, spFuncCallQuery);
            else
                spFuncCallQuery.Reset();
            return bResult;
        }

        typedef BSTHashMap<unsigned int, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>,
                           BSTDefaultScatterTable<unsigned int, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> > >
            StackMap;

        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface, public IVMDebugInterface
        {
        private:
            bool LoadSuspendQueue(const BSStorage& akStorage, BSTCommonStaticMessageQueue<SuspendedStack, 128>& akTargetQueue,
                                  BSTArray<SuspendedStack, BSTArrayHeapAllocator>& akTargetOverflow, bool& arbDataValid);
            void EmptyStack(Stack* apStack);

        public:
            char cPad0028[0xbd58 - 0x28];
            BSSpinLock kRunningStacksLock;   // bd58
            StackMap kAllRunningStacks;      // bd60
        };
    }
}

namespace BSScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 0x1427425b0 (BSScript::Internal::VirtualMachine::EmptyStack, same unit; inlined into LoadSuspendQueue)
        // @f4-second-body 0x1427425b0
        void VirtualMachine::EmptyStack(Stack* apStack)
        {
            StackFrame* pFrame = apStack->QTopFrame();
            while (pFrame)
            {
                const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& spSelf = pFrame->kSelf.AsObjectReference();
                if (spSelf.pPtr)
                    spSelf->UnlockForRunning(apStack);
                pFrame = pFrame->pPreviousFrame;
                apStack->PopFrame();
            }
        }

        // src: PC_PDB_2019 0x14274a990
        bool VirtualMachine::LoadSuspendQueue(const BSStorage& akStorage, BSTCommonStaticMessageQueue<SuspendedStack, 128>& akTargetQueue,
                                              BSTArray<SuspendedStack, BSTArrayHeapAllocator>& akTargetOverflow, bool& arbDataValid)
        {
            MemoryContextScope kContext(0x12);
            unsigned int uiCount = 0;
            bool bResult = akStorage.Read(uiCount) == BSStorageDefs::kSuccess;
            SuspendedStack ksuspendedStack;
            BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> kinvalidStacks;
            for (unsigned int i = 0; i < uiCount && bResult; ++i)
            {
                bool bmsgValid = true;
                bResult = ksuspendedStack.ReadStack(akStorage, *this, *this, bmsgValid);
                if (bResult && bmsgValid)
                {
                    if (!akTargetQueue.AddMessage(ksuspendedStack))
                    {
                        unsigned int uiIndex;
                        {
                            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&akTargetOverflow);
                            uiIndex = akTargetOverflow.AddUninitialized(functor, akTargetOverflow.capacity, sizeof(SuspendedStack));
                        }
                        if (uiIndex != 0xFFFFFFFF)
                        {
                            SuspendedStack* pItem = static_cast<SuspendedStack*>(akTargetOverflow.data) + uiIndex;
                            if (pItem)
                                new (pItem) SuspendedStack(ksuspendedStack);
                        }
                    }
                }
                else
                {
                    PostCachedErrorToLogger(CachedErrorMessageImpl<const char*>("Failed to read suspended stack from save game"), ErrorLogger::ERR_ERROR);
                    arbDataValid = false;
                    if (ksuspendedStack.spStack.pPtr)
                        kinvalidStacks.Add(ksuspendedStack.spStack->QStackID());
                }
            }

            if (kinvalidStacks.QSize() > 0)
            {
                BSAutoLock<BSSpinLock> kLock(kRunningStacksLock);
                for (unsigned int uiStackID : kinvalidStacks)
                {
                    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStack;
                    if (kAllRunningStacks.GetAt(kAllRunningStacks.pTable, kAllRunningStacks.Hash(uiStackID), uiStackID, spStack) && spStack.pPtr)
                    {
                        EmptyStack(spStack.GetPtr());
                        // src: PC_PDB_2019 0x14274a990, inlined removal of a running stack
                        typedef StackMap::TableType::EntryType EntryType;
                        unsigned int uiHashValue = kAllRunningStacks.Hash(uiStackID);
                        if (kAllRunningStacks.pTable)
                        {
                            EntryType* pEntry = kAllRunningStacks.HashToEntry(kAllRunningStacks.pTable, uiHashValue);
                            if (pEntry->pNext)
                            {
                                EntryType* pPrevious = 0;
                                do
                                {
                                    if (pEntry->QKey() == uiStackID)
                                    {
                                        EntryType* pNext = pEntry->pNext;
                                        if (pNext == kAllRunningStacks.QTerminatorAddr())
                                        {
                                            if (pPrevious)
                                                pPrevious->pNext = kAllRunningStacks.QTerminatorAddr();
                                            pEntry->EntryType::~EntryType();
                                        }
                                        else
                                        {
                                            pEntry->EntryType::~EntryType();
                                            memcpy_s(pEntry, sizeof(EntryType), pNext, sizeof(EntryType));
                                            pNext->pNext = 0;
                                        }
                                        ++kAllRunningStacks.uiFree;
                                        break;
                                    }
                                    pPrevious = pEntry;
                                    pEntry = pEntry->pNext;
                                } while (pEntry != kAllRunningStacks.QTerminatorAddr());
                            }
                        }
                    }
                }
            }
            return bResult;
        }
    }
}
