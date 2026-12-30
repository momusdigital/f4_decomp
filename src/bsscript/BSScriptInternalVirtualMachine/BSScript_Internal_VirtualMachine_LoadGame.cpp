// src: PC_PDB_2019 0x14273a3f0
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define CACHEDERRORMESSAGE_CHARPTR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_ICachedErrorMessage.h"
#include "MemoryManager.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSTObjectArenaScrapAlloc.h"

inline void* operator new(size_t, void* apMemory) { return apMemory; }
inline void operator delete(void*, void*) {}

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long auiMilliseconds);

int BSsprintf(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

extern const char str_VM_Save_file_version_number_is_too_new_E[];
extern const char str_Failed_to_load_string_table_for_internal[54];
extern const char str_Failed_to_load_type_table_for_internal_V[52];
extern const char str_VM_tried_to_load_save_that_was_made_whil[];
extern const char str_VM_tried_to_load_save_flagged_as_invalid[];

int BSTBTreePolicy_IterateNode_lambda_51394d9e(const void* apNode, void* apFunctor);

template<class T> __forceinline void SwapVal(T& a, T& b) { T t = a; a = b; b = t; }
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual uint32_t Seek(uint64_t auiOffset, uint32_t aeSeekMode) const = 0;
    virtual uint32_t Read(uint64_t auiNumBytes, void* apBuffer) const = 0;

    template<class T>
    __forceinline uint32_t ReadValue(T& arValue) const
    {
        __declspec(align(8)) T kTemp;
        uint32_t uiErr = Read(sizeof(T), &kTemp);
        if (uiErr == 0) {
            arValue = kTemp;
        }
        return uiErr;
    }
};

struct InlineSpinLock
{
    uint32_t uiOwningThread;
    long iLockCount;

    __forceinline void Lock()
    {
        uint32_t uiThreadID = GetCurrentThreadId();
        if (uiOwningThread == uiThreadID) {
            _InterlockedIncrement(&iLockCount);
        } else {
            uint32_t uiSpinCount = 0;
            while (_InterlockedCompareExchange(&iLockCount, 1, 0) != 0) {
                if (uiSpinCount < 10000) {
                    ++uiSpinCount;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            }
            uiOwningThread = uiThreadID;
            _mm_mfence();
        }
    }

    __forceinline void Unlock()
    {
        const uint32_t uiCount = static_cast<uint32_t>(iLockCount);
        const uint32_t uiRemaining = uiCount - 1;
        if (uiRemaining == 0) {
            uiOwningThread = uiRemaining;
            _mm_mfence();
            _InterlockedCompareExchange(&iLockCount, static_cast<long>(uiRemaining), static_cast<long>(uiCount));
        } else {
            _InterlockedDecrement(&iLockCount);
        }
    }
};

template<class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static __forceinline void Acquire(T* apPointer)
    {
        apPointer->IncRef();
    }

    static __forceinline void Release(T* apPointer)
    {
        if (apPointer->DecRef() == 0) {
            apPointer->DestroySelf();
        }
    }
};

