// Functions of gamebryo/corelibs/nimain/NiObjectNET in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "shared/BSAutoLockReadLockPolicy.h"

// @f4 0x141b97360  gamebryo/corelibs/nimain/NiObjectNET.cpp:46
namespace ns_NiObjectNET_CopyMembers {
class NiObject;
class NiCloningProcess;
class NiNode;
class BSGeometry;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
    BSTHashMap<NiObject*, bool> m_kProcessMap;
    int m_eCopyType;
    char m_cAppendChar;
};

// src: PC_PDB_2019 (class name).  Only the slots this function calls are named (RTTI casts).
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual NiNode* IsNode();               // slot 4
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual BSGeometry* IsGeometry();       // slot 8
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);   // slot 26
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void ProcessClone(NiCloningProcess& kCloning);   // slot 32
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void PostLinkObject(NiObject* apObject);   // slot 42 (reasoned name)

    void CopyMembers(NiObject* pkDest, NiCloningProcess& kCloning);

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& kPtr)
    {
        if (m_pObject != kPtr.m_pObject) {
            if (kPtr.m_pObject) {
                kPtr.m_pObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = kPtr.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

void* NiMalloc(size_t stSize);
void NiFree(void* pvMem);

// src: PC_PDB_2019 (class and member names)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    BSFixedString& operator=(BSFixedString&& arOther);

    const char* QString() const;
    operator const char*() const { return QString(); }

    void* pData;
};

class NiTimeController;

// src: PC_PDB_2019 (class name)
class NiExtraDataContainer {
protected:
    friend class NiObjectNET;
    NiExtraDataContainer* Clone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 (class and member names)
class NiObjectNET : public NiObject {
public:
    enum CopyType {
        COPY_NONE,
        COPY_EXACT,
        COPY_UNIQUE
    };

    void CopyMembers(NiObjectNET* pkDest, NiCloningProcess& kCloning);

    BSFixedString m_kName;
    NiPointer<NiObject> m_spControllers;
    NiExtraDataContainer* pExtra;
};

// src: PC_PDB_2019 0x141b97360
void NiObjectNET::CopyMembers(NiObjectNET* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);

    if (kCloning.m_eCopyType == COPY_EXACT) {
        pkDest->m_kName = m_kName;
    } else if (kCloning.m_eCopyType == COPY_UNIQUE) {
        if (m_kName) {
            size_t stQuantity = strlen(m_kName) + 2;
            char* pcNamePlus = static_cast<char*>(NiMalloc(stQuantity));
            strcpy_s(pcNamePlus, stQuantity, m_kName);
            pcNamePlus[stQuantity - 2] = kCloning.m_cAppendChar;
            pcNamePlus[stQuantity - 1] = 0;
            pkDest->m_kName = BSFixedString(pcNamePlus);
            NiFree(pcNamePlus);
        }
    }

    if (pExtra) {
        pkDest->pExtra = pExtra->Clone(kCloning);
    }

    if (m_spControllers.m_pObject) {
        pkDest->m_spControllers = m_spControllers.m_pObject->CreateClone(kCloning);
    }
}
}   // namespace ns_NiObjectNET_CopyMembers

// @f4 0x141b97c30  gamebryo/corelibs/nimain/NiObjectNET.cpp:291
namespace ns_NiObjectNET_RemoveController {
// NiObjectNET::RemoveController: unlinks a controller from the object's controller list.
// src: symbol map (?RemoveController@NiObjectNET@@QEAAXPEAVNiTimeController@@@Z)



class NiTimeController : public NiRefObject
{
public:
    NiTimeController* GetNext() const { return m_spNext; }
    void SetNext(NiTimeController* pkNext) { m_spNext = pkNext; }

    uint8_t unk10[0x40 - 0x10];
    NiPointer<NiTimeController> m_spNext;
};

class NiObjectNET : public NiRefObject
{
public:
    void RemoveController(NiTimeController* pkControl);

    void* m_kName;
    NiPointer<NiTimeController> m_spControllers;
};

void NiObjectNET::RemoveController(NiTimeController* pkControl)
{
    if (pkControl && m_spControllers)
    {
        if (m_spControllers == pkControl)
        {
            NiPointer<NiTimeController> spControl = pkControl;
            m_spControllers = pkControl->GetNext();
            spControl->SetNext(0);
        }
        else
        {
            NiTimeController* pkPrev = m_spControllers;
            NiTimeController* pkNext = pkPrev->GetNext();
            while (pkNext && pkNext != pkControl)
            {
                pkPrev = pkNext;
                pkNext = pkNext->GetNext();
            }
            if (pkNext)
            {
                NiPointer<NiTimeController> spControl = pkControl;
                pkPrev->SetNext(pkControl->GetNext());
                spControl->SetNext(0);
            }
        }
    }
}
}   // namespace ns_NiObjectNET_RemoveController

// @f4 0x141b98220  gamebryo/corelibs/nimain/NiExtraData.h:132

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct RefObj {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Obj {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t unk14;
    BSReadWriteLock lock18;
};

extern "C" void NiExtraDataContainer_CheckLargeSize(Obj* self);

void NiExtraDataContainer_Add(Obj* self, RefObj* obj) {
    AutoWriteLock guard(&self->lock18);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> func(&self->alloc);
    uint32_t idx = self->base.AddUninitialized(func, self->alloc.capacity, sizeof(RefObj*));
    if (idx != static_cast<uint32_t>(-1)) {
        RefObj** slot = static_cast<RefObj**>(self->alloc.data) + idx;
        if (slot) {
            *slot = obj;
            if (obj) {
                _InterlockedIncrement(&obj->refCount);
            }
        }
    }
    NiExtraDataContainer_CheckLargeSize(self);
}

// @f4 0x141b982b0  gamebryo/corelibs/nimain/NiExtraData.h:151
namespace BSStringPool { struct Entry; }

template<class T, class A = BSTArrayHeapAllocator> class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return this->data[i]; }
    const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
};

class NiExtraDataContainer {
protected:
    NiExtraData* FindExtra(const BSFixedString& arKey) const;
    int FindIndex(const BSFixedString& arKey) const;
    BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator> ExtraA;
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141b982b0
NiExtraData* NiExtraDataContainer::FindExtra(const BSFixedString& arKey) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(Lock);
    int iIndex = FindIndex(arKey);
    return iIndex >= 0 ? ExtraA[iIndex] : NiPointer<NiExtraData>();
}
