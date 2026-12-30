// Functions of bsscript/BSScriptObjectBindPolicy in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/FixedStr.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSStorage.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "enums/BSContainer.h"

// @f4 0x1426e2200  bsscript/BSScriptObjectBindPolicy.cpp:480
namespace ns_BSScript_ObjectBindPolicy_GetBoundInfoDiff {

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear(bool abFreeMemory);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& auiCRC, unsigned __int64 auiData, uint32_t auiStart);
}

class MemoryManager {
public:
    static MemoryManager& Instance();
    void Deallocate(void* apBlock, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
    template <class T>
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(&apPtr->uiRefCount) == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr)
    {
        if (arPtr.pPtr) {
            RefManager::Acquire(arPtr.pPtr);
        }
    }
    ~BSTSmartPointer()
    {
        if (pPtr) {
            RefManager::Release(pPtr);
        }
    }
    // Class-level heap operators: the game's deleting destructor frees through the memory manager.
    static void operator delete(void* apBlock) { MemoryManager::Instance().Deallocate(apBlock, false); }
    static void* operator new(size_t, void* apPlace) { return apPlace; }
    static void operator delete(void*, void*) {}
    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr);

    T* pPtr;
};

// An array that keeps a single item in place and shares a heap block for more.
template <class T>
class BSTSmallSharedArray {
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1) {
            Local()->~T();
        }
    }

    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arRhs)
    {
        if (arRhs.uiSize == 1) {
            if (uiSize == 1) {
                *Local() = *arRhs.Local();
            } else {
                new (Local()) T(*arRhs.Local());
            }
        } else {
            if (uiSize == 1) {
                Local()->~T();
            }
            kData.pHeap = arRhs.kData.pHeap;
        }
        uiSize = arRhs.uiSize;
        return *this;
    }

    template <class Allocator>
    void CopyTo(BSTArray<T, Allocator>& arArray) const;

    T* Local() { return reinterpret_cast<T*>(&kData.pLocal); }
    const T* Local() const { return reinterpret_cast<const T*>(&kData.pLocal); }

    uint32_t uiSize;
    union {
        void* pHeap;
        void* pLocal;
    } kData;
};


template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

struct BSTDefaultScatterTable;

// Stand-in for BSTHashMap<Key, Value, BSTDefaultScatterTable>; layout from the engine's scatter table.
template <class Key, class Value, class Table>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;

    Entry* GetEntry(const Key& akKey) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    bool GetValue(const Key& akKey, Value& arValue) const
    {
        Entry* pEntry = GetEntry(akKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->value;
        }
        return bFound;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    uint64_t unk20;
    Entry* pEntries;
};

namespace BSScript {
    class BoundScript {
    public:
        ~BoundScript() { ClearProperties(); }
        static void operator delete(void* apBlock) { MemoryManager::Instance().Deallocate(apBlock, false); }
        void ClearProperties();

        volatile long uiRefCount;
        BSFixedString kName;
    };

    class IObjectHandlePolicy {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(uint32_t auiType, unsigned __int64 auiHandle) const;
        virtual bool GetHandleType(unsigned __int64 auiHandle, uint32_t& auiType) const;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const;
        virtual unsigned __int64 EmptyHandle() const;
    };

    class IVirtualMachine {
    public:
        virtual void vf00();
        virtual void vf01();
        virtual void vf02();
        virtual void vf03();
        virtual void vf04();
        virtual void vf05();
        virtual void vf06();
        virtual void vf07();
        virtual void vf08();
        virtual void vf09();
        virtual void vf10();
        virtual void vf11();
        virtual void vf12();
        virtual void vf13();
        virtual void vf14();
        virtual void vf15();
        virtual void vf16();
        virtual void vf17();
        virtual void vf18();
        virtual void vf19();
        virtual void vf20();
        virtual void vf21();
        virtual void vf22();
        virtual void vf23();
        virtual void vf24();
        virtual void vf25();
        virtual void vf26();
        virtual void vf27();
        virtual void vf28();
        virtual void vf29();
        virtual void vf30();
        virtual void vf31();
        virtual void vf32();
        virtual void vf33();
        virtual void vf34();
        virtual void vf35();
        virtual void vf36();
        virtual void vf37();
        virtual void vf38();
        virtual void vf39();
        virtual void vf40();
        virtual void vf41();
        virtual void vf42();
        virtual void vf43();
        virtual void vf44();
        virtual void vf45();
        virtual void vf46();
        virtual void vf47();
        virtual void vf48();
        virtual void vf49();
        virtual void vf50();
        virtual IObjectHandlePolicy& GetObjectHandlePolicy() const;
    };

    class IVMObjectBindInterface;

    class ObjectBindPolicy {
    public:
        virtual ~ObjectBindPolicy();

        void GetBoundInfoDiff(unsigned __int64 auiCObjHandle, BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >& arBoundScripts) const;

        IVirtualMachine* pVM;
        IVMObjectBindInterface* pBindInterface;
        mutable BSSpinLock kAttachedScriptsLock;
        BSTHashMap<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >, BSTDefaultScatterTable> kAttachedScripts;
    };
}

// The thread's memory-context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory-context id for the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x1426e2200
void BSScript::ObjectBindPolicy::GetBoundInfoDiff(unsigned __int64 auiCObjHandle, BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >& arBoundScripts) const
{
    MemoryContextScope kScope(0x16);
    arBoundScripts.Clear(true);
    if (auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle()) {
        BSAutoLock<BSSpinLock> kLock(kAttachedScriptsLock);
        BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > attachedScripts;
        if (kAttachedScripts.GetValue(auiCObjHandle, attachedScripts)) {
            attachedScripts.CopyTo(arBoundScripts);
        }
    }
}
}   // namespace ns_BSScript_ObjectBindPolicy_GetBoundInfoDiff

// @f4 0x1426e23b0  bsscript/BSScriptObjectBindPolicy.cpp:503
namespace ns_BSScript_ObjectBindPolicy_GetSingleBoundInfo {
// src: PC_PDB_2019 0x1426e23b0

// The current thread's memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// The memory context scope: switches the thread's context id and restores it on exit.
struct MemoryContextGuard {
    MemoryContextGuard(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextGuard() { etMemContextS = uiSaved; }
    uint32_t uiSaved;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aValue, unsigned int auiStart);
}

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    ~BSFixedString();
    bool operator==(const BSFixedString& a) const { return pData == a.pData; }
    void* pData;
};

namespace BSScript {
// src: PC_PDB_2019 (class name)
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t auiType, unsigned __int64 auiHandle) const = 0;
    virtual bool GetHandleType(unsigned __int64 auiHandle, uint32_t& auiType) const = 0;
    virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const = 0;
    virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const = 0;
    virtual unsigned __int64 EmptyHandle() const = 0;
    virtual unsigned __int64 GetHandleForObject(uint32_t auiType, const void* apObject) const = 0;
    virtual bool HasParent(unsigned __int64 auiHandle) const = 0;
    virtual unsigned __int64 GetParentHandle(unsigned __int64 auiHandle) const = 0;
};

// src: PC_PDB_2019 (class name); only the slots used here are named.
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk50();
    virtual IObjectHandlePolicy& GetObjectHandlePolicy();
};

}

namespace BSScript {
// src: PC_PDB_2019 (class name)
class BoundScript {
public:
    ~BoundScript() { ClearProperties(); }
    void ClearProperties();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

    uint32_t uiRefCount;        // +0x00
    BSFixedString kObjName;     // +0x08
    uint32_t uiFlags;           // +0x10
};
}

// src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* p) { _InterlockedIncrement((long*)&p->uiRefCount); }
    template <class T>
    static __forceinline void Release(T* p)
    {
        if (_InterlockedDecrement((long*)&p->uiRefCount) == 0) {
            p->~T();
            T::operator delete(p);
        }
    }
};

// src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& a) : pObject(a.pObject)
    {
        if (a.pObject) RefManager::Acquire(a.pObject);
    }
    ~BSTSmartPointer()
    {
        if (pObject) RefManager::Release(pObject);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& a);
    BSTSmartPointer& operator=(T* a)
    {
        if (pObject != a) {
            T* pOld = pObject;
            pObject = a;
            if (a) RefManager::Acquire(a);
            if (pOld) RefManager::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }
    operator bool() const { return pObject != 0; }
    T* pObject;
};

// BSTSmartPointer<BSScript::BoundScript>'s scalar deleting destructor (??_G).
void* BSTSmartPointer_scalar_deleting_dtor_BoundScript(void* apThis, unsigned int auiFlags);

// src: PC_PDB_2019 (class name)
template <class T>
class BSTSmallSharedArray {
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1) {
            Local().~T();
        }
    }
    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& a)
    {
        if (a.uiSize == 1) {
            if (uiSize == 1) {
                Local() = a.Local();
            } else {
                new (&kLocal) T(a.Local());
            }
        } else {
            if (uiSize == 1) {
                BSTSmartPointer_scalar_deleting_dtor_BoundScript(&kLocal, 0);
            }
            pHeap = a.pHeap;
        }
        uiSize = a.uiSize;
        return *this;
    }
    T& Local() { return *reinterpret_cast<T*>(&kLocal); }
    const T& Local() const { return *reinterpret_cast<const T*>(&kLocal); }
    T* data() { return uiSize > 1 ? pHeap : &Local(); }
    T& operator[](uint32_t i) { return data()[i]; }
    uint32_t size() const { return uiSize; }

    uint32_t uiSize;
    union {
        T* pHeap;
        uint64_t kLocal;
    };
};

// src: PC_PDB_2019 (class name)
template <class K>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef Hash hasher;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    entry_type* pSentinel;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
struct BSTScatterTable : BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> kernel_type;
    typedef typename kernel_type::entry_type entry_type;
    typedef typename kernel_type::key_type key_type;
    typedef typename kernel_type::mapped_type mapped_type;

    entry_type* Find(const key_type& aKey) const
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        entry_type* pResult = 0;
        if (pEntries) {
            entry_type* p = &pEntries[uiHash & (this->uiCapacity - 1)];
            if (p && p->pNext) {
                do {
                    if (p->key == aKey) {
                        pResult = p;
                        break;
                    }
                    p = p->pNext;
                } while (p && p != this->pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(const key_type& aKey, mapped_type& aValue) const
    {
        entry_type* p = Find(aKey);
        bool bFound = p != 0;
        if (bFound) {
            aValue = p->value;
        }
        return bFound;
    }

    void* pAllocator;
    entry_type* pEntries;
};

// The word in front of the table.
struct BSTScatterTableHeader {
    void* unk00;
};

// src: PC_PDB_2019 (class name)
template <class K, class V>
class BSTHashMap : public BSTScatterTableHeader, public BSTScatterTable<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
};

namespace BSScript {
class IVMObjectBindInterface;

// src: PC_PDB_2019 (class name)
class MergedBoundScript {
public:
    MergedBoundScript(const BSTSmartPointer<BoundScript>& apChild, const BSTSmartPointer<BoundScript>& apParent)
        : pkChildScript(apChild), pkParentScript(apParent) {}
    BSTSmartPointer<BoundScript> pkChildScript;
    BSTSmartPointer<BoundScript> pkParentScript;
};

// src: PC_PDB_2019 (class name)
class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();

    MergedBoundScript GetSingleBoundInfo(unsigned __int64 auiCObjHandle, const BSFixedString& asObjName) const;

    IVirtualMachine* pVM;                       // +0x08
    IVMObjectBindInterface* pBindInterface;     // +0x10
    mutable BSSpinLock kAttachedScriptsLock;    // +0x18
    BSTHashMap<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BoundScript> > > kAttachedScripts;  // +0x20
};

// src: PC_PDB_2019 0x1426e23b0
MergedBoundScript ObjectBindPolicy::GetSingleBoundInfo(unsigned __int64 auiCObjHandle, const BSFixedString& asObjName) const
{
    MemoryContextGuard kContext(0x16);
    const unsigned __int64 uiEmptyHandle = pVM->GetObjectHandlePolicy().EmptyHandle();
    BSTSmartPointer<BoundScript> spChild;
    BSTSmartPointer<BoundScript> spParent;
    if (auiCObjHandle != uiEmptyHandle) {
        {
            BSAutoLock<BSSpinLock> kLock(kAttachedScriptsLock);
            BSTSmallSharedArray<BSTSmartPointer<BoundScript> > boundArray;
            if (kAttachedScripts.GetAt(auiCObjHandle, boundArray)) {
                for (uint32_t i = 0; i < boundArray.size() && !spChild; ++i) {
                    if (boundArray[i]->kObjName == asObjName) {
                        spChild = boundArray[i].get();
                    }
                }
            }
            if (!spChild || (spChild->uiFlags & 7) == 1) {
                const unsigned __int64 uiParent = pVM->GetObjectHandlePolicy().GetParentHandle(auiCObjHandle);
                if (uiParent != uiEmptyHandle && kAttachedScripts.GetAt(uiParent, boundArray)) {
                    for (uint32_t i = 0; i < boundArray.size() && !spParent; ++i) {
                        if (boundArray[i]->kObjName == asObjName) {
                            spParent = boundArray[i].get();
                        }
                    }
                }
            }
        }
        if (spChild && (spChild->uiFlags & 7) == 3) {
            spChild = 0;
        }
    }
    return MergedBoundScript(spChild, spParent);
}
}
}   // namespace ns_BSScript_ObjectBindPolicy_GetSingleBoundInfo

