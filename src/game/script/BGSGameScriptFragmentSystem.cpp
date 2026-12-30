// Functions of game/script/BGSGameScriptFragmentSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include "shared/HashMap.h"
#include "shared/RefCountedBlock.h"
#include "shared/RemovedEntry.h"
#include "BSFixedString.h"
#include "shared/ScatterEntry.h"

// @f4 0x1412d4f20  game/script/BGSGameScriptFragmentSystem.cpp:49
namespace ns_GameScript_FragmentSystem_GetQuestFragment {

extern "C" {
    extern uint8_t MemoryManager_Instance_cbuffer;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern BSFixedString BSFixedString_QEmptyString_empty;
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
    void BSFixedString_ctor_char(BSFixedString* dst, const char* str);
    BSFixedString& BSFixedString_operator_assign(BSFixedString* dst, const BSFixedString* src);
    void atexit_BSFixedString_QEmptyString_empty();
    int atexit(void (*func)(void));
    void BSTScatterTableKernel_NoOpFunctor_Fragment(const uint32_t& k, const void* v);
    void BSTScatterTableKernel_NoOpFunctor_QuestStageFragments(const uint32_t& k, const void* v);
    void BSTScatterTableBase_KillTable_QuestStageFragments(void* tbl, void (*fn)(const uint32_t&, const void*), bool freeBuf);
    void BSTScatterTableBase_KillTable_Fragment(void* tbl, void (*fn)(const uint32_t&, const void*), bool freeBuf);
    void BSFixedString_dtor(void* str);
}

struct InnerObj {
    volatile long refCount;
    uint32_t pad04;
    BSFixedString scriptName;
    BSFixedString funcName;

    __forceinline void Destroy() {
        BSFixedString_dtor(&funcName);
        BSFixedString_dtor(&scriptName);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
};

template <class T>
struct SmartPtrXAdd {
    T* ptr;
    __forceinline SmartPtrXAdd() : ptr(0) {}
    __forceinline ~SmartPtrXAdd() {
        if (ptr && (_InterlockedExchangeAdd(&ptr->refCount, -1) - 1) == 0) {
            ptr->Destroy();
        }
    }
};

template <class T>
struct SmartPtrDec {
    T* ptr;
    __forceinline SmartPtrDec() : ptr(0) {}
    __forceinline ~SmartPtrDec() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
};

template <class V>
struct MapEntry {
    uint32_t key;
    uint32_t pad04;
    V* val;
    MapEntry* next;
};

template <class V, class SP>
struct FragMap {
    uint8_t pad00[0x0c];
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    MapEntry<V>* sentinel;
    uint64_t pad20;
    MapEntry<V>* entries;

