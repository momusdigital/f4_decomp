// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x14008a960  shared/extradata/ExtraDataList.cpp:6884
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
    kExtraData_HeadingTarget = 0x45
};




// A TESObjectREFR member that refreshes its head tracking (bound in the shared symbol map)
void TESObjectREFR_SetTargeted(TESObjectREFR* apRef, bool abUpdate);

template <class T>
class NiPointer {
public:
    struct Adopt {
    };

    NiPointer(T* apObject, Adopt) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle(const ObjectRefHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    uint32_t uiHandle;
};

// BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer (bound; returns the reference with a count taken)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& arHandle, TESObjectREFR*& arpRef);

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    BSExtraData() : pNext(nullptr) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraHeadingTarget : public BSExtraData {
public:
    explicit ExtraHeadingTarget(ObjectRefHandle ahTarget) : uiTarget(ahTarget.uiHandle) { usFlags = 0; ucType = kExtraData_HeadingTarget; }
    virtual ~ExtraHeadingTarget();

    void SetTarget(ObjectRefHandle ahTarget) { uiTarget = ahTarget.uiHandle; }

    uint32_t uiTarget;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetHeadTrackTargetExtra(ObjectRefHandle ahRef);
};

// src: PC_PDB_2019 0x14008a960
void ExtraDataList::SetHeadTrackTargetExtra(ObjectRefHandle ahRef)
{
    ScopedMemoryContext context(94);
    TESObjectREFR* spref = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, spref);
    NiPointer<TESObjectREFR> spRef(spref, NiPointer<TESObjectREFR>::Adopt());
    if (spRef) {
        ExtraHeadingTarget* pExtra = static_cast<ExtraHeadingTarget*>(ExtraDataList_GetExtraData(this, kExtraData_HeadingTarget));
        if (pExtra) {
            pExtra->SetTarget(ahRef);
        } else {
            AddExtra(new ExtraHeadingTarget(ahRef));
        }
        TESObjectREFR_SetTargeted(spRef, true);
    } else {
        RemoveExtra(kExtraData_HeadingTarget);
    }
}