// @f4 0x1426e2870  bsscript/BSScriptObjectBindPolicy.cpp:558
namespace ns_BSScript_ObjectBindPolicy_GetInitialPropertyValues {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};


namespace BSStringPool
{
    class Entry;
}


struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSScript
{
    class BoundScript;
    class Object;

    class TypeInfo
    {
    public:
        uint64_t uiRawType;   // guessed name
    };

    class Variable
    {
    public:
        ~Variable() { Cleanup(); }

        TypeInfo VarType;
        unsigned __int64 uiValue;

    private:
        void Cleanup();
    };

    // The scripts bound to one object, merged with their parent scripts.
    class MergedBoundScript
    {
    public:
        ~MergedBoundScript();

        BSTSmartPointer<BoundScript> spChildScript;    // guessed name
        BSTSmartPointer<BoundScript> spParentScript;   // guessed name
    };
}

// ---- Scrap hash map: only what the function uses --------------------------------------------------------------

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Entry>
class BSTScatterTableScrapAllocator
{
public:
    void Deallocate(Entry* apMemory) { pHeap->Deallocate(apMemory); }

    ScrapHeap* pHeap;   // guessed name
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:   // private in the game (pdb AEAA); public here so the caller can reach it
    // Destroys every used entry and, when asked, frees the table.
    template <class Functor>
    void KillTable(Functor& aFunctor, bool abFreeMemory)
    {
        typedef typename Traits::entry_type Entry;
        Entry* entry = pTable;
        if (entry)
        {
            for (unsigned remaining = this->uiSize; remaining--; ++entry)
            {
                if (entry->pNext)
                {
                    aFunctor(entry->key, entry->value);
                    entry->pNext = 0;
                    entry->~Entry();
                }
            }
            if (abFreeMemory)
            {
                this->Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        }
        else
            this->uiSize = 0;
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

    typename Traits::entry_type* pTable;
};

// The table's NoOpFunctor for this map; the symbol map does not bind it (a shared empty function).
void BSTScatterTableKernel_NoOpFunctor_Variable(const BSFixedString&, const BSScript::Variable&);

template <class Key, class Value>
class BSTScrapHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableScrapAllocator<Entry>, 8> > Table;

    uint64_t uiUnknown00;   // meaning unknown
    Table kTable;
};

// ---- Script policies ------------------------------------------------------------------------------------------

namespace BSScript
{
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& auiType) const = 0;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const = 0;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const = 0;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const = 0;   // guessed name
        virtual unsigned __int64 EmptyHandle() const = 0;                              // guessed name
    };

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        // Slots 0x08 to 0x190 are not used here.
        virtual void UnknownVirtual08(); virtual void UnknownVirtual10(); virtual void UnknownVirtual18(); virtual void UnknownVirtual20();
        virtual void UnknownVirtual28(); virtual void UnknownVirtual30(); virtual void UnknownVirtual38(); virtual void UnknownVirtual40();
        virtual void UnknownVirtual48(); virtual void UnknownVirtual50(); virtual void UnknownVirtual58(); virtual void UnknownVirtual60();
        virtual void UnknownVirtual68(); virtual void UnknownVirtual70(); virtual void UnknownVirtual78(); virtual void UnknownVirtual80();
        virtual void UnknownVirtual88(); virtual void UnknownVirtual90(); virtual void UnknownVirtual98(); virtual void UnknownVirtualA0();
        virtual void UnknownVirtualA8(); virtual void UnknownVirtualB0(); virtual void UnknownVirtualB8(); virtual void UnknownVirtualC0();
        virtual void UnknownVirtualC8(); virtual void UnknownVirtualD0(); virtual void UnknownVirtualD8(); virtual void UnknownVirtualE0();
        virtual void UnknownVirtualE8(); virtual void UnknownVirtualF0(); virtual void UnknownVirtualF8(); virtual void UnknownVirtual100();
        virtual void UnknownVirtual108(); virtual void UnknownVirtual110(); virtual void UnknownVirtual118(); virtual void UnknownVirtual120();
        virtual void UnknownVirtual128(); virtual void UnknownVirtual130(); virtual void UnknownVirtual138(); virtual void UnknownVirtual140();
        virtual void UnknownVirtual148(); virtual void UnknownVirtual150(); virtual void UnknownVirtual158(); virtual void UnknownVirtual160();
        virtual void UnknownVirtual168(); virtual void UnknownVirtual170(); virtual void UnknownVirtual178(); virtual void UnknownVirtual180();
        virtual void UnknownVirtual188(); virtual void UnknownVirtual190();
        virtual IObjectHandlePolicy& GetObjectHandlePolicy() = 0;   // guessed name
    };

    class IVMObjectBindInterface;

    class ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();

        void GetInitialPropertyValues(unsigned __int64 auiCObjHandle, const BSFixedString& asObjName,
                                      BSTScrapHashMap<BSFixedString, Variable>& arkPropertyValues,
                                      unsigned int& aruiFailedConversionCount) const;
        MergedBoundScript GetSingleBoundInfo(unsigned __int64 auiCObjHandle, const BSFixedString& asObjName) const;

    protected:
        virtual void EnsureBaseDataLoaded(unsigned __int64 auiCObjHandle) = 0;
        virtual void ObjectNoLongerNeeded(unsigned __int64 auiCObjHandle) = 0;
        virtual void AddBoundInfoImpl(unsigned __int64 auiCObjHandle) = 0;
        virtual void ClearBoundInfoImpl(unsigned __int64 auiCObjHandle) = 0;
        virtual void ClearDiskLoadedBoundInfoImpl(unsigned __int64 auiCObjHandle) = 0;
        virtual void ClearAllBoundInfoImpl() = 0;
        virtual void UnknownVirtual38();   // not used here
        virtual void UnknownVirtual40();   // not used here
        virtual void UnknownVirtual48();   // not used here
        virtual void UnknownVirtual50();   // not used here
        virtual void UnknownVirtual58();   // not used here
        virtual void UnknownVirtual60();   // not used here
        virtual void ResolveProperties(unsigned __int64 auiCObjHandle, const BSTSmartPointer<Object>& arObject,
                                       const BSTSmartPointer<BoundScript>& arBoundScript, bool abUnknown) = 0;
        virtual void ConvertProperties(unsigned __int64 auiCObjHandle, const BSTSmartPointer<BoundScript>& arBoundScript,
                                       bool abUnknown, BSTScrapHashMap<BSFixedString, Variable>& arkPropertyValues,
                                       unsigned int& aruiFailedConversionCount) const = 0;
        virtual void ConvertProperties(unsigned __int64 auiCObjHandle, const MergedBoundScript& arMergedScript,
                                       bool abUnknown, BSTScrapHashMap<BSFixedString, Variable>& arkPropertyValues,
                                       unsigned int& aruiFailedConversionCount) const = 0;

    public:
        IVirtualMachine* pVM;
        IVMObjectBindInterface* pBindInterface;
    };
}

// src: PC_PDB_2019 0x1426e2870
void BSScript::ObjectBindPolicy::GetInitialPropertyValues(unsigned __int64 auiCObjHandle, const BSFixedString& asObjName,
                                                          BSTScrapHashMap<BSFixedString, Variable>& arkPropertyValues,
                                                          unsigned int& aruiFailedConversionCount) const
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(22), false, 0, 0);
    arkPropertyValues.kTable.KillTable(BSTScatterTableKernel_NoOpFunctor_Variable, true);
    aruiFailedConversionCount = 0;
    if (auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle())
    {
        MergedBoundScript kmergedScript = GetSingleBoundInfo(auiCObjHandle, asObjName);
        if (kmergedScript.spChildScript.pPtr || kmergedScript.spParentScript.pPtr)
            ConvertProperties(auiCObjHandle, kmergedScript, false, arkPropertyValues, aruiFailedConversionCount);
    }
}
}   // namespace ns_BSScript_ObjectBindPolicy_GetInitialPropertyValues

// @f4 0x1426e3080  bsscript/BSScriptObjectBindPolicy.cpp:655
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_ObjectBindPolicy_AddBoundInfo {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

namespace BSCRC32
{
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

inline bool operator==(const BSFixedString& a, const BSFixedString& b) { return a.pData == b.pData; }

namespace BSScript
{
    class BoundScript;
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr) { if (arPtr.pPtr) arPtr.pPtr->IncRef(); }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && p->DecRefInline() == 0)
            delete p;
    }

    __forceinline void DestroyInline()
    {
        T* p = pPtr;
        if (p && p->DecRefInline() == 0)
            delete p;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr);

    __forceinline const BSTSmartPointer& AssignInline(const BSTSmartPointer& arPtr)
    {
        T* pOldPtr = pPtr;
        if (arPtr.pPtr != pOldPtr)
        {
            T* apPtr = arPtr.pPtr;
            if (apPtr) apPtr->IncRef();
            pPtr = apPtr;
            if (pOldPtr && pOldPtr->DecRefInline() == 0)
                delete pOldPtr;
        }
        return *this;
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

// BSTSmartPointer<BSScript::BoundScript>'s scalar deleting destructor (??_G).
void* BSTSmartPointer_scalar_deleting_dtor_BoundScript(void* apThis, unsigned int auiFlags);

namespace BSScript
{
    class BoundScript : public BSIntrusiveRefCounted
    {
    public:
        ~BoundScript() { ClearProperties(); }
        static void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

        void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
        unsigned int DecRefInline() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

        void ClearProperties();
        static void MakeDiff(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arResult, const BoundScript& arSource);
        static void Copy(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arResult, const BoundScript& arSource);

        BSFixedString sClassName;   // +0x08
        unsigned int eDiffType : 3; // +0x10
        unsigned int uiOther : 29;
    };
}

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    explicit BSTArray(uint32_t auiReserve)
    {
        BSTArrayAllocatorFunctor<TAllocator> kFunctor(this);
        InitialReserve(kFunctor, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        T* pData = static_cast<T*>(this->QBuffer());
        if (pData)
        {
            uint32_t n = this->size;
            for (uint32_t i = 0; i < n; ++i)
                pData[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }

    uint32_t QSize() const { return size; }
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(this->data)[i]; }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<TAllocator> kFunctor(this);
            uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        }
        if (uiIndex != 0xFFFFFFFF)
            new (&static_cast<T*>(this->data)[uiIndex]) T(arItem);
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            reinterpret_cast<T*>(InternalStorage)->DestroyInline();
    }

    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arOther)
    {
        if (arOther.uiSize == 1)
        {
            if (uiSize == 1)
                *reinterpret_cast<T*>(InternalStorage) = *reinterpret_cast<const T*>(arOther.InternalStorage);
            else
                new (InternalStorage) T(*reinterpret_cast<const T*>(arOther.InternalStorage));
        }
        else
        {
            if (uiSize == 1)
                BSTSmartPointer_scalar_deleting_dtor_BoundScript(reinterpret_cast<T*>(InternalStorage), 0);
            pExternalStorage = arOther.pExternalStorage;
        }
        uiSize = arOther.uiSize;
        return *this;
    }

    template <class TInit>
    void Add(const TInit& arItemInitializer);
    template <class TAllocator>
    void CopyFrom(const BSTArray<T, TAllocator>& arArray);

    T& operator[](unsigned int aiIndex) { return QPtr()[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return QPtr()[aiIndex]; }
    unsigned int QSize() const { return uiSize; }
    T* QPtr() { return uiSize > 1 ? pExternalStorage : reinterpret_cast<T*>(InternalStorage); }
    const T* QPtr() const { return uiSize > 1 ? pExternalStorage : reinterpret_cast<const T*>(InternalStorage); }

    unsigned int uiSize;
    union
    {
        T* pExternalStorage;
        unsigned char InternalStorage[sizeof(T)];
    };
};

template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const TLookup& aKey, const TStored& aValue) : Key(aKey), Value(aValue) {}
    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : public TKVStorage<TLookup, TStored>
{
    BSTScatterTableEntry(const TLookup& aKey, const TStored& aValue, BSTScatterTableEntry* apNext)
        : TKVStorage<TLookup, TStored>(aKey, aValue), pNext(apNext)
    {
    }
    TStored& QValue() { return this->Value; }
    const TLookup& QKey() const { return this->Key; }
    const TStored& QValue() const { return this->Value; }

    BSTScatterTableEntry* pNext;
};