    __forceinline bool Find(uint32_t key, SP& out) const {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        const MapEntry<V>* buckets = entries;
        const MapEntry<V>* found = 0;
        if (buckets) {
            const MapEntry<V>* cur = buckets + static_cast<size_t>(hash & (size - 1));
            if (cur && cur->next) {
                do {
                    if (cur->key == key) {
                        found = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) {
            V* p = found->val;
            if (p) {
                out.ptr = p;
                _InterlockedIncrement(&p->refCount);
            }
        }
        return ok;
    }
};

struct MidObj {
    volatile long refCount;
    uint32_t pad04;
    FragMap<InnerObj, SmartPtrXAdd<InnerObj> > subMap;

    __forceinline void Destroy() {
        BSTScatterTableBase_KillTable_Fragment(reinterpret_cast<uint8_t*>(this) + 0x10, BSTScatterTableKernel_NoOpFunctor_Fragment, true);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
};

struct OuterObj {
    volatile long refCount;
    uint32_t pad04;
    FragMap<MidObj, SmartPtrXAdd<MidObj> > subMap;

    __forceinline void Destroy() {
        BSTScatterTableBase_KillTable_QuestStageFragments(reinterpret_cast<uint8_t*>(this) + 0x10, BSTScatterTableKernel_NoOpFunctor_QuestStageFragments, true);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
};

static __forceinline const BSFixedString& GetEmptyString() {
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

struct FragmentSystem {
    FragMap<OuterObj, SmartPtrDec<OuterObj> > fragMap;
    mutable BSSpinLock lock;

    // Looks up a nested script fragment entry under the fragment system spinlock.
    // src: PC_PDB_2019 0x1412d4f20
    bool GetQuestFragment(uint32_t formId, uint32_t stageId, uint32_t itemId, BSFixedString& outScriptName, BSFixedString& outFuncName) const;
};

bool FragmentSystem::GetQuestFragment(uint32_t auiQuestFormID, uint32_t auiStageID, uint32_t auiItemID, BSFixedString& arsObjectName, BSFixedString& arsFunctionName) const {
    BSAutoLock<BSSpinLock> guard(lock);
    SmartPtrDec<OuterObj> outer;
    bool hasOuter = fragMap.Find(auiQuestFormID, outer) && outer.ptr;
    SmartPtrXAdd<MidObj> mid;
    bool hasMid = hasOuter && outer.ptr->subMap.Find(auiStageID, mid) && mid.ptr;
    SmartPtrXAdd<InnerObj> inner;
    bool ok = hasMid && mid.ptr->subMap.Find(auiItemID, inner) && inner.ptr;
    BSFixedString_operator_assign(&arsObjectName, ok ? &inner.ptr->scriptName : &GetEmptyString());
    BSFixedString_operator_assign(&arsFunctionName, ok ? &inner.ptr->funcName : &GetEmptyString());
    return ok;
}
}   // namespace ns_GameScript_FragmentSystem_GetQuestFragment

// @f4 0x1412d6820  game/script/BGSGameScriptFragmentSystem.cpp:251
namespace ns_GameScript_FragmentSystem_GetSceneActionFragment {

extern "C" {
    extern uint8_t MemoryManager_Instance_cbuffer;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern BSFixedString BSFixedString_QEmptyString_empty;
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
    void BSFixedString_ctor_char(BSFixedString* dst, const char* str);
    BSFixedString& BSFixedString_operator_assign(BSFixedString* dst, const BSFixedString* src);
    void atexit_BSFixedString_QEmptyString_empty();
    int atexit(void (*func)(void));
    void GameScript_FragmentSystem_SceneFragments_dtor(void* obj);
    void BSFixedString_dtor(void* str);
}

struct InnerObj {
    volatile long refCount;
    uint32_t pad04;
    BSFixedString scriptName;
    BSFixedString funcName;

    __forceinline void Destroy() {
        BSFixedString_dtor(&funcName);
        BSFixedString_dtor(&scriptName);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
};

template <class T>
struct SmartPtrXAdd {
    T* ptr;
    __forceinline SmartPtrXAdd() : ptr(0) {}
    __forceinline ~SmartPtrXAdd() {
        if (ptr && (_InterlockedExchangeAdd(&ptr->refCount, -1) - 1) == 0) {
            ptr->Destroy();
        }
    }
};

template <class T>
struct SmartPtrDec {
    T* ptr;
    __forceinline SmartPtrDec() : ptr(0) {}
    __forceinline ~SmartPtrDec() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
};

template <class V>
struct MapEntry {
    uint32_t key;
    uint32_t pad04;
    V* val;
    MapEntry* next;
};

template <class V, class SP>
struct FragMap {
    uint8_t pad00[0x0c];
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    MapEntry<V>* sentinel;
    uint64_t pad20;
    MapEntry<V>* entries;

    __forceinline bool Find(uint32_t key, SP& out) const {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        const MapEntry<V>* buckets = entries;
        const MapEntry<V>* found = 0;
        if (buckets) {
            const MapEntry<V>* cur = buckets + static_cast<size_t>(hash & (size - 1));
            if (cur && cur->next) {
                do {
                    if (cur->key == key) {
                        found = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) {
            V* p = found->val;
            if (p) {
                out.ptr = p;
                _InterlockedIncrement(&p->refCount);
            }
        }
        return ok;
    }
};

struct OuterObj {
    volatile long refCount;
    uint32_t pad04;
    uint8_t padSub[0x10];
    FragMap<InnerObj, SmartPtrXAdd<InnerObj> > subMap;

    __forceinline void Destroy() {
        GameScript_FragmentSystem_SceneFragments_dtor(this);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
};

static __forceinline const BSFixedString& GetEmptyString() {
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

struct FragmentSystem {
    uint8_t pad00[0x70];
    FragMap<OuterObj, SmartPtrDec<OuterObj> > fragMap;
    mutable BSSpinLock lock;

    // Looks up a nested script fragment entry under the fragment system spinlock.
    // src: PC_PDB_2019 0x1412d6820
    bool GetSceneActionFragment(uint32_t formId, uint32_t subId, BSFixedString& outScriptName, BSFixedString& outFuncName) const;
};

bool FragmentSystem::GetSceneActionFragment(uint32_t auiSceneFormID, uint32_t auiActionID, BSFixedString& arsObjectName, BSFixedString& arsFunctionName) const {
    BSAutoLock<BSSpinLock> guard(lock);
    SmartPtrDec<OuterObj> outer;
    bool hasOuter = fragMap.Find(auiSceneFormID, outer) && outer.ptr;
    SmartPtrXAdd<InnerObj> inner;
    bool ok = hasOuter && outer.ptr->subMap.Find(auiActionID, inner) && inner.ptr;
    BSFixedString_operator_assign(&arsObjectName, ok ? &inner.ptr->scriptName : &GetEmptyString());
    BSFixedString_operator_assign(&arsFunctionName, ok ? &inner.ptr->funcName : &GetEmptyString());
    return ok;
}
}   // namespace ns_GameScript_FragmentSystem_GetSceneActionFragment

// @f4 0x1412d7c20  game/script/BGSGameScriptFragmentSystem.cpp:421
namespace ns_GameScript_FragmentSystem_GetPerkEntryFragment {

extern "C" {
    extern uint8_t MemoryManager_Instance_cbuffer;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern BSFixedString BSFixedString_QEmptyString_empty;
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
    void BSFixedString_ctor_char(BSFixedString* dst, const char* str);
    BSFixedString& BSFixedString_operator_assign(BSFixedString* dst, const BSFixedString* src);
    void atexit_BSFixedString_QEmptyString_empty();
    int atexit(void (*func)(void));
    void BSTScatterTableKernel_NoOpFunctor_Fragment(const uint32_t& k, const void* v);
    void BSTScatterTableBase_KillTable_Fragment(void* tbl, void (*fn)(const uint32_t&, const void*), bool freeBuf);
    void BSFixedString_dtor(void* str);
}

struct InnerObj {
    volatile long refCount;
    uint32_t pad04;
    BSFixedString scriptName;
    BSFixedString funcName;

    __forceinline void Destroy() {
        BSFixedString_dtor(&funcName);
        BSFixedString_dtor(&scriptName);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
};

template <class T>
struct SmartPtrXAdd {
    T* ptr;
    __forceinline SmartPtrXAdd() : ptr(0) {}
    __forceinline ~SmartPtrXAdd() {
        if (ptr && (_InterlockedExchangeAdd(&ptr->refCount, -1) - 1) == 0) {
            ptr->Destroy();
        }
    }
};

template <class T>
struct SmartPtrDec {
    T* ptr;
    __forceinline SmartPtrDec() : ptr(0) {}
    __forceinline ~SmartPtrDec() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
};

template <class V>
struct MapEntry {
    uint32_t key;
    uint32_t pad04;
    V* val;
    MapEntry* next;
};

template <class V, class SP>
struct FragMap {
    uint8_t pad00[0x0c];
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    MapEntry<V>* sentinel;
    uint64_t pad20;
    MapEntry<V>* entries;

    __forceinline bool Find(uint32_t key, SP& out) const {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        const MapEntry<V>* buckets = entries;
        const MapEntry<V>* found = 0;
        if (buckets) {
            const MapEntry<V>* cur = buckets + static_cast<size_t>(hash & (size - 1));
            if (cur && cur->next) {
                do {
                    if (cur->key == key) {
                        found = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) {
            V* p = found->val;
            if (p) {
                out.ptr = p;
                _InterlockedIncrement(&p->refCount);
            }
        }
        return ok;
    }
};

struct OuterObj {
    volatile long refCount;
    uint32_t pad04;
    FragMap<InnerObj, SmartPtrXAdd<InnerObj> > subMap;

    __forceinline void Destroy() {
        BSTScatterTableBase_KillTable_Fragment(reinterpret_cast<uint8_t*>(this) + 0x10, BSTScatterTableKernel_NoOpFunctor_Fragment, true);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
};

static __forceinline const BSFixedString& GetEmptyString() {
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

struct FragmentSystem {
    uint8_t pad00[0xe0];
    FragMap<OuterObj, SmartPtrDec<OuterObj> > fragMap;
    mutable BSSpinLock lock;

    // Looks up a nested script fragment entry under the fragment system spinlock.
    // src: PC_PDB_2019 0x1412d7c20
    bool GetPerkEntryFragment(uint32_t formId, uint32_t subId, BSFixedString& outScriptName, BSFixedString& outFuncName) const;
};

bool FragmentSystem::GetPerkEntryFragment(uint32_t auiPerkFormID, uint32_t auiEntryID, BSFixedString& arsObjectName, BSFixedString& arsFunctionName) const {
    BSAutoLock<BSSpinLock> guard(lock);
    SmartPtrDec<OuterObj> outer;
    bool hasOuter = fragMap.Find(auiPerkFormID, outer) && outer.ptr;
    SmartPtrXAdd<InnerObj> inner;
    bool ok = hasOuter && outer.ptr->subMap.Find(auiEntryID, inner) && inner.ptr;
    BSFixedString_operator_assign(&arsObjectName, ok ? &inner.ptr->scriptName : &GetEmptyString());
    BSFixedString_operator_assign(&arsFunctionName, ok ? &inner.ptr->funcName : &GetEmptyString());
    return ok;
}
}   // namespace ns_GameScript_FragmentSystem_GetPerkEntryFragment

// @f4 0x1412d8120  game/script/BGSGameScriptFragmentSystem.cpp:457
namespace ns_GameScript_FragmentSystem_GetTerminalMenuItemFragment {

extern "C" {
    extern uint8_t MemoryManager_Instance_cbuffer;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern BSFixedString BSFixedString_QEmptyString_empty;
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
    void BSFixedString_ctor_char(BSFixedString* dst, const char* str);
    BSFixedString& BSFixedString_operator_assign(BSFixedString* dst, const BSFixedString* src);
    void atexit_BSFixedString_QEmptyString_empty();
    int atexit(void (*func)(void));
    void BSTScatterTableKernel_NoOpFunctor_Fragment(const uint32_t& k, const void* v);
    void BSTScatterTableBase_KillTable_Fragment(void* tbl, void (*fn)(const uint32_t&, const void*), bool freeBuf);
    void BSFixedString_dtor(void* str);
}

struct InnerObj {
    volatile long refCount;
    uint32_t pad04;
    BSFixedString scriptName;
    BSFixedString funcName;

    __forceinline void Destroy() {
        BSFixedString_dtor(&funcName);
        BSFixedString_dtor(&scriptName);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
};

template <class T>
struct SmartPtrXAdd {
    T* ptr;
    __forceinline SmartPtrXAdd() : ptr(0) {}
    __forceinline ~SmartPtrXAdd() {
        if (ptr && (_InterlockedExchangeAdd(&ptr->refCount, -1) - 1) == 0) {
            ptr->Destroy();
        }
    }
};

template <class T>
struct SmartPtrDec {
    T* ptr;
    __forceinline SmartPtrDec() : ptr(0) {}
    __forceinline ~SmartPtrDec() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
};

template <class V>
struct MapEntry {
    uint32_t key;
    uint32_t pad04;
    V* val;
    MapEntry* next;
};

template <class V, class SP>
struct FragMap {
    uint8_t pad00[0x0c];
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    MapEntry<V>* sentinel;
    uint64_t pad20;
    MapEntry<V>* entries;

    __forceinline bool Find(uint32_t key, SP& out) const {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        const MapEntry<V>* buckets = entries;
        const MapEntry<V>* found = 0;
        if (buckets) {
            const MapEntry<V>* cur = buckets + static_cast<size_t>(hash & (size - 1));
            if (cur && cur->next) {
                do {
                    if (cur->key == key) {
                        found = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) {
            V* p = found->val;
            if (p) {
                out.ptr = p;
                _InterlockedIncrement(&p->refCount);
            }
        }
        return ok;
    }
};

struct OuterObj {
    volatile long refCount;
    uint32_t pad04;
    FragMap<InnerObj, SmartPtrXAdd<InnerObj> > subMap;

    __forceinline void Destroy() {
        BSTScatterTableBase_KillTable_Fragment(reinterpret_cast<uint8_t*>(this) + 0x10, BSTScatterTableKernel_NoOpFunctor_Fragment, true);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
};

static __forceinline const BSFixedString& GetEmptyString() {
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

struct FragmentSystem {
    uint8_t pad00[0x118];
    FragMap<OuterObj, SmartPtrDec<OuterObj> > fragMap;
    mutable BSSpinLock lock;

    // Looks up a nested script fragment entry under the fragment system spinlock.
    // src: PC_PDB_2019 0x1412d8120
    bool GetTerminalMenuItemFragment(uint32_t formId, uint32_t subId, BSFixedString& outScriptName, BSFixedString& outFuncName) const;
};

bool FragmentSystem::GetTerminalMenuItemFragment(uint32_t auiTerminalFormID, uint32_t auiMenuItemID, BSFixedString& arsObjectName, BSFixedString& arsFunctionName) const {
    BSAutoLock<BSSpinLock> guard(lock);
    SmartPtrDec<OuterObj> outer;
    bool hasOuter = fragMap.Find(auiTerminalFormID, outer) && outer.ptr;
    SmartPtrXAdd<InnerObj> inner;
    bool ok = hasOuter && outer.ptr->subMap.Find(auiMenuItemID, inner) && inner.ptr;
    BSFixedString_operator_assign(&arsObjectName, ok ? &inner.ptr->scriptName : &GetEmptyString());
    BSFixedString_operator_assign(&arsFunctionName, ok ? &inner.ptr->funcName : &GetEmptyString());
    return ok;
}
}   // namespace ns_GameScript_FragmentSystem_GetTerminalMenuItemFragment

// @f4 0x1412d84d0  game/script/BGSGameScriptFragmentSystem.cpp:487
namespace ns_GameScript_FragmentSystem_GetFragmentBoundInfo {
class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct ScriptRecord {
    volatile long references;
    unsigned char alignment[4];
    BSFixedString name;
};

void BSScript_BoundScript_ClearProperties(ScriptRecord*) throw();

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct ScriptTable {};

bool BSTScatterTableBase_GetAtImpl_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount(ScriptTable* table, uint32_t* id, ScriptRecord** out) throw();

struct FragmentSystem
{
    bool GameScript_FragmentSystem_GetFragmentBoundInfo(uint32_t id, ScriptRecord** out);

    char pad00[0x158];
    ScriptTable table;              // 0x158
    char pad159[0x180 - 0x159];
    BSSpinLock lock;                // 0x180
};

bool FragmentSystem::GameScript_FragmentSystem_GetFragmentBoundInfo(uint32_t auiFormID, ScriptRecord** arBoundScript)
{
    BSAutoLock guard(&lock);
    bool result;
    if (BSTScatterTableBase_GetAtImpl_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount(&table, &auiFormID, arBoundScript) && *arBoundScript != 0) {
        result = true;
    } else {
        result = false;
        ScriptRecord* entry = *arBoundScript;
        if (entry) {
            *arBoundScript = 0;
            if (_InterlockedDecrement(&entry->references) == 0) {
                BSScript_BoundScript_ClearProperties(entry);
                entry->name.~BSFixedString();
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(entry, false);
            }
        }
    }
    return result;
}
}   // namespace ns_GameScript_FragmentSystem_GetFragmentBoundInfo

// @f4 0x1412d85c0  game/script/BGSGameScriptFragmentSystem.cpp:498
namespace ns_GameScript_FragmentSystem_ClearFragments {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer();
    T* pPtr;
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const Key& a, const Key& b) { return a == b; }
    static unsigned int Hash(const Key& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const Key& GetKey() const { return Storage::GetKey(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* e) { next = e; }
    void Destroy() { first.~Key(); second.~Value(); next = 0; }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    Key first;
    Value second;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    Entry* entries;
};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int MinCapacity>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef Hash Hasher;
    typedef Allocator AllocatorType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Key, class Value>
class BSTDefaultScatterTable;

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::Entry Entry;

    struct AlwaysMatchFunctor {
        bool operator()(const typename Traits::ValueType&) const { return true; }
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    template <class Predicate>
    bool ConditionalRemoveAt(Entry* entries, unsigned int hash, const Key& key, Predicate& predicate);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412d95f0
// @f4-second-body 0x1412d9230
// @f4-second-body 0x1412d96e0
// @f4-second-body 0x1412d9410
// @f4-second-body 0x1412d9500
// @f4-second-body 0x1412d97d0
template <class Traits>
template <class Predicate>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* entries, unsigned int hash, const Key& key, Predicate& predicate)
{
    if (!entries)
        return false;
    Entry* entry = GetEntry(entries, hash);
    if (entry->IsEmpty())
        return false;
    Entry* prev = 0;
    Entry* curr = entry;
    do {
        if (Traits::Hasher::Equal(curr->GetKey(), key)) {
            if (!predicate(curr->second))
                return false;
            if (prev) {
                prev->SetNext(curr->GetNext());
                curr->Destroy();
            } else if (curr->GetNext() == sentinel) {
                curr->Destroy();
            } else {
                Entry* next = curr->GetNext();
                curr->Destroy();
                curr->Relocate(*next);
                next->SetNext(0);
            }
            ++freeCount;
            return true;
        }
        prev = curr;
        curr = curr->GetNext();
    } while (curr != sentinel);
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor predicate;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, predicate);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap {
public:
    bool Remove(const Key& key) { return table.RemoveAt(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSScript {
class BoundScript;
}

namespace GameScript {
class FragmentSystem {
public:
    void ClearFragments(unsigned int auiFormID);

private:
    class QuestFragments;
    class BeginEndFragments;
    class SceneFragments;
    class PackageFragments;
    class PerkFragments;
    class TerminalFragments;

    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments> > kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments> > kTopicInfoFragments;
    BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments> > kSceneFragments;
    BSSpinLock kSceneFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PackageFragments> > kPackageFragments;
    BSSpinLock kPackageFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PerkFragments> > kPerkFragments;
    BSSpinLock kPerkFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<TerminalFragments> > kTerminalFragments;
    BSSpinLock kTerminalFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BSScript::BoundScript> > kBoundScripts;
    BSSpinLock kBindInfoSpinLock;
};

// src: PC_PDB_2019 0x1412d85c0
void FragmentSystem::ClearFragments(unsigned int auiFormID)
{
    kQuestFragmentSpinLock.Lock();
    kQuestFragments.Remove(auiFormID);
    kQuestFragmentSpinLock.Unlock();

    kTopicInfoFragmentSpinLock.Lock();
    kTopicInfoFragments.Remove(auiFormID);
    kTopicInfoFragmentSpinLock.Unlock();

    kSceneFragmentSpinLock.Lock();
    kSceneFragments.Remove(auiFormID);
    kSceneFragmentSpinLock.Unlock();

    kPackageFragmentSpinLock.Lock();
    kPackageFragments.Remove(auiFormID);
    kPackageFragmentSpinLock.Unlock();

    kPerkFragmentSpinLock.Lock();
    kPerkFragments.Remove(auiFormID);
    kPerkFragmentSpinLock.Unlock();

    kTerminalFragmentSpinLock.Lock();
    kTerminalFragments.Remove(auiFormID);
    kTerminalFragmentSpinLock.Unlock();
}
}
}   // namespace ns_GameScript_FragmentSystem_ClearFragments

// @f4 0x1412d89e0  game/script/BGSGameScriptFragmentSystem.cpp:541
namespace ns_GameScript_FragmentSystem_GetOrCreateTopicInfoFragments {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint8_t MemoryManager_Instance_cbuffer;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    bool BSTScatterTableBase_GetAtImpl_BeginEndFragments(void* map, uint32_t* key, void* outPtr);
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
    void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem(void* map, void* entries, uint32_t hash, uint32_t* key, void* valPtr, void* outPos);
    void BSTScatterTableBase_Rehash_BeginEndFragments(void* map);
    void GameScript_FragmentSystem_BeginEndFragments_dtor(void* obj);
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct BeginEndFragments {
    volatile long refCount;
    uint32_t pad04;
    uint64_t pBeginFragment;
    uint64_t pEndFragment;

    __forceinline void Destroy() {
        GameScript_FragmentSystem_BeginEndFragments_dtor(this);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
};

struct SmartPtr {
    BeginEndFragments* ptr;
    __forceinline SmartPtr(BeginEndFragments* p) : ptr(p) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    __forceinline ~SmartPtr() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
    __forceinline void Swap(SmartPtr& other) {
        if (ptr != other.ptr) {
            BeginEndFragments* t = ptr;
            ptr = other.ptr;
            other.ptr = t;
        }
    }
};

struct FragMap {
    uint8_t pad00[0x20];
    void* entries;
    __forceinline bool Insert(uint32_t& key, SmartPtr& val, bool* inserted) {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        uint32_t h = hash;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem(this, entries, h, &key, &val, inserted)) {
            BSTScatterTableBase_Rehash_BeginEndFragments(this);
        }
        return true;
    }
};

struct FragmentSystem {
    uint8_t pad00[0x40];
    FragMap fragMap;

    void GetOrCreateTopicInfoFragments(uint32_t formId, SmartPtr& out);
};

// Looks up or allocates and inserts script fragments for the given form ID.
// src: PC_PDB_2019 0x1412d89e0
void FragmentSystem::GetOrCreateTopicInfoFragments(uint32_t auiTopicInfoFormID, SmartPtr& apFragments) {
    FragMap* map = &fragMap;
    if (!BSTScatterTableBase_GetAtImpl_BeginEndFragments(map, &auiTopicInfoFormID, &apFragments) || !apFragments.ptr) {
        MemoryContextTracker tracker(0x16);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false);
        BeginEndFragments* p;
        if (mem) {
            p = static_cast<BeginEndFragments*>(mem);
            p->refCount = 0;
            p->pBeginFragment = 0;
            p->pEndFragment = 0;
        } else {
            p = 0;
        }
        {
            SmartPtr tmp(p);
            apFragments.Swap(tmp);
        }
        bool inserted;
        map->Insert(auiTopicInfoFormID, apFragments, &inserted);
    }
}
}   // namespace ns_GameScript_FragmentSystem_GetOrCreateTopicInfoFragments

// @f4 0x1412d8b70  game/script/BGSGameScriptFragmentSystem.cpp:554
namespace ns_GameScript_FragmentSystem_GetOrCreateSceneFragments {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint8_t MemoryManager_Instance_cbuffer;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t BSTScatterTableKernel_deadbeef_Fragment[];
    extern uint8_t BSTScatterTableKernel_deadbeef_BeginEndFragments[];
    bool BSTScatterTableBase_GetAtImpl_SceneFragments(void* map, uint32_t* key, void* outPtr);
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
    void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_7(void* map, void* entries, uint32_t hash, uint32_t* key, void* valPtr, void* outPos);
    void BSTScatterTableBase_Rehash_SceneFragments(void* map);
    void GameScript_FragmentSystem_SceneFragments_dtor(void* obj);
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct SubTable {
    uint8_t pad00[0x0c];
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    void* sentinel;
    uint64_t pad20;
    void* entries;
    __forceinline SubTable(void* s) : size(0), freeCount(0), freeOffset(0), sentinel(s), entries(0) {}
};

struct SceneFragments {
    volatile long refCount;
    uint32_t pad04;
    uint64_t f08;
    uint64_t f10;
    SubTable t1;
    SubTable t2;

    __forceinline SceneFragments() : refCount(0), f08(0), f10(0), t1(BSTScatterTableKernel_deadbeef_Fragment), t2(BSTScatterTableKernel_deadbeef_BeginEndFragments) {}

    __forceinline void Destroy() {
        GameScript_FragmentSystem_SceneFragments_dtor(this);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
};

struct SmartPtr {
    SceneFragments* ptr;
    __forceinline SmartPtr(SceneFragments* p) : ptr(p) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    __forceinline ~SmartPtr() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
    __forceinline void Swap(SmartPtr& other) {
        if (ptr != other.ptr) {
            SceneFragments* t = ptr;
            ptr = other.ptr;
            other.ptr = t;
        }
    }
};

struct FragMap {
    uint8_t pad00[0x20];
    void* entries;
    __forceinline bool Insert(uint32_t& key, SmartPtr& val, bool* inserted) {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        uint32_t h = hash;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_7(this, entries, h, &key, &val, inserted)) {
            BSTScatterTableBase_Rehash_SceneFragments(this);
        }
        return true;
    }
};

struct FragmentSystem {
    uint8_t pad00[0x78];
    FragMap fragMap;

    void GetOrCreateSceneFragments(uint32_t formId, SmartPtr& out);
};

// Looks up or allocates and inserts scene script fragments for the given form ID.
// src: PC_PDB_2019 0x1412d8b70
void FragmentSystem::GetOrCreateSceneFragments(uint32_t auiSceneFormID, SmartPtr& apFragments) {
    FragMap* map = &fragMap;
    if (!BSTScatterTableBase_GetAtImpl_SceneFragments(map, &auiSceneFormID, &apFragments) || !apFragments.ptr) {
        MemoryContextTracker tracker(0x16);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x78, 0, false);
        SceneFragments* p;
        if (mem) {
            p = new (mem) SceneFragments();
        } else {
            p = 0;
        }
        {
            SmartPtr tmp(p);
            apFragments.Swap(tmp);
        }
        bool inserted;
        map->Insert(auiSceneFormID, apFragments, &inserted);
    }
}
}   // namespace ns_GameScript_FragmentSystem_GetOrCreateSceneFragments

// @f4 0x1412d8d30  game/script/BGSGameScriptFragmentSystem.cpp:567
namespace ns_GameScript_FragmentSystem_GetOrCreatePackageFragments {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint8_t MemoryManager_Instance_cbuffer;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    bool BSTScatterTableBase_GetAtImpl_PackageFragments(void* map, uint32_t* key, void* outPtr);
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
    void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_3(void* map, void* entries, uint32_t hash, uint32_t* key, void* valPtr, void* outPos);
    void BSTScatterTableBase_Rehash_PackageFragments(void* map);
    void GameScript_FragmentSystem_PackageFragments_dtor(void* obj);
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct PackageFragments {
    volatile long refCount;
    uint32_t pad04;
    uint64_t pBeginFragment;
    uint64_t pEndFragment;
    uint64_t pChangeFragment;

    __forceinline void Destroy() {
        GameScript_FragmentSystem_PackageFragments_dtor(this);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
};

struct SmartPtr {
    PackageFragments* ptr;
    __forceinline SmartPtr(PackageFragments* p) : ptr(p) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    __forceinline ~SmartPtr() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
    __forceinline void Swap(SmartPtr& other) {
        if (ptr != other.ptr) {
            PackageFragments* t = ptr;
            ptr = other.ptr;
            other.ptr = t;
        }
    }
};

struct FragMap {
    uint8_t pad00[0x20];
    void* entries;
    __forceinline bool Insert(uint32_t& key, SmartPtr& val, bool* inserted) {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        uint32_t h = hash;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_3(this, entries, h, &key, &val, inserted)) {
            BSTScatterTableBase_Rehash_PackageFragments(this);
        }
        return true;
    }
};

struct FragmentSystem {
    uint8_t pad00[0xb0];
    FragMap fragMap;

    void GetOrCreatePackageFragments(uint32_t formId, SmartPtr& out);
};

// Looks up or allocates and inserts script fragments for the given form ID.
// src: PC_PDB_2019 0x1412d8d30
void FragmentSystem::GetOrCreatePackageFragments(uint32_t auiPackageFormID, SmartPtr& apFragments) {
    FragMap* map = &fragMap;
    if (!BSTScatterTableBase_GetAtImpl_PackageFragments(map, &auiPackageFormID, &apFragments) || !apFragments.ptr) {
        MemoryContextTracker tracker(0x16);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PackageFragments* p;
        if (mem) {
            p = static_cast<PackageFragments*>(mem);
            p->refCount = 0;
            p->pBeginFragment = 0;
            p->pEndFragment = 0;
            p->pChangeFragment = 0;
        } else {
            p = 0;
        }
        {
            SmartPtr tmp(p);
            apFragments.Swap(tmp);
        }
        bool inserted;
        map->Insert(auiPackageFormID, apFragments, &inserted);
    }
}
}   // namespace ns_GameScript_FragmentSystem_GetOrCreatePackageFragments

// @f4 0x1412d9230  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BeginEndFragments {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_dtor_BeginEndFragments(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey(HandleMap* map, HandleMapEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        HandleMapEntry* entry = &apTable[auiHashValue & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_dtor_BeginEndFragments(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_BeginEndFragments(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BeginEndFragments

// @f4 0x1412d9320  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSScript_BoundScript {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_dtor_BSScript_BoundScript(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry(HandleMap* map, HandleMapEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        HandleMapEntry* entry = &apTable[auiHashValue & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_dtor_BSScript_BoundScript(entry);
                    } else {
                        BSTScatterTableEntry_dtor_BSScript_BoundScript(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSScript_BoundScript

// @f4 0x1412d9410  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PackageFragments {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_dtor_PackageFragments(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey(HandleMap* map, HandleMapEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        HandleMapEntry* entry = &apTable[auiHashValue & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_dtor_PackageFragments(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_PackageFragments(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PackageFragments

// @f4 0x1412d9500  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PerkFragments {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_dtor_PerkFragments(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry(HandleMap* map, HandleMapEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        HandleMapEntry* entry = &apTable[auiHashValue & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_dtor_PerkFragments(entry);
                    } else {
                        BSTScatterTableEntry_dtor_PerkFragments(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PerkFragments

// @f4 0x1412d95f0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_QuestFragments {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_dtor_QuestFragments(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry(HandleMap* map, HandleMapEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        HandleMapEntry* entry = &apTable[auiHashValue & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_dtor_QuestFragments(entry);
                    } else {
                        BSTScatterTableEntry_dtor_QuestFragments(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_QuestFragments

// @f4 0x1412d96e0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_SceneFragments {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_dtor_SceneFragments(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey(HandleMap* map, HandleMapEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        HandleMapEntry* entry = &apTable[auiHashValue & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_dtor_SceneFragments(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_SceneFragments(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_SceneFragments

// @f4 0x1412d97d0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TerminalFragments {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_dtor_TerminalFragments(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry(HandleMap* map, HandleMapEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        HandleMapEntry* entry = &apTable[auiHashValue & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_dtor_TerminalFragments(entry);
                    } else {
                        BSTScatterTableEntry_dtor_TerminalFragments(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TerminalFragments

// @f4 0x1412d98c0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem {
extern "C" void BSTSmartPointer_operator_assign_BeginEndFragments(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem(Table* t, Entry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_BeginEndFragments(aValue, &found->val);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem

// @f4 0x1412d9930  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem {
extern "C" void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem(Table* t, Entry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(aValue, &found->val);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem

// @f4 0x1412d99a0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_2 {
extern "C" void BSTSmartPointer_operator_assign_GameScript_FragmentSystem_Fragment_BGSGameScriptFragmentSystem(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_2(Table* t, Entry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_GameScript_FragmentSystem_Fragment_BGSGameScriptFragmentSystem(aValue, &found->val);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_2

// @f4 0x1412d9a10  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_3 {
extern "C" void BSTSmartPointer_operator_assign_PackageFragments(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_3(Table* t, Entry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_PackageFragments(aValue, &found->val);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_3

// @f4 0x1412d9a80  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_4 {
struct SharedRecord;

struct RecordReference
{
    SharedRecord* record;
};

struct FormEntry
{
    uint32_t formId;
    RecordReference value;
    FormEntry* next;
};

struct FormTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    FormEntry* chainEnd;

    const FormEntry* Find(const FormEntry* entries, uint32_t hash, const uint32_t& formId) const
    {
        const FormEntry* found = 0;
        const FormEntry* entry = entries ? entries + (static_cast<size_t>(hash) & (capacity - 1)) : 0;
        if (entry && entry->next)
        {
            do
            {
                if (entry->formId == formId)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
        return found;
    }

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_4(const FormEntry* entries, uint32_t hash, const uint32_t& formId,
                      RecordReference& value) const;
};

RecordReference* BSTSmartPointer_operator_assign_PerkFragments(RecordReference* output, const RecordReference* source);

bool FormTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_4(const FormEntry* apTable, uint32_t auiHashValue, const uint32_t& aKey,
                             RecordReference& aValue) const
{
    const FormEntry* entry = Find(apTable, auiHashValue, aKey);
    const bool found = entry ? true : false;
    if (found)
    {
        BSTSmartPointer_operator_assign_PerkFragments(&aValue, &entry->value);
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_4

// @f4 0x1412d9af0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_5 {
extern "C" void BSTSmartPointer_operator_assign_QuestFragments(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_5(Table* t, Entry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_QuestFragments(aValue, &found->val);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_5

// @f4 0x1412d9b60  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_6 {
extern "C" void BSTSmartPointer_operator_assign_QuestStageFragments(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_6(Table* t, Entry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_QuestStageFragments(aValue, &found->val);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_6

// @f4 0x1412d9bd0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_7 {
extern "C" void BSTSmartPointer_operator_assign_SceneFragments(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_7(Table* t, Entry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_SceneFragments(aValue, &found->val);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_7

// @f4 0x1412d9c40  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_8 {
extern "C" void BSTSmartPointer_operator_assign_TerminalFragments(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_8(Table* t, Entry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_TerminalFragments(aValue, &found->val);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_8

// @f4 0x1412d9cb0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BeginEndFragments {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct BeginEndFragments
{
    long uiRefCount;
};

void GameScript_FragmentSystem_BeginEndFragments_dtor(BeginEndFragments* holder);

struct Entry
{
    uint64_t field_00;
    BeginEndFragments* holder;
    void* payload;
};

typedef void (*EntryCallback)(Entry* entry, BeginEndFragments** holderSlot);

struct EntryList
{
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

// Runs a callback over each live entry, drops its shared reference, and optionally frees the storage.
void BSTScatterTableBase_KillTable_BeginEndFragments(EntryList* list, EntryCallback aFunctor, bool abFreeMemory)
{
    Entry* entry = list->entries;
    if (entry != 0)
    {
        uint32_t remaining = list->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->payload != 0)
                {
                    aFunctor(entry, &entry->holder);
                    BeginEndFragments* holder = entry->holder;
                    entry->payload = 0;
                    if (holder != 0 && _InterlockedDecrement(&holder->uiRefCount) == 0)
                    {
                        GameScript_FragmentSystem_BeginEndFragments_dtor(holder);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory)
        {
            Entry* storage = list->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, 0);
            list->count = 0;
            list->entries = 0;
        }
    }
    else
    {
        list->count = 0;
    }
    list->field_08 = list->count;
    list->field_0c = list->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BeginEndFragments

// @f4 0x1412d9dc0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_Fragment {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BSTScatterTableBase_KillTable_Fragment(Cls* self, void (*aFunctor)(void*, void*), uint8_t abFreeMemory)
{
    Entry* entry = static_cast<Entry*>(self->unk20);
    if (entry != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (entry->unk10 != nullptr) {
                    aFunctor(entry, &entry->unk08);
                    void* rbx = entry->unk08;
                    entry->unk10 = nullptr;
                    if (rbx != nullptr) {
                        if (_InterlockedDecrement(&static_cast<RefCounted*>(rbx)->refCount) == 0) {
                            BSFixedString_dtor(reinterpret_cast<uint8_t*>(rbx) + 0x10);
                            BSFixedString_dtor(reinterpret_cast<uint8_t*>(rbx) + 8);
                            if (MemoryManager_Instance_uiinitFence != 2) {
                                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                            }
                            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
                        }
                    }
                }
                entry = reinterpret_cast<Entry*>(reinterpret_cast<uint8_t*>(entry) + 0x18);
            } while (count != 0);
        }
        if (abFreeMemory != 0) {
            void* rbx = self->unk20;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Fragment

// @f4 0x1412d9ee0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_QuestStageFragments {
extern char BSTScatterTableKernel_NoOpFunctor_Fragment;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTScatterTableBase_KillTable_Fragment(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct QuestStageFragments {
    long uiRefCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    QuestStageFragments* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, QuestStageFragments** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* EntryPages_Root_pVoidPrev;
    void* EntryPages_Root_pVoidNext;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_QuestStageFragments(EntryTable* table, EntryCallback aFunctor, bool abFreeMemory) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    aFunctor(entry, &entry->shared);
                    QuestStageFragments* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->uiRefCount) == 0) {
                            BSTScatterTableBase_KillTable_Fragment(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_Fragment, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_QuestStageFragments

// @f4 0x1412da000  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem {
struct RefCounted {
    volatile long refCount;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void GameScript_FragmentSystem_BeginEndFragments_dtor(RefCounted* obj);
}

struct SmartPtr {
    RefCounted* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefCounted* old = ptr;
        RefCounted* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                GameScript_FragmentSystem_BeginEndFragments_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr value;
    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr& newValue, UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem

// @f4 0x1412da1e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem {
struct RefCounted {
    volatile long refCount;
};

struct SmartPtr {
    RefCounted* ptr;

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr value;
    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr& newValue, UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(SmartPtr* dst, const SmartPtr* src);

struct UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem

// @f4 0x1412da370  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_2 {
struct RefCounted {
    volatile long refCount;
};

struct SmartPtr {
    RefCounted* ptr;

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr value;
    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr& newValue, UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_GameScript_FragmentSystem_Fragment_BGSGameScriptFragmentSystem(SmartPtr* dst, const SmartPtr* src);

struct UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSTSmartPointer_operator_assign_GameScript_FragmentSystem_Fragment_BGSGameScriptFragmentSystem(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_2

// @f4 0x1412da500  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_3 {
struct RefCounted {
    volatile long refCount;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void GameScript_FragmentSystem_PackageFragments_dtor(RefCounted* obj);
}

struct SmartPtr {
    RefCounted* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefCounted* old = ptr;
        RefCounted* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                GameScript_FragmentSystem_PackageFragments_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr value;
    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr& newValue, UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_3

// @f4 0x1412da6e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_4 {
struct RefCounted {
    volatile long refCount;
};

struct SmartPtr {
    RefCounted* ptr;

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr value;
    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr& newValue, UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_PerkFragments(SmartPtr* dst, const SmartPtr* src);

struct UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSTSmartPointer_operator_assign_PerkFragments(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_4

// @f4 0x1412da870  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_5 {
struct RefCounted {
    volatile long refCount;
};

struct SmartPtr {
    RefCounted* ptr;

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr value;
    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr& newValue, UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_QuestFragments(SmartPtr* dst, const SmartPtr* src);

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSTSmartPointer_operator_assign_QuestFragments(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_5

// @f4 0x1412daa00  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_6 {
struct RefCounted {
    volatile long refCount;
};

struct SmartPtr {
    RefCounted* ptr;

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr value;
    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr& newValue, UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_QuestStageFragments(SmartPtr* dst, const SmartPtr* src);

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSTSmartPointer_operator_assign_QuestStageFragments(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_6

// @f4 0x1412dab90  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_7 {
struct RefCounted {
    volatile long refCount;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void GameScript_FragmentSystem_SceneFragments_dtor(RefCounted* obj);
}

struct SmartPtr {
    RefCounted* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefCounted* old = ptr;
        RefCounted* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                GameScript_FragmentSystem_SceneFragments_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr value;
    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr& newValue, UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_7

// @f4 0x1412dad70  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_8 {
struct RefCounted {
    volatile long refCount;
};

struct SmartPtr {
    RefCounted* ptr;

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr value;
    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr& newValue, UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_TerminalFragments(SmartPtr* dst, const SmartPtr* src);

struct UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSTSmartPointer_operator_assign_TerminalFragments(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_8

// @f4 0x1412daf00  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BeginEndFragments(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BeginEndFragments(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem

// @f4 0x1412daf90  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_2 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_2(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_2

// @f4 0x1412db020  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_3 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_Fragment(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_3(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_2(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_Fragment(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_3

// @f4 0x1412db0b0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_4 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_PackageFragments(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_4(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_3(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_PackageFragments(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_4

// @f4 0x1412db140  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_5 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_PerkFragments(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_5(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_4(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_PerkFragments(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_5

// @f4 0x1412db1d0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_6 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_5(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_QuestFragments(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_6(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_5(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_QuestFragments(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_6

// @f4 0x1412db260  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_7 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_6(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_QuestStageFragments(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_7(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_6(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_QuestStageFragments(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_7

// @f4 0x1412db2f0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_8 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_7(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_SceneFragments(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_8(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_7(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_SceneFragments(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_8

// @f4 0x1412db380  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_9 {
struct Table
{
    char pad00[0x20];
    void* entries;              // 0x20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_8(Table* table, void* entries, uint32_t hash, const uint32_t* key, void* value, void* extra);
void BSTScatterTableBase_Rehash_TerminalFragments(Table* table);

static inline uint32_t Hash(uint32_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

// Inserts the key, growing the table with BSTScatterTableBase_Rehash_TerminalFragments until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_9(Table* table, const uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hash = Hash(*aKey);
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_8(table, table->entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_TerminalFragments(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_9

// @f4 0x1412dbb00  game/script/BGSGameScriptFragmentSystem.h:116
namespace ns_GameScript_FragmentSystem_Fragment_ctor {
extern "C" void BSFixedString_ctor_2(void* self, void* src);

struct Fragment {
    uint32_t uiRefCount;
    uint32_t unk04;
    uint64_t sObjectName;
    uint64_t sFunctionName;
};

extern "C" Fragment* GameScript_FragmentSystem_Fragment_ctor(Fragment* self, void* asObjectName, void* asFunctionName)
{
    self->uiRefCount = 0;
    BSFixedString_ctor_2(&self->sObjectName, asObjectName);
    BSFixedString_ctor_2(&self->sFunctionName, asFunctionName);
    return self;
}
}   // namespace ns_GameScript_FragmentSystem_Fragment_ctor

// @f4 0x1412dbd70
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BeginEndFragments {
struct MemoryManager;

// Reference-counted shared block; the count is its first field.
struct BeginEndFragments
{
    long uiRefCount;
};

// Holder of one shared block reference.
struct SharedBlockHolder
{
    void* vtable;
    BeginEndFragments* block;  // 0x08
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void GameScript_FragmentSystem_BeginEndFragments_dtor(BeginEndFragments* block);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Drops the holder's reference; the last one destroys the block and returns its memory to the heap.
void BSTScatterTableDefaultKVStorage_dtor_BeginEndFragments(SharedBlockHolder* holder)
{
    BeginEndFragments* block = holder->block;
    if (block && _InterlockedDecrement(&block->uiRefCount) == 0)
    {
        GameScript_FragmentSystem_BeginEndFragments_dtor(block);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BeginEndFragments

// @f4 0x1412dbdd0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_uint_BoundScript {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSScript_BoundScript_ClearProperties(char*);
void BSFixedString_dtor(void* member);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableDefaultKVStorage_dtor_uint_BoundScript(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSScript_BoundScript_ClearProperties(value1);
            BSFixedString_dtor((value1 + 0x8));
            int value5 = MemoryManager_Instance_uiinitFence;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_uint_BoundScript

// @f4 0x1412dbe30
namespace ns_BSTScatterTableDefaultKVStorage_dtor_Fragment {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Fragment {
    volatile long refCount;
    uint32_t pad04;
    uint64_t sObjectName;
    uint64_t sFunctionName;
};

struct Holder {
    uint64_t unk00;
    Fragment* ptr;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_Fragment(Holder* self)
{
    Fragment* obj = self->ptr;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 0x8);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_Fragment

// @f4 0x1412dbe90
namespace ns_BSTScatterTableDefaultKVStorage_dtor_PackageFragments {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void GameScript_FragmentSystem_PackageFragments_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableDefaultKVStorage_dtor_PackageFragments(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            GameScript_FragmentSystem_PackageFragments_dtor(value1);
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_PackageFragments

// @f4 0x1412dbef0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_PerkFragments {
// Stand-in for the reference-counted control block held by the smart pointer.
// src: reasoned from the release path and the neighbouring scatter-table helpers.
struct PerkFragments {
    long uiRefCount;      // +0x00 interlocked decrement target
    uint32_t unk04;     // +0x04
    uint32_t unk08;     // +0x08
    uint32_t unk0C;     // +0x0c
    char table;         // +0x10 managed scatter table passed to BSTScatterTableBase_KillTable_Fragment
};

// Stand-in for the holder: the object pointer lives at offset 8.
// src: reasoned from the release path.
struct SmartPtr {
    void* unk00;              // +0x00
    PerkFragments* object; // +0x08
};

extern "C" char BSTScatterTableKernel_NoOpFunctor_Fragment;
extern "C" char MemoryManager_Instance_cbuffer;
extern "C" long MemoryManager_Instance_uiinitFence;

extern "C" void BSTScatterTableBase_KillTable_Fragment(void* table, const void* dispose, bool freeEntries);
extern "C" void MemoryManager_UpdateInitState(void* allocator, long* initFlag);
extern "C" void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

extern "C" void BSTScatterTableDefaultKVStorage_dtor_PerkFragments(SmartPtr* self)
{
    PerkFragments* object = self->object;
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
    {
        BSTScatterTableBase_KillTable_Fragment(&object->table, &BSTScatterTableKernel_NoOpFunctor_Fragment, true);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_PerkFragments

// @f4 0x1412dbf50
namespace ns_BSTScatterTableDefaultKVStorage_dtor_QuestFragments {
// Releases a reference to a shared, ref-counted hash map block and frees it on the last release.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct SharedMap {
    uint32_t data;
};

struct SharedMapEntry;
void BSTScatterTableKernel_NoOpFunctor_QuestStageFragments(SharedMapEntry* entry, void* value);
typedef void (*SharedMapVisitor)(SharedMapEntry* entry, void* value);
void BSTScatterTableBase_KillTable_QuestStageFragments(SharedMap* map, SharedMapVisitor visitor, bool freeEntries);

struct QuestFragments {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap map;
};

struct SharedMapHandle {
    uint64_t unk00;
    QuestFragments* block;
};

void BSTScatterTableDefaultKVStorage_dtor_QuestFragments(SharedMapHandle* handle)
{
    QuestFragments* block = handle->block;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        BSTScatterTableBase_KillTable_QuestStageFragments(&block->map, BSTScatterTableKernel_NoOpFunctor_QuestStageFragments, true);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_QuestFragments

// @f4 0x1412dbfb0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_QuestStageFragments {
struct MemoryManager;
struct FixedString;
struct NameIndexEntry;
struct NameRecord;
struct Registry;

struct NameIndex
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const NameIndexEntry* chainEnd;
    Registry* owner;
    NameIndexEntry* entries;
};

struct QuestStageFragments
{
    long uiRefCount;
    Registry* owner;
    NameIndex index;
};

struct NameIndexReference
{
    Registry* registry;
    QuestStageFragments* sharedIndex;

    void BSTScatterTableDefaultKVStorage_dtor_QuestStageFragments();
};

typedef void (*UnlinkNameRecord)(FixedString* key, NameRecord** record);
void BSTScatterTableKernel_NoOpFunctor_Fragment(FixedString* key, NameRecord** record);
void BSTScatterTableBase_KillTable_Fragment(NameIndex* index, UnlinkNameRecord unlink, bool releaseEntries);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

void NameIndexReference::BSTScatterTableDefaultKVStorage_dtor_QuestStageFragments()
{
    QuestStageFragments* held = sharedIndex;
    if (held && !_InterlockedDecrement(&held->uiRefCount))
    {
        BSTScatterTableBase_KillTable_Fragment(&held->index, BSTScatterTableKernel_NoOpFunctor_Fragment, true);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_QuestStageFragments

// @f4 0x1412dc010
namespace ns_BSTScatterTableDefaultKVStorage_dtor_SceneFragments {
struct SceneFragments
{
    volatile long referenceCount;
};

struct SharedReference
{
    void* dispatch;
    SceneFragments* state;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void GameScript_FragmentSystem_SceneFragments_dtor(SceneFragments* state);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTScatterTableDefaultKVStorage_dtor_SceneFragments(SharedReference* reference)
{
    SceneFragments* state = reference->state;
    if (state && !_InterlockedDecrement(&state->referenceCount))
    {
        GameScript_FragmentSystem_SceneFragments_dtor(state);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, state, false);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_SceneFragments

// @f4 0x1412dc070
namespace ns_BSTScatterTableDefaultKVStorage_dtor_TerminalFragments {
extern "C" void BSTScatterTableBase_KillTable_Fragment(void* self, void* a, bool b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTScatterTableKernel_NoOpFunctor_Fragment;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[8];
    void* ref;
};

struct Ref {
    volatile long refCount;
    uint8_t unk04[12];
    uint8_t body[1];
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_TerminalFragments(Cls* self)
{
    Ref* ref = static_cast<Ref*>(self->ref);
    if (ref == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&ref->refCount) != 0) {
        return;
    }
    BSTScatterTableBase_KillTable_Fragment(ref->body, &BSTScatterTableKernel_NoOpFunctor_Fragment, true);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ref, false);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_TerminalFragments

// @f4 0x1412dc0d0  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_BeginEndFragments {
struct BeginEndFragments
{
    long uiRefCount;
};

struct Reference
{
    uint8_t unknown000[8];
    BeginEndFragments* object;
    uint64_t unknown010;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

extern "C" long _InterlockedDecrement(long* addend);

void GameScript_FragmentSystem_BeginEndFragments_dtor(BeginEndFragments* object);
void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableEntry_dtor_BeginEndFragments(Reference* reference)
{
    BeginEndFragments* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->uiRefCount) == 0)
        {
            GameScript_FragmentSystem_BeginEndFragments_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_BeginEndFragments

// @f4 0x1412dc130  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_BSScript_BoundScript {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSScript_BoundScript_ClearProperties(char*);
void BSFixedString_dtor(void* member);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor_BSScript_BoundScript(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    *reinterpret_cast<char**>((self + 0x10)) = 0;
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSScript_BoundScript_ClearProperties(value1);
            BSFixedString_dtor((value1 + 0x8));
            int value5 = MemoryManager_Instance_uiinitFence;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSScript_BoundScript

// @f4 0x1412dc1a0  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_Fragment {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Fragment {
    volatile long refCount;
    uint32_t unk04;
    uint64_t sObjectName;
    uint64_t sFunctionName;
};

struct Holder {
    uint64_t unk00;
    Fragment* ptr;
    uint64_t unk10;
};

extern "C" void BSTScatterTableEntry_dtor_Fragment(Holder* self)
{
    Fragment* p = self->ptr;
    self->unk10 = 0;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(p) + 0x10);
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(p) + 0x8);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_Fragment

// @f4 0x1412dc210  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_PackageFragments {
struct PackageFragments
{
    long uiRefCount;
};

struct Reference
{
    uint8_t unknown000[8];
    PackageFragments* object;
    uint64_t unknown010;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

extern "C" long _InterlockedDecrement(long* addend);

void GameScript_FragmentSystem_PackageFragments_dtor(PackageFragments* object);
void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableEntry_dtor_PackageFragments(Reference* reference)
{
    PackageFragments* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->uiRefCount) == 0)
        {
            GameScript_FragmentSystem_PackageFragments_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_PackageFragments

// @f4 0x1412dc270  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_PerkFragments {
struct PerkFragments
{
    long uiRefCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    uint8_t unknown000[8];
    PerkFragments* object;
    uint64_t unknown010;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_Fragment[];
extern unsigned char MemoryManager_Instance_cbuffer[];

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_Fragment(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableEntry_dtor_PerkFragments(Reference* reference)
{
    PerkFragments* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->uiRefCount) == 0)
        {
            BSTScatterTableBase_KillTable_Fragment(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_Fragment, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_PerkFragments

// @f4 0x1412dc2e0  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_QuestFragments {
extern "C" void BSTScatterTableBase_KillTable_QuestStageFragments(void* self, const void* param, uint8_t flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTScatterTableKernel_NoOpFunctor_QuestStageFragments;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct QuestFragments
{
    volatile long refCount;
};

struct BSTScatterTableEntry_dtor_QuestFragments_Struct
{
    uint64_t unk00;
    QuestFragments* ptr08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableEntry_dtor_QuestFragments(BSTScatterTableEntry_dtor_QuestFragments_Struct* self)
{
    QuestFragments* ptr = self->ptr08;
    self->unk10 = 0;
    if (ptr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&ptr->refCount) != 0) {
        return;
    }
    BSTScatterTableBase_KillTable_QuestStageFragments(reinterpret_cast<uint8_t*>(ptr) + 0x10, &BSTScatterTableKernel_NoOpFunctor_QuestStageFragments, 1);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}
}   // namespace ns_BSTScatterTableEntry_dtor_QuestFragments

// @f4 0x1412dc350  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_QuestStageFragments {
extern "C" void BSTScatterTableBase_KillTable_Fragment(void* self, const void* param, uint8_t flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTScatterTableKernel_NoOpFunctor_Fragment;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct QuestStageFragments
{
    volatile long refCount;
};

struct BSTScatterTableEntry_dtor_QuestFragments_Struct
{
    uint64_t unk00;
    QuestStageFragments* ptr08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableEntry_dtor_QuestStageFragments(BSTScatterTableEntry_dtor_QuestFragments_Struct* self)
{
    QuestStageFragments* ptr = self->ptr08;
    self->unk10 = 0;
    if (ptr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&ptr->refCount) != 0) {
        return;
    }
    BSTScatterTableBase_KillTable_Fragment(reinterpret_cast<uint8_t*>(ptr) + 0x10, &BSTScatterTableKernel_NoOpFunctor_Fragment, 1);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}
}   // namespace ns_BSTScatterTableEntry_dtor_QuestStageFragments

// @f4 0x1412dc3c0  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_SceneFragments {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-in for the shared object; its destructor is GameScript_FragmentSystem_SceneFragments_dtor.
class SceneFragments
{
public:
    ~SceneFragments() throw();

    static void operator delete(void* memory) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    long refCount;     // 0x00
};

class Holder
{
public:
    void BSTScatterTableEntry_dtor_SceneFragments();

    void* unknown00;
    SceneFragments* shared;   // 0x08
    uint64_t value;                 // 0x10
};

void Holder::BSTScatterTableEntry_dtor_SceneFragments()
{
    SceneFragments* p = shared;
    value = 0;
    if (p && _InterlockedDecrement((long*)&p->refCount) == 0)
        delete p;
}
}   // namespace ns_BSTScatterTableEntry_dtor_SceneFragments

// @f4 0x1412dc420  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_TerminalFragments {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char BSTScatterTableKernel_NoOpFunctor_Fragment;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSTScatterTableBase_KillTable_Fragment(void* p, void* arg, bool flag);

struct TerminalFragments
{
    volatile long refCount;
    long pad;
    char payload[1];
};

struct Holder_BSTScatterTableEntry_dtor_TerminalFragments
{
    void* pad0;
    TerminalFragments* block;
    void* second;

    void BSTScatterTableEntry_dtor_TerminalFragments();
};

void Holder_BSTScatterTableEntry_dtor_TerminalFragments::BSTScatterTableEntry_dtor_TerminalFragments()
{
    TerminalFragments* b = block;
    second = 0;
    if (b && _InterlockedDecrement(&b->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_Fragment(b->payload + 8, &BSTScatterTableKernel_NoOpFunctor_Fragment, true);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, b, false);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_TerminalFragments

// @f4 0x1412dc4f0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_BeginEndFragments {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void GameScript_FragmentSystem_BeginEndFragments_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor_BeginEndFragments(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    GameScript_FragmentSystem_BeginEndFragments_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_dtor_BeginEndFragments

// @f4 0x1412dc550  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_Fragment {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct BSTSmartPointer_dtor_BSConnectPoint_Struct
{
    volatile long refCount;
    uint32_t pad04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTSmartPointer_dtor_Fragment(BSTSmartPointer_dtor_BSConnectPoint_Struct** self)
{
    BSTSmartPointer_dtor_BSConnectPoint_Struct* obj = *self;
    if (obj != nullptr)
    {
        if (_InterlockedDecrement(&obj->refCount) == 0)
        {
            BSFixedString_dtor((uint8_t*)obj + 0x10);
            BSFixedString_dtor((uint8_t*)obj + 0x8);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
}
}   // namespace ns_BSTSmartPointer_dtor_Fragment

// @f4 0x1412dc5b0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_PackageFragments {
// Lock-ceremony globals (claim 115/133 family).
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

extern void MemoryManager_UpdateInitState(void*, void*);
extern void GameScript_FragmentSystem_PackageFragments_dtor(void*);
extern void MemoryManager_Deallocate(void*, void*, int);

// Holder: refcounted object pointer at +0x00.
struct P1_196 {
    void* f00;              // +0x00
};

void BSTSmartPointer_dtor_PackageFragments(P1_196* self)
{
    void* obj = self->f00;
    if (obj && _InterlockedDecrement((long*)obj) == 0) {
        GameScript_FragmentSystem_PackageFragments_dtor(obj);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, 0);
    }
}
}   // namespace ns_BSTSmartPointer_dtor_PackageFragments

// @f4 0x1412dc610  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_PerkFragments {

struct PerkFragments
{
    long uiRefCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    PerkFragments* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_Fragment[];
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_Fragment(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_PerkFragments(Reference* reference)
{
    PerkFragments* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->uiRefCount) != 0)
        return;
    BSTScatterTableBase_KillTable_Fragment(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_Fragment, true);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_BSTSmartPointer_dtor_PerkFragments

// @f4 0x1412dc670  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_QuestFragments {

struct QuestFragments
{
    long uiRefCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    QuestFragments* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_QuestStageFragments[];
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_QuestStageFragments(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_QuestFragments(Reference* reference)
{
    QuestFragments* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->uiRefCount) != 0)
        return;
    BSTScatterTableBase_KillTable_QuestStageFragments(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_QuestStageFragments, true);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_BSTSmartPointer_dtor_QuestFragments

// @f4 0x1412dc6d0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_QuestStageFragments {

struct QuestStageFragments
{
    long uiRefCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    QuestStageFragments* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_Fragment[];
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_Fragment(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_QuestStageFragments(Reference* reference)
{
    QuestStageFragments* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->uiRefCount) != 0)
        return;
    BSTScatterTableBase_KillTable_Fragment(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_Fragment, true);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_BSTSmartPointer_dtor_QuestStageFragments

// @f4 0x1412dc730  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_SceneFragments {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct RefCountedBuffer
{
    long referenceCount;
};

void GameScript_FragmentSystem_SceneFragments_dtor(RefCountedBuffer* buffer);

void BSTSmartPointer_dtor_SceneFragments(RefCountedBuffer* const* reference)
{
    RefCountedBuffer* buffer = *reference;
    if (buffer && _InterlockedDecrement(&buffer->referenceCount) == 0)
    {
        GameScript_FragmentSystem_SceneFragments_dtor(buffer);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
    }
}
}   // namespace ns_BSTSmartPointer_dtor_SceneFragments

// @f4 0x1412dc790  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_TerminalFragments {

struct TerminalFragments
{
    long uiRefCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    TerminalFragments* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_Fragment[];
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_Fragment(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_TerminalFragments(Reference* reference)
{
    TerminalFragments* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->uiRefCount) != 0)
        return;
    BSTScatterTableBase_KillTable_Fragment(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_Fragment, true);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_BSTSmartPointer_dtor_TerminalFragments

// @f4 0x1412dc7f0
namespace ns_GameScript_FragmentSystem_BeginEndFragments_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BeginEndFragments {
    uint8_t unk00[8];
    void* pBeginFragment;
    void* pEndFragment;
};

struct Ref {
    volatile long refCount;
    uint8_t unk04[4];
    uint8_t unk08[8];
    uint8_t unk10[8];
};

static inline void Release(Ref* ref)
{
    if (ref == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&ref->refCount) != 0) {
        return;
    }
    BSFixedString_dtor(&ref->unk10);
    BSFixedString_dtor(&ref->unk08);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ref, false);
}

extern "C" void GameScript_FragmentSystem_BeginEndFragments_dtor(BeginEndFragments* self)
{
    Release(static_cast<Ref*>(self->pEndFragment));
    Release(static_cast<Ref*>(self->pBeginFragment));
}
}   // namespace ns_GameScript_FragmentSystem_BeginEndFragments_dtor

// @f4 0x1412dc8b0
namespace ns_GameScript_FragmentSystem_Fragment_dtor {

// Object holding two released slots at +0x08 and +0x10.
struct Fragment
{
    void*   unk00;    // +0x00
    BSFixedString sObjectName;    // +0x08
    BSFixedString sFunctionName;   // +0x10
};
void BSFixedString_dtor(void**);

// Releases both held references, the second one in tail position.
void GameScript_FragmentSystem_Fragment_dtor(Fragment* self)
{
    BSFixedString_dtor((void**)&self->sFunctionName);
    return BSFixedString_dtor((void**)&self->sObjectName);
}
}   // namespace ns_GameScript_FragmentSystem_Fragment_dtor

// @f4 0x1412dc8d0
namespace ns_GameScript_FragmentSystem_PackageFragments_dtor {
struct PackageFragments;
struct Fragment;
struct Type2_10;
struct Type3_8;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct PackageFragments
{
	char pad00[0x8];
	Type3_8* pBeginFragment;
	Type2_10* pEndFragment;
	Fragment* pChangeFragment;
};

struct Fragment
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString sObjectName;
	BSFixedString sFunctionName;
};

struct Type2_10
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString k8;
	BSFixedString k10;
};

struct Type3_8
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString k8;
	BSFixedString k10;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void GameScript_FragmentSystem_PackageFragments_dtor(PackageFragments* apThis)
{
	Fragment* p182 = apThis->pChangeFragment;
	if (p182)
	{
	if (!_InterlockedDecrement(&p182->u0))
	{
	p182->sFunctionName.~BSFixedString();
	p182->sObjectName.~BSFixedString();
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(p182, false);
	}
	}
	Type2_10* p102 = apThis->pEndFragment;
	if (p102)
	{
	if (!_InterlockedDecrement(&p102->u0))
	{
	p102->k10.~BSFixedString();
	p102->k8.~BSFixedString();
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(p102, false);
	}
	}
	Type3_8* v2 = apThis->pBeginFragment;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u0))
	{
	v2->k10.~BSFixedString();
	v2->k8.~BSFixedString();
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(v2, false);
	}
	}
}
}   // namespace ns_GameScript_FragmentSystem_PackageFragments_dtor

// @f4 0x1412dca40
namespace ns_GameScript_FragmentSystem_SceneFragments_dtor {
struct SceneFragments;
struct Fragment;
struct Type2_8;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Member20_Object
{
	char data[0x30];
};

struct Member50_Object
{
	char data[0x8];
};

struct SceneFragments
{
	char pad00[0x8];
	Type2_8* p8;
	Fragment* p10;
	char pad18[0x8];
	Member20_Object k20;
	Member50_Object k50;
};

struct Fragment
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString sObjectName;
	BSFixedString sFunctionName;
};

struct Type2_8
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString k8;
	BSFixedString k10;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char BSTScatterTableKernel_NoOpFunctor_BeginEndFragments[];
extern char BSTScatterTableKernel_NoOpFunctor_Fragment[];
void BSTScatterTableBase_KillTable_BeginEndFragments(void*, void*, unsigned char);
void BSTScatterTableBase_KillTable_Fragment(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void GameScript_FragmentSystem_SceneFragments_dtor(SceneFragments* apThis)
{
	BSTScatterTableBase_KillTable_BeginEndFragments(&apThis->k50, BSTScatterTableKernel_NoOpFunctor_BeginEndFragments, 1);
	BSTScatterTableBase_KillTable_Fragment(&apThis->k20, BSTScatterTableKernel_NoOpFunctor_Fragment, 1);
	Fragment* p102 = apThis->p10;
	if (p102)
	{
	if (!_InterlockedDecrement(&p102->u0))
	{
	p102->sFunctionName.~BSFixedString();
	p102->sObjectName.~BSFixedString();
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(p102, false);
	}
	}
	Type2_8* v1 = apThis->p8;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u0))
	{
	v1->k10.~BSFixedString();
	v1->k8.~BSFixedString();
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(v1, false);
	}
	}
}
}   // namespace ns_GameScript_FragmentSystem_SceneFragments_dtor

// @f4 0x1412dcb70  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BeginEndFragments {
struct Ref {
    volatile long ref;
};
extern "C" void GameScript_FragmentSystem_BeginEndFragments_dtor(Ref*);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager*, int*);
Ref** BSTSmartPointer_operator_assign_BeginEndFragments(Ref** dst, Ref** aRhs) {
    Ref* val = *aRhs;
    Ref* old = *dst;
    if (val != old) {
        if (val) _InterlockedIncrement(&val->ref);
        *dst = val;
        if (old && _InterlockedDecrement(&old->ref) == 0) {
            GameScript_FragmentSystem_BeginEndFragments_dtor(old);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(old, false);
        }
    }
    return dst;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BeginEndFragments

// @f4 0x1412dcc10  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem {
extern "C" void BSScript_BoundScript_ClearProperties(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    void* ptr;
};

extern "C" Cls* BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(Cls* self, void** aRhs)
{
    void* rax = *aRhs;
    void* rdi = self->ptr;
    if (rax != rdi) {
        if (rax != nullptr) {
            _InterlockedIncrement(&static_cast<RefCounted*>(rax)->refCount);
        }
        self->ptr = rax;
        if (rdi != nullptr) {
            if (_InterlockedDecrement(&static_cast<RefCounted*>(rdi)->refCount) == 0) {
                BSScript_BoundScript_ClearProperties(rdi);
                BSFixedString_dtor(reinterpret_cast<uint8_t*>(rdi) + 8);
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem

// @f4 0x1412dcc90  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_GameScript_FragmentSystem_Fragment_BGSGameScriptFragmentSystem {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    RefCounted* ptr;
};

extern "C" Cls* BSTSmartPointer_operator_assign_GameScript_FragmentSystem_Fragment_BGSGameScriptFragmentSystem(Cls* self, Cls* aRhs)
{
    RefCounted* rax = aRhs->ptr;
    RefCounted* rdi = self->ptr;
    if (rax != rdi) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rdi != nullptr) {
            if (_InterlockedDecrement(&rdi->refCount) == 0) {
                BSFixedString_dtor(reinterpret_cast<uint8_t*>(rdi) + 0x10);
                BSFixedString_dtor(reinterpret_cast<uint8_t*>(rdi) + 8);
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_FragmentSystem_Fragment_BGSGameScriptFragmentSystem

// @f4 0x1412dcd10  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_GameScript_FragmentSystem_Fragment_BGSGameScriptFragmentSystem_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_GameScript_FragmentSystem_Fragment_BGSGameScriptFragmentSystem_2(void** self, long* apRhs) {
    long* old = static_cast<long*>(*self);
    if (apRhs != old) {
        if (apRhs != nullptr) {
            _InterlockedIncrement(apRhs);
        }
        *self = apRhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            uint8_t* p = reinterpret_cast<uint8_t*>(old);
            BSFixedString_dtor(p + 16);
            BSFixedString_dtor(p + 8);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_FragmentSystem_Fragment_BGSGameScriptFragmentSystem_2

// @f4 0x1412dcdb0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_PackageFragments {
struct Ref {
    volatile long ref;
};
extern "C" void GameScript_FragmentSystem_PackageFragments_dtor(Ref*);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager*, int*);
Ref** BSTSmartPointer_operator_assign_PackageFragments(Ref** dst, Ref** aRhs) {
    Ref* val = *aRhs;
    Ref* old = *dst;
    if (val != old) {
        if (val) _InterlockedIncrement(&val->ref);
        *dst = val;
        if (old && _InterlockedDecrement(&old->ref) == 0) {
            GameScript_FragmentSystem_PackageFragments_dtor(old);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(old, false);
        }
    }
    return dst;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PackageFragments

// @f4 0x1412dce50  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_PerkFragments {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_Fragment;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_Fragment(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_operator_assign_PerkFragments(SharedBlock** self, SharedBlock** aRhs)
{
    SharedBlock* block = *aRhs;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_Fragment(previous->payload, &BSTScatterTableKernel_NoOpFunctor_Fragment, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PerkFragments

// @f4 0x1412dcef0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_QuestFragments {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_QuestStageFragments;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_QuestStageFragments(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_operator_assign_QuestFragments(SharedBlock** self, SharedBlock** aRhs)
{
    SharedBlock* block = *aRhs;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_QuestStageFragments(previous->payload, &BSTScatterTableKernel_NoOpFunctor_QuestStageFragments, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_QuestFragments

// @f4 0x1412dcf90  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_QuestStageFragments {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_Fragment;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_Fragment(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_operator_assign_QuestStageFragments(SharedBlock** self, SharedBlock** aRhs)
{
    SharedBlock* block = *aRhs;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_Fragment(previous->payload, &BSTScatterTableKernel_NoOpFunctor_Fragment, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_QuestStageFragments

// @f4 0x1412dd030  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_SceneFragments {
// Intrusive smart pointer assignment: takes a reference on the new object, then drops the old one; the last
// reference destroys the old object and returns its memory to the pool.

struct RefPool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void MemoryManager_Deallocate(void* a_memory, int32_t a_flags);
};

extern RefPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct RefCounted
{
	void GameScript_FragmentSystem_SceneFragments_dtor();

	long refCount;  // 00
};

struct RefPointer
{
	RefPointer& operator=(const RefPointer& a_rhs);

	RefCounted* ptr;  // 00
};

// src: reasoned name (smart pointer copy assignment)
RefPointer& RefPointer::operator=(const RefPointer& a_rhs)
{
	RefCounted* incoming = a_rhs.ptr;
	RefCounted* old = ptr;
	if (incoming != old) {
		if (incoming)
			_InterlockedIncrement(&incoming->refCount);
		ptr = incoming;
		if (old && _InterlockedDecrement(&old->refCount) == 0) {
			old->GameScript_FragmentSystem_SceneFragments_dtor();
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
			MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(old, 0);
		}
	}
	return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_SceneFragments

// @f4 0x1412dd0d0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_TerminalFragments {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_Fragment;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_Fragment(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_operator_assign_TerminalFragments(SharedBlock** self, SharedBlock** aRhs)
{
    SharedBlock* block = *aRhs;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_Fragment(previous->payload, &BSTScatterTableKernel_NoOpFunctor_Fragment, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_TerminalFragments

// @f4 0x1412dd470
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BeginEndFragments {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Shared state with an intrusive count in its first field; torn down by GameScript_FragmentSystem_BeginEndFragments_dtor.
struct BeginEndFragments
{
    volatile long refCount;
};

void GameScript_FragmentSystem_BeginEndFragments_dtor(BeginEndFragments* state);

// Handle onto a shared state plus a cached pointer into it.
struct StateHandle
{
    uint64_t unk00;
    BeginEndFragments* state;  // 0x08
    void* cached;        // 0x10

    ~StateHandle()
    {
        BeginEndFragments* shared = state;
        cached = 0;
        if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        {
            GameScript_FragmentSystem_BeginEndFragments_dtor(shared);
            GameHeapFree(shared);
        }
    }

    StateHandle* BSTScatterTableEntry_scalar_deleting_dtor_BeginEndFragments(uint32_t flags);
};

// Deleting destructor: releases the shared state and frees the handle when asked to.
StateHandle* StateHandle::BSTScatterTableEntry_scalar_deleting_dtor_BeginEndFragments(uint32_t flags)
{
    this->~StateHandle();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BeginEndFragments

// @f4 0x1412dd520
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTSmartPointer {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableEntry_dtor_BSScript_BoundScript(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSTSmartPointer(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_BSScript_BoundScript(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTSmartPointer

// @f4 0x1412dd580
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Fragment {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableEntry_dtor_Fragment(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_Fragment(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_Fragment(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Fragment

// @f4 0x1412dd5e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PackageFragments {
class MemoryManager;

struct SharedScriptStorage {
    volatile long referenceCount;
};

struct SharedScriptStorageOwner {
    void* unknown00;
    SharedScriptStorage* storage;
    void* value;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void GameScript_FragmentSystem_PackageFragments_dtor(SharedScriptStorage* storage);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// src: reasoned name from dropping shared script storage and optionally freeing its owner.
SharedScriptStorageOwner* DestroySharedScriptStorageOwner(SharedScriptStorageOwner* owner, uint32_t flags)
{
    SharedScriptStorage* storage = owner->storage;
    owner->value = nullptr;
    if (storage && _InterlockedDecrement(&storage->referenceCount) == 0) {
        GameScript_FragmentSystem_PackageFragments_dtor(storage);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, false);
    }
    return owner;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PackageFragments

// @f4 0x1412dd690
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PerkFragments {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableEntry_dtor_PerkFragments(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_PerkFragments(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_PerkFragments(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PerkFragments

// @f4 0x1412dd6f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_QuestFragments {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableEntry_dtor_QuestFragments(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_QuestFragments(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_QuestFragments(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_QuestFragments

// @f4 0x1412dd750
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_QuestStageFragments {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableEntry_dtor_QuestStageFragments(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_QuestStageFragments(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_QuestStageFragments(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_QuestStageFragments

// @f4 0x1412dd7b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SceneFragments {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence);
void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned);

namespace GameScript {
namespace FragmentSystem {
struct SceneFragments {
    volatile long m_uiRefCount;
};
} // namespace FragmentSystem
} // namespace GameScript

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T>
struct BSTSmartPointer {
    T* pPtr;
};

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage {
    TKey Key;
    TValue Value;
};

template <class TKey, class TValue, template <class, class> class TStorage>
struct BSTScatterTableEntry : TStorage<TKey, TValue> {
    BSTScatterTableEntry* pNext;
};

typedef BSTSmartPointer<GameScript::FragmentSystem::SceneFragments> SceneFragmentsPtr;
typedef BSTScatterTableDefaultKVStorage<unsigned int, SceneFragmentsPtr> SceneFragmentsStorage;
typedef BSTScatterTableEntry<unsigned int, SceneFragmentsPtr, BSTScatterTableDefaultKVStorage> SceneFragmentsEntry;

void GameScript_FragmentSystem_SceneFragments_dtor(GameScript::FragmentSystem::SceneFragments* pPtr);

// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'  // src: PDB 1.10.155
SceneFragmentsEntry* BSTScatterTableEntry_scalar_deleting_dtor_SceneFragments(SceneFragmentsEntry* entry, int flags)
{
    GameScript::FragmentSystem::SceneFragments* pPtr = entry->Value.pPtr;
    entry->pNext = nullptr;

    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->m_uiRefCount) == 0)
    {
        GameScript_FragmentSystem_SceneFragments_dtor(pPtr);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pPtr, false);
    }

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, entry, false);
    }

    return entry;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SceneFragments

// @f4 0x1412dd860
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TerminalFragments {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct Object;

void BSTScatterTableEntry_dtor_TerminalFragments(Object* object);

// Deleting destructor: destroys the object and frees it when asked to.
Object* BSTScatterTableEntry_scalar_deleting_dtor_TerminalFragments(Object* object, uint32_t flags)
{
    BSTScatterTableEntry_dtor_TerminalFragments(object);
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), object, false);
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TerminalFragments

// @f4 0x1412dd8c0
namespace ns_GameScript_FragmentSystem_BeginEndFragments_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_FragmentSystem_BeginEndFragments_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_FragmentSystem_BeginEndFragments_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_FragmentSystem_BeginEndFragments_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_GameScript_FragmentSystem_BeginEndFragments_scalar_deleting_dtor

// @f4 0x1412dd920
namespace ns_GameScript_FragmentSystem_Fragment_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* GameScript_FragmentSystem_Fragment_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x10);
    BSFixedString_dtor((char*)apArg1 + 8);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_GameScript_FragmentSystem_Fragment_scalar_deleting_dtor

// @f4 0x1412dd990
namespace ns_GameScript_FragmentSystem_PackageFragments_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_FragmentSystem_PackageFragments_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_FragmentSystem_PackageFragments_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_FragmentSystem_PackageFragments_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_GameScript_FragmentSystem_PackageFragments_scalar_deleting_dtor

// @f4 0x1412dd9f0
namespace ns_GameScript_FragmentSystem_PerkFragments_scalar_deleting_dtor {
struct PerkFragments {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_Fragment(void* member);
void BSTScatterTableBase_KillTable_Fragment(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* GameScript_FragmentSystem_PerkFragments_scalar_deleting_dtor(PerkFragments* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_Fragment(object->members, BSTScatterTableKernel_NoOpFunctor_Fragment, true);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_GameScript_FragmentSystem_PerkFragments_scalar_deleting_dtor

// @f4 0x1412dda60
namespace ns_GameScript_FragmentSystem_QuestFragments_scalar_deleting_dtor {
struct QuestFragments {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_QuestStageFragments(void* member);
void BSTScatterTableBase_KillTable_QuestStageFragments(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* GameScript_FragmentSystem_QuestFragments_scalar_deleting_dtor(QuestFragments* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_QuestStageFragments(object->members, BSTScatterTableKernel_NoOpFunctor_QuestStageFragments, true);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_GameScript_FragmentSystem_QuestFragments_scalar_deleting_dtor

// @f4 0x1412ddad0
namespace ns_GameScript_FragmentSystem_QuestStageFragments_scalar_deleting_dtor {
struct QuestStageFragments {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_Fragment(void* member);
void BSTScatterTableBase_KillTable_Fragment(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* GameScript_FragmentSystem_QuestStageFragments_scalar_deleting_dtor(QuestStageFragments* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_Fragment(object->members, BSTScatterTableKernel_NoOpFunctor_Fragment, true);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_GameScript_FragmentSystem_QuestStageFragments_scalar_deleting_dtor

// @f4 0x1412ddb40
namespace ns_GameScript_FragmentSystem_SceneFragments_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_FragmentSystem_SceneFragments_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_FragmentSystem_SceneFragments_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_FragmentSystem_SceneFragments_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_GameScript_FragmentSystem_SceneFragments_scalar_deleting_dtor

// @f4 0x1412ddba0
namespace ns_GameScript_FragmentSystem_TerminalFragments_scalar_deleting_dtor {
struct TerminalFragments {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_Fragment(void* member);
void BSTScatterTableBase_KillTable_Fragment(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* GameScript_FragmentSystem_TerminalFragments_scalar_deleting_dtor(TerminalFragments* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_Fragment(object->members, BSTScatterTableKernel_NoOpFunctor_Fragment, true);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_GameScript_FragmentSystem_TerminalFragments_scalar_deleting_dtor

// @f4 0x1412ddca0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BeginEndFragments {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BeginEndFragments(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BeginEndFragments

// @f4 0x1412ddcf0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScript_BoundScript {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSScript_BoundScript(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScript_BoundScript

// @f4 0x1412ddd40  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_Fragment(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}

// @f4 0x1412ddd90  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_PackageFragments {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PackageFragments(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PackageFragments

// @f4 0x1412ddde0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_PerkFragments {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PerkFragments(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PerkFragments

// @f4 0x1412dde30  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_QuestFragments {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_QuestFragments(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_QuestFragments

// @f4 0x1412dde80  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_QuestStageFragments {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_QuestStageFragments(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_QuestStageFragments

// @f4 0x1412dded0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_SceneFragments {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_SceneFragments(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_SceneFragments

// @f4 0x1412ddf20  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TerminalFragments {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TerminalFragments(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TerminalFragments

// @f4 0x1412de120  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BeginEndFragments {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BeginEndFragments(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BeginEndFragments

// @f4 0x1412de160  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScript_BoundScript {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSScript_BoundScript(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScript_BoundScript

// @f4 0x1412de1a0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_Fragment {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_Fragment(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_Fragment

// @f4 0x1412de1e0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_PackageFragments {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_PackageFragments(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_PackageFragments

// @f4 0x1412de220  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_PerkFragments {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_PerkFragments(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_PerkFragments

// @f4 0x1412de260  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_QuestFragments {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_QuestFragments(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_QuestFragments

// @f4 0x1412de2a0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_QuestStageFragments {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_QuestStageFragments(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_QuestStageFragments

// @f4 0x1412de2e0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_SceneFragments {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_SceneFragments(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_SceneFragments

// @f4 0x1412de320  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TerminalFragments {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TerminalFragments(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TerminalFragments

// @f4 0x1412de480  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_9 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_9(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_9(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* result = NULL;
    if (apTable != NULL)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_9

// @f4 0x1412de4e0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem_2

// @f4 0x1412de540  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_10 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_10(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_10(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_10

// @f4 0x1412de5a0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_11 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_11(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_11(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_11

// @f4 0x1412de600  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_12 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_12(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_12(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_12

// @f4 0x1412de660  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_13 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_13(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_13(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* result = NULL;
    if (apTable != NULL)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_13

// @f4 0x1412de6c0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_14 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_14(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_14(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* result = NULL;
    if (apTable != NULL)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_14

// @f4 0x1412de720  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_15 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_15(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_15(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* result = NULL;
    if (apTable != NULL)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_15

// @f4 0x1412de780  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_16 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_16(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_16(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_16

// @f4 0x1412de7e0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BeginEndFragments {

struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BeginEndFragments(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_BeginEndFragments(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_BeginEndFragments(aValue, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BeginEndFragments

// @f4 0x1412de880  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount {

struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(aValue, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount

// @f4 0x1412de920  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_Fragment {

struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_GameScript_FragmentSystem_Fragment_BGSGameScriptFragmentSystem(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_Fragment(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_GameScript_FragmentSystem_Fragment_BGSGameScriptFragmentSystem(aValue, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_Fragment

// @f4 0x1412de9c0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_PackageFragments {

struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_PackageFragments(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_PackageFragments(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_PackageFragments(aValue, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_PackageFragments

// @f4 0x1412dea60  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_PerkFragments {

struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_PerkFragments(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_PerkFragments(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_PerkFragments(aValue, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_PerkFragments

// @f4 0x1412deb00  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_QuestFragments {

struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_QuestFragments(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_QuestFragments(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_QuestFragments(aValue, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_QuestFragments

// @f4 0x1412deba0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_QuestStageFragments {
// A chain node in the hash table: key at offset 0, reference-counted payload
// at offset 8, next node in the chain at offset 0x10.
struct Node {
    uint32_t key;
    uint32_t unk04;
    void* value;
    Node* next;
};

// The table's control block.
struct Table {
    uint32_t unk00;
    uint32_t numBuckets;
    uint32_t unk08;
    uint32_t unk0c;
    Node* end;
    uint32_t unk18;
    uint32_t unk1c;
    Node* buckets;
};

struct Key {
    uint32_t value;
};

extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* hashOut, uint32_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_QuestStageFragments(void** dst, void** src);
}

// Look up a key in the table and, when found, assign its payload into *out.
bool BSTScatterTableBase_GetAtImpl_QuestStageFragments(Table* table, Key* aKey, void** aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey->value, 0);

    Node* found = nullptr;
    Node* buckets = table->buckets;
    if (buckets != nullptr) {
        Node* bucket = &buckets[(table->numBuckets - 1) & hash];
        if (bucket != nullptr && bucket->next != nullptr) {
            Node* cur = bucket;
            do {
                if (cur->key == aKey->value) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur != nullptr && cur != table->end);
        }
    }

    bool result = (found != nullptr);
    if (result) {
        BSTSmartPointer_operator_assign_QuestStageFragments(aValue, &found->value);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_QuestStageFragments

// @f4 0x1412dec40  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_SceneFragments {

struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_SceneFragments(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_SceneFragments(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_SceneFragments(aValue, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SceneFragments

// @f4 0x1412dece0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TerminalFragments {

struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_TerminalFragments(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_TerminalFragments(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_TerminalFragments(aValue, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TerminalFragments

// @f4 0x1412ded80  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BeginEndFragments {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BeginEndFragments

// @f4 0x1412dede0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount {
// BSTScatterTableEntry<uint, BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount

// @f4 0x1412dee40  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_Fragment {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_Fragment

// @f4 0x1412deea0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_PackageFragments {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PackageFragments

// @f4 0x1412def00  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_PerkFragments {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PerkFragments

// @f4 0x1412def60  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_QuestFragments {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_QuestFragments

// @f4 0x1412defc0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_QuestStageFragments {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_QuestStageFragments

// @f4 0x1412df020  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_SceneFragments {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SceneFragments

// @f4 0x1412df080  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TerminalFragments {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TerminalFragments

// @f4 0x1412df4d0  bscore/BSTScatterTable.h:148
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_BeginEndFragments()
{
}

// @f4 0x1412df4e0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_Fragment {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_Fragment()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_Fragment

// @f4 0x1412df4f0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_QuestStageFragments {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_QuestStageFragments()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_QuestStageFragments

// @f4 0x1412df790  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BeginEndFragments {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_9(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BeginEndFragments();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BeginEndFragments() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_9(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BeginEndFragments

// @f4 0x1412df8a0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount

// @f4 0x1412df9b0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_Fragment {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_10(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_Fragment();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_Fragment() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_10(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_Fragment

// @f4 0x1412dfac0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_PackageFragments {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_11(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_PackageFragments();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_PackageFragments() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_11(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PackageFragments

// @f4 0x1412dfbd0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_PerkFragments {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_12(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_PerkFragments();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_PerkFragments() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_12(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PerkFragments

// @f4 0x1412dfce0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_QuestFragments {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_13(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_QuestFragments();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_QuestFragments() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_13(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_QuestFragments

// @f4 0x1412dfdf0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_QuestStageFragments {
struct MemoryManager;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct UInt32ScatterEntry24 {
    uint32_t key;
    uint64_t value;
    UInt32ScatterEntry24* next;
};

struct UInt32Entry24ScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_14(
    UInt32Entry24ScatterTable* table,
    UInt32ScatterEntry24* entries,
    uint32_t hash,
    UInt32ScatterEntry24* sourceEntry);

// UInt32Entry24ScatterTable::Grow  // src: reasoned
struct UInt32Entry24ScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const UInt32ScatterEntry24* sentinel;
    uint64_t allocatorTag;
    UInt32ScatterEntry24* entries;

    void Grow();
};

void UInt32Entry24ScatterTable::Grow() {
    uint32_t oldCapacity = capacity;
    UInt32ScatterEntry24* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    UInt32ScatterEntry24* newEntries = static_cast<UInt32ScatterEntry24*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(UInt32ScatterEntry24),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        UInt32ScatterEntry24* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        UInt32ScatterEntry24* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_14(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_QuestStageFragments

// @f4 0x1412dff00  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SceneFragments {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_15(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_SceneFragments();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_SceneFragments() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_15(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_SceneFragments

// @f4 0x1412e0010  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TerminalFragments {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_TerminalFragments
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_BSTScatterTableBase_Rehash_TerminalFragments* next;
};

struct Table_BSTScatterTableBase_Rehash_TerminalFragments
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_TerminalFragments* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_16(Table_BSTScatterTableBase_Rehash_TerminalFragments* table, Entry_BSTScatterTableBase_Rehash_TerminalFragments* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_TerminalFragments* source);

void BSTScatterTableBase_Rehash_TerminalFragments(Table_BSTScatterTableBase_Rehash_TerminalFragments* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_TerminalFragments* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_TerminalFragments* entries = (Entry_BSTScatterTableBase_Rehash_TerminalFragments*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_TerminalFragments), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_TerminalFragments* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_16(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TerminalFragments

// @f4 0x1412e0120  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_BeginEndFragments {
class MemoryManager;

struct ReferencedResourceStorage {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void GameScript_FragmentSystem_BeginEndFragments_dtor(ReferencedResourceStorage* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(ReferencedResourceStorage* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->referenceCount) == 0) {
        GameScript_FragmentSystem_BeginEndFragments_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_BeginEndFragments

// @f4 0x1412e01d0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_PackageFragments {
class MemoryManager;

struct ReferencedResourceStorag {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void GameScript_FragmentSystem_PackageFragments_dtor(ReferencedResourceStorag* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(ReferencedResourceStorag* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->referenceCount) == 0) {
        GameScript_FragmentSystem_PackageFragments_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_PackageFragments

// @f4 0x1412e0220  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_PerkFragments {
struct VMValue;
struct MemoryManager;

struct PerkFragments
{
    long uiRefCount;
    uint32_t capacity;
    uint64_t type;
    VMValue* values;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSTScatterTableKernel_NoOpFunctor_Fragment(VMValue* value);
void BSTScatterTableBase_KillTable_Fragment(VMValue** values, void (*destroy)(VMValue* value), bool releaseStorage);

inline void ReleaseStorage(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

void BSTSmartPointerIntrusiveRefCount_Release_PerkFragments(PerkFragments* apPtr)
{
    if (apPtr && !_InterlockedDecrement(&apPtr->uiRefCount))
    {
        BSTScatterTableBase_KillTable_Fragment(&apPtr->values, BSTScatterTableKernel_NoOpFunctor_Fragment, true);
        ReleaseStorage(apPtr);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_PerkFragments

// @f4 0x1412e0280  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_QuestFragments {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_QuestStageFragments(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_QuestStageFragments(void* item);

// A BSIntrusiveRefCounted container.
struct QuestFragments {
    long uiRefCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_QuestFragments(QuestFragments* apPtr)
{
    if (apPtr != NULL && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
    {
        BSTScatterTableBase_KillTable_QuestStageFragments(apPtr->contents, BSTScatterTableKernel_NoOpFunctor_QuestStageFragments, true);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_QuestFragments

// @f4 0x1412e02e0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_QuestStageFragments {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_Fragment(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_Fragment(void* item);

// A BSIntrusiveRefCounted container.
struct QuestStageFragments {
    long uiRefCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_QuestStageFragments(QuestStageFragments* apPtr)
{
    if (apPtr != NULL && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
    {
        BSTScatterTableBase_KillTable_Fragment(apPtr->contents, BSTScatterTableKernel_NoOpFunctor_Fragment, true);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_QuestStageFragments

// @f4 0x1412e0340  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_SceneFragments {
class MemoryManager;

struct ReferencedResourceStorag {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void GameScript_FragmentSystem_SceneFragments_dtor(ReferencedResourceStorag* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(ReferencedResourceStorag* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->referenceCount) == 0) {
        GameScript_FragmentSystem_SceneFragments_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_SceneFragments

// @f4 0x1412e0390  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_TerminalFragments {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_Fragment(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_Fragment(void* item);

// A BSIntrusiveRefCounted container.
struct TerminalFragments {
    long uiRefCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_TerminalFragments(TerminalFragments* apPtr)
{
    if (apPtr != NULL && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
    {
        BSTScatterTableBase_KillTable_Fragment(apPtr->contents, BSTScatterTableKernel_NoOpFunctor_Fragment, true);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_TerminalFragments

// @f4 0x1412e03f0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BeginEndFragments {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BeginEndFragments(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BeginEndFragments(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BeginEndFragments(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BeginEndFragments

// @f4 0x1412e0440  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSScript_BoundScript {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSScript_BoundScript(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BSScript_BoundScript(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSScript_BoundScript(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSScript_BoundScript

// @f4 0x1412e0490  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_PackageFragments {
struct Key {
    uint32_t value;
};

struct Object {
    void* vtable;
    void* field_08;
    uint8_t field_10[0x10];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
struct Holder {
    uint64_t field_00;
    Object inner;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_PackageFragments(Object* object, void* data, uint32_t key, uint32_t* id, void* result);

bool BSTHashMapBase_Remove_PackageFragments(Holder* holder, uint32_t* aKey)
{
    Object* obj = &holder->inner;
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    void* data = obj->field_20;
    uint8_t result;
    return BSTScatterTableKernel_ConditionalRemoveAt_PackageFragments(obj, data, value, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_PackageFragments

// @f4 0x1412e04e0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_PerkFragments {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_PerkFragments(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_PerkFragments(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_PerkFragments(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_PerkFragments

// @f4 0x1412e0530  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_QuestFragments {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_QuestFragments(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_QuestFragments(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_QuestFragments(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_QuestFragments

// @f4 0x1412e0580  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_SceneFragments {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_SceneFragments(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_SceneFragments(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_SceneFragments(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_SceneFragments

// @f4 0x1412e05d0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TerminalFragments {
struct Key {
    uint32_t value;
};

struct Object {
    void* vtable;
    void* field_08;
    uint8_t field_10[0x10];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
struct Holder {
    uint64_t field_00;
    Object inner;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_TerminalFragments(Object* object, void* data, uint32_t key, uint32_t* id, void* result);

bool BSTHashMapBase_Remove_TerminalFragments(Holder* holder, uint32_t* aKey)
{
    Object* obj = &holder->inner;
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    void* data = obj->field_20;
    uint8_t result;
    return BSTScatterTableKernel_ConditionalRemoveAt_TerminalFragments(obj, data, value, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TerminalFragments

// @f4 0x1412e0620  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BeginEndFragments {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_BeginEndFragments(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_BeginEndFragments(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_BeginEndFragments(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BeginEndFragments

// @f4 0x1412e0640  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSScript_BoundScript {
void* BSTScatterTableKernel_ConditionalRemoveAt_BSScript_BoundScript(void* object, void* first, void* second, void* third, void** outExtra);

// src: reasoned name (overload that discards the extra out-value)
void* BSTScatterTableKernel_Remove_BSScript_BoundScript(void* object, void* apTable, void* auiHashValue, void* aKey)
{
    void* functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSScript_BoundScript(object, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSScript_BoundScript

// @f4 0x1412e0660  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_PackageFragments {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_PackageFragments(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_PackageFragments(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_PackageFragments(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_PackageFragments

// @f4 0x1412e0680  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_PerkFragments {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_PerkFragments(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_PerkFragments(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_PerkFragments(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_PerkFragments

// @f4 0x1412e06a0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_QuestFragments {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_QuestFragments(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_QuestFragments(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_QuestFragments(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_QuestFragments

// @f4 0x1412e06c0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_SceneFragments {
void* BSTScatterTableKernel_ConditionalRemoveAt_SceneFragments(void* owner, void* key, void* data, void* context, void** outEntry);

// src: reasoned name (the lookup with the out entry discarded)
void* FindEntryIgnoringResult(void* owner, void* apTable, void* auiHashValue, void* aKey)
{
    void* functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_SceneFragments(owner, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_SceneFragments

// @f4 0x1412e06e0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TerminalFragments {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_TerminalFragments(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_TerminalFragments(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_TerminalFragments(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TerminalFragments

// @f4 0x1412e0700  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BeginEndFragments {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BeginEndFragments(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BeginEndFragments(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BeginEndFragments(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BeginEndFragments

// @f4 0x1412e0750  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSScript_BoundScript {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BSScript_BoundScript(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BSScript_BoundScript(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSScript_BoundScript(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSScript_BoundScript

// @f4 0x1412e07a0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_PackageFragments {
// The hash of a key: the low word is the value used for the lookup.
// src: reasoned name
struct Hash
{
    unsigned int value;    // 0x00
    unsigned int m_pad04;  // 0x04
};

// The iterator the removal fills in.  src: reasoned name
struct Iter
{
    unsigned int m_index;   // 0x00
};

// The map holder.  src: reasoned name
struct Self
{
    char pad000[0x20];
    void* m_p20;   // 0x20
};

// Computes the hash of the key.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC_2(Hash* aOut, unsigned int aKey, unsigned int aSeed);

// Removes the entry for the key, reporting the position through aIter.
// src: reasoned name
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_PackageFragments(void* aMap, void* aEntry, unsigned int aHash, const unsigned int* aKey, Iter* aIter);

// Removes the entry for the key.
// src: reasoned name
bool BSTScatterTableBase_RemoveImpl_PackageFragments(Self* self, const unsigned int* aKey)
{
    Hash h;
    BSCRC32_GenerateCRC_2(&h, *aKey, 0);
    Iter it;
    return BSTScatterTableKernel_ConditionalRemoveAt_PackageFragments(self, self->m_p20, h.value, aKey, &it);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_PackageFragments

// @f4 0x1412e07f0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_PerkFragments {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_PerkFragments(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_PerkFragments(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_PerkFragments(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_PerkFragments

// @f4 0x1412e0840  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_QuestFragments {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_QuestFragments(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_QuestFragments(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_QuestFragments(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_QuestFragments

// @f4 0x1412e0890  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_SceneFragments {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_SceneFragments(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_SceneFragments(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_SceneFragments(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_SceneFragments

// @f4 0x1412e08e0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TerminalFragments {
struct Entry;
struct FormTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    uint32_t sizePolicy;
    Entry* chainEnd;
    void* allocator;
    Entry* buckets;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t formId, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TerminalFragments(FormTable* table, Entry* buckets, uint32_t hash,
    const uint32_t* formId, bool* relocated);

bool BSTScatterTableBase_RemoveImpl_TerminalFragments(FormTable* table, const uint32_t* aKey)
{
    uint32_t hash;
    bool relocated;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_TerminalFragments(table, table->buckets, hash, aKey, &relocated);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TerminalFragments

// @f4 0x1412e09c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_9 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BeginEndFragments(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_9(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BeginEndFragments(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_9

// @f4 0x1412e0b10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem_2 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem_2

// @f4 0x1412e0c60  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_10 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_Fragment(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_10(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Fragment(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_10

// @f4 0x1412e0db0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_11 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PackageFragments(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_11(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PackageFragments(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_11

// @f4 0x1412e0f00  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_12 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PerkFragments(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_12(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PerkFragments(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_12

// @f4 0x1412e1050  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_13 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_QuestFragments(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_13(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_QuestFragments(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_13

// @f4 0x1412e11a0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_14 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_QuestStageFragments(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_14(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_QuestStageFragments(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_14

// @f4 0x1412e12f0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_15 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_SceneFragments(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_15(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_SceneFragments(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_15

// @f4 0x1412e1440  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_16 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TerminalFragments(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_16(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TerminalFragments(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_16

// @f4 0x1412e1590  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_10 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BeginEndFragments(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_10(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BeginEndFragments(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_10

// @f4 0x1412e1620  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_11 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_11(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptFragmentSystem(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSScript_BoundScript_BSTSmartPointerIntrusiveRefCount(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_11

// @f4 0x1412e16b0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_12 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_2(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_Fragment(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_12(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_2(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_Fragment(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_12

// @f4 0x1412e1740  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_13 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_3(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_PackageFragments(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_13(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_3(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_PackageFragments(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_13

// @f4 0x1412e17d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_14 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_4(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_PerkFragments(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_14(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_4(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_PerkFragments(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_14

// @f4 0x1412e1860  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_15 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_5(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_QuestFragments(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_15(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_5(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_QuestFragments(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_15

// @f4 0x1412e18f0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_6(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_QuestStageFragments(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_16(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_6(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_QuestStageFragments(map);
    }
}

// @f4 0x1412e1980  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_17 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_7(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_SceneFragments(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_17(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_7(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_SceneFragments(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_17

// @f4 0x1412e1a10  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_18 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_8(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_TerminalFragments(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_18(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptFragmentSystem_8(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_TerminalFragments(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptFragmentSystem_18

// @f4 0x142ad25d0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentSystem {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptFragmentSystem;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentSystem();
int atexit_atonexit(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentSystem()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptFragmentSystem, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentSystem);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentSystem

// @f4 0x142ad2600  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentSystem {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptFragmentSystem[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentSystem();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentSystem()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptFragmentSystem, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentSystem);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentSystem

// @f4 0x142ad2630  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentSystem {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptFragmentSystem;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentSystem();
int atexit_atonexit(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int init_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentSystem()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptFragmentSystem, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentSystem);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentSystem

// @f4 0x142ad2660  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentSystem {
extern BSFixedString sStateVarNameC_BGSGameScriptFragmentSystem;
extern char atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentSystem;
void BSFixedString_ctor_char(BSFixedString *string, const char *text);
void atexit_atonexit(void *callback);

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentSystem()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptFragmentSystem, "::State");
    atexit_atonexit(&atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentSystem);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentSystem

// @f4 0x142ad2690  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentSystem {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptFragmentSystem[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentSystem();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentSystem()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptFragmentSystem, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentSystem);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentSystem

// @f4 0x142bf6ee0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentSystem {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptFragmentSystem;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentSystem() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptFragmentSystem); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentSystem

// @f4 0x142bf6ef0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentSystem {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptFragmentSystem;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentSystem() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptFragmentSystem); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentSystem

// @f4 0x142bf6f00
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentSystem {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptFragmentSystem;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentSystem() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptFragmentSystem); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentSystem

// @f4 0x142bf6f10
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentSystem {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptFragmentSystem;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentSystem() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptFragmentSystem); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentSystem

// @f4 0x142bf6f20
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentSystem {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptFragmentSystem;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentSystem() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptFragmentSystem); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentSystem
