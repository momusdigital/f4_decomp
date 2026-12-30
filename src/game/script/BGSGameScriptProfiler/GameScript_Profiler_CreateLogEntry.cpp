#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "types/ScrapHeap.h"

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    const char* QString() const;

    BSStringPool::Entry* pData;
};

extern BSFixedString sNoneC; // sNoneC

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObj) {
        if (apObj) {
            apObj->IncRef();
        }
    }

    static void Release(T* apObj) {
        if (apObj && apObj->DecRef() == 0) {
            delete apObj;
        }
    }
};

template <class T, template <class> class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) {
        RefPolicy<T>::Acquire(arOther.pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther) {
        if (pPtr != arOther.pPtr) {
            if (pPtr) {
                RefPolicy<T>::Release(pPtr);
            }
            pPtr = arOther.pPtr;
            if (pPtr) {
                RefPolicy<T>::Acquire(pPtr);
            }
        }
        return *this;
    }
    ~BSTSmartPointer() {
        RefPolicy<T>::Release(pPtr);
    }

    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSTDefaultScatterTable;

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap {
public:
    uint64_t fields[6];
};

class BSLog;


extern uint64_t BSTimer_uiFrequency;

namespace GameScript {
    class Profiler;
}

class BSTimer {
    friend class GameScript::Profiler;
protected:
    int64_t GetHighPrecisionTime() const;

    int64_t iLastTime;
    int64_t timerData[7];
};

int BSsprintf(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

namespace BSScript {
    class TypeInfo {
    public:
        uint64_t data;
    };

    class Object {
    public:
        ~Object();
        uint64_t GetHandle() const;
        void IncRef();
        uint32_t DecRef();

        void operator delete(void* apPtr) {
            MemoryManager::Instance().Deallocate(apPtr, false);
        }
    };

    class Variable {
    public:
        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;

        TypeInfo VarType;
        uint64_t uiValue;
    };

    struct IObjectHandlePolicy {
        virtual ~IObjectHandlePolicy() {}
        virtual void Slot1() = 0;
        virtual void Slot2() = 0;
        virtual void Slot3() = 0;
        virtual void Slot4() = 0;
        virtual void Slot5() = 0;
        virtual void Slot6() = 0;
        virtual void Slot7() = 0;
        virtual void Slot8() = 0;
        virtual void Slot9() = 0;
        virtual void Slot10() = 0;
        virtual void Slot11() = 0;
        virtual void Slot12() = 0;
        virtual void Slot13() = 0;
        virtual void Slot14() = 0;
        virtual void ConvertHandleToString(uint64_t auiHandle, BSFixedString& arOutString) const = 0;
    };

    class IVirtualMachine {
    public:
        virtual ~IVirtualMachine() {}

        void IncRef() {
            _InterlockedIncrement(&uiRefCount);
        }

        uint32_t DecRef() {
            return static_cast<uint32_t>(_InterlockedDecrement(&uiRefCount));
        }

        volatile long uiRefCount;
    };

    class IProfilePolicy {
    public:
        virtual ~IProfilePolicy() {}
    };
}

extern BSScript::IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

class GameVM {
public:
    uintptr_t gameVMData[22];
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

namespace GameScript {
    class Profiler : public BSScript::IProfilePolicy {
    public:
        BSSpinLock kDataLock;
        BSLog* pGlobalProfilingLog;
        BSTHashMap<unsigned int, BSLog*, BSTDefaultScatterTable> kWatchedStacks;
        BSTHashMap<BSFixedString, BSLog*, BSTDefaultScatterTable> kWatchedScripts;
        BSTHashMap<uint64_t, BSLog*, BSTDefaultScatterTable> kWatchedObjects;
        BSTArray<BSTTuple<BSFixedString, uint64_t>, BSTArrayHeapAllocator> WatchedStackRoots;
        BSTimer ktimer;

    private:
        void CreateLogEntry(
            const char* asPrefix,
            unsigned int auiStackID,
            unsigned int auiFrameNumber,
            const BSScript::Variable& akSelf,
            const BSFixedString& asScriptName,
            const BSFixedString& asStateName,
            const BSFixedString& asFunctionName,
            char*& arpLogEntry);
    };
}

// src: PC_PDB_2019 0x1413447f0
void GameScript::Profiler::CreateLogEntry(
    const char* asPrefix,
    unsigned int auiStackID,
    unsigned int auiFrameNumber,
    const BSScript::Variable& akSelf,
    const BSFixedString& asScriptName,
    const BSFixedString& asStateName,
    const BSFixedString& asFunctionName,
    char*& arpLogEntry)
{
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
    spVM = BSTSingletonSDMBase_pinstanceS_GameVM->spVM;
    BSFixedString sObjName(sNoneC);
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> sobj(akSelf.AsObjectReference());
    if (sobj) {
        BSScript_Object_pHandlePolicy->ConvertHandleToString(sobj->GetHandle(), sObjName);
    }

    size_t uiPrefixLen = strlen(asPrefix);
    size_t uiObjLen = strlen(sObjName.QString());
    size_t uiScriptLen = strlen(asScriptName.QString());
    size_t uiStateLen = strlen(asStateName.QString());
    size_t uiFuncLen = strlen(asFunctionName.QString());
    uint32_t uiBufSize = static_cast<uint32_t>(uiFuncLen + uiObjLen) + static_cast<uint32_t>(uiPrefixLen + uiScriptLen + uiStateLen + 48);

    arpLogEntry = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiBufSize, 8));

    const char* pFunc = asFunctionName.QString();
    const char* pState = asStateName.QString();
    const char* pScript = asScriptName.QString();
    const char* pObj = sObjName.QString();
    uint64_t uiTime = static_cast<uint64_t>(ktimer.GetHighPrecisionTime() - ktimer.iLastTime) * 1000000ULL / BSTimer_uiFrequency;

    BSsprintf(
        arpLogEntry,
        uiBufSize,
        "%I64u^%s^%u^%u^%s^%s.%s.%s",
        uiTime,
        asPrefix,
        auiStackID,
        auiFrameNumber,
        pObj,
        pScript,
        pState,
        pFunc);
}