template <class TLookup, class TStored, template <class, class> class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType&) {}
    };

    unsigned int HashToIndex(unsigned int auiHash) const { return auiHash & (uiSize - 1); }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = apTable + HashToIndex(aHashValue);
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
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValueHandler)
    {
        if (!apTable)
            return false;

        unsigned int uiMask = uiSize - 1;
        EntryType* pBucket = apTable + (auiHashValue & uiMask);
        if (!pBucket->pNext)
        {
            new (pBucket) EntryType(aKey, aValue, pTerminator);
            --uiFree;
            return true;
        }

        EntryType* pCurr = pBucket;
        do
        {
            if (pCurr->QKey() == aKey)
            {
                arPreviousValueHandler(pCurr->QValue());
                pCurr->QValue() = aValue;
                return true;
            }
            pCurr = pCurr->pNext;
        } while (pCurr != pTerminator);

        unsigned int uiCurFree = uiFree;
        EntryType* pFree = 0;
        if (uiCurFree == 0)
            return false;

        do
        {
            uiLastFree = (uiLastFree - 1) & uiMask;
            EntryType* pCandidate = apTable + uiLastFree;
            if (!pCandidate->pNext)
                pFree = pCandidate;
        } while (!pFree);

        uiFree = uiCurFree - 1;

        EntryType* pHome = apTable + HashToIndex(this->Hash(pBucket->QKey()));
        if (pBucket == pHome)
        {
            new (pFree) EntryType(aKey, aValue, pBucket->pNext);
            pBucket->pNext = pFree;
        }
        else
        {
            EntryType* pPrev = pHome;
            while (pPrev->pNext != pBucket)
                pPrev = pPrev->pNext;

            memcpy_s(pFree, sizeof(EntryType), pBucket, sizeof(EntryType));
            pPrev->pNext = pFree;

            new (pBucket) EntryType(aKey, aValue, pTerminator);
        }
        return true;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = KernelType::GetAt(pTable, this->Hash(aKey), aKey);
        bool bFound = (pEntry != 0);
        if (bFound) aValue = pEntry->QValue();
        return bFound;
    }

    template <class TFunctor>
    __forceinline bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValue)
    {
        unsigned int uiHash = this->Hash(aKey);
        while (!KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue))
            Rehash();
        return true;
    }

private:
    void Rehash();

public:
    EntryType* pTable;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>,
                                                                         TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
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

template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool GetAt(const KeyType& aKey, ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    __forceinline bool SetAt(const KeyType& aKey, const ValueType& aValue)
    {
        typename TableType::KernelType::NoOpPreviousValueFunctor functor;
        return this->SetAtImpl(aKey, aValue, functor);
    }
};

template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace BSScript
{
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& auiType) const = 0;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const = 0;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const = 0;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const = 0;
        virtual unsigned __int64 EmptyHandle() const = 0;
        virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject) const = 0;
        virtual bool HasParent(unsigned __int64 auiHandle) const = 0;
    };

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void unk01();
        virtual void unk02();
        virtual void unk03();
        virtual void unk04();
        virtual void unk05();
        virtual void unk06();
        virtual void unk07();
        virtual void unk08();
        virtual void unk09();
        virtual void unk10();
        virtual void unk11();
        virtual void unk12();
        virtual void unk13();
        virtual void unk14();
        virtual void unk15();
        virtual void unk16();
        virtual void unk17();
        virtual void unk18();
        virtual void unk19();
        virtual void unk20();
        virtual void unk21();
        virtual void unk22();
        virtual void unk23();
        virtual void unk24();
        virtual void unk25();
        virtual void unk26();
        virtual void unk27();
        virtual void unk28();
        virtual void unk29();
        virtual void unk30();
        virtual void unk31();
        virtual void unk32();
        virtual void unk33();
        virtual void unk34();
        virtual void unk35();
        virtual void unk36();
        virtual void unk37();
        virtual void unk38();
        virtual void unk39();
        virtual void unk40();
        virtual void unk41();
        virtual void unk42();
        virtual void unk43();
        virtual void unk44();
        virtual void unk45();
        virtual void unk46();
        virtual void unk47();
        virtual void unk48();
        virtual void unk49();
        virtual void unk50();
        virtual IObjectHandlePolicy& GetObjectHandlePolicy();
    };

    struct IVMObjectBindInterface;

    class ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();
        virtual void unk01();
        virtual void unk02();
        virtual void AddBoundInfoImpl(unsigned __int64 auiCObjHandle);

        void AddBoundInfo(unsigned __int64 auiCObjHandle, const BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >& akBoundScripts);

        IVirtualMachine* pVM;                          // +0x08
        IVMObjectBindInterface* pBindInterface;        // +0x10
        BSSpinLock kAttachedScriptsLock;               // +0x18
        BSTHashMap<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >, BSTDefaultScatterTable> kAttachedScripts;   // +0x20
    };
}

// src: PC_PDB_2019 0x1426e3080
void BSScript::ObjectBindPolicy::AddBoundInfo(unsigned __int64 auiCObjHandle, const BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >& akBoundScripts)
{
    if (auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle())
    {
        MemoryContextScope scope(0x16);
        BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > kaddedScripts(akBoundScripts.QSize());
        BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> pitem;
        bool bHasParent = pVM->GetObjectHandlePolicy().HasParent(auiCObjHandle);
        for (unsigned int i = 0; i < akBoundScripts.QSize(); ++i)
        {
            if (bHasParent)
            {
                BoundScript::MakeDiff(pitem, *akBoundScripts[i].pPtr);
                if (pitem->eDiffType != 2)
                    kaddedScripts.Add(pitem);
            }
            else if (akBoundScripts[i]->eDiffType != 3)
            {
                BoundScript::Copy(pitem, *akBoundScripts[i].pPtr);
                pitem->eDiffType = 0;
                kaddedScripts.Add(pitem);
            }
        }

        if (kaddedScripts.QSize() > 0)
        {
            BSAutoLock<BSSpinLock> lock(kAttachedScriptsLock);
            BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > attachedScripts;
            if (kAttachedScripts.GetAt(auiCObjHandle, attachedScripts))
            {
                for (unsigned int i = 0; i < kaddedScripts.QSize(); ++i)
                {
                    bool bFound = false;
                    for (unsigned int j = 0; !bFound && j < attachedScripts.QSize(); ++j)
                    {
                        bFound = attachedScripts[j]->sClassName == kaddedScripts[i]->sClassName;
                        if (bFound)
                            attachedScripts[j].AssignInline(kaddedScripts[i]);
                    }
                    if (!bFound)
                        attachedScripts.Add(kaddedScripts[i]);
                }
            }
            else
            {
                if (lock.pLock) attachedScripts.CopyFrom(kaddedScripts); else attachedScripts.CopyFrom(kaddedScripts);
            }
            kAttachedScripts.SetAt(auiCObjHandle, attachedScripts);
        }
        AddBoundInfoImpl(auiCObjHandle);
    }
}
}   // namespace ns_BSScript_ObjectBindPolicy_AddBoundInfo
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1426e3670  bsscript/BSScriptObjectBindPolicy.cpp:725
namespace ns_BSScript_ObjectBindPolicy_ClearBoundInfo {
// src: PC_PDB_2019 0x14131cbc0

// The current thread's memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// The memory context scope: switches the thread's context id and restores it on exit.
struct MemoryContextGuard {
    MemoryContextGuard(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextGuard() { etMemContextS = uiSaved; }
    uint32_t uiSaved;
};

struct MemoryContextScope {
    void Enter(uint32_t auiContext)
    {
        uiSaved = etMemContextS;
        etMemContextS = auiContext;
    }
    void Leave() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aValue, unsigned int auiStart);
}

namespace BSScript {
// src: PC_PDB_2019 (class name)
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t auiType, unsigned __int64 auiHandle) const = 0;
    virtual bool GetHandleType(unsigned __int64 auiHandle, uint32_t& auiType) const = 0;
    virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const = 0;
    virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const = 0;
    virtual unsigned __int64 EmptyHandle() const = 0;
    virtual unsigned __int64 GetHandleForObject(uint32_t auiType, const void* apObject) const = 0;
    virtual bool HasParent(unsigned __int64 auiHandle) const = 0;
};

// src: PC_PDB_2019 (class name); only the slots used here are named.
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk50();
    virtual IObjectHandlePolicy& GetObjectHandlePolicy();
};

class IVMObjectBindInterface {
public:
    virtual ~IVMObjectBindInterface();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void RemoveAllBoundObjects(unsigned __int64 auiHandle);
};
class BoundScript;
}

// BSTSmartPointer<BSScript::BoundScript>'s scalar deleting destructor (??_G).
void* BSTSmartPointer_scalar_deleting_dtor_BoundScript(void* apThis, unsigned int auiFlags);

// src: PC_PDB_2019 (class name)
template <class T>
class BSTSmallSharedArray {
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1) {
            BSTSmartPointer_scalar_deleting_dtor_BoundScript(&kLocal, 0);
        }
    }

    void Clear();

    uint32_t uiSize;
    union {
        T* pHeap;
        uint64_t kLocal;
    };
};

// src: PC_PDB_2019 (class name)
template <class K>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }
};


// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef Hash hasher;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    // Moves the removed entry's value out.
    struct AlwaysMatchExtractValueFunctor {
        mapped_type* pValue;
    };

    template <class F>
    __declspec(noalias) bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& aKey, F& aFunctor);

    void* unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    uint32_t unk14;
    entry_type* pSentinel;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
struct BSTScatterTable : BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> kernel_type;

    bool RemoveAndExtract(const typename kernel_type::key_type& aKey, typename kernel_type::mapped_type& aValue)
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        typename kernel_type::AlwaysMatchExtractValueFunctor kFunctor = { &aValue };
        return this->ConditionalRemoveAt(pEntries, uiHash, aKey, kFunctor);
    }

    typename kernel_type::entry_type* pEntries;
};

// The word in front of the table.
struct BSTScatterTableHeader {
    void* unk00;
};

// src: PC_PDB_2019 (class name)
template <class K, class V>
class BSTHashMap : public BSTScatterTableHeader, public BSTScatterTable<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
public:
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8>
        traits_type;

};

// src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer();
    T* pObject;
};

namespace BSScript {
// src: PC_PDB_2019 (class name)
class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void ClearBoundInfoImpl(unsigned __int64 auiCObjHandle);

    void ClearBoundInfo(unsigned __int64 auiCObjHandle);

    IVirtualMachine* pVM;                       // +0x08
    IVMObjectBindInterface* pBindInterface;     // +0x10
    BSSpinLock kAttachedScriptsLock;            // +0x18
    BSTHashMap<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BoundScript> > > kAttachedScripts;  // +0x20
};

// src: PC_PDB_2019 0x1426e3670
void ObjectBindPolicy::ClearBoundInfo(unsigned __int64 auiCObjHandle)
{
    if (auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle()) {
        ClearBoundInfoImpl(auiCObjHandle);
        MemoryContextGuard kContext(0x16);
        BSAutoLock<BSSpinLock> kLock(kAttachedScriptsLock);
        pBindInterface->RemoveAllBoundObjects(auiCObjHandle);
        BSTSmallSharedArray<BSTSmartPointer<BoundScript> > attachedScripts;
        kAttachedScripts.RemoveAndExtract(auiCObjHandle, attachedScripts);
        attachedScripts.Clear();
    }
}
}
}   // namespace ns_BSScript_ObjectBindPolicy_ClearBoundInfo

// @f4 0x1426e37c0  bsscript/BSScriptObjectBindPolicy.cpp:748
namespace ns_BSScript_ObjectBindPolicy_ClearAllDiskLoadedBoundInfo {


template <typename T, typename Alloc, int N>
struct BSTObjectArena : public BSTObjectArenaScrapAllocBase {
    struct Chunk {
        T items[N];
        Chunk* next;
    };
    Chunk* headBlock;
    Chunk** tailPtr;
    Chunk* tailBlock;
    void* unk20;
    void* curEnd;
    T* cur;
    unsigned int count;
    unsigned int unk44;

    BSTObjectArena() {
        headBlock = 0;
        tailPtr = &headBlock;
        tailBlock = 0;
        unk20 = 0;
        curEnd = 0;
        cur = 0;
        count = 0;
    }
    ~BSTObjectArena();
};

struct CopyHandlesFunctor {
    BSTObjectArena<unsigned __int64, BSTObjectArenaScrapAlloc, 32>* arena;
    CopyHandlesFunctor(BSTObjectArena<unsigned __int64, BSTObjectArenaScrapAlloc, 32>& a) : arena(&a) {}
};

extern void BSTScatterTableBase_ForEachImpl_ObjBindPolicyInternal(const void* map, CopyHandlesFunctor& fn);

namespace BSScript {
struct ObjectBindPolicy {
    unsigned char unk0[0x18];
    BSSpinLock lock;
    unsigned char unk20[8];
    unsigned char map[0x28];

