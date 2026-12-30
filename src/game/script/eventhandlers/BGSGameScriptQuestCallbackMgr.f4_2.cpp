// Functions of game/script/eventhandlers/BGSGameScriptQuestCallbackMgr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

// @f4 0x14134c600  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:485
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_ClearWait {
namespace BSCRC32 {
void GenerateCRC(unsigned int&, unsigned int, unsigned int);
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void*, bool);

protected:
    static void UpdateInitState(char*, unsigned int*);
};

struct BSIntrusiveRefCounted {
    mutable long refCount;
};

namespace GameScript {
struct PendingStackTable;
struct SuspendedScriptArray;
}

void BSTScatterTableBase_dtor_uint_bool(GameScript::PendingStackTable*);
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(GameScript::SuspendedScriptArray*);

namespace GameScript {
struct PendingStackTable {
    unsigned long long tableState[5];
    ~PendingStackTable() { BSTScatterTableBase_dtor_uint_bool(this); }
};

struct SuspendedScriptArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~SuspendedScriptArray() { BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(this); }
};

namespace {
struct WaitingOnQuestStageItemScripts : BSIntrusiveRefCounted {
    SuspendedScriptArray kSuspendedScripts;
    unsigned long long kPendingStacksBase;
    PendingStackTable kPendingStacks;
    unsigned int uiPendingItems;

    static void operator delete(void* memory) {
        MemoryManager::GetSingleton().Deallocate(memory, false);
    }
};
}
}

void GameScript_WaitingOnQuestStageItemScripts_ClearWait(GameScript::WaitingOnQuestStageItemScripts*, unsigned int);

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* next = other.pointer;
        if (next != pointer) {
            if (next)
                _InterlockedIncrement(&next->refCount);
            Release();
            pointer = next;
        }
        return *this;
    }
    ~BSTSmartPointer() { Release(); }
    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    void Release() {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0)
            delete pointer;
    }

    T* pointer;
};

struct StageEntry {
    unsigned int stage;
    BSTSmartPointer<GameScript::WaitingOnQuestStageItemScripts> scripts;
    StageEntry* next;
};

struct StageTableKernel {
    struct AlwaysMatchFunctor {};

    const StageEntry* FindEntry(const StageEntry* table, unsigned int hash, unsigned int stage) const {
        const StageEntry* result = nullptr;
        if (table) {
            const StageEntry* entry = table + ((capacity - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->stage == stage) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        return result;
    }

    bool GetAt(const StageEntry* table, unsigned int hash, unsigned int stage,
               BSTSmartPointer<GameScript::WaitingOnQuestStageItemScripts>& scripts) const {
        const StageEntry* entry = FindEntry(table, hash, stage);
        const bool found = entry != nullptr;
        if (found)
            scripts = entry->scripts;
        return found;
    }

    void Remove(const unsigned int& stage);

    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    StageEntry* end;
    unsigned long long reservedAllocator;
    StageEntry* entries;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(StageTableKernel*, StageEntry*, unsigned int, const unsigned int&,
                   const StageTableKernel::AlwaysMatchFunctor&);

inline void StageTableKernel::Remove(const unsigned int& stage) {
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, stage, 0);
    const StageTableKernel::AlwaysMatchFunctor match;
    BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(this, entries, hash, stage, match);
}

struct StageMap {
    unsigned long long reserved;
    StageTableKernel table;
};

namespace GameScript {
namespace QuestMgrInternal {
class WaitingOnQuestStageScripts : public BSIntrusiveRefCounted {
public:
    void ClearWait(unsigned int auiStageToWaitFor, unsigned int auiStackID);

private:
    unsigned int uiQuestFormID;
    StageMap kStages;
};

// src: PC_PDB_2019 0x14134c600
void WaitingOnQuestStageScripts::ClearWait(unsigned int auiStageToWaitFor, unsigned int auiStackID) {
    StageTableKernel& table = kStages.table;
    const unsigned int stage = auiStageToWaitFor;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, stage, 0);
    BSTSmartPointer<WaitingOnQuestStageItemScripts> scripts;
    if (table.GetAt(table.entries, hash, stage, scripts) && scripts) {
        GameScript_WaitingOnQuestStageItemScripts_ClearWait(scripts.operator->(), auiStackID);
        if (scripts->kSuspendedScripts.size == 0)
            table.Remove(auiStageToWaitFor);
    }
}
}
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_ClearWait

// @f4 0x14134c720  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:499
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_HandleItemDone {
namespace BSCRC32 {
void GenerateCRC(unsigned int&, unsigned int, unsigned int);
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void*, bool);

protected:
    static void UpdateInitState(char*, unsigned int*);
};

struct BSIntrusiveRefCounted {
    mutable long refCount;
};

namespace GameScript {
struct PendingStackTable;
struct SuspendedScriptArray;
}

void BSTScatterTableBase_dtor_uint_bool(GameScript::PendingStackTable*);
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(GameScript::SuspendedScriptArray*);

namespace GameScript {
struct PendingStackTable {
    unsigned long long tableState[5];
    ~PendingStackTable() { BSTScatterTableBase_dtor_uint_bool(this); }
};

struct SuspendedScriptArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~SuspendedScriptArray() { BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(this); }
};

namespace {
struct WaitingOnQuestStageItemScripts : BSIntrusiveRefCounted {
    SuspendedScriptArray kSuspendedScripts;
    unsigned long long kPendingStacksBase;
    PendingStackTable kPendingStacks;
    unsigned int uiPendingItems;

    static void operator delete(void* memory) {
        MemoryManager::GetSingleton().Deallocate(memory, false);
    }
};
}
}

void GameScript_WaitingOnQuestStageItemScripts_HandleItemDone(GameScript::WaitingOnQuestStageItemScripts*, unsigned int);

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* next = other.pointer;
        if (next != pointer) {
            if (next)
                _InterlockedIncrement(&next->refCount);
            Release();
            pointer = next;
        }
        return *this;
    }
    ~BSTSmartPointer() { Release(); }
    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    void Release() {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0)
            delete pointer;
    }

    T* pointer;
};

