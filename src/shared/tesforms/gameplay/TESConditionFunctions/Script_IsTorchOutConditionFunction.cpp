#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPointer.h"

extern __declspec(thread) bool Script_m_bSystemOutput;

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;


class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }
    long uiRefCount;
};

struct IntrusiveRefCountPolicy {
    template <class T>
    static void Release(T* apObject) {
        if (apObject && apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T>
class BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> {
public:
    void TryDetach() {
        if (pObject)
            IntrusiveRefCountPolicy::Release(pObject);
    }
    ~BSTSmartPointer() { TryDetach(); }

    T* pObject;
};

struct EquippedTorchEntry {
    void* pItem;
    BSTSmartPointer<BSIntrusiveRefCounted, BSTSmartPointerIntrusiveRefCount> spInstance;
    uint64_t uiUnk10;
    uint64_t uiUnk18;
    NiPointer<NiRefObject> spModel;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Destroy(T* p, uint32_t n)
    {
        for (uint32_t i = 0; i < n; ++i) p[i].~T();
    }
    void Release()
    {
        T* p = static_cast<T*>(QBuffer());
        if (p) {
            Destroy(p, size);
            Deallocate();
            size = 0;
        }
    }
    ~BSScrapArray() { Release(); }
};

struct TorchCollector {
    TorchCollector(BSScrapArray<EquippedTorchEntry>* apArray) : pArray(apArray) {}
    BSScrapArray<EquippedTorchEntry>* pArray;
};

class AIProcess {
public:
    bool ForEachEquippedItem(unsigned char aucType, const TorchCollector& arFunctor) const;
};

struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
};

class Script : public TESForm {
public:
    static bool IsTorchOutConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404cbbc0
bool Script::IsTorchOutConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (arData.pActionRef) {
        TESObjectREFR* pRef = arData.pActionRef;
        Actor* pActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
        if (pActor && pActor->pCurrentProcess) {
            BSScrapArray<EquippedTorchEntry> torchArray;
            pActor->pCurrentProcess->ForEachEquippedItem(0x22, TorchCollector(&torchArray));
            afReturnValue = torchArray.size ? 1.0f : 0.0f;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsTorchOut >> %0.2f", afReturnValue);
    return true;
}
