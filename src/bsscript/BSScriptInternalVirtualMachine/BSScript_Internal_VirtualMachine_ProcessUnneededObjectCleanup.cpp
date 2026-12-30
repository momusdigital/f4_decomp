#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScript_IVirtualMachine.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

extern "C" float BSPrecisionTimer_fFrequencyMS;
extern "C" __declspec(thread) int etMemContextS;

namespace BSCRC32 {
void GenerateCRC(unsigned&, uint64_t, unsigned);
}

struct BSPrecisionTimer {
    static int64_t GetTimer();
};

enum MEM_CONTEXT {
    MC_VM = 20
};

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT memContext) : iOldMemContext(etMemContextS) {
        etMemContextS = memContext;
    }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }

    int iOldMemContext;
};

template <class T, template <class> class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) {
        if (apPtr)
            apPtr->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(0) {
        T* p = arOther.pPtr;
        if (p) {
            pPtr = p;
            p->IncRef();
        }
    }
    ~BSTSmartPointer() {
        if (pPtr && pPtr->DecRef() == 0)
            delete pPtr;
    }

    const BSTSmartPointer& operator=(T* apPtr);

    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSScript {

struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int typeID, uint64_t handle) const = 0;
    virtual bool GetHandleType(uint64_t handle, unsigned int& typeID) const = 0;
    virtual bool IsHandleLoaded(uint64_t handle) const = 0;
    virtual bool IsHandleObjectAvailable(uint64_t handle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(uint64_t handle) const = 0;
    virtual uint64_t EmptyHandle() const = 0;
};

class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();
    virtual void EnsureBaseDataLoaded(uint64_t handle) = 0;
    virtual void ObjectNoLongerNeeded(uint64_t handle) = 0;
};

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }

    BSFixedString name;
};

class Object {
public:
    ~Object();
    void IncRef();
    unsigned DecRef();
    bool GetInUse(unsigned) const;

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
    static void operator delete(void*, void*) {}

    uintptr_t flags;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spType;
};

namespace Internal {
class AttachedScript {
public:
    uintptr_t uiPtrAndFlagsStorage;

    AttachedScript(const AttachedScript& source) {
        Object* object = source.GetObject();
        uiPtrAndFlagsStorage = reinterpret_cast<uintptr_t>(object);
        if (object)
            object->IncRef();
        uiPtrAndFlagsStorage = source.uiPtrAndFlagsStorage;
    }

    ~AttachedScript() {
        Object* object = GetObject();
        uiPtrAndFlagsStorage = reinterpret_cast<uintptr_t>(object);
        if (object && object->DecRef() == 0)
            delete object;
    }

    AttachedScript& operator=(const AttachedScript& source) {
        const uintptr_t script = source.uiPtrAndFlagsStorage;
        uiPtrAndFlagsStorage &= ~uintptr_t(1);
        *reinterpret_cast<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>*>(this) =
            reinterpret_cast<Object*>(script & ~uintptr_t(1));
        uiPtrAndFlagsStorage = script;
        return *this;
    }

    Object* GetObject() const {
        return reinterpret_cast<Object*>(uiPtrAndFlagsStorage & ~uintptr_t(1));
    }

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
    static void operator delete(void*, void*) {}
};
}
}

template <class T>
class BSTSmallSharedArray {
public:
    unsigned uiSize;
    union {
        uintptr_t inlineStorage;
        T* pExternalStorage;
    };

    BSTSmallSharedArray() : uiSize(0) {}

    ~BSTSmallSharedArray() {
        if (uiSize == 1)
            Single()->~T();
    }

    BSTSmallSharedArray& operator=(const BSTSmallSharedArray&);
    void RemoveFast(unsigned);

    void CopyFrom(const BSTSmallSharedArray& source) {
        if (source.uiSize == 1)
            new (Single()) T(*source.Single());
        else
            inlineStorage = source.inlineStorage;
        uiSize = source.uiSize;
    }

    __forceinline void Assign(const BSTSmallSharedArray& source) {
        if (source.uiSize == 1) {
            if (uiSize == 1) {
                *Single() = *source.Single();
            } else {
                new (Single()) T(*source.Single());
            }
        } else {
            DestroySingle();
            inlineStorage = source.inlineStorage;
        }
        uiSize = source.uiSize;
    }

    void DestroySingle() {
        if (uiSize == 1)
            Single()->~T();
    }

    T* Single() { return reinterpret_cast<T*>(&inlineStorage); }
    const T* Single() const { return reinterpret_cast<const T*>(&inlineStorage); }

    T* Data() { return uiSize > 1 ? pExternalStorage : Single(); }
};

namespace BSScript {
namespace Internal {

struct AttachedScriptEntry {
    uint64_t key;
    BSTSmallSharedArray<AttachedScript> value;
    AttachedScriptEntry* pNext;
};

struct AttachedScriptIterator {
    AttachedScriptEntry* pCurr;
    AttachedScriptEntry* pEnd;

    AttachedScriptIterator() {}
    ~AttachedScriptIterator() {}
    AttachedScriptIterator(AttachedScriptEntry* current, AttachedScriptEntry* end) : pCurr(current), pEnd(end) {}
    AttachedScriptIterator(const AttachedScriptIterator& source) : pCurr(source.pCurr), pEnd(source.pEnd) {}
    AttachedScriptIterator& operator=(const AttachedScriptIterator& source) {
        if (this == &source)
            return *this;
        pCurr = source.pCurr;
        pEnd = source.pEnd;
        return *this;
    }

