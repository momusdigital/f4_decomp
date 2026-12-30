// Functions of shared/extradata/ExtraInitActions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <memory>
#include "BSTArray.h"
#include <stdio.h>
#include <new>
#include "TESForm.h"
#include "shared/TableEntry.h"

// @f4 0x140044970  shared/extradata/ExtraInitActions.cpp:45
namespace ns_InitActionI_Append {
class InitActionI
{
public:
    virtual ~InitActionI();

    void SetNext(std::unique_ptr<InitActionI> aupNext)
    {
        upNext = std::move(aupNext);
    }

    template <class Func>
    void ForEach(const Func& arFunc)
    {
        for (InitActionI* pIter = this; pIter; pIter = pIter->upNext.get())
        {
            if (!arFunc(*pIter))
            {
                break;
            }
        }
    }

protected:
    static void Append(std::unique_ptr<InitActionI>& arHead, std::unique_ptr<InitActionI> aAction);

    std::unique_ptr<InitActionI> upNext;
};

// src: PC_PDB_2019 0x140044970
void InitActionI::Append(std::unique_ptr<InitActionI>& arHead, std::unique_ptr<InitActionI> aAction)
{
    if (aAction)
    {
        if (!arHead)
        {
            arHead = std::move(aAction);
        }
        else
        {
            // Hang the new action off the last one in the chain.
            arHead->ForEach([&](InitActionI& arAction) -> bool
            {
                if (!arAction.upNext)
                {
                    arAction.SetNext(std::move(aAction));
                    return false;
                }
                return true;
            });
        }
    }
}
}   // namespace ns_InitActionI_Append

// @f4 0x140044d90  shared/extradata/ExtraInitActions.cpp:240
namespace ns_ExtraInitActions_GetOrCreate {
extern char MemoryManager_Instance_cbuffer[];       // MemoryManager cbuffer
extern uint32_t MemoryManager_Instance_uiinitFence;     // MemoryManager uiinitFence

class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAlignmentRequired);
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apInitFence);
};


class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};

class BSExtraData {
public:
    BSExtraData(uint8_t aeType) : pNext(0), usFlags(0), eType(aeType) {}
    virtual ~BSExtraData();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);

    BSExtraData* pNext;   // 08
    uint16_t usFlags;     // 10
    uint8_t eType;        // 12
};

class InitActionI;
class TESObjectREFR;

class ExtraInitActions : public BSExtraData {
public:
    ExtraInitActions() : BSExtraData(0x16), upHead(0) {}
    ~ExtraInitActions();
    static ExtraInitActions* GetOrCreate(TESObjectREFR& arReference);

    InitActionI* upHead;   // 18
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    BSExtraData* pHead;
    uint64_t ppTail;
    uint64_t pFlags;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t aeType) const {
        BSAutoReadLock lock(&ExtraRWLock);
        return ExtraData.GetExtraData(aeType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra) {
        BSAutoWriteLock lock(&ExtraRWLock);
        return ExtraData.AddExtra(apExtra);
    }

    uint32_t uiRefCount;                   // 00
    BaseExtraList ExtraData;               // 08
    mutable BSReadWriteLock ExtraRWLock;   // 20
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};


class TESObjectREFR : public TESForm {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t data_pObjectReference;
    uint64_t unke8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;   // 100
};

// src: PC_PDB_2019 0x140044d90
ExtraInitActions* ExtraInitActions::GetOrCreate(TESObjectREFR& arReference) {
    ExtraInitActions* pExtra = static_cast<ExtraInitActions*>(arReference.spExtraList->GetByType(0x16));
    if (!pExtra) {
        pExtra = new ExtraInitActions();
        arReference.spExtraList->AddExtra(pExtra);
        arReference.AddChange(0x80000000);
    }
    return pExtra;
}
}   // namespace ns_ExtraInitActions_GetOrCreate

// @f4 0x140045550  shared/extradata/ExtraInitActions.h:77
namespace ns_InitActionI_ForEach_lambda_0d0705f6 {
class InitActionI
{
public:
    virtual ~InitActionI();

    void SetNext(std::unique_ptr<InitActionI> aupNext)
    {
        upNext = std::move(aupNext);
    }

    template <class Func>
    void ForEach(const Func& arFunc);

    std::unique_ptr<InitActionI> upNext;
};

struct lambda_0d0705f6f07f702c9b3c9fc8c11bbfa0
{
    std::unique_ptr<InitActionI>* pupNext;