    void ClearAllDiskLoadedBoundInfo();
    void ClearDiskLoadedBoundInfo(unsigned __int64 handle);
};
}

// src: PC_PDB_2019 0x1426e37c0
void BSScript::ObjectBindPolicy::ClearAllDiskLoadedBoundInfo() {
    BSAutoLock<BSSpinLock> guard(lock);
    BSTObjectArena<unsigned __int64, BSTObjectArenaScrapAlloc, 32> kallHandles;
    CopyHandlesFunctor kcopyHandleFunctor(kallHandles);
    BSTScatterTableBase_ForEachImpl_ObjBindPolicyInternal(map, kcopyHandleFunctor);
    BSTObjectArena<unsigned __int64, BSTObjectArenaScrapAlloc, 32>::Chunk* blk = kallHandles.headBlock;
    unsigned int rem = kallHandles.count;
    unsigned __int64* p = kallHandles.cur;
    unsigned __int64* end = (unsigned __int64*)((char*)blk + 0x100);
    while (rem != 0) {
        rem--;
        ClearDiskLoadedBoundInfo(*p);
        p++;
        if (p >= end) {
            blk = blk->next;
            if (blk) {
                p = blk->items;
                end = (unsigned __int64*)((char*)blk + 0x100);
            }
        }
    }
}
}   // namespace ns_BSScript_ObjectBindPolicy_ClearAllDiskLoadedBoundInfo

// @f4 0x1426e38d0  bsscript/BSScriptObjectBindPolicy.cpp:763
namespace ns_BSScript_ObjectBindPolicy_ClearAllBoundInfo {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* l) throw() : lock(l) { lock->Lock(0); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct IObjectHandlePolicy
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void* Get30();
};

struct IVirtualMachine
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual IObjectHandlePolicy* Get198();
};

struct Pair
{
    void* first;
    void* second;
};

struct Table
{
    void BSTScatterTableBase_KillTable_ClearBoundInfoFunctor(Pair* pair, int zero) throw();
};

struct ObjectBindPolicy
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void Get30();
    IVirtualMachine* holder;         // 0x08
    void* field10;          // 0x10
    BSSpinLock lock;        // 0x18
    char pad20[8];
    Table table;  // 0x28

    void BSScript_ObjectBindPolicy_ClearAllBoundInfo();
};

void ObjectBindPolicy::BSScript_ObjectBindPolicy_ClearAllBoundInfo()
{
    ScopedMemoryContext memoryContext(0x16);
    Get30();
    BSAutoLock guard(&lock);
    void* result = holder->Get198()->Get30();
    Pair kclearInfoFunctor;
    kclearInfoFunctor.first = field10;
    kclearInfoFunctor.second = result;
    table.BSTScatterTableBase_KillTable_ClearBoundInfoFunctor(&kclearInfoFunctor, 0);
}
}   // namespace ns_BSScript_ObjectBindPolicy_ClearAllBoundInfo

// @f4 0x1426e39a0  bsscript/BSScriptObjectBindPolicy.cpp:778
namespace ns_BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo {
// src: PC_PDB_2019 0x1426e39a0

// The current thread's memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// The memory context scope: switches the thread's context id and restores it on exit.
struct MemoryContextGuard {
    MemoryContextGuard(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextGuard() { etMemContextS = uiSaved; }
    uint32_t uiSaved;
};

struct MemoryContextScope {
    void Enter(uint32_t auiContext)
    {
        uiSaved = etMemContextS;
        etMemContextS = auiContext;
    }
    void Leave() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aValue, unsigned int auiStart);
}

namespace BSScript {
// src: PC_PDB_2019 (class name)
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t auiType, unsigned __int64 auiHandle) const = 0;
    virtual bool GetHandleType(unsigned __int64 auiHandle, uint32_t& auiType) const = 0;
    virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const = 0;
    virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const = 0;
    virtual unsigned __int64 EmptyHandle() const = 0;
    virtual unsigned __int64 GetHandleForObject(uint32_t auiType, const void* apObject) const = 0;
    virtual bool HasParent(unsigned __int64 auiHandle) const = 0;
};

// src: PC_PDB_2019 (class name); only the slots used here are named.
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk50();
    virtual IObjectHandlePolicy& GetObjectHandlePolicy();
};

class IVMObjectBindInterface {
public:
    virtual ~IVMObjectBindInterface();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void RemoveAllBoundObjects(unsigned __int64 auiHandle);
    virtual void RemoveAllDiskLoadedBoundObjects(unsigned __int64 auiHandle);
};
class BoundScript;
}

// BSTSmartPointer<BSScript::BoundScript>'s scalar deleting destructor (??_G).
void* BSTSmartPointer_scalar_deleting_dtor_BoundScript(void* apThis, unsigned int auiFlags);

// src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& a) : pObject(a.pObject)
    {
        if (a.pObject) _InterlockedIncrement((long*)a.pObject);
    }
    ~BSTSmartPointer();
    const BSTSmartPointer& operator=(const BSTSmartPointer& a);
    T* pObject;
};

// BSTSmartPointer<BSScript::BoundScript>'s scalar deleting destructor (??_G).
void* BSTSmartPointer_scalar_deleting_dtor_BoundScript(void* apThis, unsigned int auiFlags);

// src: PC_PDB_2019 (class name)
template <class T>
class BSTSmallSharedArray {
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1) {
            BSTSmartPointer_scalar_deleting_dtor_BoundScript(&kLocal, 0);
        }
    }
    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& a)
    {
        if (a.uiSize == 1) {
            if (uiSize == 1) {
                Local() = a.Local();
            } else {
                new (&kLocal) T(a.Local());
            }
        } else {
            if (uiSize == 1) {
                BSTSmartPointer_scalar_deleting_dtor_BoundScript(&kLocal, 0);
            }
            pHeap = a.pHeap;
        }
        uiSize = a.uiSize;
        return *this;
    }
    T& Local() { return *reinterpret_cast<T*>(&kLocal); }
    const T& Local() const { return *reinterpret_cast<const T*>(&kLocal); }

    void Clear();

    uint32_t uiSize;
    union {
        T* pHeap;
        uint64_t kLocal;
    };
};

// src: PC_PDB_2019 (class name)
template <class K>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef Hash hasher;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor {
    };

    template <class F>
    __declspec(noalias) bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& aKey, F& aFunctor);

    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    entry_type* pSentinel;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
struct BSTScatterTable : BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> kernel_type;
    typedef typename kernel_type::entry_type entry_type;
    typedef typename kernel_type::key_type key_type;
    typedef typename kernel_type::mapped_type mapped_type;

    entry_type* Find(const key_type& aKey) const
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        entry_type* pResult = 0;
        if (pEntries) {
            entry_type* p = &pEntries[uiHash & (this->uiCapacity - 1)];
            if (p && p->pNext) {
                do {
                    if (p->key == aKey) {
                        pResult = p;
                        break;
                    }
                    p = p->pNext;
                } while (p && p != this->pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(const key_type& aKey, mapped_type& aValue) const
    {
        entry_type* p = Find(aKey);
        bool bFound = p != 0;
        if (bFound) {
            aValue = p->value;
        }
        return bFound;
    }

    bool Remove(const key_type& aKey)
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        typename kernel_type::AlwaysMatchFunctor kFunctor;
        return this->ConditionalRemoveAt(pEntries, uiHash, aKey, kFunctor);
    }

    void* pAllocator;
    entry_type* pEntries;
};

// The word in front of the table.
struct BSTScatterTableHeader {
    void* unk00;
};

// src: PC_PDB_2019 (class name)
template <class K, class V>
class BSTHashMap : public BSTScatterTableHeader, public BSTScatterTable<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
};

namespace BSScript {
// src: PC_PDB_2019 (class name)
class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void ClearBoundInfoImpl(unsigned __int64 auiCObjHandle);
    virtual void ClearDiskLoadedBoundInfoImpl(unsigned __int64 auiCObjHandle);
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual bool IsIgnoringClear(unsigned __int64 auiCObjHandle);

    void ClearDiskLoadedBoundInfo(unsigned __int64 auiCObjHandle);

    IVirtualMachine* pVM;                       // +0x08
    IVMObjectBindInterface* pBindInterface;     // +0x10
    BSSpinLock kAttachedScriptsLock;            // +0x18
    BSTHashMap<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BoundScript> > > kAttachedScripts;  // +0x20
};

// src: PC_PDB_2019 0x1426e39a0
void ObjectBindPolicy::ClearDiskLoadedBoundInfo(unsigned __int64 auiCObjHandle)
{
    if (!IsIgnoringClear(auiCObjHandle) && auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle()) {
        MemoryContextGuard kContext(0x16);
        ClearDiskLoadedBoundInfoImpl(auiCObjHandle);
        BSAutoLock<BSSpinLock> kLock(kAttachedScriptsLock);
        pBindInterface->RemoveAllDiskLoadedBoundObjects(auiCObjHandle);
        BSTSmallSharedArray<BSTSmartPointer<BoundScript> > boundArray;
        if (kAttachedScripts.GetAt(auiCObjHandle, boundArray)) {
            kAttachedScripts.Remove(auiCObjHandle);
            boundArray.Clear();
        }
    }
}
}
}   // namespace ns_BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo

// @f4 0x1426e3c40  bsscript/BSScriptObjectBindPolicy.cpp:839
namespace ns_BSScript_ObjectBindPolicy_HandleLoadedBinding {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
class BSFixedString;

enum MEM_CONTEXT { kScriptContext = 22 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

namespace BSScript {
class Object;
class IVirtualMachine;
typedef BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

struct IVMObjectBindInterface {
    virtual ~IVMObjectBindInterface();
    virtual uint64_t GetObjectHandle(const ObjectPtr& object) = 0;
    virtual bool TypeCanBeBound(const BSFixedString& typeName, uint64_t handle) = 0;
    virtual void BindObject(const ObjectPtr& object, uint64_t handle, bool attached) = 0;
    virtual void HandleLoadedBinding(const ObjectPtr& object, uint64_t handle, bool attached) = 0;
};

class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();
    void HandleLoadedBinding(const ObjectPtr& object, uint64_t handle, bool attached);

private:
    IVirtualMachine* vm;
    IVMObjectBindInterface* bindInterface;
};

// src: PC_PDB_2019 0x1426e3c40
void ObjectBindPolicy::HandleLoadedBinding(const ObjectPtr& apObj, uint64_t auiCObjHandle, bool abLoadedFromDisk)
{
    AutoMemContext context(kScriptContext);
    if (bindInterface)
        bindInterface->HandleLoadedBinding(apObj, auiCObjHandle, abLoadedFromDisk);
}
}
}   // namespace ns_BSScript_ObjectBindPolicy_HandleLoadedBinding

// @f4 0x1426e3e90  bsscript/BSScriptObjectBindPolicy.cpp:888
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_ObjectBindPolicy_FillBoundInfoBuffer {
// src: PC_PDB_2019 0x1426e3e90
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};


namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0
};

struct StreamBuffer
{
    void* pStart;
    void* pEnd;
    char* pCurrent;
};
}


class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual void Seek();
    virtual void Read();
    virtual BSStorageDefs::ErrorCode Write(uint64_t auiNumBytes, const char* apBytes);

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);

    template <class T>
    __forceinline BSStorageDefs::ErrorCode WriteValue(T aValue)
    {
        BSStorageDefs::ErrorCode error;
        if (UseStreamBuffer && upStreamBuffer)
        {
            error = PrepareStreamBuffer(sizeof(T));
            if (error == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* buffer = upStreamBuffer;
                memcpy(buffer->pCurrent, &aValue, sizeof(T));
                buffer->pCurrent += sizeof(T);
            }
        }
        else
            error = Write(sizeof(T), reinterpret_cast<const char*>(&aValue));
        return error;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t auiNumBytes);

public:
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

namespace BSScript
{
class BoundScript
{
public:
    void ClearProperties();

    ~BoundScript() { ClearProperties(); }

    volatile long iRefCount;
    BSFixedString sClassName;
};
}

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0)
        {
            p->~T();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }

    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) { pItem[0] = apItem; }
        T& operator*() const { return *pItem[0]; }
        iterator& operator++()
        {
            ++pItem[0];
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pItem[0] != arOther.pItem[0]; }

        T* pItem[1];
    };

    __forceinline ~BSTArray()
    {
        if (this->data)
        {
            T* items = static_cast<T*>(this->data);
            const uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
            {
                items->~T();
                ++items;
            }
            Allocator::Deallocate();
            size = 0;
        }
    }

    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size ? static_cast<T*>(this->data) + size : 0); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    __forceinline ~BSScrapArray() {}
};

namespace BSScript
{
struct IHandleReaderWriter
{
    virtual ~IHandleReaderWriter();
    virtual uint16_t GetHandleVersion() const;
};

class IObjectHandlePolicy
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual uint64_t EmptyHandle() const;
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual IObjectHandlePolicy& GetObjectHandlePolicy() const;
};

class IVMObjectBindInterface;

class ObjectBindPolicy
{
public:
    virtual ~ObjectBindPolicy();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void FillAdditionalBoundInfo(uint64_t auiCObjHandle, const IHandleReaderWriter& akHandleReaderWriter, BSStorage& arkStorage) const;