    void Advance() {
        do {
            ++pCurr;
        } while (pCurr < pEnd && !pCurr->pNext);
    }
};

struct AttachedScriptsTable {
    unsigned allocatorTag;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    AttachedScriptEntry* pTerminator;
    void* allocator;
    AttachedScriptEntry* pTable;

    AttachedScriptEntry* End() const {
        return pTable ? pTable + uiSize : 0;
    }

    AttachedScriptIterator Begin() const {
        AttachedScriptEntry* current = 0;
        AttachedScriptEntry* end = 0;
        if (AttachedScriptEntry* table = pTable) {
            current = table;
            end = table + uiSize;
            while (current < end ? !current->pNext : false)
                ++current;
        }
        return AttachedScriptIterator(current, end);
    }

    AttachedScriptIterator BSTScatterTableBase_FindImpl(const uint64_t& handle);

    AttachedScriptIterator Find(const uint64_t& handle) {
        return BSTScatterTableBase_FindImpl(handle);
    }

    bool Empty() const { return uiSize - uiFree == 0; }

    __forceinline AttachedScriptIterator Erase(AttachedScriptIterator position) {
        AttachedScriptEntry* current = position.pCurr;
        if (current) {
            AttachedScriptEntry* entry = current->pNext;
            if (entry) {
                if (entry == pTerminator) {
                    unsigned crc;
                    BSCRC32::GenerateCRC(crc, current->key, 0);
                    AttachedScriptEntry* previous = pTable + ((uiSize - 1) & crc);
                    if (previous != current) {
                        while (previous->pNext != current)
                            previous = previous->pNext;
                        previous->pNext = pTerminator;
                    }
                    entry = current;
                    ++current;
                } else {
                    current->key = entry->key;
                    current->value = entry->value;
                    current->pNext = entry->pNext;
                    if (entry < current)
                        ++current;
                }
                entry->pNext = 0;
                entry->value.DestroySingle();
                ++uiFree;
            }
            while (current < position.pEnd ? !current->pNext : false)
                ++current;
        }
        return AttachedScriptIterator(current, position.pEnd);
    }
};

class VirtualMachine : public IVirtualMachine {
    char vmInterfaces[0x80];
    IObjectHandlePolicy& rkHandlePolicy;
    ObjectBindPolicy& rkObjectBindPolicy;
    char vmState[0xbd58];
    BSSpinLock kAttachedScriptsLock;
    uint64_t attachedScriptMapHeader;
    AttachedScriptsTable kAttachedScripts;
    unsigned int uiNextObjectToClean;
    unsigned int cleanupPad;
    uint64_t NextAttachedObjToClean;

    bool ProcessUnneededObjectCleanup(float aTimeBudget);
};

// src: PC_PDB_2019 0x142740fe0
bool VirtualMachine::ProcessUnneededObjectCleanup(float aTimeBudget)
{
    AutoMemContext memContext(MC_VM);
    BSAutoLock<BSSpinLock> lock(kAttachedScriptsLock);
    const bool unlimited = !(aTimeBudget > 0.0f);
    AttachedScriptIterator currentObject =
        NextAttachedObjToClean != rkHandlePolicy.EmptyHandle() && !unlimited
            ? kAttachedScripts.Find(NextAttachedObjToClean)
            : kAttachedScripts.Begin();
    if (currentObject.pCurr == kAttachedScripts.End())
        currentObject = kAttachedScripts.Begin();

    bool removedScript = false;
    bool done = kAttachedScripts.Empty();
    const int64_t start = BSPrecisionTimer::GetTimer();
    const int64_t budget = static_cast<int64_t>(BSPrecisionTimer_fFrequencyMS * aTimeBudget);
    uint64_t handle;
    while (!done) {
        BSTSmallSharedArray<AttachedScript> scriptList;
        if (currentObject.pCurr) {
            handle = currentObject.pCurr->key;
            scriptList.CopyFrom(currentObject.pCurr->value);
        }

        if (rkHandlePolicy.ShouldAttemptToCleanHandle(handle)) {
            const unsigned single = scriptList.uiSize == 1;
            bool unbound = false;
            for (unsigned index = 0; index < scriptList.uiSize;) {
                AttachedScript* scripts = scriptList.Data();
                Object* object = scripts[index].GetObject();
                bool discard = object == 0;
                if (!discard && !object->GetInUse(single)) {
                    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> type(scripts[index].GetObject()->spType);
                    unsigned scrap = 0;
                    if (GetTypeIDForScriptObject(type->name, scrap)) {
                        unbound = true;
                        discard = true;
                    }
                }
                if (discard) {
                    removedScript = true;
                    scriptList.RemoveFast(index);
                } else {
                    ++index;
                }
            }
            if (scriptList.uiSize == 0) {
                rkObjectBindPolicy.ObjectNoLongerNeeded(handle);
                currentObject = kAttachedScripts.Erase(currentObject);
            } else if (unbound) {
                if (currentObject.pCurr)
                    currentObject.pCurr->value.Assign(scriptList);
                currentObject.Advance();
            } else {
                currentObject.Advance();
            }
        } else {
            currentObject.Advance();
        }

        if (currentObject.pCurr == kAttachedScripts.End())
            done = true;
        else if (kAttachedScripts.Empty())
            done = true;
        else if (!unlimited && BSPrecisionTimer::GetTimer() - start > budget)
            done = true;
    }

    if (currentObject.pCurr != kAttachedScripts.End()) {
        if (currentObject.pCurr)
            NextAttachedObjToClean = currentObject.pCurr->key;
    } else {
        NextAttachedObjToClean = rkHandlePolicy.EmptyHandle();
    }
    return removedScript;
}
}
}