    bool operator()(InitActionI& arAction) const
    {
        if (!arAction.upNext)
        {
            arAction.SetNext(std::move(*pupNext));
            return false;
        }
        return true;
    }
};

// src: PC_PDB_2019 0x140045550
template <>
void InitActionI::ForEach<lambda_0d0705f6f07f702c9b3c9fc8c11bbfa0>(
    const lambda_0d0705f6f07f702c9b3c9fc8c11bbfa0& arFunc)
{
    for (InitActionI* pIter = this; pIter; pIter = pIter->upNext.get())
    {
        if (!arFunc(*pIter))
        {
            break;
        }
    }
}
}   // namespace ns_InitActionI_ForEach_lambda_0d0705f6

// @f4 0x140045630  shared/extradata/ExtraInitActions.h:77
namespace ns_InitActionI_ForEach_lambda_660a9935 {
// src: PC_PDB_2019 (InitActionI, Shared/ExtraData/ExtraInitActions.cpp): one queued init action; the actions form a
// singly linked chain owned through upNext.
class InitActionI
{
public:
    virtual ~InitActionI();

    template <class Func>
    void ForEach(const Func& arFunc)
    {
        for (InitActionI* pAction = this; pAction; pAction = pAction->upNext.get()) {
            if (arFunc(*pAction))
                return;
        }
    }

    std::unique_ptr<InitActionI> upNext;  // 08
};

// The lambda of the original (it captures the action to unlink by reference): finds the action whose successor is
// the target and splices the target out of the chain, which deletes it.
struct UnlinkInitActionFunc
{
    bool operator()(InitActionI& arAction) const
    {
        if (arAction.upNext.get() == rpTarget) {
            std::unique_ptr<InitActionI> upRest(std::move(rpTarget->upNext));
            arAction.upNext = std::move(upRest);
            return true;
        }
        return false;
    }

    InitActionI* const& rpTarget;

private:
    UnlinkInitActionFunc& operator=(const UnlinkInitActionFunc&);
};

// src: PC_PDB_2019 0x140045630: InitActionI::ForEach<lambda> (Shared/ExtraData/ExtraInitActions.cpp)
template void InitActionI::ForEach<UnlinkInitActionFunc>(const UnlinkInitActionFunc& arFunc);
}   // namespace ns_InitActionI_ForEach_lambda_660a9935

// @f4 0x140045ee0  shared/tesforms/world/TESObjectREFR.h:676
namespace ns_TESObjectREFR_GetExtraData {
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

// Holds a read lock for a scope.  src: modding community (BSAutoReadLock)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

struct ExtraDataList {
    uint64_t unk00;
    uint8_t table[0x18];
    uint8_t lock[8];
};

TableEntry* BaseExtraList_GetExtraData(void* table, bool create);

struct TESObjectREFR {
    TableEntry* TESObjectREFR_GetExtraData(bool create);

    uint8_t unk000[0x100];
    ExtraDataList* spExtraList;
};

// Looks up the entry under the table's read lock.
TableEntry* TESObjectREFR::TESObjectREFR_GetExtraData(bool aType) {
    ExtraDataList* locked = spExtraList;
    BSAutoReadLock guard(reinterpret_cast<BSReadWriteLock*>(locked->lock));
    return BaseExtraList_GetExtraData(locked->table, aType);
}
}   // namespace ns_TESObjectREFR_GetExtraData

// @f4 0x1400461b0  shared/extradata/ExtraInitActions.h:105
class Controller {
public:
    virtual ~Controller();
};

template <class T>
struct UniquePtr {
    ~UniquePtr() {
        if (pointer) {
            delete pointer;
        }
    }

    UniquePtr& operator=(UniquePtr&& other) {
        if (this != &other) {
            T* incoming = other.pointer;
            other.pointer = 0;
            if (incoming != pointer) {
                if (pointer) {
                    delete pointer;
                }
                pointer = incoming;
            }
        }
        return *this;
    }

    T* pointer;
    uint64_t deleter;
};

struct ControllerOwner {
    void InitActionI_SetNext(UniquePtr<Controller> controller);

    uint64_t unk00;
    UniquePtr<Controller> current;
};

// Takes ownership of the controller.
void ControllerOwner::InitActionI_SetNext(UniquePtr<Controller> controller) {
    current = static_cast<UniquePtr<Controller>&&>(controller);
}