    void FillBoundInfoBuffer(uint64_t auiCObjHandle, const IHandleReaderWriter& akHandleReaderWriter, BSStorage& arkStorage) const;
    void GetBoundInfoDiff(uint64_t auiCObjHandle, BSScrapArray<BSTSmartPointer<BoundScript> >& arBoundScripts) const;

protected:
    static bool WriteBoundInfo(BSStorage& arkStorage, const IHandleReaderWriter& akHandleReaderWriter, const BoundScript* apBoundScript);

public:
    IVirtualMachine* pVM;
    IVMObjectBindInterface* pBindInterface;
};

void ObjectBindPolicy::FillBoundInfoBuffer(uint64_t auiCObjHandle, const IHandleReaderWriter& akHandleReaderWriter, BSStorage& arkStorage) const
{
    if (auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle() && arkStorage.GetSize())
    {
        MemoryContextScope scope(0x16);
        BSScrapArray<BSTSmartPointer<BoundScript> > kboundScripts;
        GetBoundInfoDiff(auiCObjHandle, kboundScripts);
        arkStorage.WriteValue<uint16_t>(6);
        arkStorage.Write<uint16_t>(akHandleReaderWriter.GetHandleVersion());
        arkStorage.Write<uint16_t>((uint16_t)kboundScripts.size);
        for (BSScrapArray<BSTSmartPointer<BoundScript> >::iterator it = kboundScripts.begin(), itEnd = kboundScripts.end(); it != itEnd; ++it)
            WriteBoundInfo(arkStorage, akHandleReaderWriter, (*it).pPtr);
        if (arkStorage.GetPosition() < arkStorage.GetSize())
            FillAdditionalBoundInfo(auiCObjHandle, akHandleReaderWriter, arkStorage);
    }
}
}
}   // namespace ns_BSScript_ObjectBindPolicy_FillBoundInfoBuffer
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1426e40e0  bsscript/BSScriptObjectBindPolicy.cpp:925
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("PAD")
namespace ns_BSScript_ObjectBindPolicy_LoadFromBoundInfoBuffer {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS


// Private BSStorage: only the virtual slots this function calls are named.
class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual unsigned Seek(unsigned __int64, unsigned) const = 0;
  virtual unsigned Read(unsigned __int64 auiBytes, void *apBuffer) const = 0;
};

// Pads stand in for the virtual functions this function never calls, so the
// two used slots land at the game's vtable offsets (0x30 and 0x198).
namespace BSScript {
struct IHandleReaderWriter;
struct IObjectHandlePolicy {
  virtual ~IObjectHandlePolicy();
  virtual void Slot1() = 0;
  virtual void Slot2() = 0;
  virtual void Slot3() = 0;
  virtual void Slot4() = 0;
  virtual void Slot5() = 0;
  virtual unsigned __int64 EmptyHandle() const = 0;
};
class IVirtualMachine {
public:
  virtual ~IVirtualMachine();
#define PAD(n) virtual void Slot##n() = 0;
  PAD(1) PAD(2) PAD(3) PAD(4) PAD(5) PAD(6) PAD(7) PAD(8) PAD(9) PAD(10)
  PAD(11) PAD(12) PAD(13) PAD(14) PAD(15) PAD(16) PAD(17) PAD(18) PAD(19) PAD(20)
  PAD(21) PAD(22) PAD(23) PAD(24) PAD(25) PAD(26) PAD(27) PAD(28) PAD(29) PAD(30)
  PAD(31) PAD(32) PAD(33) PAD(34) PAD(35) PAD(36) PAD(37) PAD(38) PAD(39) PAD(40)
  PAD(41) PAD(42) PAD(43) PAD(44) PAD(45) PAD(46) PAD(47) PAD(48) PAD(49) PAD(50)
#undef PAD
  virtual IObjectHandlePolicy &GetObjectHandlePolicy() = 0;
};
} // namespace BSScript

// Callees declared by address. The two private handle-reader and scrap-array
// types are not modeled, so those parameters are untyped pointers (the listing
// passes plain addresses either way).
extern void BSScript_BoundScript_ClearProperties(void *self);
extern bool BSScript_ObjectBindPolicy_ReadBoundInfo(const BSStorage &aStorage, const void *aHandleReaderWriter,
                          unsigned short ausHandleVersion, void *arpBoundInfo);
extern void BSScript_ObjectBindPolicy_AddBoundInfo(void *self, unsigned __int64 auiCObjHandle,
                          const void *akBoundScripts);
extern void BSScript_IVirtualMachine_PostErrorToLogger_char_56_BSScriptObjectBindPolicy(void *self, void *aFunctorOrString, int aSeverity);
extern const char str_Master_file_version_too_old_Must_be_vers[56];
extern __declspec(thread) unsigned etMemContextS;

namespace BSScript {
class BoundScript {
public:
  long refCount;
  BSFixedString sType;
  ~BoundScript() { BSScript_BoundScript_ClearProperties(this); }
  static void operator delete(void *ptr) {
    MemoryManager::Instance().Deallocate(ptr, false);
  }
};
} // namespace BSScript

// Private BSTSmartPointer: the release is inlined in the listing (lock dec, then
// ~BoundScript and MemoryManager::Deallocate), so the body is written out.
template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  __forceinline ~BSTSmartPointer() {
    T *previous = ptr;
    if (previous && _InterlockedDecrement(&previous->refCount) == 0)
      delete previous;
  }
  T *ptr;
};

// Private BSScrapArray<T>: the shared header has only the allocator. The
// constructor and destructor are inlined in the listing.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  __forceinline explicit BSScrapArray(unsigned count) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    size = 0; // the listing stores the count after the BSTArrayBase constructor
    if (InitialReserve(functor, count, sizeof(T)) && count) {
      T *items = static_cast<T *>(data);
      for (unsigned i = 0; i < count; ++i)
        new (&items[i]) T();
      size = count;
    }
  }
  __forceinline ~BSScrapArray() {
    if (data) {
      T *items = static_cast<T *>(data);
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i)
        items[i].~T();
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

typedef BSTSmartPointer<BSScript::BoundScript> BoundScriptPtr;

namespace BSScript {
class ObjectBindPolicy {
public:
  virtual ~ObjectBindPolicy();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void ReadExtraInfo(unsigned __int64 auiCObjHandle,
                             unsigned short ausHandleVersion,
                             const IHandleReaderWriter &akHandleReaderWriter,
                             const BSStorage &akStorage);

  void LoadFromBoundInfoBuffer(unsigned __int64 auiCObjHandle,
                               const IHandleReaderWriter &akHandleReaderWriter,
                               const BSStorage &akStorage);

  IVirtualMachine *pVM;
  void *pBindInterface;
  BSSpinLock kAttachedScriptsLock;
  char kAttachedScripts[48]; // hash map, untouched here: size only
};
} // namespace BSScript

template <class T> static __forceinline T ReadOrZero(const BSStorage &aStorage) {
  // The listing gives each read buffer its own 8-byte frame slot (the 2-byte
  // values would otherwise share one), so the buffer is an 8-byte union.
  union {
    T value;
    unsigned __int64 slot;
  } read;
  T result = 0;
  if (aStorage.Read(sizeof(T), &read.value) == 0)
    result = read.value;
  return result;
}

// src: PC_PDB_2019 0x1426e40e0
void BSScript::ObjectBindPolicy::LoadFromBoundInfoBuffer(
    unsigned __int64 auiCObjHandle,
    const IHandleReaderWriter &akHandleReaderWriter, const BSStorage &akStorage) {
  if (auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle() &&
      akStorage.GetSize()) {
    unsigned short usVersion = ReadOrZero<unsigned short>(akStorage);
    // Declared before the version test: the listing keeps the select and
    // compare (cmove, cmp) and uses the zero register as the loop offset;
    // with the index declared in the for statement the compiler threads the
    // version test past the select.
    unsigned i = 0;
    if (usVersion >= 5) {
      MemoryContext context(0x16);
      unsigned short usHandleVersion = ReadOrZero<unsigned short>(akStorage);
      unsigned short usCount = ReadOrZero<unsigned short>(akStorage);
      BSScrapArray<BoundScriptPtr> kattached(usCount);
      BSFixedString ktypeName;
      for (; i < usCount; ++i)
        BSScript_ObjectBindPolicy_ReadBoundInfo(akStorage, &akHandleReaderWriter, usHandleVersion,
                      &kattached[i]);
      if (akStorage.GetPosition() < akStorage.GetSize())
        ReadExtraInfo(auiCObjHandle, usHandleVersion, akHandleReaderWriter,
                      akStorage);
      if (kattached.size > 0)
        BSScript_ObjectBindPolicy_AddBoundInfo(this, auiCObjHandle, &kattached);
    } else {
      BSScript_IVirtualMachine_PostErrorToLogger_char_56_BSScriptObjectBindPolicy(pVM, const_cast<char *>(str_Master_file_version_too_old_Must_be_vers), 2);
    }
  }
}
}   // namespace ns_BSScript_ObjectBindPolicy_LoadFromBoundInfoBuffer
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("PAD")

// @f4 0x1426e43a0  bsscript/BSScriptObjectBindPolicy.cpp:972
namespace ns_BSScript_ObjectBindPolicy_FindBoundObject {
typedef unsigned __int64 Handle;
void BSCRC32_GenerateCRC_uint64(unsigned &, Handle, unsigned);
namespace BSScript {
struct BoundScript {
  long refCount;
  char state[12];
  unsigned flags;
};
struct ScriptPtr {
  BoundScript *object;
};
void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(ScriptPtr *, const ScriptPtr *);
void BSTSmartPointer_scalar_deleting_dtor_BoundScript(ScriptPtr *, BoundScript *);
struct Scripts {
  unsigned count;
  union {
    ScriptPtr single;
    ScriptPtr *multiple;
  };

  Scripts() : count(0) {}
  ~Scripts() {
    if (count == 1)
      BSTSmartPointer_scalar_deleting_dtor_BoundScript(&single, 0);
  }
  void Assign(const Scripts &other) {
    if (other.count == 1) {
      if (count == 1) {
        BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(&single, &other.single);
      } else {
        single = other.single;
        if (other.single.object)
          _InterlockedIncrement(&other.single.object->refCount);
      }
    } else {
      if (count == 1)
        BSTSmartPointer_scalar_deleting_dtor_BoundScript(&single, 0);
      multiple = other.multiple;
    }
    count = other.count;
  }
  template <class Visitor> void ForEach(Visitor &visit) const {
    const ScriptPtr *entries = count > 1 ? multiple : &single;
    int result = 1;
    for (unsigned i = 0; i < count && result == 1; ++i)
      result = visit(entries[i]);
  }
};
struct ScriptMap {
  struct Entry {
    Handle key;
    Scripts value;
    Entry *next;
  };
  unsigned header[3], capacity, limits[2];
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(Handle key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    return hash;
  }
  const Entry *Find(Handle key, unsigned hash) const {

    const Entry *found = 0;
    if (entries) {
      const Entry *cursor = entries + ((capacity - 1) & hash);
      if (cursor && cursor->next) {
        while (cursor) {
          if (cursor->key == key)
            break;
          cursor = cursor->next;
          if (!cursor)
            break;
          if (cursor == sentinel)
            return 0;
        }
        found = cursor;
      }
    }
    return found;
  }
};
struct IFindBoundObjectFunctor {
  virtual ~IFindBoundObjectFunctor();
  virtual bool operator()(const ScriptPtr &) const = 0;
};
struct ParentVisitor {
  int operator()(const ScriptPtr &);
  ParentVisitor(const Scripts &child, const IFindBoundObjectFunctor &fun)
      : rChildScripts(child), kFunctor(fun), bFound(false) {}
  const Scripts &rChildScripts;
  const IFindBoundObjectFunctor &kFunctor;
  bool bFound;
};
int BSScript_ObjBindPolicyInternal_FindBoundObjectOnParentFunctor_operator_call(ParentVisitor *, const ScriptPtr &);
inline int ParentVisitor::operator()(const ScriptPtr &obj) {
  return BSScript_ObjBindPolicyInternal_FindBoundObjectOnParentFunctor_operator_call(this, obj);
}
struct ChildCall {
  const IFindBoundObjectFunctor &kFunctor;
  bool found;
  int operator()(const ScriptPtr &obj) {
    found =
        found || (obj.object && (obj.object->flags & 7) != 3 && kFunctor(obj));
    return !found;
  }
};
struct HandlePolicy {
  struct Methods {
    void *typeChecks[6];
    Handle (*empty)(HandlePolicy *);
    void *other[2];
    Handle (*parent)(HandlePolicy *, Handle);
  } *methods;
};
struct IVirtualMachine {
  struct Methods {
    void *operations[51];
    HandlePolicy *(*getPolicy)(IVirtualMachine *);
  } *methods;
};
struct LockGuard {
  BSSpinLock *lock;
  LockGuard(BSSpinLock *l) : lock(l) { lock->Lock(); }
  ~LockGuard() {
    if (lock)
      lock->Unlock();
  }
};
class ObjectBindPolicy {
public:
  void *vtable;
  IVirtualMachine *pVM;
  void *pBindInterface;
  mutable BSSpinLock kAttachedScriptsLock;
  ScriptMap kAttachedScripts;
  bool FindBoundObject(Handle auiCObjHandle,
                       const IFindBoundObjectFunctor &akFunctor) const;
};

// src: PC_PDB_2019 0x1426e43a0
bool ObjectBindPolicy::FindBoundObject(
    Handle auiCObjHandle, const IFindBoundObjectFunctor &akFunctor) const {
  bool result = false;
  HandlePolicy *handles = pVM->methods->getPolicy(pVM);
  if (auiCObjHandle != handles->methods->empty(handles)) {
    Handle parent = handles->methods->parent(handles, auiCObjHandle);
    LockGuard guard(&kAttachedScriptsLock);
    Scripts childScripts;
    {
      const ScriptMap::Entry *entry =
          kAttachedScripts.Find(auiCObjHandle, ScriptMap::Hash(auiCObjHandle));
      if (entry) {
        childScripts.Assign(entry->value);
      }
    }
    Scripts parentScripts;
    if (parent != handles->methods->empty(handles)) {
      const ScriptMap::Entry *entry =
          kAttachedScripts.Find(parent, ScriptMap::Hash(parent));
      if (entry) {
        parentScripts.Assign(entry->value);
      }
    }
    ParentVisitor kparentFunctor(childScripts, akFunctor);
    parentScripts.ForEach(kparentFunctor);
    bool found = kparentFunctor.bFound;
    if (!found) {
      ChildCall visit = {akFunctor, found};
      childScripts.ForEach(visit);
      found = visit.found;
    }
    result = found;
  }
  return result;
}
} // namespace BSScript
}   // namespace ns_BSScript_ObjectBindPolicy_FindBoundObject

