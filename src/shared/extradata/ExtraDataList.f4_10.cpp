// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSSimpleList.h"
#include "BSPointerHandle.h"

// @f4 0x14008ea30  shared/extradata/ExtraDataList.cpp:9670
namespace ns_ExtraDataList_AddActivateParent {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

enum EXTRA_DATA_TYPE {
    kExtraData_ActivateRef = 0x52
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

class TESObjectREFR;

// src: PC_PDB_2019 (class name)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        uiHandle = arHandle.uiHandle;
        return *this;
    }

    unsigned int uiHandle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

// src: PC_PDB_2019 (struct name).  Reasoned fields.
struct REF_ACTIVATE_DATA {
    REF_ACTIVATE_DATA() : fDelay(0.0f) {}

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    ObjectRefHandle hRef;  // 00
    float fDelay;          // 04
};

// Puts an item at the front of an engine list (the old head moves into a new second node).
template <class T>
__forceinline void PushFront(BSSimpleList<T>& arList, const T& arItem)
{
    if (arList.m_item) {
        BSSimpleList<T>* pNode = static_cast<BSSimpleList<T>*>(MemoryManager::GetSingleton().Allocate(sizeof(BSSimpleList<T>), 0, false));
        if (pNode) {
            pNode->m_item = arList.m_item;
            pNode->m_pkNext = nullptr;
        } else {
            pNode = nullptr;
        }
        pNode->m_pkNext = arList.m_pkNext;
        arList.m_pkNext = pNode;
    }
    arList.m_item = arItem;
}

// src: PC_PDB_2019 (class and member names)
class ExtraActivateRef : public BSExtraData {
public:
    ExtraActivateRef();
    virtual ~ExtraActivateRef();

    REF_ACTIVATE_DATA* GetData(TESObjectREFR* apRef);

    char pad18[0x20 - 0x18];
    BSSimpleList<REF_ACTIVATE_DATA*> kParents;  // 20
};

// ExtraDataList::GetByType
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void AddActivateParent(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x14008ea30
void ExtraDataList::AddActivateParent(TESObjectREFR* apRef)
{
    if (apRef) {
        ScopedMemoryContext context(94);
        ExtraActivateRef* pExtra = static_cast<ExtraActivateRef*>(ExtraDataList_GetExtraData(this, kExtraData_ActivateRef));
        if (pExtra) {
            if (!pExtra->GetData(apRef)) {
                REF_ACTIVATE_DATA* pData = new REF_ACTIVATE_DATA();
                pData->hRef = apRef->GetHandle();
                PushFront(pExtra->kParents, pData);
            }
        } else {
            pExtra = new ExtraActivateRef();
            AddExtra(pExtra);
            REF_ACTIVATE_DATA* pData = new REF_ACTIVATE_DATA();
            pData->hRef = apRef->GetHandle();
            PushFront(pExtra->kParents, pData);
        }
    }
}
}   // namespace ns_ExtraDataList_AddActivateParent

// @f4 0x14008ed60  shared/extradata/ExtraDataList.cpp:9742
namespace ns_ExtraDataList_SetActivateDelay {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

enum EXTRA_DATA_TYPE {
    kExtraData_ActivateRef = 0x52
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

class TESObjectREFR;

// src: PC_PDB_2019 (class name)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        uiHandle = arHandle.uiHandle;
        return *this;
    }

    unsigned int uiHandle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

// src: PC_PDB_2019 (struct name).  Reasoned fields.
struct REF_ACTIVATE_DATA {
    REF_ACTIVATE_DATA() : fDelay(0.0f) {}

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    ObjectRefHandle hRef;  // 00
    float fDelay;          // 04
};

// Puts an item at the front of an engine list (the old head moves into a new second node).
template <class T>
__forceinline void PushFront(BSSimpleList<T>& arList, const T& arItem)
{
    if (arList.m_item) {
        BSSimpleList<T>* pNode = static_cast<BSSimpleList<T>*>(MemoryManager::GetSingleton().Allocate(sizeof(BSSimpleList<T>), 0, false));
        if (pNode) {
            pNode->m_item = arList.m_item;
            pNode->m_pkNext = nullptr;
        } else {
            pNode = nullptr;
        }
        pNode->m_pkNext = arList.m_pkNext;
        arList.m_pkNext = pNode;
    }
    arList.m_item = arItem;
}

// src: PC_PDB_2019 (class and member names)
class ExtraActivateRef : public BSExtraData {
public:
    ExtraActivateRef();
    virtual ~ExtraActivateRef();

    REF_ACTIVATE_DATA* GetData(TESObjectREFR* apRef);

    char pad18[0x20 - 0x18];
    BSSimpleList<REF_ACTIVATE_DATA*> kParents;  // 20
};

// ExtraDataList::GetByType
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetActivateDelay(TESObjectREFR* apRef, float afVal);
};

// src: PC_PDB_2019 0x14008ed60
void ExtraDataList::SetActivateDelay(TESObjectREFR* apRef, float afVal)
{
    if (apRef) {
        ScopedMemoryContext context(94);
        REF_ACTIVATE_DATA* pData = nullptr;
        ExtraActivateRef* pExtra = static_cast<ExtraActivateRef*>(ExtraDataList_GetExtraData(this, kExtraData_ActivateRef));
        if (!pExtra) {
            pExtra = new ExtraActivateRef();
            AddExtra(pExtra);
        } else {
            pData = pExtra->GetData(apRef);
        }
        if (!pData) {
            REF_ACTIVATE_DATA* pNew = new REF_ACTIVATE_DATA();
            pData = pNew;
            if (pData) {
                PushFront(pExtra->kParents, pData);
            }
            pData->hRef = apRef->GetHandle();
        }
        pData->fDelay = afVal;
    }
}
}   // namespace ns_ExtraDataList_SetActivateDelay