struct StageEntry {
    unsigned int stage;
    BSTSmartPointer<GameScript::WaitingOnQuestStageItemScripts> scripts;
    StageEntry* next;
};

struct StageTableKernel {
    struct AlwaysMatchFunctor {};

    const StageEntry* FindEntry(const StageEntry* table, unsigned int hash, unsigned int stage) const {
        const StageEntry* result = nullptr;
        if (table) {
            const StageEntry* entry = table + ((capacity - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->stage == stage) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        return result;
    }

    bool GetAt(const StageEntry* table, unsigned int hash, unsigned int stage,
               BSTSmartPointer<GameScript::WaitingOnQuestStageItemScripts>& scripts) const {
        const StageEntry* entry = FindEntry(table, hash, stage);
        const bool found = entry != nullptr;
        if (found)
            scripts = entry->scripts;
        return found;
    }

    void Remove(const unsigned int& stage);

    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    StageEntry* end;
    unsigned long long reservedAllocator;
    StageEntry* entries;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(StageTableKernel*, StageEntry*, unsigned int, const unsigned int&,
                   const StageTableKernel::AlwaysMatchFunctor&);

inline void StageTableKernel::Remove(const unsigned int& stage) {
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, stage, 0);
    const StageTableKernel::AlwaysMatchFunctor match;
    BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(this, entries, hash, stage, match);
}

struct StageMap {
    unsigned long long reserved;
    StageTableKernel table;
};

namespace GameScript {
namespace QuestMgrInternal {
class WaitingOnQuestStageScripts : public BSIntrusiveRefCounted {
public:
    void HandleItemDone(unsigned int auiStageToWaitFor, unsigned int auiStackID);

private:
    unsigned int uiQuestFormID;
    StageMap kStages;
};

// src: PC_PDB_2019 0x14134c720
void WaitingOnQuestStageScripts::HandleItemDone(unsigned int auiStageID, unsigned int auiItemID) {
    StageTableKernel& table = kStages.table;
    const unsigned int stage = auiStageID;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, stage, 0);
    BSTSmartPointer<WaitingOnQuestStageItemScripts> scripts;
    if (table.GetAt(table.entries, hash, stage, scripts) && scripts) {
        GameScript_WaitingOnQuestStageItemScripts_HandleItemDone(scripts.operator->(), auiItemID);
        if (scripts->kSuspendedScripts.size == 0)
            table.Remove(auiStageID);
    }
}
}
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_HandleItemDone