// @f4 0x1426e4960  bsscript/BSScriptObjectBindPolicy.cpp:1063
namespace ns_BSScript_ObjectBindPolicy_ReadObjectHandle {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class BSStorage
{
public:
    virtual void v00();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual int Query(uint32_t id, void** out);     // 0x20
};

class IHandleReaderWriter
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual bool Forward(BSStorage* source, void** out);   // 0x18
};

bool BSScript_ObjectBindPolicy_ReadObjectHandle(BSStorage* akStorage, IHandleReaderWriter* akHandleReaderWriter, uint16_t ausReadHandleVersion, void** arhHandle)
{
    ScopedMemoryContext scope(0x16);
    bool result;
    if (ausReadHandleVersion < 2)
    {
        void* value;
        void* object = 0;
        int hr = akStorage->Query(8, &value);
        if (hr == 0)
            object = value;
        *arhHandle = object;
        result = hr == 0;
    }
    else
    {
        result = akHandleReaderWriter->Forward(akStorage, arhHandle);
    }
    return result;
}
}   // namespace ns_BSScript_ObjectBindPolicy_ReadObjectHandle

// @f4 0x1426e4b20  bsscript/BSScriptObjectBindPolicy.cpp:1118
namespace ns_BSScript_ObjectBindPolicy_ReadBoundInfo {
// src: PC_PDB_2019 0x1426e4b20

// Reads one bound script (type name, diff type and property values) from a save stream.

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    bool operator==(const BSFixedString& aRhs) const { return pData == aRhs.pData; }
    bool operator!=(const BSFixedString& aRhs) const { return pData != aRhs.pData; }

    void* pData;
};

namespace BSStorageDefs {
// src: PC_PDB_2019 (enum name)
enum ErrorCode {
    kNoError = 0
};
}


// The scatter table's empty-chain sentinel.
extern char BSTScatterTableKernel_deadbeef_SimpleValue;

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aValue, unsigned int auiStart);
}

// src: PC_PDB_2019 (class name)
template <class K>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)aKey.pData, 0);
        return uiCRC;
    }
};


// src: PC_PDB_2019 (class name)
template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    BSTScatterTableScrapAllocator() : pScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()), pEntries(0) {}

    ScrapHeap* pScrapHeap;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef Hash hasher;
    typedef Alloc allocator_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    // src: PC_PDB_2019 (class name)
    struct NoOpPreviousValueFunctor {
    };

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& aKey, const mapped_type& aValue, F& aFunctor);

    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    entry_type* pSentinel;

protected:
    BSTScatterTableKernel() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((entry_type*)&BSTScatterTableKernel_deadbeef_SimpleValue) {}
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    void Rehash();

    bool Insert(const typename Traits::key_type& aKey, const typename Traits::mapped_type& aValue)
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
        while (!this->SetAt(kAllocator.pEntries, uiHash, aKey, aValue, kFunctor)) {
            Rehash();
        }
        return true;
    }

    typename Traits::allocator_type kAllocator;

protected:
    BSTScatterTableBase() {}
    ~BSTScatterTableBase();
};

// The word in front of the table.
struct BSTScatterTableHeader {
    void* unk00;
};

// src: PC_PDB_2019 (class name)
template <class K, class V>
class BSTScrapHashMap : public BSTScatterTableHeader, public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                  BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
};

// src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefManager>
class BSTSmartPointer;

namespace BSScript {
// src: PC_PDB_2019 (class name)
struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
};

// src: PC_PDB_2019 (class name)
class BoundScript {
public:
    // src: PC_PDB_2019 (enum name)
    enum DiffType {
        kDiffNone = 0
    };

    // src: PC_PDB_2019 (class name)
    class SimpleValue {
    public:
        SimpleValue() : uiType(0x10000) { uiData1 = 0; uiData0 = 0; }
        ~SimpleValue();

        uint32_t uiType;
        uint64_t uiData0;
        uint64_t uiData1;
    };

    ~BoundScript()
    {
        ClearProperties();
    }

    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    static void Create(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arpBoundScript, const BSFixedString& aTypeName, DiffType aeDiffType,
                       const BSTScrapHashMap<BSFixedString, SimpleValue>& aProperties);
    void ClearProperties();

    uint32_t uiRefCount;
    BSFixedString sTypeName;
};
}

// src: PC_PDB_2019 (class name)
template <class T, class RefManager>
class BSTSmartPointer {
public:
    __forceinline BSTSmartPointer& operator=(T* apObject)
    {
        if (pPtr != apObject) {
            T* pOld = pPtr;
            pPtr = apObject;
            if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0) {
                delete pOld;
            }
        }
        return *this;
    }

    T* pPtr;
};

// The function-local empty type name and its guard.
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];
void atexit_BSFixedString_QEmptyString_empty();

namespace BSScript {
// src: PC_PDB_2019 (class name)
class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();

protected:
    static bool ReadString(const BSStorage& aStorage, BSFixedString& aString);
    static bool ReadBoundInfo(const BSStorage& aStorage, const IHandleReaderWriter& aHandleReaderWriter, unsigned short ausHandleVersion,
                              BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arpBoundInfo);

private:
    static bool ReadPropertyValue(const BSStorage& aStorage, const IHandleReaderWriter& aHandleReaderWriter, unsigned short ausHandleVersion, BSFixedString& aName,
                                  BoundScript::SimpleValue& aValue);
};

// src: PC_PDB_2019 0x1426e4b20
bool ObjectBindPolicy::ReadBoundInfo(const BSStorage& aStorage, const IHandleReaderWriter& aHandleReaderWriter, unsigned short ausHandleVersion,
                                     BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arpBoundInfo)
{
    BSFixedString stypeName;
    bool bretVal = ReadString(aStorage, stypeName);
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (stypeName != BSFixedString_QEmptyString_empty) {
        __declspec(align(8)) unsigned char ucDiffType;
        unsigned char ucDiff = 0;
        if (bretVal && aStorage.Read(1, &ucDiffType) == BSStorageDefs::kNoError) {
            ucDiff = ucDiffType;
            bretVal = true;
        } else {
            bretVal = false;
        }
        BoundScript::DiffType eDiffType = (BoundScript::DiffType)ucDiff;
        __declspec(align(8)) unsigned short usCountRead;
        unsigned short usCount = 0;
        if (bretVal && aStorage.Read(2, (unsigned char*)&usCountRead) == BSStorageDefs::kNoError) {
            usCount = usCountRead;
            bretVal = true;
        } else {
            bretVal = false;
        }

        BSFixedString spropName;
        BoundScript::SimpleValue propValue;
        BSTScrapHashMap<BSFixedString, BoundScript::SimpleValue> properties;
        for (uint32_t i = 0; bretVal && i < usCount; ++i) {
            bretVal = ReadPropertyValue(aStorage, aHandleReaderWriter, ausHandleVersion, spropName, propValue);
            properties.Insert(spropName, propValue);
        }
        BoundScript::Create(arpBoundInfo, stypeName, eDiffType, properties);
    } else {
        arpBoundInfo = 0;
    }
    return bretVal;
}
}
}   // namespace ns_BSScript_ObjectBindPolicy_ReadBoundInfo

// @f4 0x1426e59a0  bsscript/BSScriptObjectBindPolicy.cpp:1249
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_ObjectBindPolicy_ReadPropertyValue {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual uint32_t Seek(uint64_t aOffset, uint32_t aMode) const = 0;
    virtual uint32_t Read(uint64_t aNumBytes, void* apBuffer) const = 0;

    template <class T>
    bool Read(T& arValue) const {
        T value;
        if (Read(sizeof(T), &value) == 0) {
            arValue = value;
            return true;
        }
        return false;
    }
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            T* p = static_cast<T*>(this->data);
            uint32_t count = this->size;
            if (count != 0) {
                size_t remaining = count;
                do {
                    p->~T();
                    ++p;
                } while (--remaining != 0);
            }
            this->Deallocate();
            this->size = 0;
        }
    }

    bool SetSize(uint32_t aNewSize);

    T& operator[](uint32_t aIndex) {
        return static_cast<T*>(this->data)[aIndex];
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace BSScript {

struct IHandleReaderWriter;

class TypeInfo {
public:
    enum RawType {
        kNone = 0
    };
};

namespace BoundScript {

enum DiffType {
    kDiffNone = 0
};

class SimpleValue {
public:
    uint32_t eType : 16;
    DiffType eDiffType : 16;
    int64_t data[2];

    ~SimpleValue();
    void FromArray(const BSScrapArray<SimpleValue>& arArray);
};

}

class ObjectBindPolicy {
protected:
    static bool ReadString(const BSStorage& aStorage, BSFixedString& arsName);

private:
    static bool ReadSingleValue(TypeInfo::RawType aeRawType, const IHandleReaderWriter& aHandleReaderWriter,
                                unsigned short ausHandleVersion, const BSStorage& aStorage,
                                BoundScript::SimpleValue& arValue);
    static bool ReadPropertyValue(const BSStorage& aStorage, const IHandleReaderWriter& aHandleReaderWriter,
                                  unsigned short ausHandleVersion, BSFixedString& arsName,
                                  BoundScript::SimpleValue& arValue);
};

}

// src: PC_PDB_2019 0x1426e59a0
bool BSScript::ObjectBindPolicy::ReadPropertyValue(const BSStorage& aStorage,
                                                   const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                                                   unsigned short ausHandleVersion,
                                                   BSFixedString& arsName,
                                                   BSScript::BoundScript::SimpleValue& arValue) {
    uint8_t ucType = 0;
    bool bSuccess = ReadString(aStorage, arsName) && aStorage.Read(ucType);

    uint8_t ucDiffType = 0;
    bSuccess = bSuccess && aStorage.Read(ucDiffType);
    arValue.eDiffType = static_cast<BoundScript::DiffType>(ucDiffType);

    bool bRet = false;
    if (bSuccess) {
        if ((ucType >= 8 && ucType <= 10) || ucType >= 18) {
            bRet = false;
        } else {
            uint32_t uiType = ucType;
            if (uiType >= 11 && uiType <= 17) {
                TypeInfo::RawType eElemType = static_cast<TypeInfo::RawType>(uiType - 10);
                uint32_t uiCount = 0;
                bRet = aStorage.Read(uiCount);

                BSScrapArray<BoundScript::SimpleValue> arrayValue;
                arrayValue.SetSize(uiCount);

                for (uint32_t i = 0; bRet && i < uiCount; ++i) {
                    bRet = ReadSingleValue(eElemType,
                                           aHandleReaderWriter, ausHandleVersion, aStorage, arrayValue[i]);
                }

                arValue.FromArray(arrayValue);
            } else {
                bRet = bSuccess && ReadSingleValue(static_cast<TypeInfo::RawType>(uiType),
                                                   aHandleReaderWriter, ausHandleVersion, aStorage, arValue);
            }
        }
    }

    return bRet;
}
}   // namespace ns_BSScript_ObjectBindPolicy_ReadPropertyValue
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1426e5db0  bsscript/BSScriptObjectBindPolicy.cpp:1322
namespace ns_BSScript_ObjectBindPolicy_ReadSingleValue {

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    static const BSFixedString& QEmptyString();

    BSStringPool::Entry* pData;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aruiCRC, uint64_t auiVal, unsigned int auiInitValue);
}

namespace BSStorageDefs {
    enum ErrorCode {
        kNone = 0
    };
    struct StreamBuffer;
}