template<class T, template<class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPointer(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPointer(arOther.pPointer)
    {
        if (arOther.pPointer) {
            RefCountPolicy<T>::Acquire(arOther.pPointer);
        }
    }
    ~BSTSmartPointer()
    {
        T* p = pPointer;
        if (p) {
            RefCountPolicy<T>::Release(p);
        }
    }

    operator bool() const { return pPointer != 0; }

    T* pPointer;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        T* pItems = this->data;
        if (pItems) {
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pItems[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t AddUninitializedSlot()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    void push_back(const T& arValue)
    {
        uint32_t uiIndex = AddUninitializedSlot();
        if (uiIndex != 0xFFFFFFFFu) {
            T* pSlot = static_cast<T*>(this->data) + uiIndex;
            if (pSlot) {
                new (pSlot) T(arValue);
            }
        }
    }

    template<class Functor>
    void ConditionalRemove(Functor& arFunctor, bool abPreserveOrder);
};

template<class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() {}
    __forceinline ~BSScrapArray()
    {
        T* pItems = static_cast<T*>(data);
        if (pItems) {
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pItems[i].~T();
            }
            Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(data)[auiIndex];
    }
};

template<class T, uint32_t Size>
class BSTCommonStaticMessageQueue
{
public:
    virtual ~BSTCommonStaticMessageQueue();
    virtual bool Push(const T& arMessage) = 0;
    virtual bool TryPush(const T& arMessage) = 0;
    virtual bool Pop(T& arMessage) = 0;
};



template<class Key, class Value, class Entry, class Allocator, unsigned int PageSize, unsigned int Flags>
class BSTBTreePolicy : public Allocator
{
public:
    static const unsigned int MAX_ENTRIES = (sizeof(Entry) == 8) ? 6 : 8;

    struct Node
    {
        Entry aEntries[MAX_ENTRIES];
        Node* aChildren[MAX_ENTRIES + 1];
        uint32_t uiNumEntries;
    };

    BSTBTreePolicy() : uiSize(0), uiMaxEntries(MAX_ENTRIES), pRoot(0), pFreeList(0)
    {
        Node* pNode = static_cast<Node*>(this->Allocate(PageSize));
        pNode->uiNumEntries = 0;
        pNode->aChildren[0] = 0;
        pRoot = pNode;
    }

    ~BSTBTreePolicy();

    uint32_t uiSize;
    uint32_t uiMaxEntries;
    Node* pRoot;
    void* pFreeList;
};

template<class Key>
class BSTScrapSet
{
public:
    struct Entry
    {
        Key kKey;
    };

    typedef BSTBTreePolicy<Key, Key, Entry, BSTObjectArenaScrapAlloc, 128, 0> TreeType;

    template<class Functor>
    struct SetForEachConstShimFunctor
    {
        const Functor* pFunctor;
    };

    template<class Functor>
    void ForEach(const Functor& arFunctor) const
    {
        SetForEachConstShimFunctor<Functor> kShim = { &arFunctor };
        typedef typename TreeType::Node Node;
        Node* pNode = kTree.pRoot;
        if (pNode && pNode->uiNumEntries != 0) {
            uint32_t uiCount = pNode->uiNumEntries;
            const Entry* pEntry = pNode->aEntries;
            Node* const* pChild = pNode->aChildren;
            do {
                if (*pChild && BSTBTreePolicy_IterateNode_lambda_51394d9e(*pChild, &kShim) != 1) {
                    return;
                }
                (*kShim.pFunctor)(pEntry->kKey);
                ++pEntry;
                ++pChild;
            } while (--uiCount != 0);
            if (*pChild) {
                BSTBTreePolicy_IterateNode_lambda_51394d9e(*pChild, &kShim);
            }
        }
    }

    uint32_t size() const { return kTree.uiSize; }

    TreeType kTree;
};

namespace BSScript
{
    struct IHandleReaderWriter;
    namespace Internal { class VirtualMachine; }

    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual void PersistHandle(uint64_t aHandle) = 0;
    };

    class ErrorLogger
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3
        };

        template<class T>
        void PostError(const T& arMessage, Severity aeSeverity);

    private:
        friend class Internal::VirtualMachine;
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
    };

    template<>
    inline void ErrorLogger::PostError<char*>(char* const& arMessage, Severity aeSeverity)
    {
        Internal::CachedErrorMessageImpl<char*> kMessage(arMessage);
        PostCachedError(kMessage, aeSeverity);
    }

    template<>
    inline void ErrorLogger::PostError<const char*>(const char* const& arMessage, Severity aeSeverity)
    {
        Internal::CachedErrorMessageImpl<const char*> kMessage(arMessage);
        PostCachedError(kMessage, aeSeverity);
    }

    class Object
    {
    public:
        ~Object();
        void IncRef();
        unsigned int DecRef();
        __forceinline void DestroySelf()
        {
            this->~Object();
            operator delete(this);
        }
        static void operator delete(void* apMemory)
        {
            MemoryManager::Instance().Deallocate(apMemory, false);
        }
    };

    class Stack : public BSIntrusiveRefCounted
    {
    public:
        ~Stack();
        void IncRef()
        {
            _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount));
        }
        __forceinline void DestroySelf()
        {
            this->~Stack();
            operator delete(this);
        }
        static void operator delete(void* apMemory)
        {
            MemoryManager::Instance().Deallocate(apMemory, false);
        }
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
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
        virtual void Slot01() = 0;
        virtual void Slot02() = 0;
        virtual void Slot03() = 0;
        virtual void Slot04() = 0;
        virtual void Slot05() = 0;
        virtual void Slot06() = 0;
        virtual void Slot07() = 0;
        virtual void Slot08() = 0;
        virtual void Slot09() = 0;
        virtual void Slot10() = 0;
        virtual bool GetObjectByHandle(uint64_t aHandle, BSTSmartPointer<Object>& arObject) = 0;
        virtual void Slot12() = 0;
        virtual void Slot13() = 0;
        virtual void Slot14() = 0;
        virtual void Slot15() = 0;
        virtual void Slot16() = 0;
        virtual void Slot17() = 0;
        virtual bool GetStackByID(uint32_t auiStackID, BSTSmartPointer<Stack>& arStack) = 0;
        virtual bool LoadGame(const BSStorage& arBuffer, const IHandleReaderWriter& akHandleReaderWriter, bool& arbDataValid, bool& arbDataMissing) = 0;
    };

    namespace Internal
    {
        enum StringIndexSize
        {
            kSmall = 0,
            kLarge = 1
        };

        class ReadableStringTable
        {
        public:
            bool Init(const BSStorage& arBuffer, StringIndexSize aeSize);
            uint8_t pad[0x28];
        };

        class ReadableTypeTable
        {
        public:
            bool Init(const BSStorage& arBuffer, IVMSaveLoadInterface& arSaveLoad, IVirtualMachine& arVM);
            uint8_t pad[0x28];
        };

        class IFuncCallQuery : public BSIntrusiveRefCounted
        {
        public:
            virtual void DeleteThis(unsigned int auiFlags) = 0;
            void IncRef()
            {
                _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount));
            }
            __forceinline void DestroySelf()
            {
                DeleteThis(1);
            }
        };

        struct SuspendedStack
        {
            BSTSmartPointer<Stack> spStack;
            BSTSmartPointer<IFuncCallQuery> spFuncQuery;
        };

        namespace
        {
            class DeadlockedStacksCollectionFunctor
            {
            public:
                DeadlockedStacksCollectionFunctor(const BSTScrapSet<unsigned int>& arDeadlockedStacks)
                    : rkDeadlockedStacks(arDeadlockedStacks)
                {
                }

                const BSTScrapSet<unsigned int>& rkDeadlockedStacks;
                BSScrapArray<SuspendedStack> aCollectedStacks;
            };
        }

        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface
        {
        public:
            virtual bool LoadGame(const BSStorage& arBuffer, const IHandleReaderWriter& akHandleReaderWriter, bool& arbDataValid, bool& arbDataMissing);

        private:
            bool LoadObjectTable(const BSStorage& arBuffer, const IHandleReaderWriter& akHandleReaderWriter, unsigned int& aruiNumObjects, BSTScrapSet<unsigned __int64>& arRemovedObjects, bool& arbDataValid);
            bool LoadStructTable(const BSStorage& arBuffer, unsigned int& aruiNumStructs, bool& arbDataValid);
            bool LoadArrayTable(const BSStorage& arBuffer, unsigned int& aruiNumArrays, bool& arbDataValid);
            bool LoadStackTable(const BSStorage& arBuffer, unsigned int& aruiNumStacks, bool& arbDataValid);
            bool LoadObjects(const BSStorage& arBuffer, unsigned int auiNumObjects, bool& arbDataValid, BSTScrapSet<unsigned int>& arDeadlockedStacks);
            bool LoadStructs(const BSStorage& arBuffer, unsigned int auiNumStructs, bool& arbDataValid);
            bool LoadArrays(const BSStorage& arBuffer, unsigned int auiNumArrays, bool& arbDataValid);
            bool LoadStacks(const BSStorage& arBuffer, unsigned int auiNumStacks, bool& arbDataValid);
            bool LoadFuncMsgQueue(const BSStorage& arBuffer, bool& arbDataValid);
            bool LoadSuspendQueue(const BSStorage& arBuffer, BSTCommonStaticMessageQueue<SuspendedStack, 128>& arQueue, BSTArray<SuspendedStack, BSTArrayHeapAllocator>& arArray, bool& arbDataValid);
            bool LoadPendingLatentReturns(const BSStorage& arBuffer, bool& arbDataValid);
            bool LoadQueuedUnbindArray(const BSStorage& arBuffer, bool& arbDataValid);
            bool LoadEventRelays(const BSStorage& arBuffer, const IHandleReaderWriter& akHandleReaderWriter, bool& arbDataValid);
            bool SuspendStack(Stack* apStack, const BSTSmartPointer<IFuncCallQuery>& arFuncQuery);
            bool AllStacksFrozen() const;

            struct PersistFunctor
            {
                VirtualMachine* pVM;
                void operator()(uint64_t aHandle) const
                {
                    pVM->pHandlePolicy->PersistHandle(aHandle);
                }
            };

            uint8_t pad0020[0x60];
            ErrorLogger* pErrorLogger;                                  // 0x0080 (r15 + 0x0068)
            uint8_t pad0088[0x10];
            IObjectHandlePolicy* pHandlePolicy;                         // 0x0098
            uint8_t pad00a0[0x1a0];
            BSSpinLock kFuncMsgQueueLock;                               // 0x0240 (r15 + 0x0228)
            uint8_t pad0248[0xbae8];
            BSSpinLock kSuspendLock;                                    // 0xbd30 (r15 + 0xbd18)
            BSTCommonStaticMessageQueue<SuspendedStack, 128>* pSuspendQueue1; // 0xbd38 (r15 + 0xbd20)
            BSTArray<SuspendedStack, BSTArrayHeapAllocator>* pSuspendArray1;  // 0xbd40 (r15 + 0xbd28)
            BSTCommonStaticMessageQueue<SuspendedStack, 128>* pSuspendQueue2; // 0xbd48 (r15 + 0xbd30)
            BSTArray<SuspendedStack, BSTArrayHeapAllocator>* pSuspendArray2;  // 0xbd50 (r15 + 0xbd38)
            BSSpinLock kStructTableLock;                                // 0xbd58 (r15 + 0xbd40)
            uint8_t padbd60[0x64];
            BSSpinLock kActiveStackLock;                                // 0xbdc4 (r15 + 0xbdac)
            uint8_t padbdcc[0x1c];
            BSTSmartPointer<Stack> spActiveStack;                       // 0xbde8 (r15 + 0xbdd0)
            uint32_t uiActiveStackFlag;                                 // 0xbdf0 (r15 + 0xbdd8)
            uint8_t padbdf4[0x04];
            BSSpinLock kObjectTableLock;                                // 0xbdf8 (r15 + 0xbde0)
            uint8_t padbe00[0x58];
            BSSpinLock kStackTableLock;                                 // 0xbe58 (r15 + 0xbe40)
            uint8_t padbe60[0x20];
            BSSpinLock kArrayTableLock;                                 // 0xbe80 (r15 + 0xbe68)
            uint8_t padbe88[0x20];
            BSSpinLock kQueuedObjectsLock;                              // 0xbea8 (r15 + 0xbe90)
            BSTArray<BSTSmartPointer<Object> > aQueuedObjects;          // 0xbeb0 (r15 + 0xbe98)
            uint8_t padbec8[0xc8];
            InlineSpinLock kQueuedUnbindLock;                           // 0xbf90 (r15 + 0xbf78)
            uint8_t padbf98[0x18];
            InlineSpinLock kEventRelayLock;                             // 0xbfb0 (r15 + 0xbf98)
            uint8_t padbfb8[0x30];
            uint16_t usSaveVersion;                                     // 0xbfe8 (r15 + 0xbfd0)
            uint8_t padbfea[0x26];
            ReadableStringTable kStringTable;                           // 0xc010 (r15 + 0xbff8)
            ReadableTypeTable kTypeTable;                               // 0xc038 (r15 + 0xc020)
        };

        bool VirtualMachine::LoadGame(const BSStorage& arBuffer, const IHandleReaderWriter& akHandleReaderWriter, bool& arbDataValid, bool& arbDataMissing)
        {
            usSaveVersion = 0;
            bool bSuccess = (arBuffer.ReadValue(usSaveVersion) == 0);
            arbDataMissing = !(bSuccess && usSaveVersion != 0xFFFF);
            if (!arbDataMissing) {
                if (usSaveVersion > 3) {
                    char serrorString[1024];
                    BSsprintf(serrorString, sizeof(serrorString), str_VM_Save_file_version_number_is_too_new_E, 3, static_cast<unsigned int>(usSaveVersion));
                    pErrorLogger->PostError<char*>(serrorString, ErrorLogger::ERR_ERROR);
                    bSuccess = false;
                } else if (bSuccess) {
                    bSuccess = kStringTable.Init(arBuffer, (usSaveVersion >= 3) ? kLarge : kSmall);
                    if (!bSuccess) {
                        pErrorLogger->PostError(str_Failed_to_load_string_table_for_internal, ErrorLogger::ERR_ERROR);
                    } else if (!kTypeTable.Init(arBuffer, *this, *this)) {
                        bSuccess = false;
                        pErrorLogger->PostError(str_Failed_to_load_type_table_for_internal_V, ErrorLogger::ERR_ERROR);
                    }

                    BSTScrapSet<unsigned __int64> kobjectsToLoadBaseDataOn;
                    BSTScrapSet<unsigned int> kpossiblyDeadlockedStacks;

                    {
                        BSAutoLock<BSSpinLock> kObjectLock(kObjectTableLock);
                        BSAutoLock<BSSpinLock> kStructLock(kStructTableLock);
                        BSAutoLock<BSSpinLock> kArrayLock(kArrayTableLock);
                        BSAutoLock<BSSpinLock> kStackLock(kStackTableLock);

                        unsigned int uiobjectCount = 0;
                        unsigned int uistructCount = 0;
                        unsigned int uiarrayCount = 0;
                        unsigned int uistackCount = 0;

                        bSuccess = bSuccess
                            && LoadObjectTable(arBuffer, akHandleReaderWriter, uiobjectCount, kobjectsToLoadBaseDataOn, arbDataValid)
                            && LoadStructTable(arBuffer, uistructCount, arbDataValid)
                            && LoadArrayTable(arBuffer, uiarrayCount, arbDataValid)
                            && LoadStackTable(arBuffer, uistackCount, arbDataValid)
                            && LoadObjects(arBuffer, uiobjectCount, arbDataValid, kpossiblyDeadlockedStacks)
                            && LoadStructs(arBuffer, uistructCount, arbDataValid)
                            && LoadArrays(arBuffer, uiarrayCount, arbDataValid)
                            && LoadStacks(arBuffer, uistackCount, arbDataValid);
                    }

                    PersistFunctor kPersist = { this };
                    kobjectsToLoadBaseDataOn.ForEach(kPersist);

                    {
                        BSAutoLock<BSSpinLock> kLock(kFuncMsgQueueLock);
                        bSuccess = bSuccess && LoadFuncMsgQueue(arBuffer, arbDataValid);
                    }

                    {
                        BSAutoLock<BSSpinLock> kLock(kSuspendLock);
                        bSuccess = bSuccess
                            && LoadSuspendQueue(arBuffer, *pSuspendQueue2, *pSuspendArray2, arbDataValid)
                            && LoadSuspendQueue(arBuffer, *pSuspendQueue1, *pSuspendArray1, arbDataValid);
                    }

                    {
                        BSAutoLock<BSSpinLock> kLock(kActiveStackLock);
                        bSuccess = bSuccess && (arBuffer.ReadValue(uiActiveStackFlag) == 0);
                        if (bSuccess && uiActiveStackFlag != 0) {
                            uint32_t uiStackID;
                            if (arBuffer.ReadValue(uiStackID) == 0) {
                                arbDataValid = GetStackByID(uiStackID, spActiveStack) && arbDataValid;
                            } else {
                                bSuccess = false;
                            }
                        }
                        if (usSaveVersion >= 2) {
                            bSuccess = bSuccess && LoadPendingLatentReturns(arBuffer, arbDataValid);
                        }
                    }

                    {
                        BSAutoLock<BSSpinLock> kLock(kQueuedObjectsLock);
                        uint32_t uiNumQueued = 0;
                        bSuccess = bSuccess && (arBuffer.ReadValue(uiNumQueued) == 0);
                        for (uint32_t i = 0; i < uiNumQueued && bSuccess; ++i) {
                            uint64_t hObject;
                            bSuccess = bSuccess && (arBuffer.ReadValue(hObject) == 0);
                            if (bSuccess) {
                                BSTSmartPointer<Object> pobj;
                                arbDataValid = GetObjectByHandle(hObject, pobj) && arbDataValid;
                                if (pobj.pPointer) {
                                    aQueuedObjects.push_back(pobj);
                                }
                            }
                        }
                    }

                    {
                        kQueuedUnbindLock.Lock();
                        bSuccess = bSuccess && LoadQueuedUnbindArray(arBuffer, arbDataValid);
                        kQueuedUnbindLock.Unlock();
                    }

                    {
                        kEventRelayLock.Lock();
                        bSuccess = bSuccess && LoadEventRelays(arBuffer, akHandleReaderWriter, arbDataValid);
                        kEventRelayLock.Unlock();
                    }

                    if (kpossiblyDeadlockedStacks.size() > 0) {
                        BSAutoLock<BSSpinLock> kLock(kSuspendLock);
                        DeadlockedStacksCollectionFunctor kfunctor(kpossiblyDeadlockedStacks);
                        pSuspendArray2->ConditionalRemove(kfunctor, true);
                        pSuspendArray1->ConditionalRemove(kfunctor, true);

                        uint32_t uiDrainCount = (kfunctor.aCollectedStacks.size / 2) + 1;
                        bool bQueue2Empty = false;
                        bool bQueue1Empty = false;
                        for (uint32_t i = 0; i < uiDrainCount && (!bQueue2Empty || !bQueue1Empty); ++i) {
                            SuspendedStack kstack;
                            if (!bQueue1Empty && pSuspendQueue1->Pop(kstack)) {
                                pSuspendArray1->push_back(kstack);
                            } else {
                                bQueue1Empty = true;
                            }
                            if (!bQueue2Empty && pSuspendQueue2->Pop(kstack)) {
                                pSuspendArray2->push_back(kstack);
                            } else {
                                bQueue2Empty = true;
                            }
                        }

                        for (uint32_t i = 0; i < kfunctor.aCollectedStacks.size; ++i) {
                            SuspendedStack& kEntry = kfunctor.aCollectedStacks[i];
                            if (kLock.pLock) SuspendStack(kEntry.spStack.pPointer, kEntry.spFuncQuery); else SuspendStack(kEntry.spStack.pPointer, kEntry.spFuncQuery);

                            SwapVal(pSuspendQueue2, pSuspendQueue1);
                            SwapVal(pSuspendArray2, pSuspendArray1);
                        }
                    }

                    if (!AllStacksFrozen()) {
                        pErrorLogger->PostError<const char*>(str_VM_tried_to_load_save_that_was_made_whil, ErrorLogger::ERR_ERROR);
                        bSuccess = false;
                    }
                }
            } else {
                pErrorLogger->PostError<const char*>(str_VM_tried_to_load_save_flagged_as_invalid, ErrorLogger::ERR_ERROR);
                bSuccess = false;
            }
            return bSuccess;
        }
    }
}