class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t aiOffset, int aiFrom) const;
    virtual BSStorageDefs::ErrorCode DoRead(uint64_t auiSize, void* apBuffer) const;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arValue) const {
        T temp;
        BSStorageDefs::ErrorCode err = DoRead(sizeof(T), &temp);
        if (err == BSStorageDefs::kNone) {
            arValue = temp;
        }
        return err;
    }

    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};



template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& arKey);
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString> {
    static unsigned int Hash(const BSFixedString& arKey) {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<uint64_t>(arKey.pData), 0);
        return uiCRC;
    }
};


template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value value_type;
    typedef KVStorage kv_storage_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, KVStorage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::hash_policy_type, public Traits::kv_storage_type {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const value_type& arValue, PreviousValueFunctor& arPrevFunctor);

    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::hash_policy_type hash_policy_type;

protected:
    BSTScatterTableBase(uint32_t auiInitialSize);
    ~BSTScatterTableBase();

    bool SetAtImpl(const key_type& arKey, const value_type& arValue) {
        unsigned int uiHash = hash_policy_type::Hash(arKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor prevFunctor;
        while (!this->SetAt(pTable, uiHash, arKey, arValue, prevFunctor)) {
            Rehash();
        }
        return true;
    }

private:
    void Rehash();

protected:
    entry_type* pTable;
};

template <class Key, class Value, template <class> class HashPolicy = BSTScatterTableDefaultHashPolicy>
class BSTDefaultScrapScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, HashPolicy<Key>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, HashPolicy<Key>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > base_type;

    BSTDefaultScrapScatterTable(uint32_t auiInitialSize) : base_type(auiInitialSize) {}
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits {
    typedef Key key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::table_type table_type;

    BSTHashMapBase(uint32_t auiInitialSize) : table_type(auiInitialSize) {}

    bool SetAt(const key_type& arKey, const value_type& arValue) {
        return this->SetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, BSTDefaultScrapScatterTable<Key, Value> > > {
public:
    typedef BSTHashMapBase<BSTHashMapTraits<Key, Value, BSTDefaultScrapScatterTable<Key, Value> > > base_type;

    BSTScrapHashMap(uint32_t auiInitialSize) : base_type(auiInitialSize) {}
};

namespace BSScript {
    class TypeInfo {
    public:
        enum RawType {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5,
            kVar = 6,
            kStruct = 7
        };
    };

    struct IHandleReaderWriter {
        virtual ~IHandleReaderWriter();
    };

    class BoundScript {
    public:
        enum DiffType {
            kNoDiff = 0,
            kDefault = 1
        };

        class SimpleValue {
        public:
            SimpleValue() : eType(0), eDiffType(kDefault) {
                data[1] = 0;
                data[0] = 0;
            }
            ~SimpleValue();
            void FromNone();
            void FromObjectHandle(uint64_t ahHandle);
            void FromInt(int aiVal);
            void FromFloat(float afVal);
            void FromString(const BSFixedString& arVal);
            void FromBool(bool abVal);
            void FromStruct(const BSTScrapHashMap<BSFixedString, SimpleValue>& arVal);

            unsigned int eType : 16;
            DiffType eDiffType : 16;
            int64_t data[2];
        };
    };

    class ObjectBindPolicy {
    public:
        virtual ~ObjectBindPolicy();

    protected:
        static bool ReadString(const BSStorage& aStorage, BSFixedString& arString);
        static bool ReadObjectHandle(const BSStorage& aStorage, const IHandleReaderWriter& aHandleReaderWriter, unsigned short ausHandleVersion, uint64_t& arHandle);

    private:
        static bool ReadPropertyValue(const BSStorage& aStorage, const IHandleReaderWriter& aHandleReaderWriter, unsigned short ausHandleVersion, BSFixedString& arName, BoundScript::SimpleValue& arValue);
        static bool ReadSingleValue(TypeInfo::RawType aeValueType, const IHandleReaderWriter& aHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& aStorage, BoundScript::SimpleValue& arValue);
    };

    // src: PC_PDB_2019 0x1426e5db0
    bool ObjectBindPolicy::ReadSingleValue(TypeInfo::RawType aeValueType, const IHandleReaderWriter& aHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& aStorage, BoundScript::SimpleValue& arValue) {
        bool bSuccess = true;
        if (aeValueType >= TypeInfo::kNone && aeValueType <= TypeInfo::kStruct) {
            switch (aeValueType) {
                case TypeInfo::kNone:
                    arValue.FromNone();
                    break;
                case TypeInfo::kInt: {
                    int ival = 0;
                    bSuccess = (aStorage.Read(ival) == BSStorageDefs::kNone);
                    arValue.FromInt(ival);
                    break;
                }
                case TypeInfo::kFloat: {
                    float fval = 0.0f;
                    bSuccess = (aStorage.Read(fval) == BSStorageDefs::kNone);
                    arValue.FromFloat(fval);
                    break;
                }
                case TypeInfo::kObject: {
                    uint64_t hval;
                    bSuccess = ReadObjectHandle(aStorage, aHandleReaderWriter, ausHandleVersion, hval);
                    arValue.FromObjectHandle(hval);
                    break;
                }
                case TypeInfo::kString: {
                    BSFixedString sval(BSFixedString::QEmptyString());
                    bSuccess = ReadString(aStorage, sval);
                    arValue.FromString(sval);
                    break;
                }
                case TypeInfo::kBool: {
                    uint8_t bval = 0;
                    bSuccess = (aStorage.Read(bval) == BSStorageDefs::kNone);
                    arValue.FromBool(bval != 0);
                    break;
                }
                case TypeInfo::kStruct: {
                    uint32_t uiCount = 0;
                    bSuccess = (aStorage.Read(uiCount) == BSStorageDefs::kNone);
                    BSTScrapHashMap<BSFixedString, BoundScript::SimpleValue> elements(uiCount);
                    BSFixedString selementName;
                    BoundScript::SimpleValue elementValue;
                    for (uint32_t i = 0; bSuccess && i < uiCount; ++i) {
                        bSuccess = ReadPropertyValue(aStorage, aHandleReaderWriter, ausHandleVersion, selementName, elementValue);
                        elements.SetAt(selementName, elementValue);
                    }
                    arValue.FromStruct(elements);
                    break;
                }
                default:
                    bSuccess = false;
                    break;
            }
        } else {
            bSuccess = false;
        }
        return bSuccess;
    }
}
}   // namespace ns_BSScript_ObjectBindPolicy_ReadSingleValue

// @f4 0x1426e60a0  bsscript/BSScriptObjectBindPolicy.cpp:1405
namespace ns_BSScript_ObjectBindPolicy_WriteSingleValue {
// src: PC_PDB_2019 0x1426e60a0

// Writes one bound-script property value to a save stream according to its raw type.


namespace BSStorageDefs {
// src: PC_PDB_2019 (enum name)
enum ErrorCode {
    kNoError = 0
};
}

// src: PC_PDB_2019 (class name)
class BSStorage {
public:
    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);
};

// The scatter table's empty-chain sentinel.
extern char BSTScatterTableKernel_deadbeef_SimpleValue;

// src: PC_PDB_2019 (class name)
template <class K>
struct BSTScatterTableDefaultHashPolicy {
};


// src: PC_PDB_2019 (class name)
template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    BSTScatterTableScrapAllocator() : pScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()), pEntries(0) {}

    ScrapHeap* pScrapHeap;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef Alloc allocator_type;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableBase {
public:
    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    void* pSentinel;
    typename Traits::allocator_type kAllocator;

    uint32_t size() const { return uiCapacity - uiFree; }

protected:
    BSTScatterTableBase() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&BSTScatterTableKernel_deadbeef_SimpleValue) {}
    ~BSTScatterTableBase();
};

// The word in front of the table.
struct BSTScatterTableHeader {
    void* unk00;
};

// src: PC_PDB_2019 (class name)
template <class K, class V>
class BSTScrapHashMap : public BSTScatterTableHeader, public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                  BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
};

namespace BSScript {
// src: PC_PDB_2019 (class name)
struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
    virtual void unk01();
    virtual bool WriteHandle(BSStorage& arStorage, unsigned __int64 auiHandle) const;
};

// src: PC_PDB_2019 (class name)
class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kStruct = 7
    };
};

// src: PC_PDB_2019 (class name)
class BoundScript {
public:
    // src: PC_PDB_2019 (class name)
    class SimpleValue {
    public:
        void AsObjectHandle(unsigned __int64& aValue) const;
        void AsInt(int& aValue) const;
        void AsFloat(float& aValue) const;
        void AsString(BSFixedString& aValue) const;
        void AsBool(bool& aValue) const;
        void AsStruct(BSTScrapHashMap<BSFixedString, SimpleValue>& aValue) const;

        uint32_t uiType;
        uint64_t data[2];
    };
};

// BSTScatterTableBase_ForEachImpl_lambda_e352e1db: the struct elements' ForEach with the writing lambda.
struct WriteStructElementFunctor {
    bool* pbretVal;
    BSStorage* pStorage;
    const IHandleReaderWriter* pHandleReaderWriter;
};
void BSTScatterTableBase_ForEachImpl_lambda_e352e1db(void* apTable, WriteStructElementFunctor& aFunctor);

// src: PC_PDB_2019 (class name)
class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();

protected:
    static bool WriteString(BSStorage& arStorage, const BSFixedString& aString);

private:
    static bool WriteSingleValue(TypeInfo::RawType aeValueType, BSStorage& arStorage, const IHandleReaderWriter& aHandleReaderWriter, const BoundScript::SimpleValue& aValue);
};

// src: PC_PDB_2019 0x1426e60a0
bool ObjectBindPolicy::WriteSingleValue(TypeInfo::RawType aeValueType, BSStorage& arStorage, const IHandleReaderWriter& aHandleReaderWriter, const BoundScript::SimpleValue& aValue)
{
    bool bretVal = true;
    switch (aeValueType) {
    case TypeInfo::kNone:
        break;
    case TypeInfo::kInt: {
        int ival = 0;
        aValue.AsInt(ival);
        bretVal = arStorage.Write<int>(ival) == BSStorageDefs::kNoError;
    } break;
    case TypeInfo::kFloat: {
        float fval = 0.0f;
        aValue.AsFloat(fval);
        bretVal = arStorage.Write<float>(fval) == BSStorageDefs::kNoError;
    } break;
    case TypeInfo::kObject: {
        unsigned __int64 hval;
        aValue.AsObjectHandle(hval);
        bretVal = aHandleReaderWriter.WriteHandle(arStorage, hval);
    } break;
    case TypeInfo::kString: {
        BSFixedString sval;
        aValue.AsString(sval);
        bretVal = WriteString(arStorage, sval);
    } break;
    case TypeInfo::kBool: {
        bool bval = false;
        aValue.AsBool(bval);
        bretVal = arStorage.Write<unsigned char>(bval ? 1 : 0) == BSStorageDefs::kNoError;
    } break;
    case TypeInfo::kVar:
        break;
    case TypeInfo::kStruct: {
        BSTScrapHashMap<BSFixedString, BoundScript::SimpleValue> structElements;
        aValue.AsStruct(structElements);
        bretVal = arStorage.Write<unsigned int>(structElements.size()) == BSStorageDefs::kNoError;
        WriteStructElementFunctor kFunctor = { &bretVal, &arStorage, &aHandleReaderWriter };
        BSTScatterTableBase_ForEachImpl_lambda_e352e1db(static_cast<BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BoundScript::SimpleValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                                                     BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BoundScript::SimpleValue, BSTScatterTableDefaultKVStorage> >, 8> >*>(&structElements),
                      kFunctor);
    } break;
    default:
        bretVal = false;
        break;
    }
    return bretVal;
}
}
}   // namespace ns_BSScript_ObjectBindPolicy_WriteSingleValue

// @f4 0x1426e62d0  bsscript/BSScriptObjectBindPolicy.cpp:180
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize {
#define BSTARRAY_SPECIAL_MEMBERS


namespace BSStringPool { struct Entry; }


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pItems = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i) {
            pItems[i].~T();
        }
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace BSScript {

namespace BoundScript {
enum DiffType {
};

class SimpleValue {
public:
    ~SimpleValue();
    void AsArray(BSScrapArray<SimpleValue>& arArray) const;

    unsigned int eType : 16;
    DiffType eDiffType : 16;
    __int64 data[2];   // the value itself (pdb: __int64[16B])
};
}

namespace ObjBindPolicyInternal {
class CalculatePropertySizeFunctor {
    unsigned int CalculatePropertySize(const BSFixedString& asKey, const BoundScript::SimpleValue& akValue) const;
    unsigned int CalculateSingleValueSize(const BoundScript::SimpleValue& akValue) const;

    unsigned int uiSize;
};

// src: PC_PDB_2019 0x1426e62d0
unsigned int CalculatePropertySizeFunctor::CalculatePropertySize(const BSFixedString& asKey,
                                                                 const BoundScript::SimpleValue& akValue) const
{
    // the key's length plus 4
    unsigned int uiPropertySize = (unsigned int)strlen(asKey.QString()) + 4;
    switch (akValue.eType) {
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17: {
        // 11-17 are the array types (element type + 10): 4 more for the count, then the elements
        uiPropertySize += 4;
        BSScrapArray<BoundScript::SimpleValue> translatedArray;
        akValue.AsArray(translatedArray);
        switch (akValue.eType) {
        case 12:
        case 17:
            // string (12) and struct (17) arrays: each element has its own size
            for (uint32_t i = 0; i < translatedArray.size; ++i) {
                uiPropertySize += CalculateSingleValueSize(translatedArray[i]);
            }
            break;
        default: {
            // every element has the size of the first
            uint32_t uiCount = translatedArray.size;
            if (uiCount != 0) {
                uiPropertySize += uiCount * CalculateSingleValueSize(translatedArray[0]);
            }
            break;
        }
        }
        break;
    }
    default:
        uiPropertySize += CalculateSingleValueSize(akValue);
        break;
    }
    return uiPropertySize;
}
}

}
}   // namespace ns_BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1426e7250  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_MergedBoundScript {
// The memory context of this thread.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct Unknown_ContextScope {
    Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};


namespace BSScript {

// A script bound to an object; its reference count sits at 0x00.
class BoundScript {
public:
    enum DiffType {
        kDiffNone,
        kDiffAdded,
        kDiffChanged,
        kDiffRemoved
    };

    uint32_t uiRefCount;
};

// Holds a reference to a BoundScript.
class Unknown_ScriptPtr {
public:
    Unknown_ScriptPtr(const Unknown_ScriptPtr& other) : pointer(other.pointer)
    {
        if (other.pointer) {
            _InterlockedIncrement(reinterpret_cast<long*>(&other.pointer->uiRefCount));
        }
    }

    BoundScript* pointer;
};

// A script and the script it was merged with.  src: PC_PDB_2019 BSScript::MergedBoundScript, f4decomp_symbols.json
class MergedBoundScript {
public:
    BoundScript::DiffType GetDiffType() const;

    Unknown_ScriptPtr pkChildScript;
    Unknown_ScriptPtr pkParentScript;
};

}

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

// A BSScrapArray<BSScript::MergedBoundScript>.
struct Unknown_Array {
    void Add(const BSScript::MergedBoundScript& script)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSScript::MergedBoundScript));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BSScript::MergedBoundScript*>(allocator.data) + index) BSScript::MergedBoundScript(script);
        }
    }

    Unknown_ScrapAllocator allocator;
    BSTArrayBase base;
};

// What the table walk collects into: the list, and whether removed scripts are kept.
struct ConvertScriptMapToList {
    Unknown_Array* rkTargetList;
    bool bIncludeDeleted;
};

// One slot of the table.
struct Unknown_Entry {
    BSFixedString key;
    BSScript::MergedBoundScript value;
    Unknown_Entry* next;

};

// A position in the table; it skips the empty slots.
struct Unknown_Iterator {
    Unknown_Iterator(Unknown_Entry* entries, uint32_t capacity) : entry(nullptr), last(nullptr)
    {
        if (entries) {
            entry = entries;
            last = entries + capacity;
            SkipEmpty();
        }
    }
    explicit Unknown_Iterator(Unknown_Entry* entry) : entry(entry), last(entry) {}
    void SkipEmpty()
    {
        while (!AtUsedSlot()) {
            ++entry;
        }
    }
    bool AtUsedSlot() const
    {
        return entry >= last || entry->next;
    }
    Unknown_Entry& operator*() const { return *entry; }
    Unknown_Iterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->next);
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return entry != other.entry; }

    Unknown_Entry* entry;
    Unknown_Entry* last;
};

// A BSTScatterTable<BSFixedString, BSScript::MergedBoundScript> on the scrap allocator.
class Unknown {
public:
    Unknown_Iterator begin()
    {
        return Unknown_Iterator(entries, capacity);
    }
    Unknown_Iterator end()
    {
        Unknown_Entry* last;
        if (!entries) {
            last = nullptr;
        } else {
            last = entries + capacity;
        }
        return Unknown_Iterator(last);
    }

    void BSTScatterTableBase_ForEachImpl_MergedBoundScript(ConvertScriptMapToList& aFunctor);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Unknown_Entry* sentinel;
    void* unk18;
    Unknown_Entry* entries;
};

// Adds every script of the table to the collector's list, leaving out removed ones unless it keeps them.
// src: PC_PDB_2019 0x1426e7250
void Unknown::BSTScatterTableBase_ForEachImpl_MergedBoundScript(ConvertScriptMapToList& aFunctor)
{
    Unknown_Iterator it = begin();
    Unknown_Iterator itEnd = end();
    for (; it != itEnd; ++it) {
        Unknown_ContextScope context(0x16);
        if ((*it).value.GetDiffType() != BSScript::BoundScript::kDiffRemoved || aFunctor.bIncludeDeleted) {
            aFunctor.rkTargetList->Add((*it).value);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_MergedBoundScript

// @f4 0x1426e73b0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_ObjBindPolicyInternal {
// Thread-local memory context slot (.tls + 0x9c0).
// src: PC_PDB_2019 0x146a8c9c0
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
}

class BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 0x141b138a0
    void* Allocate(uint32_t size) const;
};

template <class T, uint32_t PageSize = 32>
class BSTObjectArena : public BSTObjectArenaScrapAlloc {
public:
    struct Page {
        T items[PageSize];
        Page* next;
    };

    uint64_t pad00;
    uint64_t pad08;
    Page** tailNext;
    Page* curPage;
    Page* freePages;
    T* curPos;
    Page* headPage;
    uint32_t count;

    inline void AddPage() {
        Page* p = freePages;
        if (p) {
            freePages = p->next;
        } else {
            p = static_cast<Page*>(Allocate(sizeof(Page)));
        }
        if (p) {
            p->next = 0;
            *tailNext = p;
            tailNext = &p->next;
        }
        curPos = p->items;
        curPage = p;
        if (!headPage) {
            headPage = p;
        }
    }

    inline T* AllocSlot() {
        if (curPage) {
            if (curPos == &curPage->items[PageSize]) {
                AddPage();
            }
        } else {
            AddPage();
        }
        T* slot = curPos;
        ++count;
        curPos = slot + 1;
        return slot;
    }

    inline void Push(T val) {
        new (AllocSlot()) T(val);
    }
};

struct AutoMemoryContext {
    uint32_t prev;

    inline AutoMemoryContext(uint32_t ctx) {
        prev = etMemContextS;
        etMemContextS = ctx;
    }

    inline ~AutoMemoryContext() {
        etMemContextS = prev;
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

namespace BSScript {
    class BoundScript;

    namespace ObjBindPolicyInternal {
        class CopyHandlesFunctor {
        public:
            BSTObjectArena<uint64_t, 32>* arena;

            inline void operator()(uint64_t handle) {
                AutoMemoryContext ctx(0x16);
                arena->Push(handle);
            }
        };
    }
}

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

template <class T>
class BSTSmallSharedArray {
public:
    uint64_t data[2];
};


template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};


template <class K, class V, class Storage, class HashPolicy, class Allocator, uint32_t InitialSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::entry_type entry_type;

    struct const_iterator {
        entry_type* cur;
        entry_type* end;

        inline const_iterator(entry_type* e, uint32_t cap) : cur(0), end(0) {
            if (e) {
                cur = e;
                end = e + cap;
                bool go = true;
                while (go) {
                    if (cur >= end || cur->next) {
                        go = false;
                    } else {
                        ++cur;
                    }
                }
            }
        }

        inline void Advance() {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    };

    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    entry_type* entries;

protected:
    // Iterates occupied scatter table entries and copies each handle into the functor's object arena.
    // src: PC_PDB_2019 0x1426e73b0
    template <class Functor>
    void ForEachImpl(Functor& aFunctor) const {
        const_iterator it(entries, capacity);
        entry_type* endPtr = entries ? entries + capacity : 0;
        while (it.cur != endPtr) {
            aFunctor(it.cur->key);
            it.Advance();
        }
    }
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        uint64_t,
        BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> >,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<uint64_t>,
        BSTScatterTableHeapAllocator<
            BSTScatterTableEntry<
                uint64_t,
                BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> >,
                BSTScatterTableDefaultKVStorage
            >
        >,
        8
    >
> BoundScriptTable;

template void BoundScriptTable::ForEachImpl<BSScript::ObjBindPolicyInternal::CopyHandlesFunctor>(
    BSScript::ObjBindPolicyInternal::CopyHandlesFunctor& functor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_ObjBindPolicyInternal

// @f4 0x1426e7a30  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ClearBoundInfoFunctor {
class MemoryManager;
namespace BSScript {
class BoundScript;
}
void BSTScatterTableBase_KillTable_ClearBoundInfoFunctor(uint8_t *self,uint8_t *a1,bool a2);
namespace BSScript {
class BoundScript {
public:
    void ClearProperties();
};
}
class MemoryManager {
    friend void BSTScatterTableBase_KillTable_ClearBoundInfoFunctor(uint8_t *self,uint8_t *a1,bool a2);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

void BSFixedString_dtor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void BSTScatterTableBase_KillTable_ClearBoundInfoFunctor(uint8_t *self,uint8_t *aFunctor,bool abFreeMemory)
{
    int interlockedDecrement;
    int64_t v3;
    uint8_t *this_00;
    uint8_t *v4;
    int64_t *v6;
    unsigned int v8;

    v6 = *(int64_t **)(self + 0x20);
    if (v6 != (int64_t *)0x0) {
        v8 = *(int *)(self + 4);
        {
            while (v8 != 0) {
                v8 = v8 + -1;
                if (v6[3] != 0) {
                    v3 = *v6;
                    if (v3 != *(int64_t *)(aFunctor + 8)) {
                        MemoryContextScope ctx0(0x16);
                        (*(void (**)(int64_t *, int64_t))(**(int64_t **)aFunctor + 0x28))(*(int64_t **)aFunctor,v3);
                    }
                    int64_t *pv = v6 + 1;
                    v6[3] = 0;
                    if (*(int *)pv == 1) {
                        this_00 = *(uint8_t **)(pv + 1);
                        if (this_00 != (uint8_t *)0x0) {
                        interlockedDecrement = _InterlockedDecrement((long *)&*this_00);
                        if (interlockedDecrement == 0) {
                            ((BSScript::BoundScript *)(this_00))->ClearProperties();
                            BSFixedString_dtor((uint8_t *)(this_00 + 8));
                            if (MemoryManager_Instance_uiinitFence != 2) {
                                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
                            }
                            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(this_00), false);
                        }
                        }
                    }
                }
                v6 = v6 + 4;
            }
        }
        if (abFreeMemory) {
            v4 = *(uint8_t **)(self + 0x20);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v4), false);
            *(uint32_t *)(self + 4) = 0;
            *(uint64_t *)(self + 0x20) = 0;
        }
    }
    else {
        *(uint32_t *)(self + 4) = 0;
    }
    *(uint32_t *)(self + 8) = *(uint32_t *)(self + 4);
    *(uint32_t *)(self + 0xc) = *(uint32_t *)(self + 4);
    return;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ClearBoundInfoFunctor

// @f4 0x1426e7db0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy {
struct MergedBoundScript { void* a; void* b; };
extern "C" void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(void** dst, void* const* src);
struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_MergedBoundScript(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const MergedBoundScript* value);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_MergedBoundScript(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    FixedStr key;
    MergedBoundScript value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const MergedBoundScript& newValue) {
        BSTScatterTableKernel_ConstructEntry_MergedBoundScript(this, nextEntry, &newKey, &newValue);
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const MergedBoundScript* value);
};

// src: PC_PDB_2019 0x1426e7db0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const MergedBoundScript* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(&cur->value.a, &aValue->a); BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(&cur->value.b, &aValue->b);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_MergedBoundScript(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_MergedBoundScript(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_MergedBoundScript(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy

// @f4 0x1426e9860  bsscript/BSScriptObjectBindPolicy.cpp:74
namespace ns_BSScript_ConvertScriptMapToList_operator_call {
__declspec(thread) char DAT_tls_pad[0x9c0];


namespace BSScript {
class BoundScript {
public:
    enum class DiffType { One = 1, Two = 2, Three = 3 };
};
class MergedBoundScript : public BoundScript {
public:
    BoundScript::DiffType GetDiffType() const;
    char pad[0x40];
};
}


template <class T, class A>
class BSTArray {
public:
    unsigned int Add(const T& value);
};

class Context {
public:
    void* array;
    bool flag;
    char pad[7];
};

struct TlsGuard {
    unsigned int previous;
    TlsGuard() : previous(etMemContextS) { etMemContextS = 0x16; }
    ~TlsGuard() { etMemContextS = previous; }
};

int BSScript_ConvertScriptMapToList_operator_call(Context* self, void* arg2, BSScript::MergedBoundScript* akScript) {
    TlsGuard guard;
    if (akScript->GetDiffType() != BSScript::BoundScript::DiffType::Three || self->flag) {
        ((BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>*)self->array)->Add(*akScript);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSScript_ConvertScriptMapToList_operator_call
