// Functions of bsshader/BSPreCulledObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstring>
#include "BSTArray.h"
#include <emmintrin.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>
#include <cstdint>
#include "shared/AlwaysMatch.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/HashMap.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/Position.h"
#include "shared/ScatterTable.h"
#include "Setting.h"
#include "shared/HashTable.h"
#include "NiAVObject.h"
#include "shared/AlwaysMatchFunctor.h"
#include "NiPointer.h"
#include "types/BGSFormChanges.h"
#include "enums/BSContainer.h"

// @f4 0x142809160  bsshader/BSPreCulledObjects.cpp:184
namespace ns_BSPreCulledObjects_UpdateIDto3DMap {
class NiAVObject
{
public:
    virtual void Dtor();
    virtual void DeleteThis();

    long m_uiRefCount; // 0x8
};


extern unsigned char BSPreCulledObjects_bUsePreCulledObjects_uValue_str;
extern unsigned char BSPreCulledObjects_IDto3Dmap_at_8[];
extern void* BSPreCulledObjects_IDto3Dmap_pTable;
extern unsigned char BSPreCulledObjects_MaxIDMapFileIndex;
extern BSSpinLock BSPreCulledObjects_IDMapLock;

void BSCRC32_GenerateCRC_2(uint32_t* crc, uint32_t data, uint32_t seed);
void BSTScatterTableBase_Rehash_NiPointer_NiAVObject(void* table);
bool BSTScatterTableKernel_SetAt_BSPreCulledObjects(void* table, void* pTable, uint32_t hash, uint32_t* key, NiAVObject** value, NiAVObject** prev);
bool BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchFunctor(void* table, void* pTable, uint32_t hash, uint32_t* key, AlwaysMatchFunctor* functor);
void BSPreCulledObjects_RemoveVisibilityCallBackForID(uint32_t id);

namespace BSPreCulledObjects
{
    // src: PC_PDB_2019 0x142809160
    void UpdateIDto3DMap(uint32_t auiID, NiAVObject* ap3D)
    {
        uint32_t id = auiID;

        if (BSPreCulledObjects_bUsePreCulledObjects_uValue_str)
        {
            BSPreCulledObjects_IDMapLock.Lock();

            if (ap3D)
            {
                NiAVObject* spprev = 0;
                NiAVObject* aValue = ap3D;
                {
                    long incCount = _InterlockedIncrement(&ap3D->m_uiRefCount);
                    (void)incCount;

                    uint32_t auiHashValue;
                    BSCRC32_GenerateCRC_2(&auiHashValue, auiID, 0);
                    id = auiHashValue;
                    while (!BSTScatterTableKernel_SetAt_BSPreCulledObjects(BSPreCulledObjects_IDto3Dmap_at_8, BSPreCulledObjects_IDto3Dmap_pTable, id, &auiID, &aValue, &spprev))
                    {
                        BSTScatterTableBase_Rehash_NiPointer_NiAVObject(BSPreCulledObjects_IDto3Dmap_at_8);
                    }

                    long decCount = _InterlockedDecrement(&ap3D->m_uiRefCount);
                    if (decCount == 0)
                    {
                        ap3D->DeleteThis();
                    }
                }

                uint8_t highByte = static_cast<uint8_t>(auiID >> 24);
                if (highByte != 0xFD)
                {
                    uint8_t current = BSPreCulledObjects_MaxIDMapFileIndex;
                    if (highByte > current)
                    {
                        current = highByte;
                    }
                    BSPreCulledObjects_MaxIDMapFileIndex = current;
                }

                if (spprev)
                {
                    long prevCount = _InterlockedDecrement(&spprev->m_uiRefCount);
                    if (prevCount == 0)
                    {
                        spprev->DeleteThis();
                    }
                }
            }
            else
            {
                uint32_t auiHashValue;
                BSCRC32_GenerateCRC_2(&auiHashValue, id, 0);
                AlwaysMatchFunctor arFunctor;
                BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchFunctor(BSPreCulledObjects_IDto3Dmap_at_8, BSPreCulledObjects_IDto3Dmap_pTable, auiHashValue, &auiID, &arFunctor);
                BSPreCulledObjects_RemoveVisibilityCallBackForID(id);
            }

            BSPreCulledObjects_IDMapLock.Unlock();
        }
    }
}
}   // namespace ns_BSPreCulledObjects_UpdateIDto3DMap

// @f4 0x142809310  bsshader/BSPreCulledObjects.cpp:225
namespace ns_BSPreCulledObjects_AddVisibilityCallBackForID {
// 16-byte value stored in the table (copied as two qwords by the insert).
struct Value
{
    void* object;
    void* extra;
};

extern bool BSPreCulledObjects_bUsePreCulledObjects_uValue_str;          // table initialized
extern BSSpinLock BSPreCulledObjects_CallbackMapsLock;    // table lock
extern char BSPreCulledObjects_IDtoCallbackMap_at_8;          // scatter table
extern void* BSPreCulledObjects_IDtoCallbackMap_pTable;         // scatter table entries

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed) throw();  // hash
// Tries to insert (key, value); false means the table must grow first. The last argument is not used by it.
bool BSTScatterTableKernel_SetAt_BSTTuple_bool_NoOpPreviousValueFunctor(void* table, void* entries, uint32_t hash, const uint32_t* key,
                   const Value* value, bool* inserted) throw();
void BSTScatterTableBase_Rehash_BSTTuple_bool(void* table) throw();                              // grow

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        uint32_t expected = lock->lockCount;
        uint32_t count = expected - 1;
        if (count == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    BSSpinLock* lock;
};

void BSPreCulledObjects_AddVisibilityCallBackForID(uint32_t auiID, const Value* arCallback)
{
    uint32_t key = auiID;
    if (BSPreCulledObjects_bUsePreCulledObjects_uValue_str) {
        BSAutoLock guard(&BSPreCulledObjects_CallbackMapsLock);
        if (arCallback->object) {
            uint32_t hashValue;
            BSCRC32_GenerateCRC_2(&hashValue, key, 0);
            uint32_t hash = hashValue;
            bool inserted;
            bool done = BSTScatterTableKernel_SetAt_BSTTuple_bool_NoOpPreviousValueFunctor(&BSPreCulledObjects_IDtoCallbackMap_at_8, BSPreCulledObjects_IDtoCallbackMap_pTable, hash, &auiID, arCallback, &inserted);
            while (!done) {
                BSTScatterTableBase_Rehash_BSTTuple_bool(&BSPreCulledObjects_IDtoCallbackMap_at_8);
                done = BSTScatterTableKernel_SetAt_BSTTuple_bool_NoOpPreviousValueFunctor(&BSPreCulledObjects_IDtoCallbackMap_at_8, BSPreCulledObjects_IDtoCallbackMap_pTable, hash, &auiID, arCallback, &inserted);
            }
        }
    }
}
}   // namespace ns_BSPreCulledObjects_AddVisibilityCallBackForID

// @f4 0x142809410  bsshader/BSPreCulledObjects.cpp:238
namespace ns_BSPreCulledObjects_ChangeVisibilityCallBackID {
struct VisibilityCallback {
  void (*function)(void *, bool);
  void *context;
  VisibilityCallback &operator=(const VisibilityCallback &rhs) {
    if (&rhs != this) {
      function = rhs.function;
      context = rhs.context;
    }
    return *this;
  }
};
struct CallbackEntry {
  unsigned key;
  VisibilityCallback value;
  CallbackEntry *next;
};
extern void BSCRC32_GenerateCRC_2(unsigned &crc, unsigned key, unsigned initial);
inline unsigned HashID(const unsigned &key) {
  unsigned crc;
  BSCRC32_GenerateCRC_2(crc, key, 0);
  return crc;
}
struct CallbackTable {
  unsigned metadata;
  unsigned capacity;
  unsigned freeCount;
  unsigned freeIndex;
  CallbackEntry *sentinel;
  void *allocator;
  CallbackEntry *entries;

  bool BSTScatterTableKernel_SetAt_BSTTuple_bool_NoOpPreviousValueFunctor(CallbackEntry *, unsigned, const unsigned &,
                     const VisibilityCallback &, NoOpPreviousValueFunctor &);
  void BSTScatterTableBase_Rehash_BSTTuple_bool();
  CallbackEntry *Find(const unsigned &key) const {
    unsigned hash = HashID(key);
    CallbackEntry *found = 0;
    if (entries) {
      CallbackEntry *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  bool Get(const unsigned &key, VisibilityCallback &value) const {
    CallbackEntry *entry = Find(key);
    bool found = entry != 0;
    if (found)
      value = entry->value;
    return found;
  }
  void Set(const unsigned &key, const VisibilityCallback &value,
           unsigned hash) {
    NoOpPreviousValueFunctor previous;
    while (!BSTScatterTableKernel_SetAt_BSTTuple_bool_NoOpPreviousValueFunctor(entries, hash, key, value, previous))
      BSTScatterTableBase_Rehash_BSTTuple_bool();
  }
};
extern bool BSPreCulledObjects_bUsePreCulledObjects_uValue_str;
extern BSSpinLock BSPreCulledObjects_CallbackMapsLock;
extern CallbackTable BSPreCulledObjects_IDtoCallbackMap_at_8;

namespace BSPreCulledObjects {
// src: PC_PDB_2019 0x142809410
void ChangeVisibilityCallBackID(unsigned auiOldID, unsigned auiNewID) {
  unsigned storedID = auiNewID;
  if (BSPreCulledObjects_bUsePreCulledObjects_uValue_str) {
    BSPreCulledObjects_CallbackMapsLock.Lock();
    VisibilityCallback callback;
    if (BSPreCulledObjects_IDtoCallbackMap_at_8.Get(auiOldID, callback)) {
      {
        unsigned hash = HashID(auiOldID);
        if (BSPreCulledObjects_IDtoCallbackMap_at_8.entries) {
          CallbackEntry *entry =
              BSPreCulledObjects_IDtoCallbackMap_at_8.entries + (hash & (BSPreCulledObjects_IDtoCallbackMap_at_8.capacity - 1));
          if (entry->next) {
            CallbackEntry *prev = 0;
            do {
              if (entry->key == auiOldID) {
                CallbackEntry *next = entry->next;
                if (next == BSPreCulledObjects_IDtoCallbackMap_at_8.sentinel) {
                  if (prev)
                    prev->next = BSPreCulledObjects_IDtoCallbackMap_at_8.sentinel;
                  entry->next = 0;
                } else {
                  entry->next = 0;
                  memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                  next->next = 0;
                }
                ++BSPreCulledObjects_IDtoCallbackMap_at_8.freeCount;
                break;
              }
              prev = entry;
              entry = entry->next;
            } while (entry != BSPreCulledObjects_IDtoCallbackMap_at_8.sentinel);
          }
        }
      }
      BSPreCulledObjects_IDtoCallbackMap_at_8.Set(auiNewID, callback, HashID(storedID));
    }
    BSPreCulledObjects_CallbackMapsLock.Unlock();
  }
}
} // namespace BSPreCulledObjects
}   // namespace ns_BSPreCulledObjects_ChangeVisibilityCallBackID

// @f4 0x142809630  bsshader/BSPreCulledObjects.cpp:210
namespace ns_BSPreCulledObjects_RemoveVisibilityCallBackForID {
struct RendererValue {
    void* descriptor;
    void* resource;
};
struct ScatterEntry {
    unsigned key;
    RendererValue value;
    ScatterEntry* next;
};

extern unsigned BSPreCulledObjects_CallbackMapsLock;
extern unsigned BSPreCulledObjects_CallbackMapsLock_uiLockCount;
extern unsigned BSPreCulledObjects_IDtoCallbackMap_uiSize, BSPreCulledObjects_IDtoCallbackMap_uiFree;
extern ScatterEntry* BSPreCulledObjects_IDtoCallbackMap_pTerminator;
extern ScatterEntry* BSPreCulledObjects_IDtoCallbackMap_pTable;

void BSSpinLock_Lock(void*, const char*) throw();
void BSCRC32_GenerateCRC_2(unsigned*, unsigned, unsigned) throw();

void BSPreCulledObjects_RemoveVisibilityCallBackForID(unsigned auiID)
{
    BSSpinLock_Lock(&BSPreCulledObjects_CallbackMapsLock, 0);
    unsigned hash;
    BSCRC32_GenerateCRC_2(&hash, auiID, 0);
    ScatterEntry* storage = BSPreCulledObjects_IDtoCallbackMap_pTable;
    if (storage) {
        ScatterEntry* entry = storage + ((BSPreCulledObjects_IDtoCallbackMap_uiSize - 1) & hash);
        if (entry->next) {
            ScatterEntry* previous = 0;
            do {
                if (entry->key == auiID) {
                    ScatterEntry* following = entry->next;
                    if (following == BSPreCulledObjects_IDtoCallbackMap_pTerminator) {
                        if (previous)
                            previous->next = BSPreCulledObjects_IDtoCallbackMap_pTerminator;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), following, sizeof(*following));
                        following->next = 0;
                    }
                    ++BSPreCulledObjects_IDtoCallbackMap_uiFree;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != BSPreCulledObjects_IDtoCallbackMap_pTerminator);
        }
    }
    unsigned expected = BSPreCulledObjects_CallbackMapsLock_uiLockCount;
    unsigned count = expected - 1;
    if (count == 0) {
        BSPreCulledObjects_CallbackMapsLock = count;
        _mm_mfence();
        _InterlockedCompareExchange(reinterpret_cast<long*>(&BSPreCulledObjects_CallbackMapsLock_uiLockCount), count, expected);
    } else {
        _InterlockedDecrement(reinterpret_cast<long*>(&BSPreCulledObjects_CallbackMapsLock_uiLockCount));
    }
}
}   // namespace ns_BSPreCulledObjects_RemoveVisibilityCallBackForID

// @f4 0x142809820  bsshader/BSPreCulledObjects.cpp:216
namespace ns_BSPreCulledObjects_RemoveVisibilityCallBackForObj {
class NiAVObject;
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destsz, const void* src, size_t count);

struct Entry {
    void* key;
    uint8_t unk8[0x10];
    Entry* next;
};

extern BSSpinLock BSPreCulledObjects_CallbackMapsLock;
extern uint32_t BSPreCulledObjects_ObjToCallbackMap_uiSize;
extern uint32_t BSPreCulledObjects_ObjToCallbackMap_uiFree;
extern Entry* BSPreCulledObjects_ObjToCallbackMap_pTerminator;
extern Entry* BSPreCulledObjects_ObjToCallbackMap_pTable;

extern void BSCRC32_GenerateCRC_uint64(uint32_t* out, void* key, uint32_t seed);

void BSPreCulledObjects_RemoveVisibilityCallBackForObj(NiAVObject* apObj) {
    BSPreCulledObjects_CallbackMapsLock.Lock();
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, apObj, 0);
    Entry* table = BSPreCulledObjects_ObjToCallbackMap_pTable;
    if (table) {
        Entry* e = &table[h & (BSPreCulledObjects_ObjToCallbackMap_uiSize - 1)];
        if (e->next) {
            Entry* sent = BSPreCulledObjects_ObjToCallbackMap_pTerminator;
            Entry* prev = 0;
            do {
                if (e->key == apObj) {
                    Entry* nxt = e->next;
                    if (nxt == sent) {
                        if (prev) {
                            prev->next = sent;
                        }
                        e->next = 0;
                    } else {
                        e->next = 0;
                        memcpy_s(e, 0x20, nxt, 0x20);
                        nxt->next = 0;
                    }
                    ++BSPreCulledObjects_ObjToCallbackMap_uiFree;
                    break;
                }
                prev = e;
                e = e->next;
            } while (e != sent);
        }
    }
    BSPreCulledObjects_CallbackMapsLock.Unlock();
}
}   // namespace ns_BSPreCulledObjects_RemoveVisibilityCallBackForObj

// @f4 0x142809910  bsshader/BSPreCulledObjects.cpp:266
namespace ns_BSPreCulledObjects_BeginFrame {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSPreCulledObjects_pPreCulledDynamicRainObjectsA;
extern void* BSPreCulledObjects_pPreCulledDynamicObjectsA;
extern void* BSPreCulledObjects_pPreCulledDynamicShadowObjectsA;
Object* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTObjectArenaScrapAllocBase_ctor(Object*);

namespace BSPreCulledObjects
{
// src: PC_PDB_2019 0x142809910
void BeginFrame()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object* result2 = (Object*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x40, 0, 0));
    if (result2 != 0)
    {
        BSTObjectArenaScrapAllocBase_ctor(result2);
        result2->m18 = 0;
        result2->m20 = 0;
        result2->m28 = 0;
        Object2* sub = (Object2*)&result2->m8;
        sub->m0 = 0;
        result2->m10 = sub;
        result2->m30 = 0;
        result2->m38 = 0;
        BSPreCulledObjects_pPreCulledDynamicObjectsA = result2;
    }
    else
    {
        BSPreCulledObjects_pPreCulledDynamicObjectsA = 0;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object* result5 = (Object*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x40, 0, 0));
    if (result5 != 0)
    {
        BSTObjectArenaScrapAllocBase_ctor(result5);
        result5->m18 = 0;
        result5->m10 = &result5->m8;
        result5->m20 = 0;
        result5->m28 = 0;
        Object3* sub2 = (Object3*)&result5->m8;
        sub2->m0 = 0;
        result5->m30 = 0;
        result5->m38 = 0;
        BSPreCulledObjects_pPreCulledDynamicShadowObjectsA = result5;
    }
    else
    {
        BSPreCulledObjects_pPreCulledDynamicShadowObjectsA = 0;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object* result8 = (Object*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x40, 0, 0));
    if (result8 != 0)
    {
        BSTObjectArenaScrapAllocBase_ctor(result8);
        result8->m18 = 0;
        result8->m10 = &result8->m8;
        result8->m20 = 0;
        result8->m28 = 0;
        Object4* sub3 = (Object4*)&result8->m8;
        sub3->m0 = 0;
        result8->m30 = 0;
        result8->m38 = 0;
        BSPreCulledObjects_pPreCulledDynamicRainObjectsA = result8;
        return;
    }
    BSPreCulledObjects_pPreCulledDynamicRainObjectsA = 0;
}
}
}   // namespace ns_BSPreCulledObjects_BeginFrame

// @f4 0x142809a90  bsshader/BSPreCulledObjects.cpp:274
namespace ns_BSPreCulledObjects_EndFrame {
void BSPreCulledObjects_ClearPreCulledData(int);

void BSPreCulledObjects_EndFrame()
{
    BSPreCulledObjects_ClearPreCulledData(0);
}
}   // namespace ns_BSPreCulledObjects_EndFrame

// @f4 0x142809aa0  bsshader/BSPreCulledObjects.cpp:298
namespace ns_BSPreCulledObjects_AddPreCulledID {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern uint8_t BSPreCulledObjects_bUsePreCulledObjects_uValue_str;
extern uint32_t* BSPreCulledObjects_PreCulledIDA;
extern uint32_t BSPreCulledObjects_PreCulledIDA_iAllocSize;
extern uint8_t BSPreCulledObjects_PreCulledIDA_iSize;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t capacity, uint32_t elemSize);

struct Functor {
    void* m_o0;
    void* m_o8;
};

void __fastcall BSPreCulledObjects_AddPreCulledID(uint32_t auiID) {
    if (BSPreCulledObjects_bUsePreCulledObjects_uValue_str != 0) {
        Functor functor;
        functor.m_o0 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.m_o8 = &BSPreCulledObjects_PreCulledIDA;
        uint32_t idx = BSTArrayBase_AddUninitialized(&BSPreCulledObjects_PreCulledIDA_iSize, &functor, BSPreCulledObjects_PreCulledIDA_iAllocSize, 4);
        if (idx != 0xFFFFFFFF) {
            uint32_t* pDst = BSPreCulledObjects_PreCulledIDA + idx;
            if (pDst) {
                *pDst = auiID;
            }
        }
    }
}
}   // namespace ns_BSPreCulledObjects_AddPreCulledID

// @f4 0x142809b10  bsshader/BSPreCulledObjects.cpp:281
namespace ns_BSPreCulledObjects_ClearPreCulledData {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint64_t BSPreCulledObjects_pPreCulledDynamicRainObjectsA;
extern uint64_t BSPreCulledObjects_pPreCulledDynamicObjectsA;
extern uint64_t BSPreCulledObjects_pPreCulledDynamicShadowObjectsA;
extern uint64_t BSPreCulledObjects_PreCulledIDA;
extern uint32_t BSPreCulledObjects_PreCulledIDA_iSize;
extern uint64_t BSPreCulledObjects_PreCulledShadowIDA;
extern uint32_t BSPreCulledObjects_PreCulledShadowIDA_iSize;
extern uint64_t BSPreCulledObjects_PreCulledRainIDA;
extern uint32_t BSPreCulledObjects_PreCulledRainIDA_iSize;
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTObjectArena_dtor_BSPreCulledObjects(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void BSPreCulledObjects_ClearPreCulledData(bool abFreeMemory)

{
  int64_t value1;

  if (BSPreCulledObjects_PreCulledIDA != 0) {
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(&BSPreCulledObjects_PreCulledIDA)));
    }
    BSPreCulledObjects_PreCulledIDA_iSize = 0;
  }
  value1 = BSPreCulledObjects_pPreCulledDynamicObjectsA;
  if (BSPreCulledObjects_pPreCulledDynamicObjectsA != 0) {
    BSTObjectArena_dtor_BSPreCulledObjects((uint64_t)(BSPreCulledObjects_pPreCulledDynamicObjectsA));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
  }
  BSPreCulledObjects_pPreCulledDynamicObjectsA = 0;
  if (BSPreCulledObjects_PreCulledShadowIDA != 0) {
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(&BSPreCulledObjects_PreCulledShadowIDA)));
    }
    BSPreCulledObjects_PreCulledShadowIDA_iSize = 0;
  }
  value1 = BSPreCulledObjects_pPreCulledDynamicShadowObjectsA;
  if (BSPreCulledObjects_pPreCulledDynamicShadowObjectsA != 0) {
    BSTObjectArena_dtor_BSPreCulledObjects((uint64_t)(BSPreCulledObjects_pPreCulledDynamicShadowObjectsA));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
  }
  BSPreCulledObjects_pPreCulledDynamicShadowObjectsA = 0;
  if (BSPreCulledObjects_PreCulledRainIDA != 0) {
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(&BSPreCulledObjects_PreCulledRainIDA)));
    }
    BSPreCulledObjects_PreCulledRainIDA_iSize = 0;
  }
  value1 = BSPreCulledObjects_pPreCulledDynamicRainObjectsA;
  if (BSPreCulledObjects_pPreCulledDynamicRainObjectsA != 0) {
    BSTObjectArena_dtor_BSPreCulledObjects((uint64_t)(BSPreCulledObjects_pPreCulledDynamicRainObjectsA));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
  }
  BSPreCulledObjects_pPreCulledDynamicRainObjectsA = 0;
  return;
}
}   // namespace ns_BSPreCulledObjects_ClearPreCulledData

// @f4 0x142809c80  bsshader/BSPreCulledObjects.cpp:309
namespace ns_BSPreCulledObjects_QPreCulledIDs {
extern char BSPreCulledObjects_PreCulledIDA;

class BGSProcedureRangeExecState
{
public:
    const void* BSPreCulledObjects_QPreCulledIDs() const;
};

const void* BGSProcedureRangeExecState::BSPreCulledObjects_QPreCulledIDs() const
{
    return &BSPreCulledObjects_PreCulledIDA;
}
}   // namespace ns_BSPreCulledObjects_QPreCulledIDs

// @f4 0x142809c90  bsshader/BSPreCulledObjects.cpp:316
namespace ns_BSPreCulledObjects_QPreCulledObjects {
// A global singleton pointer.
extern void* BSPreCulledObjects_pPreCulledDynamicObjectsA;

// Returns the singleton stored at BSPreCulledObjects_pPreCulledDynamicObjectsA.
void* BSPreCulledObjects_QPreCulledObjects()
{
    return BSPreCulledObjects_pPreCulledDynamicObjectsA;
}
}   // namespace ns_BSPreCulledObjects_QPreCulledObjects

// @f4 0x142809ca0  bsshader/BSPreCulledObjects.cpp:323
namespace ns_BSPreCulledObjects_QPreCulledShadowIDs {
extern char BSPreCulledObjects_PreCulledShadowIDA;

class BGSProcedureRangeExecState
{
public:
    const void* BSPreCulledObjects_QPreCulledShadowIDs() const;
};

const void* BGSProcedureRangeExecState::BSPreCulledObjects_QPreCulledShadowIDs() const
{
    return &BSPreCulledObjects_PreCulledShadowIDA;
}
}   // namespace ns_BSPreCulledObjects_QPreCulledShadowIDs

// @f4 0x142809cb0  bsshader/BSPreCulledObjects.cpp:330
namespace ns_BSPreCulledObjects_QPreCulledShadowObjects {
extern void* BSPreCulledObjects_pPreCulledDynamicShadowObjectsA;

void* BSPreCulledObjects_QPreCulledShadowObjects()
{
    return BSPreCulledObjects_pPreCulledDynamicShadowObjectsA;
}
}   // namespace ns_BSPreCulledObjects_QPreCulledShadowObjects

// @f4 0x142809cc0  bsshader/BSPreCulledObjects.cpp:337
namespace ns_BSPreCulledObjects_QPreCulledRainIDs {
extern char BSPreCulledObjects_PreCulledRainIDA;

class BGSProcedureRangeExecState
{
public:
    const void* BSPreCulledObjects_QPreCulledRainIDs() const;
};

const void* BGSProcedureRangeExecState::BSPreCulledObjects_QPreCulledRainIDs() const
{
    return &BSPreCulledObjects_PreCulledRainIDA;
}
}   // namespace ns_BSPreCulledObjects_QPreCulledRainIDs

// @f4 0x142809cd0  bsshader/BSPreCulledObjects.cpp:344
namespace ns_BSPreCulledObjects_QPreCulledRainObjects {
extern void* BSPreCulledObjects_pPreCulledDynamicRainObjectsA;

void* BSPreCulledObjects_QPreCulledRainObjects()
{
    return BSPreCulledObjects_pPreCulledDynamicRainObjectsA;
}
}   // namespace ns_BSPreCulledObjects_QPreCulledRainObjects

// @f4 0x142809ce0  bsshader/BSPreCulledObjects.cpp:87
namespace ns_BSPreCulledObjects_TrackVisibility_NiAVObject {
extern unsigned char BSPreCulledObjects_ObjToCallbackMap_uiSize[];
extern unsigned char BSPreCulledObjects_ObjToCallbackMap_pTerminator[];
extern unsigned char BSPreCulledObjects_ObjToCallbackMap_pTable[];
extern unsigned char BSPreCulledObjects_VisibleTrackedObjSet_at_8[];
extern unsigned char BSPreCulledObjects_VisibleTrackedObjSet_pTable[];
extern unsigned char BSPreCulledObjects_CallbackMapsLock[];
extern unsigned char BSPreCulledObjects_CallbackMapsLock_uiLockCount[];
void BSSpinLock_Lock(__int64, int);
void BSCRC32_GenerateCRC_uint64(__int64, __int64, int);
unsigned char BSTScatterTableKernel_SetAt_NiAVObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash_NiAVObject_BSTSetKeyValuePolicy(__int64);

void BSPreCulledObjects_TrackVisibility_NiAVObject(__int64 apObj)
{
    __int64 v1002;
    __int64 v1003;
    unsigned int v1004;
    __int64 v1018;
    unsigned int v1019;
    __int64 v1020;
    __int64 v1034;
    unsigned int v1035;
    __int64 v1036;
    int v_lh2;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned int v1043;
    __int64 v1044;
    unsigned int v1058;
    int v_lh3;
    __int64 v1059;
    __int64 v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;
    unsigned int v1064;
    unsigned char noOpPreviousValueFunctor;
    __int64 v1078;
    __int64 v1092;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1096;
    unsigned int v1097;
    unsigned char noOpPreviousValueFunctor2;
    unsigned int v1111;
    unsigned int v1112;
    char v_lh1;
    __int64 t31;
    int v_w_rax;
    __int64 t35;
    int t37;
    v1002 = (__int64)((__int64)(apObj));
    v1003 = (__int64)((__int64)BSPreCulledObjects_CallbackMapsLock);
    v1004 = (unsigned int)((unsigned int)0);
    BSSpinLock_Lock((__int64)(v1003), (int)((int)(v1004)));
    v1018 = (__int64)((__int64)&v_lh2);
    v1019 = (unsigned int)((unsigned int)0);
    v1020 = (__int64)(v1002);
    BSCRC32_GenerateCRC_uint64((__int64)(v1018), (__int64)(v1020), (int)((int)(v1019)));
    v1034 = (__int64)((__int64)(*(__int64*)BSPreCulledObjects_ObjToCallbackMap_pTable));
    if (v1034 != (__int64)0) {
        v1035 = (unsigned int)((int)(*(int*)BSPreCulledObjects_ObjToCallbackMap_uiSize));
        v1036 = (unsigned int)(v_lh2);
        v1037 = (unsigned int)(v1035 - (unsigned int)1);
        v1038 = (__int64)(v1037 & v1036);
        v1039 = (__int64)(v1038 << (unsigned char)5);
        v1040 = (__int64)(v1039 + v1034);
        if (v1040 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1040) + 24) != (__int64)0) {
                v1041 = (__int64)((__int64)(*(__int64*)BSPreCulledObjects_ObjToCallbackMap_pTerminator));
                LocalL:;
                if ((__int64)*(__int64*)((char*)(v1040)) != v1002) {
                    v1040 = (__int64)(*(__int64*)((char*)(v1040) + 24));
                    if (v1040 == (__int64)0) goto LCopy;
                    if (v1040 != v1041) goto LocalL;
                    goto LCopy;
                }
                v1042 = (__int64)((__int64)&v_lh3);
                v1043 = (unsigned int)((unsigned int)0);
                v1044 = (__int64)(v1002);
                BSCRC32_GenerateCRC_uint64((__int64)(v1042), (__int64)(v1044), (int)((int)(v1043)));
                v1058 = (unsigned int)(v_lh3);
                v1059 = (__int64)((__int64)(*(__int64*)BSPreCulledObjects_VisibleTrackedObjSet_pTable));
                v1060 = (__int64)((__int64)&v_lh1);
                v1061 = (__int64)((__int64)&apObj);
                v1062 = (__int64)((__int64)BSPreCulledObjects_VisibleTrackedObjSet_at_8);
                v1063 = (__int64)((__int64)&apObj);
                v1064 = (unsigned int)(v1058);
                noOpPreviousValueFunctor = (unsigned char)BSTScatterTableKernel_SetAt_NiAVObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor((__int64)(v1062), (__int64)(v1059), (int)((int)(v1064)), (__int64)(v1061), (__int64)(v1063), (__int64)(v1060));
                if (noOpPreviousValueFunctor == (unsigned char)0) {
                    do {
                        v1078 = (__int64)((__int64)BSPreCulledObjects_VisibleTrackedObjSet_at_8);
                        BSTScatterTableBase_Rehash_NiAVObject_BSTSetKeyValuePolicy((__int64)(v1078));
                        v1092 = (__int64)((__int64)(*(__int64*)BSPreCulledObjects_VisibleTrackedObjSet_pTable));
                        v1093 = (__int64)((__int64)&v_lh1);
                        v1094 = (__int64)((__int64)&apObj);
                        v1095 = (__int64)((__int64)&apObj);
                        v1096 = (__int64)((__int64)BSPreCulledObjects_VisibleTrackedObjSet_at_8);
                        v1097 = (unsigned int)(v1058);
                        noOpPreviousValueFunctor2 = (unsigned char)BSTScatterTableKernel_SetAt_NiAVObject_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor((__int64)(v1096), (__int64)(v1092), (int)((int)(v1097)), (__int64)(v1095), (__int64)(v1094), (__int64)(v1093));
                    } while (noOpPreviousValueFunctor2 == (unsigned char)0);
                }
            }
        }
    }
    LCopy:;
    v1111 = (unsigned int)((int)(*(int*)BSPreCulledObjects_CallbackMapsLock_uiLockCount));
    v1112 = (unsigned int)(v1111 + (unsigned int)(-1));
    if (v1112 == (unsigned int)0) {
        *(int*)BSPreCulledObjects_CallbackMapsLock = (int)(v1112);
        _mm_mfence();
        t31 = (__int64)((__int64)BSPreCulledObjects_CallbackMapsLock_uiLockCount);
        v_w_rax = (int)_InterlockedCompareExchange((long*)(t31), (long)((int)(v1112)), (long)((int)(v1111)));
        (int)((int)(v1111)); return;
    }
    t35 = (__int64)((__int64)BSPreCulledObjects_CallbackMapsLock_uiLockCount);
    t37 = (int)_InterlockedDecrement((long*)(t35));
    (int)((int)(v1111));
}
}   // namespace ns_BSPreCulledObjects_TrackVisibility_NiAVObject

// @f4 0x142809e30  bsshader/BSPreCulledObjects.cpp:143
namespace ns_BSPreCulledObjects_QEnabled {
extern uint8_t BSPreCulledObjects_bUsePreCulledObjects_uValue_str;
extern uint8_t BSPreCulledObjects_bWantEnabled;
extern uint8_t BSPreCulledObjects_bTempDisabled;

bool BSPreCulledObjects_QEnabled()
{
    if (BSPreCulledObjects_bWantEnabled != 0) {
        if (BSPreCulledObjects_bUsePreCulledObjects_uValue_str != 0) {
            if (BSPreCulledObjects_bTempDisabled == 0) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_BSPreCulledObjects_QEnabled

// @f4 0x142809e60  bsshader/BSPreCulledObjects.cpp:150
extern uint8_t BSPreCulledObjects_bWantEnabled;

uint32_t BSPreCulledObjects_QWantEnabled()
{
    return BSPreCulledObjects_bWantEnabled;
}

// @f4 0x142809e70  bsshader/BSPreCulledObjects.cpp:157
namespace ns_BSPreCulledObjects_SetWantEnabled {
extern bool BSPreCulledObjects_bWantEnabled;
extern bool BSPreCulledObjects_bUsePreCulledObjects_uValue_str;
extern bool BSPreCulledObjects_bTempDisabled;
void BSPreCulledObjects_TriggerAllVisibilityCallbacks();

void BSPreCulledObjects_SetWantEnabled(bool abWantEnable)
{
    BSPreCulledObjects_bWantEnabled = abWantEnable;
    if (!abWantEnable || !BSPreCulledObjects_bUsePreCulledObjects_uValue_str || BSPreCulledObjects_bTempDisabled)
    {
        BSPreCulledObjects_TriggerAllVisibilityCallbacks();
    }
}
}   // namespace ns_BSPreCulledObjects_SetWantEnabled

// @f4 0x142809ea0  bsshader/BSPreCulledObjects.cpp:166
namespace ns_BSPreCulledObjects_QTempDisabled {
extern uint8_t BSPreCulledObjects_bTempDisabled;

uint32_t BSPreCulledObjects_QTempDisabled()
{
    return BSPreCulledObjects_bTempDisabled;
}
}   // namespace ns_BSPreCulledObjects_QTempDisabled

// @f4 0x142809eb0  bsshader/BSPreCulledObjects.cpp:174
namespace ns_BSPreCulledObjects_SetTempDisabled {
extern uint8_t BSPreCulledObjects_bWantEnabled;
extern uint8_t BSPreCulledObjects_bTempDisabled;
extern uint8_t BSPreCulledObjects_bUsePreCulledObjects_uValue_str;

void BSPreCulledObjects_TriggerAllVisibilityCallbacks(void);

void BSPreCulledObjects_SetTempDisabled(bool abDisable, bool abTriggerCallbacks)
{
    bool wasEnabled = BSPreCulledObjects_bWantEnabled != 0;
    BSPreCulledObjects_bTempDisabled = abDisable;
    if (wasEnabled && BSPreCulledObjects_bUsePreCulledObjects_uValue_str != 0) {
        if (abDisable == 0) {
            return;
        }
    }
    if (abTriggerCallbacks != 0) {
        BSPreCulledObjects_TriggerAllVisibilityCallbacks();
    }
}
}   // namespace ns_BSPreCulledObjects_SetTempDisabled

// @f4 0x142809ee0  bsshader/BSPreCulledObjects.cpp:352
namespace ns_BSPreCulledObjects_AddToCullingGroup {
struct NiAVObject {
  char sceneState[0xb0];
  NiBound worldBound;
  char properties[0x48];
  union {
    unsigned __int64 flags;
    unsigned char flagBytes[8];
  };
  bool visible() const { return ((flags >> 40) & 1) == 0; }
};
class BSCullingGroup;
void BSPreCulledObjects_TrackVisibility_uint(unsigned);
void BSPreCulledObjects_CallVisibilityCallbacks();
extern NiAVObject *BSPreCulledObjects_Get3DForID(unsigned);
extern void BSCullingGroup_Add(BSCullingGroup *, NiAVObject *, const NiBound &,
                          unsigned);
extern unsigned char BSPreCulledObjects_MaxIDMapFileIndex;
extern BSSpinLock BSPreCulledObjects_IDMapLock;

struct CullEntry {
  NiAVObject *object;
  unsigned flags;
};
struct CullPage {
  CullEntry entries[512];
  CullPage *next;
  CullEntry *end() { return entries + 512; }
};
struct CullIterator {
  CullEntry *entry;
  CullPage *page;
  CullIterator(const CullIterator &it) : entry(it.entry), page(it.page) {}
  CullIterator(CullEntry *e, CullPage *p) : entry(e), page(p) {}
  void advance() {
    if (++entry >= page->end()) {
      page = page->next;
      if (page)
        entry = page->entries;
    }
  }
};
struct CullQueue {
  void *heap;
  CullPage *head, **link, *tail, *spare;
  CullEntry *back, *front;
  CullIterator end() const {
    CullEntry *e = back;
    if (tail && e >= tail->end() && tail->next)
      e = tail->next->entries;
    return CullIterator(e, 0);
  }
  CullIterator begin() const {
    return front == back ? end() : CullIterator(head ? front : 0, head);
  }
};
extern CullQueue *BSPreCulledObjects_pPreCulledDynamicObjectsA;
struct IDIterator {
  unsigned *ptr;
  IDIterator(unsigned *p) : ptr(p) {}
  unsigned &operator*() const { return *ptr; }
  IDIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const IDIterator &other) const { return ptr != other.ptr; }
};
struct IDRange {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  bool empty() const { return count.size == 0; }
  IDIterator begin() const {
    return empty() ? 0 : static_cast<unsigned *>(storage.data);
  }
  IDIterator end() const {
    unsigned *p = 0;
    if (!empty())
      p = static_cast<unsigned *>(storage.data) + count.size;
    return p;
  }
};
extern IDRange BSPreCulledObjects_PreCulledIDA;
namespace BSPreCulledObjects {
// src: PC_PDB_2019 0x142809ee0
void AddToCullingGroup(BSCullingGroup &arCullingGroup,
                       BSCullingGroup &arNonShadowCullingGroup) {
  BSPreCulledObjects_IDMapLock.Lock();
  const IDRange &ids = BSPreCulledObjects_PreCulledIDA;
  for (auto &&it = ids.begin(), &&end = ids.end(); it != end; ++it) {
    unsigned id = *it;
    unsigned group = id >> 24;
    if (!group || group == 0xfd) {
      NiAVObject *object = BSPreCulledObjects_Get3DForID(id);
      if (object && !(object->flagBytes[0] & 1)) {
        if (object->visible())
          BSCullingGroup_Add(&arCullingGroup, object, object->worldBound, 0);
        else
          BSCullingGroup_Add(&arNonShadowCullingGroup, object, object->worldBound,
                        0);
        BSPreCulledObjects_TrackVisibility_uint(id);
      }
    } else {
      for (unsigned i = 1; i <= BSPreCulledObjects_MaxIDMapFileIndex; ++i) {
        if (i != 0xfd) {
          id = (id & 0xffffff) | (i << 24);
          NiAVObject *object = BSPreCulledObjects_Get3DForID(id);
          if (object && !(object->flagBytes[0] & 1)) {
            if (object->visible())
              BSCullingGroup_Add(&arCullingGroup, object, object->worldBound, 0);
            else
              BSCullingGroup_Add(&arNonShadowCullingGroup, object,
                            object->worldBound, 0);
            BSPreCulledObjects_TrackVisibility_uint(id);
          }
        }
      }
    }
  }
  BSPreCulledObjects_IDMapLock.Unlock();
  CullQueue *queue = BSPreCulledObjects_pPreCulledDynamicObjectsA;
  if (queue) {
    CullIterator cursor = queue->begin(), stop = queue->end();
    for (; cursor.entry != stop.entry; cursor.advance()) {
      CullEntry &item = *cursor.entry;
      if (item.object->visible())
        BSCullingGroup_Add(&arCullingGroup, item.object, item.object->worldBound,
                      item.flags);
      else
        BSCullingGroup_Add(&arNonShadowCullingGroup, item.object,
                      item.object->worldBound, item.flags);
    }
  }
  BSPreCulledObjects_CallVisibilityCallbacks();
}
} // namespace BSPreCulledObjects
}   // namespace ns_BSPreCulledObjects_AddToCullingGroup

// @f4 0x14280a160  bsshader/BSPreCulledObjects.cpp:416
namespace ns_BSPreCulledObjects_AddToShadowCullingGroup {
struct NiAVObject {
  char sceneState[0xb0];
  NiBound worldBound;
  char properties[0x48];
  union {
    unsigned __int64 flags;
    unsigned char flagBytes[8];
  };
  bool visible() const { return ((flags >> 40) & 1) == 0; }
};
struct CullManager;
extern NiAVObject *BSPreCulledObjects_Get3DForID(unsigned);
extern void BSCullingGroup_Add(CullManager *, NiAVObject *, const NiBound &,
                          unsigned);
extern unsigned char BSPreCulledObjects_MaxIDMapFileIndex;
extern BSSpinLock BSPreCulledObjects_IDMapLock;
extern void BSSpinLock_Lock(BSSpinLock *, unsigned);

static void queueObject(CullManager *manager, unsigned id) {
  NiAVObject *object = BSPreCulledObjects_Get3DForID(id);
  if (object && !(object->flagBytes[0] & 1) && object->visible())
    BSCullingGroup_Add(manager, object, object->worldBound, 0);
}
struct CullEntry {
  NiAVObject *object;
  unsigned flags;
};
struct CullPage {
  CullEntry entries[512];
  CullPage *next;
  CullEntry *end() { return entries + 512; }
};
struct CullIterator {
  CullEntry *entry;
  CullPage *page;
  CullIterator(const CullIterator &it) : entry(it.entry), page(it.page) {}
  CullIterator(CullEntry *e, CullPage *p) : entry(e), page(p) {}
  void advance() {
    if (++entry >= page->end()) {
      page = page->next;
      if (page)
        entry = page->entries;
    }
  }
};
struct CullQueue {
  void *heap;
  CullPage *head, **link, *tail, *spare;
  CullEntry *back, *front;
  CullIterator end() const {
    CullEntry *e = back;
    if (tail && e >= tail->end() && tail->next)
      e = tail->next->entries;
    return CullIterator(e, 0);
  }
  CullIterator begin() const {
    return front == back ? end() : CullIterator(head ? front : 0, head);
  }
};
extern CullQueue *BSPreCulledObjects_pPreCulledDynamicShadowObjectsA;
struct IDIterator {
  unsigned *ptr;
  IDIterator(unsigned *p) : ptr(p) {}
  unsigned &operator*() const { return *ptr; }
  IDIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const IDIterator &other) const { return ptr != other.ptr; }
};
struct IDRange {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  bool empty() const { return count.size == 0; }
  IDIterator begin() const {
    return empty() ? 0 : static_cast<unsigned *>(storage.data);
  }
  IDIterator end() const {
    unsigned *p = 0;
    if (!empty())
      p = static_cast<unsigned *>(storage.data) + count.size;
    return p;
  }
};
extern IDRange BSPreCulledObjects_PreCulledShadowIDA;
void BSPreCulledObjects_AddToShadowCullingGroup(CullManager *arCullingGroup) {
  BSSpinLock_Lock(&BSPreCulledObjects_IDMapLock, 0);
  const IDRange &ids = BSPreCulledObjects_PreCulledShadowIDA;
  for (auto &&it = ids.begin(), &&end = ids.end(); it != end; ++it) {
    unsigned id = *it;
    unsigned group = id >> 24;
    if (!group || group == 0xfd) {
      queueObject(arCullingGroup, id);
    } else {
      for (unsigned i = 1; i <= BSPreCulledObjects_MaxIDMapFileIndex; ++i) {
        if (i != 0xfd) {
          id = (id & 0xffffff) | (i << 24);
          queueObject(arCullingGroup, id);
        }
      }
    }
  }
  long *count = (long*)&BSPreCulledObjects_IDMapLock.lockCount;
  long previous = *count;
  if (previous - 1 == 0) {
    BSPreCulledObjects_IDMapLock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, previous);
  } else
    _InterlockedDecrement(count);
  CullQueue *queue = BSPreCulledObjects_pPreCulledDynamicShadowObjectsA;
  if (queue) {
    CullIterator cursor = queue->begin(), stop = queue->end();
    for (; cursor.entry != stop.entry; cursor.advance()) {
      CullEntry &item = *cursor.entry;
      if (item.object->visible())
        BSCullingGroup_Add(arCullingGroup, item.object, item.object->worldBound,
                      item.flags);
    }
  }
}
}   // namespace ns_BSPreCulledObjects_AddToShadowCullingGroup

// @f4 0x14280a3c0  bsshader/BSPreCulledObjects.cpp:471
namespace ns_BSPreCulledObjects_AddToRainCullingGroup {
struct Target {
    char objectHeader[0xb0];
    char data[0x58];
    uint8_t flags;
};

// A BSTArray<uint32_t> of form identifiers.
struct HandleArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    struct iterator {
        uint32_t* current;

        iterator(uint32_t* current) : current(current) {}
        uint32_t& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }
    };

    iterator begin() const
    {
        return iterator(base.size == 0 ? 0 : static_cast<uint32_t*>(allocator.data));
    }
    iterator end() const
    {
        return iterator(base.size == 0 ? 0 : static_cast<uint32_t*>(allocator.data) + base.size);
    }
};

struct PendingEntry {
    Target* target;
    uint32_t value;
};

struct PendingBlock {
    PendingEntry entries[0x200];
    PendingBlock* next;
};

// A queue of entries kept in a chain of fixed-size blocks.
struct PendingQueue {
    void* allocator;
    PendingBlock* headBlock;
    void* reserved10;
    PendingBlock* firstBlock;
    void* reserved20;
    PendingEntry* tail;
    PendingEntry* head;

    struct iterator {
        PendingEntry* current;
        PendingBlock* block;

        iterator(PendingEntry* current, PendingBlock* block) : current(current), block(block) {}
        iterator& operator++()
        {
            ++current;
            if (current >= block->entries + 0x200) {
                block = block->next;
                if (block) {
                    current = block->entries;
                }
            }
            return *this;
        }
    };

    PendingEntry* Normalize(PendingEntry* entry)
    {
        if (firstBlock && entry >= firstBlock->entries + 0x200 && firstBlock->next) {
            entry = firstBlock->next->entries;
        }
        return entry;
    }

    iterator begin()
    {
        return head == tail ? iterator(Normalize(tail), 0) : iterator(headBlock ? head : 0, headBlock);
    }
    PendingEntry* end() { return Normalize(tail); }
};

extern PendingQueue* BSPreCulledObjects_pPreCulledDynamicRainObjectsA;
extern uint8_t BSPreCulledObjects_MaxIDMapFileIndex;
extern BSSpinLock BSPreCulledObjects_IDMapLock;
extern HandleArray BSPreCulledObjects_PreCulledRainIDA;

Target* BSPreCulledObjects_Get3DForID(uint32_t formID);
void BSCullingGroup_Add(void* owner, Target* target, void* data, uint32_t value);

// Adds every pre-culled object, and every object still pending, to the rain culling group.
void BSPreCulledObjects_AddToRainCullingGroup(void* arCullingGroup)
{
    BSPreCulledObjects_IDMapLock.Lock();
    HandleArray::iterator handle = BSPreCulledObjects_PreCulledRainIDA.begin();
    HandleArray::iterator handlesEnd = BSPreCulledObjects_PreCulledRainIDA.end();
    for (HandleArray::iterator& cursor = handle; cursor != handlesEnd; ++cursor) {
        uint32_t formID = *cursor;
        uint32_t fileIndex = formID >> 24;
        if (fileIndex == 0 || fileIndex == 0xfd) {
            Target* target = BSPreCulledObjects_Get3DForID(formID);
            if (target && !(target->flags & 1)) {
                BSCullingGroup_Add(arCullingGroup, target, target->data, 0);
            }
        } else {
            for (uint32_t index = 1; index <= BSPreCulledObjects_MaxIDMapFileIndex; ++index) {
                if (index != 0xfd) {
                    formID = (formID & 0xffffff) | (index << 24);
                    Target* target = BSPreCulledObjects_Get3DForID(formID);
                    if (target && !(target->flags & 1)) {
                        BSCullingGroup_Add(arCullingGroup, target, target->data, 0);
                    }
                }
            }
        }
    }

    BSPreCulledObjects_IDMapLock.Unlock();

    PendingQueue* queue = BSPreCulledObjects_pPreCulledDynamicRainObjectsA;
    if (queue) {
        PendingQueue::iterator it = queue->begin();
        PendingEntry* last = queue->end();
        for (; it.current != last; ++it) {
            BSCullingGroup_Add(arCullingGroup, it.current->target, it.current->target->data, it.current->value);
        }
    }
}
}   // namespace ns_BSPreCulledObjects_AddToRainCullingGroup

// @f4 0x14280a690  bsshader/BSPreCulledObjects.cpp:78
namespace ns_BSPreCulledObjects_TrackVisibility_uint {
extern unsigned char BSPreCulledObjects_IDtoCallbackMap_uiSize[];
extern unsigned char BSPreCulledObjects_IDtoCallbackMap_pTerminator[];
extern unsigned char BSPreCulledObjects_IDtoCallbackMap_pTable[];
extern unsigned char BSPreCulledObjects_VisibleTrackedIDSet_at_8[];
extern unsigned char BSPreCulledObjects_VisibleTrackedIDSet_pTable[];
extern unsigned char BSPreCulledObjects_CallbackMapsLock[];
extern unsigned char BSPreCulledObjects_CallbackMapsLock_uiLockCount[];
void BSSpinLock_Lock(__int64, int);
__int64 BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(__int64);
void BSCRC32_GenerateCRC_2(__int64, int, int);

void BSPreCulledObjects_TrackVisibility_uint(unsigned int auiID)
{
    unsigned int v1002;
    __int64 v1003;
    unsigned int v1004;
    __int64 v1018;
    unsigned int v1019;
    unsigned int v1020;
    __int64 v1034;
    unsigned int v1035;
    __int64 v1036;
    int v_lh2;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned int v1043;
    unsigned int v1044;
    unsigned int v1058;
    int v_lh3;
    __int64 v1059;
    __int64 v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;
    unsigned int v1064;
    __int64 noOpPreviousValueFunctor;
    __int64 v1078;
    __int64 v1092;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1096;
    unsigned int v1097;
    unsigned char noOpPreviousValueFunctor2;
    unsigned int v1111;
    unsigned int v1112;
    char v_lh1;
    __int64 t31;
    int v_w_rax;
    __int64 t35;
    int t37;
    v1002 = (unsigned int)((unsigned int)(auiID));
    v1003 = (__int64)((__int64)BSPreCulledObjects_CallbackMapsLock);
    v1004 = (unsigned int)((unsigned int)0);
    BSSpinLock_Lock((__int64)(v1003), (int)((int)(v1004)));
    v1018 = (__int64)((__int64)&v_lh2);
    v1019 = (unsigned int)((unsigned int)0);
    v1020 = (unsigned int)(v1002);
    BSCRC32_GenerateCRC_2((__int64)(v1018), (int)((int)(v1020)), (int)((int)(v1019)));
    v1034 = (__int64)((__int64)(*(__int64*)BSPreCulledObjects_IDtoCallbackMap_pTable));
    if (v1034 != (__int64)0) {
        v1035 = (unsigned int)((int)(*(int*)BSPreCulledObjects_IDtoCallbackMap_uiSize));
        v1036 = (unsigned int)(v_lh2);
        v1037 = (unsigned int)(v1035 - (unsigned int)1);
        v1038 = (__int64)(v1037 & v1036);
        v1039 = (__int64)(v1038 << (unsigned char)5);
        v1040 = (__int64)(v1039 + v1034);
        if (v1040 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1040) + 24) != (__int64)0) {
                v1041 = (__int64)((__int64)(*(__int64*)BSPreCulledObjects_IDtoCallbackMap_pTerminator));
                LocalL:;
                if ((int)*(int*)((char*)(v1040)) != (int)(v1002)) {
                    v1040 = (__int64)(*(__int64*)((char*)(v1040) + 24));
                    if (v1040 == (__int64)0) goto LCopy;
                    if (v1040 != v1041) goto LocalL;
                    goto LCopy;
                }
                v1042 = (__int64)((__int64)&v_lh3);
                v1043 = (unsigned int)((unsigned int)0);
                v1044 = (unsigned int)(v1002);
                BSCRC32_GenerateCRC_2((__int64)(v1042), (int)((int)(v1044)), (int)((int)(v1043)));
                v1058 = (unsigned int)(v_lh3);
                v1059 = (__int64)((__int64)(*(__int64*)BSPreCulledObjects_VisibleTrackedIDSet_pTable));
                v1060 = (__int64)((__int64)&v_lh1);
                v1061 = (__int64)((__int64)&auiID);
                v1062 = (__int64)((__int64)BSPreCulledObjects_VisibleTrackedIDSet_at_8);
                v1063 = (__int64)((__int64)&auiID);
                v1064 = (unsigned int)(v1058);
                noOpPreviousValueFunctor = (__int64)BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor((__int64)(v1062), (__int64)(v1059), (int)((int)(v1064)), (__int64)(v1061), (__int64)(v1063), (__int64)(v1060));
                if ((unsigned char)(noOpPreviousValueFunctor) == (unsigned char)0) {
                    do {
                        v1078 = (__int64)((__int64)BSPreCulledObjects_VisibleTrackedIDSet_at_8);
                        BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy((__int64)(v1078));
                        v1092 = (__int64)((__int64)(*(__int64*)BSPreCulledObjects_VisibleTrackedIDSet_pTable));
                        v1093 = (__int64)((__int64)&v_lh1);
                        v1094 = (__int64)((__int64)&auiID);
                        v1095 = (__int64)((__int64)&auiID);
                        v1096 = (__int64)((__int64)BSPreCulledObjects_VisibleTrackedIDSet_at_8);
                        v1097 = (unsigned int)(v1058);
                        noOpPreviousValueFunctor2 = (unsigned char)BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor((__int64)(v1096), (__int64)(v1092), (int)((int)(v1097)), (__int64)(v1095), (__int64)(v1094), (__int64)(v1093));
                    } while (noOpPreviousValueFunctor2 == (unsigned char)0);
                }
            }
        }
    }
    LCopy:;
    v1111 = (unsigned int)((int)(*(int*)BSPreCulledObjects_CallbackMapsLock_uiLockCount));
    v1112 = (unsigned int)(v1111 + (unsigned int)(-1));
    if (v1112 == (unsigned int)0) {
        *(int*)BSPreCulledObjects_CallbackMapsLock = (int)(v1112);
        _mm_mfence();
        t31 = (__int64)((__int64)BSPreCulledObjects_CallbackMapsLock_uiLockCount);
        v_w_rax = (int)_InterlockedCompareExchange((long*)(t31), (long)((int)(v1112)), (long)((int)(v1111)));
        (int)((int)(v1111)); return;
    }
    t35 = (__int64)((__int64)BSPreCulledObjects_CallbackMapsLock_uiLockCount);
    t37 = (int)_InterlockedDecrement((long*)(t35));
    (int)((int)(v1111));
}
}   // namespace ns_BSPreCulledObjects_TrackVisibility_uint

// @f4 0x14280a7e0  bsshader/BSPreCulledObjects.cpp:95
namespace ns_BSPreCulledObjects_CallVisibilityCallbacks {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t threadId);
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_6278f97b(void* self, void* out);
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_40a65060(void* self, void* out);
extern "C" void BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(void* self, void* other);
extern "C" void BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTSetKeyValuePolicy(void* self, void* other);

extern "C" BSSpinLock BSPreCulledObjects_CallbackMapsLock;
extern "C" volatile long BSPreCulledObjects_CallbackMapsLock_uiLockCount;
extern "C" uint8_t BSPreCulledObjects_IDtoCallbackMap_at_8;
extern "C" uint8_t BSPreCulledObjects_ObjToCallbackMap_at_8;
extern "C" uint8_t* BSPreCulledObjects_VisibleTrackedIDSet_pTable;
extern "C" uint32_t BSPreCulledObjects_VisibleTrackedIDSet_uiSize;
extern "C" uint32_t BSPreCulledObjects_VisibleTrackedIDSet_uiFree;
extern "C" uint32_t BSPreCulledObjects_VisibleTrackedIDSet_uiLastFree;
extern "C" uint8_t* BSPreCulledObjects_VisibleTrackedObjSet_pTable;
extern "C" uint32_t BSPreCulledObjects_VisibleTrackedObjSet_uiSize;
extern "C" uint32_t BSPreCulledObjects_VisibleTrackedObjSet_uiFree;
extern "C" uint32_t BSPreCulledObjects_VisibleTrackedObjSet_uiLastFree;

struct Entry {
    uint8_t unk00[8];
    void* ptr;
};

extern "C" void BSPreCulledObjects_CallVisibilityCallbacks()
{
    BSSpinLock_Lock(&BSPreCulledObjects_CallbackMapsLock, 0);

    uint8_t local30;
    uint8_t local38;
    BSTScatterTableBase_ForEachImpl_lambda_6278f97b(&BSPreCulledObjects_IDtoCallbackMap_at_8, &local30);
    BSTScatterTableBase_ForEachImpl_lambda_40a65060(&BSPreCulledObjects_ObjToCallbackMap_at_8, &local38);

    uint8_t* rbx = BSPreCulledObjects_VisibleTrackedIDSet_pTable;
    uint32_t edi;
    if (rbx != nullptr) {
        edi = BSPreCulledObjects_VisibleTrackedIDSet_uiSize;
        if (edi != 0) {
            do {
                --edi;
                Entry* e = reinterpret_cast<Entry*>(rbx);
                if (e->ptr != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(e, e);
                    e->ptr = nullptr;
                }
                rbx += 0x10;
            } while (edi != 0);
            edi = BSPreCulledObjects_VisibleTrackedIDSet_uiSize;
        }
    } else {
        edi = 0;
        BSPreCulledObjects_VisibleTrackedIDSet_uiSize = 0;
    }
    BSPreCulledObjects_VisibleTrackedIDSet_uiFree = edi;
    BSPreCulledObjects_VisibleTrackedIDSet_uiLastFree = edi;

    rbx = BSPreCulledObjects_VisibleTrackedObjSet_pTable;
    if (rbx != nullptr) {
        edi = BSPreCulledObjects_VisibleTrackedObjSet_uiSize;
        if (edi != 0) {
            do {
                --edi;
                Entry* e = reinterpret_cast<Entry*>(rbx);
                if (e->ptr != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTSetKeyValuePolicy(e, e);
                    e->ptr = nullptr;
                }
                rbx += 0x10;
            } while (edi != 0);
            edi = BSPreCulledObjects_VisibleTrackedObjSet_uiSize;
        }
    } else {
        edi = 0;
        BSPreCulledObjects_VisibleTrackedObjSet_uiSize = 0;
    }
    BSPreCulledObjects_VisibleTrackedObjSet_uiFree = edi;
    BSPreCulledObjects_VisibleTrackedObjSet_uiLastFree = edi;

    long eax = BSPreCulledObjects_CallbackMapsLock_uiLockCount;
    long ecx = eax - 1;
    if (ecx == 0) {
        BSPreCulledObjects_CallbackMapsLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&BSPreCulledObjects_CallbackMapsLock_uiLockCount, 0, eax);
    } else {
        _InterlockedDecrement(&BSPreCulledObjects_CallbackMapsLock_uiLockCount);
    }
}
}   // namespace ns_BSPreCulledObjects_CallVisibilityCallbacks

// @f4 0x14280a910  bsshader/BSPreCulledObjects.cpp:100
namespace ns_BSPreCulledObjects_lambda_6278f97b_operator_call {
// A node of the chained hash table: key, padding, next link.  src: reasoned name
struct Node {
    uint32_t key;    // +0
    uint32_t pad;    // +4
    Node*    next;   // +8
};

// Callback record invoked with the lookup result.  src: reasoned name
struct Handler {
    void (*fn)(void*, bool);
    void* ctx;
};

extern "C" Node*    BSPreCulledObjects_VisibleTrackedIDSet_pTable;
extern "C" uint32_t BSPreCulledObjects_VisibleTrackedIDSet_uiSize;
extern "C" Node*    BSPreCulledObjects_VisibleTrackedIDSet_pTerminator;

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, uint32_t seed);

// Looks the key up in the global hash table and reports the outcome to the
// handler's callback.  src: reasoned name
int BSPreCulledObjects_lambda_6278f97b_operator_call(void* unused, uint32_t auiID, Handler* h)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, auiID, 0);

    Node* found = NULL;
    Node* base = BSPreCulledObjects_VisibleTrackedIDSet_pTable;
    if (base) {
        Node* bucket = (Node*)((char*)base +
            ((uint64_t)hash & (uint64_t)(BSPreCulledObjects_VisibleTrackedIDSet_uiSize - 1)) * 16);
        if (bucket && bucket->next) {
            Node* end = BSPreCulledObjects_VisibleTrackedIDSet_pTerminator;
            Node* p = bucket;
            do {
                if (p->key == auiID) {
                    found = p;
                    break;
                }
                p = p->next;
            } while (p != NULL && p != end);
        }
    }

    h->fn(h->ctx, found != NULL);
    return BSContainer::Continue;
}
}   // namespace ns_BSPreCulledObjects_lambda_6278f97b_operator_call

// @f4 0x14280a9a0  bsshader/BSPreCulledObjects.cpp:103
namespace ns_BSPreCulledObjects_lambda_6278f97b_helper_func_cdecl {
struct Pair {
    void* first;
    void* second;
};
void* BSPreCulledObjects_lambda_6278f97b_operator_call(void* a, uint32_t id, Pair* pair);

// Calls BSPreCulledObjects_lambda_6278f97b_operator_call with a null first argument, the id and a copy of the pair.
void* BSPreCulledObjects_lambda_6278f97b_helper_func_cdecl(uint32_t auiID, const Pair* aCallback)
{
    Pair copy = *aCallback;
    return BSPreCulledObjects_lambda_6278f97b_operator_call(0, auiID, &copy);
}
}   // namespace ns_BSPreCulledObjects_lambda_6278f97b_helper_func_cdecl

// @f4 0x14280a9e0  bsshader/BSPreCulledObjects.cpp:106
namespace ns_BSPreCulledObjects_lambda_40a65060_operator_call {
// An entry of the engine's chained hash map.  src: reasoned name (the table's find code)
struct HashEntry {
    uint64_t key;
    HashEntry* next;
};

// The map's storage.  src: reasoned name (the table's find code)
extern HashEntry* BSPreCulledObjects_VisibleTrackedObjSet_pTable;    // bucket array
extern uint32_t BSPreCulledObjects_VisibleTrackedObjSet_uiSize;      // bucket count
extern HashEntry* BSPreCulledObjects_VisibleTrackedObjSet_pTerminator;    // end-of-chain marker

// src: reasoned name (the map's find code): a callable and its context.
struct Visitee {
    void (*invoke)(void* context, bool found);
    void* context;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

int32_t BSPreCulledObjects_lambda_40a65060_operator_call(uint64_t unused, uint64_t apObj, Visitee* visitee)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, apObj, 0);

    HashEntry* found = 0;
    if (BSPreCulledObjects_VisibleTrackedObjSet_pTable) {
        HashEntry* entry = (HashEntry*)((char*)BSPreCulledObjects_VisibleTrackedObjSet_pTable
            + ((uint64_t)(hash & (BSPreCulledObjects_VisibleTrackedObjSet_uiSize - 1)) << 4));
        if (entry && entry->next) {
            do {
                if (entry->key == apObj) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != BSPreCulledObjects_VisibleTrackedObjSet_pTerminator);
        }
    }

    visitee->invoke(visitee->context, found != 0);
    return BSContainer::Continue;
}
}   // namespace ns_BSPreCulledObjects_lambda_40a65060_operator_call

// @f4 0x14280aa70  bsshader/BSPreCulledObjects.cpp:109
namespace ns_BSPreCulledObjects_lambda_40a65060_helper_func_cdecl {
struct Pair {
    void* first;
    void* second;
};
void* BSPreCulledObjects_lambda_40a65060_operator_call(void* a, void* b, Pair* pair);

// Calls BSPreCulledObjects_lambda_40a65060_operator_call with a null first argument and a copy of the pair.
void* BSPreCulledObjects_lambda_40a65060_helper_func_cdecl(void* apObj, const Pair* aCallback)
{
    Pair copy = *aCallback;
    return BSPreCulledObjects_lambda_40a65060_operator_call(0, apObj, &copy);
}
}   // namespace ns_BSPreCulledObjects_lambda_40a65060_helper_func_cdecl

// @f4 0x14280ac10  bsshader/BSPreCulledObjects.cpp:123
namespace ns_BSPreCulledObjects_lambda_21e58582_operator_call {
extern "C" {
    typedef void (__fastcall *FUN_VTABLE_ENTRY)(void* self, uint8_t param);
}

int32_t BSPreCulledObjects_lambda_21e58582_operator_call(void* self, void* parameter0, void** aCallback)
{
    void** vtable_ptr = aCallback;
    FUN_VTABLE_ENTRY func = (FUN_VTABLE_ENTRY)(*vtable_ptr);

    void* param_r8_8 = *(void**)((uint8_t*)aCallback + 8);
    func(param_r8_8, 1);

    return BSContainer::Continue;
}
}   // namespace ns_BSPreCulledObjects_lambda_21e58582_operator_call

// @f4 0x14280ac30  bsshader/BSPreCulledObjects.cpp:126
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

typedef void (*Callback2V)(uint64_t, uint8_t);

// <lambda_21e585828bb4d80b34152a75e924ab47>::<helper_func_cdecl> in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): <lambda_21e585828bb4d80b34152a75e924ab47>::<helper_func_cdecl>)
uint64_t BSPreCulledObjects_lambda_21e58582_helper_func_cdecl(uint64_t parameter0,uint64_t *aCallback)
{
  uint64_t pair[2] = { aCallback[0], aCallback[1] };
  ((Callback2V)pair[0])(pair[1], (uint8_t)1);
  return 1;
}

// @f4 0x14280ac60  bsshader/BSPreCulledObjects.cpp:129
extern "C" {
    typedef void (__fastcall *FUN_VTABLE_ENTRY)(void* self, uint8_t param);
}

int32_t BSPreCulledObjects_lambda_f17fd087_operator_call(void* self, void* parameter0, void** aCallback)
{
    void** vtable_ptr = aCallback;
    FUN_VTABLE_ENTRY func = (FUN_VTABLE_ENTRY)(*vtable_ptr);

    void* param_r8_8 = *(void**)((uint8_t*)aCallback + 8);
    func(param_r8_8, 1);

    return 1;
}

// @f4 0x14280ac80  bsshader/BSPreCulledObjects.cpp:132
typedef void (*Callback2V)(uint64_t, uint8_t);

uint64_t BSPreCulledObjects_lambda_f17fd087_helper_func_cdecl(uint64_t parameter0,uint64_t *aCallback)
{
  uint64_t pair[2] = { aCallback[0], aCallback[1] };
  ((Callback2V)pair[0])(pair[1], (uint8_t)1);
  return 1;
}

// @f4 0x14280acd0  bsshader/BSPreCulledObjects.cpp:359
namespace ns_BSPreCulledObjects_lambda_2ba89ec2_operator_call {
struct NiBound
{
    uint32_t data; // +0x0
};

struct NiObject
{
    uint8_t pad0[0xb0]; // +0x0
    NiBound bound; // +0xb0
    uint8_t pad1[0x54]; // +0xb4
    uint64_t flags; // +0x108
};

struct Capture
{
    void* primary; // +0x0
    void* secondary; // +0x8
};

void* BSPreCulledObjects_Get3DForID(uint32_t id);
void BSCullingGroup_Add(void* group, void* object, const NiBound* bound, uint32_t zero);
void BSPreCulledObjects_TrackVisibility_uint(uint32_t id);

void BSPreCulledObjects_lambda_2ba89ec2_operator_call(Capture* capture, uint32_t auiID)
{
    NiObject* object = (NiObject*)BSPreCulledObjects_Get3DForID(auiID);
    if (object != 0 && (*(uint8_t*)((uint8_t*)object + 0x108) & 1) == 0)
    {
        uint64_t state = object->flags;
        if ((~(uint64_t)(state >> 0x28) & 1) != 0)
        {
            BSCullingGroup_Add(capture->primary, object, &object->bound, 0);
        }
        else
        {
            BSCullingGroup_Add(capture->secondary, object, &object->bound, 0);
        }
        BSPreCulledObjects_TrackVisibility_uint(auiID);
    }
}
}   // namespace ns_BSPreCulledObjects_lambda_2ba89ec2_operator_call

// @f4 0x14280ad50  bsshader/BSPreCulledObjects.cpp:424
namespace ns_BSPreCulledObjects_lambda_d6230e15_operator_call {
struct Entry {
    uint8_t unk000[0xb0];
    uint8_t data[0x58];
    union {
        uint64_t flags;
        struct {
            uint8_t disabled : 1;
        } bits;
    };
};

struct Manager;

Entry* BSPreCulledObjects_Get3DForID(uint32_t id);
void BSCullingGroup_Add(Manager* manager, Entry* entry, void* data, void* extra);

// Passes the entry for an id on to the manager unless one of its two disabling flags is set.
void BSPreCulledObjects_lambda_d6230e15_operator_call(Manager** manager, uint32_t auiID)
{
    Entry* entry = BSPreCulledObjects_Get3DForID(auiID);
    if (entry && !entry->bits.disabled) {
        bool visible = !((entry->flags >> 40) & 1);
        if (visible)
            BSCullingGroup_Add(*manager, entry, entry->data, nullptr);
    }}
}   // namespace ns_BSPreCulledObjects_lambda_d6230e15_operator_call

// @f4 0x14280adc0  bsshader/BSPreCulledObjects.cpp:478
namespace ns_BSPreCulledObjects_lambda_c01adde3_operator_call {
struct Item {
    char pad00[0xb0];
    char transform[0x58];  // B0
    uint8_t flags;         // 108
};
struct Object {
    void* scene;
};
Item* BSPreCulledObjects_Get3DForID(uint32_t id);
void BSCullingGroup_Add(void* scene, Item* item, void* transform, void* extra);

// Adds the item for id to the object's scene (BSCullingGroup_Add) unless its flag bit 0 is set.
void BSPreCulledObjects_lambda_c01adde3_operator_call(Object* object, uint32_t auiID)
{
    Item* item = BSPreCulledObjects_Get3DForID(auiID);
    if (item && !(item->flags & 1)) {
        BSCullingGroup_Add(object->scene, item, item->transform, 0);
    }
}
}   // namespace ns_BSPreCulledObjects_lambda_c01adde3_operator_call

// @f4 0x14280ae00  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTTuple_bool_AlwaysMatchFunctor {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value[2];
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTTuple_bool_AlwaysMatchFunctor

// @f4 0x14280aec0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchFunctor {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct NiAVObject {
    virtual ~NiAVObject();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr {
    NiAVObject* ptr;

    __forceinline ~NiPtr() {
        NiAVObject* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry {
    uint32_t key;
    NiPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x14280aec0
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, AlwaysMatch* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *arKey) {
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchFunctor

// @f4 0x14280afe0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTTuple_bool {
struct ScatterTableEntry
{
    uint64_t key;
    uint64_t value[2];
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTTuple_bool

// @f4 0x14280b0e0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_21e58582 {
struct CreationCallbackVisitor
{
};

struct ScatterValue
{
    void (__cdecl *First)(void*, bool);
    void* Second;
};

struct ScatterEntry
{
    unsigned int key;
    ScatterValue value;
    ScatterEntry* pNext;
};

struct ScatterTable
{
    uint8_t pad00[4];
    uint32_t uiSize;
    uint8_t pad08[0x18];
    ScatterEntry* pTable;
};

// src: PC_PDB_2019 0x14280b0e0
void BSTScatterTableBase_ForEachImpl_lambda_21e58582(const ScatterTable* table,
                   const CreationCallbackVisitor& aFunctor)
{
    (void)aFunctor;
    ScatterEntry* pTable = table->pTable;
    ScatterEntry* end = nullptr;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;
    if (pTable != nullptr)
    {
        current = table->pTable;
        scanEnd = pTable + table->uiSize;
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (table->pTable != nullptr)
        end = pTable + table->uiSize;
    else
        end = nullptr;
    while (current != end)
    {
        ScatterValue value = current->value;
        value.First(value.Second, true);
        do
        {
            ++current;
        } while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_21e58582

// @f4 0x14280b180  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_40a65060 {
struct ScatterEntry {
    void* key;
    void (*invoke)(void*, bool);
    void* context;
    uint64_t occupied;
};

struct ScatterTable {
    uint8_t pad00[4];
    uint32_t count;
    uint8_t pad08[0x18];
    ScatterEntry* entries;
};

struct HashEntry {
    uint64_t key;
    HashEntry* next;
};

extern HashEntry* BSPreCulledObjects_VisibleTrackedObjSet_pTable;
extern uint32_t BSPreCulledObjects_VisibleTrackedObjSet_uiSize;
extern HashEntry* BSPreCulledObjects_VisibleTrackedObjSet_pTerminator;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScanFunctor {};

void BSTScatterTableBase_ForEachImpl_lambda_40a65060(const ScatterTable* table, const ScanFunctor& aFunctor)
{
    ScatterEntry* cur = 0;
    ScatterEntry* limit = 0;
    if (table->entries) {
        const uint32_t count = table->count;
        cur = table->entries;
        limit = cur + count;
        while (true) {
            if (cur >= limit) {
                // reached the end
            } else if (cur->occupied != 0) {
                break;
            }
            if (cur >= limit)
                break;
            ++cur;
        }
    }
    ScatterEntry* end = table->entries ? table->entries + table->count : 0;

    while (cur != end) {
        const uint64_t key = (uint64_t)cur->key;
        void (*const invoke)(void*, bool) = cur->invoke;
        void* const context = cur->context;

        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);

        HashEntry* found = 0;
        if (BSPreCulledObjects_VisibleTrackedObjSet_pTable) {
            HashEntry* entry = (HashEntry*)((uint8_t*)BSPreCulledObjects_VisibleTrackedObjSet_pTable
                + ((uint64_t)(hash & (BSPreCulledObjects_VisibleTrackedObjSet_uiSize - 1)) << 4));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != BSPreCulledObjects_VisibleTrackedObjSet_pTerminator);
            }
        }
        invoke(context, found != 0);

        do {
            ++cur;
        } while (cur < limit && cur->occupied == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_40a65060

// @f4 0x14280b290  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6278f97b {
typedef struct {
    unsigned int key;
    unsigned int unk04;
    void* next;
} GlobalEntry;

typedef struct {
    unsigned int key;
    unsigned int unk04;
    void (*callback)(void* context, bool found);
    void* context;
    void* unk18;
} Listener;

typedef struct {
    unsigned int unk00;
    unsigned int count;
    unsigned char unk08[0x18];
    Listener* slots;
} Table;

extern unsigned int BSPreCulledObjects_VisibleTrackedIDSet_uiSize;
extern GlobalEntry* BSPreCulledObjects_VisibleTrackedIDSet_pTerminator;
extern GlobalEntry* BSPreCulledObjects_VisibleTrackedIDSet_pTable;

namespace BSCRC32 { void GenerateCRC(unsigned int& hash, unsigned int key, unsigned int seed); }

static inline GlobalEntry* Find(unsigned int key)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    GlobalEntry* found = 0;
    GlobalEntry* base = BSPreCulledObjects_VisibleTrackedIDSet_pTable;
    if (base) {
        unsigned int count = BSPreCulledObjects_VisibleTrackedIDSet_uiSize;
        GlobalEntry* entry = &base[hash & (count - 1)];
        if (entry && entry->next) {
            GlobalEntry* sentinel = BSPreCulledObjects_VisibleTrackedIDSet_pTerminator;
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = (GlobalEntry*)entry->next;
                if (!entry)
                    break;
            } while (entry != sentinel);
        }
    }
    return found;
}

// src: PC_PDB_2019 0x14280b290
void ForEachImpl(Table* table)
{
    Listener* slot = 0;
    Listener* scanEnd = 0;
    if (table->slots) {
        slot = table->slots;
        unsigned int count = table->count;
        scanEnd = slot + count;
        bool done = false;
        do {
            if (slot >= scanEnd) { done = true; break; }
            if (slot->unk18 != 0) { done = true; break; }
            ++slot;
        } while (!done);
    }

    Listener* end = table->slots ? (table->slots + table->count) : 0;

    if (slot == end)
        return;

    do {
        unsigned int key = slot->key;
        void (*callback)(void*, bool) = slot->callback;
        void* context = slot->context;

        callback(context, Find(key) != 0);

        do {
            ++slot;
        } while (slot < scanEnd && slot->unk18 == 0);
    } while (slot != end);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6278f97b

// @f4 0x14280b3a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f17fd087 {
struct LambdaF17fd0875af3c42c353a9ba7efa7c71b
{
};

struct ScatterValue
{
    void (__cdecl *First)(void*, bool);
    void* Second;
};

struct ScatterEntry
{
    void* key;
    ScatterValue value;
    ScatterEntry* pNext;
};

struct ScatterTable
{
    uint8_t pad00[4];
    uint32_t uiSize;
    uint8_t pad08[0x18];
    ScatterEntry* pTable;
};

// src: PC_PDB_2019 0x14280b3a0
void BSTScatterTableBase_ForEachImpl_lambda_f17fd087(const ScatterTable* table,
                   const LambdaF17fd0875af3c42c353a9ba7efa7c71b& aFunctor)
{
    (void)aFunctor;
    ScatterEntry* pTable = table->pTable;
    ScatterEntry* end = nullptr;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;
    if (pTable != nullptr)
    {
        current = table->pTable;
        scanEnd = pTable + table->uiSize;
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (table->pTable != nullptr)
        end = pTable + table->uiSize;
    else
        end = nullptr;
    while (current != end)
    {
        ScatterValue value = current->value;
        value.First(value.Second, true);
        do
        {
            ++current;
        } while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f17fd087

// @f4 0x14280b550  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_BSTTuple {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_KillTable_uint_BSTTuple(uint8_t* self, void (*aFunctor)(void*, void*), bool abFreeMemory) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                aFunctor(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (abFreeMemory) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BSTTuple

// @f4 0x14280b610  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiAVObject_BSTTuple {
// BSTScatterTableBase_KillTable_NiAVObject_BSTTuple: empties a scatter table with pointer keys and 16-byte values: every entry in use is handed (key and
// value) to the given function and marked free; when asked, the entry block goes back
// to the heap and the table is left without entries and capacity (a table without entries just loses its capacity);
// the free count and the free index then take the capacity. The table is a private stand-in of BSTScatterTable
// (CommonLibF4 BSTHashMap.h) with field names in own words; MemoryManager::Deallocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;   // the main heap
extern int32_t MemoryManager_Instance_uiinitFence;         // its initialization state
void MemoryManager_UpdateInitState(MemoryManager* heap, int32_t* state);   // initializes the heap

inline void FreeMemory(void* pointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(pointer, false);
}

class ScatterTable
{
public:
    struct Value
    {
        uint8_t unknown000[0x10];
    };

    struct Entry
    {
        void* key;
        Value value;
        Entry* next;
    };

    typedef void (*Visit)(void* const& key, const Value& value);

    void BSTScatterTableBase_KillTable_NiAVObject_BSTTuple(Visit visit, bool freeMemory);

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    uint8_t unknown010[0x10];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_KillTable_NiAVObject_BSTTuple(Visit aFunctor, bool abFreeMemory)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                aFunctor(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            FreeMemory(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiAVObject_BSTTuple

// @f4 0x14280ba10  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSPreCulledObjects {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}



template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler = pCurrent->value;
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<unsigned int, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage> >, 8>
    NodeMapTraits_t;
typedef BSTScatterTableKernel<NodeMapTraits_t> NodeMapKernel_t;

// src: PC_PDB_2019 0x14280ba10
template bool NodeMapKernel_t::SetAt<NiPointer<NiAVObject> >(
    NodeMapKernel_t::Entry* apTable, unsigned int auiHashValue, const NodeMapKernel_t::Key& aKey, const NodeMapKernel_t::Value& aValue,
    NiPointer<NiAVObject>& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BSPreCulledObjects

// @f4 0x14280bc00  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTTuple_bool_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTTuple_bool_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSTTuple_bool(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BSTTuple_bool_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTTuple_bool_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSTTuple_bool(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTTuple_bool_BSTScatterTableKernel

// @f4 0x14280bc90  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BSTTuple_bool_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_NiAVObject_BSTTuple(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_NiAVObject_BSTTuple_bool_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_NiAVObject_BSTTuple_bool_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiAVObject_BSTTuple_bool_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_NiAVObject_BSTTuple(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BSTTuple_bool_BSTScatterTableKernel

// @f4 0x14280bd20  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSPreCulledObjects {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSPreCulledObjects(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_NiPointer_NiAVObject(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSPreCulledObjects(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSPreCulledObjects(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_NiPointer_NiAVObject(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSPreCulledObjects

// @f4 0x14280bdd0  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_unsigned_int_NiPointer_NiAVObject_ctor {
void BSTScatterTableBase_ctor_NiPointer_NiAVObject(void* apThis);

void* BSTDefaultScatterTable_unsigned_int_NiPointer_NiAVObject_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_NiPointer_NiAVObject(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_unsigned_int_NiPointer_NiAVObject_ctor

// @f4 0x14280be30  bscore/bsthashmap.h:455
void BSTScatterTableBase_ctor_NiPointer_NiAVObject(void*);

void* BSTHashMap_unsigned_int_NiPointer_NiAVObject_BSTDefaultScatterTable_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_NiPointer_NiAVObject(ptr);
    return apArg1;
}

// @f4 0x14280be90  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_NiPointer_NiAVObject {
void BSTScatterTableBase_ctor_NiPointer_NiAVObject(void*);

void* BSTHashMapBase_ctor_NiPointer_NiAVObject(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_NiPointer_NiAVObject(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_NiPointer_NiAVObject

// @f4 0x14280bed0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSPreCulledObjects {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSPreCulledObjects(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSPreCulledObjects

// @f4 0x14280bf30  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_NiPointer_NiAVObject {
void BSTScatterTableBase_ctor_NiPointer_NiAVObject();

void *BSTScatterTable_ctor_NiPointer_NiAVObject(void *object) {
  BSTScatterTableBase_ctor_NiPointer_NiAVObject();
  return object;
}
}   // namespace ns_BSTScatterTable_ctor_NiPointer_NiAVObject

// @f4 0x14280bf90  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_NiPointer_NiAVObject {
extern char BSTScatterTableKernel_deadbeef_NiPointer_NiAVObject;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor_NiPointer_NiAVObject(Table* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < auiSize) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &BSTScatterTableKernel_deadbeef_NiPointer_NiAVObject;
    Entry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (auiSize != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_NiPointer_NiAVObject

// @f4 0x14280c2a0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSPreCulledObjects {
struct QueueElement
{
    uint64_t unk00;
    uint64_t unk08;
};

struct QueueBlock
{
    QueueElement elements[512];
    QueueBlock* next;
};

struct ScrapAllocator;

struct BlockQueue
{
    ScrapAllocator* allocator;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* freeBlocks;
    QueueElement* writePos;
    QueueElement* readPos;
    uint32_t count;

    void BSTObjectArenaScrapAlloc_Deallocate(QueueBlock* block);
    void BSTObjectArenaScrapAllocBase_dtor();
    void BSTObjectArena_dtor_BSPreCulledObjects();

    void ReleaseHeadBlock()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            writePos = 0;
            readPos = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readPos = next->elements;
        }
        BSTObjectArenaScrapAlloc_Deallocate(head);
        head = next;
    }

    void PopFront()
    {
        QueueElement* end = head->elements + 512;
        if (++readPos >= end)
            ReleaseHeadBlock();
    }
};

// Drops every queued element, then frees the used and the spare blocks.
void BlockQueue::BSTObjectArena_dtor_BSPreCulledObjects()
{
    while (count != 0) {
        PopFront();
        --count;
    }
    while (head)
        ReleaseHeadBlock();
    tail = 0;
    writePos = 0;
    readPos = 0;
    tailLink = &head;
    while (freeBlocks) {
        QueueBlock* next = freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(freeBlocks);
        freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor();
}
}   // namespace ns_BSTObjectArena_dtor_BSPreCulledObjects

// @f4 0x14280c3e0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSTTuple_bool {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_BSTTuple_bool(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_BSTTuple_bool(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor_BSTTuple_bool(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSTTuple_bool

// @f4 0x14280c4a0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NiAVObject_BSTTuple {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTTuple(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_NiAVObject_BSTTuple(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTTuple(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_NiAVObject_BSTTuple

// @f4 0x14280c710
namespace ns_BSTObjectArena_scalar_deleting_dtor_BSPreCulledObjects {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTObjectArena_dtor_BSPreCulledObjects(void*, int);

void* BSTObjectArena_scalar_deleting_dtor_BSPreCulledObjects(void* apArg1, int apArg2)
{
    BSTObjectArena_dtor_BSPreCulledObjects(apArg1, apArg2);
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
}   // namespace ns_BSTObjectArena_scalar_deleting_dtor_BSPreCulledObjects

// @f4 0x14280c770
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTTuple_bool {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_BSTTuple_bool(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apObject, 0);
    }
    return apObject;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTTuple_bool

// @f4 0x14280c7c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiAVObject_BSTTuple {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_NiAVObject_BSTTuple(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apObject, 0);
    }
    return apObject;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiAVObject_BSTTuple

// @f4 0x14280c820  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTTuple_bool {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSTTuple_bool(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTTuple_bool

// @f4 0x14280c870  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_NiAVObject_BSTTuple {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_NiAVObject_BSTTuple(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_NiAVObject_BSTTuple

// @f4 0x14280c8c0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_BSPreCulledObjects {
struct Page
{
    unsigned char data[0x2000];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x2000 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_Begin_BSPreCulledObjects(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_Begin_BSPreCulledObjects(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BSPreCulledObjects

// @f4 0x14280c9b0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSPreCulledObjects {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[16];
    };

    struct Page {
        Elem items[512];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void Clear(bool freePages);
};

void BSTObjectArena::Clear(bool abFreeMemory) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 512) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (abFreeMemory) {
                BSTObjectArenaScrapAlloc_Deallocate(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (abFreeMemory) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSPreCulledObjects

// @f4 0x14280cb00  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSPreCulledObjects {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class ScrapHeap;
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    ScrapHeap* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BSPreCulledObjects::ObjectRecord (16 bytes, read from the page size).  src: reasoned
struct BSPreCulledObjects_ObjectRecordItem {
    uint8_t bytes[0x10];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSPreCulledObjects_ObjectRecordItem, BSTObjectArenaScrapAlloc, 512>::ClearFront(bool abFreeMemory)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BSPreCulledObjects_ObjectRecordItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSPreCulledObjects

// @f4 0x14280cbd0  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSTTuple_bool(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x14280cc10  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiAVObject_BSTTuple {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiAVObject_BSTTuple(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiAVObject_BSTTuple

// @f4 0x14280cdc0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSTTuple_bool {
namespace BSCRC32 { void GenerateCRC(uint32_t& aCRC, uint32_t aData, uint32_t aSeed); }

struct Tuple
{
    void (*first)(void*, bool);
    void* second;
    Tuple& operator=(const Tuple& o)
    {
        if (&o != this)
        {
            first = o.first;
            second = o.second;
        }
        return *this;
    }
};

struct Entry
{
    uint32_t key;               // 0x00
    Tuple value;      // 0x08
    Entry* next;      // 0x18
};

struct Table
{
    uint32_t pad00;
    uint32_t capacity;          // 0x04
    char pad08[8];
    Entry* sentinel;  // 0x10
    char pad18[8];
    Entry* entries;   // 0x20

    Entry* Find(uint32_t key, uint32_t hash) const
    {
        Entry* result = 0;
        if (entries)
        {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019 0x14280cdc0
bool BSTScatterTableBase_GetAtImpl_BSTTuple_bool(const Table* table, const uint32_t& aKey, Tuple& aValue)
{
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, aKey, 0);
    Entry* entry = table->Find(aKey, hash);
    bool found = entry != 0;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSTTuple_bool

// @f4 0x14280ce60  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTTuple_bool {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};


// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSTTuple_bool(HashTable* table, HashEntry* apTable)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &apTable[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTTuple_bool

// @f4 0x14280ceb0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTTuple {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};


// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTTuple(HashTable* table, HashEntry* apTable)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &apTable[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTTuple

// @f4 0x14280cf00  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSTTuple_bool {
// BSTScatterTableKernel_GetOccupied_BSTTuple_bool: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BSTTuple_bool(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSTTuple_bool

// @f4 0x14280cf20  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_NiAVObject_bool {
// BSTScatterTableKernel_GetOccupied_NiAVObject_bool: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_NiAVObject_bool(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_NiAVObject_bool

// @f4 0x14280cf40  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSTTuple_bool_BSPreCulledObjects {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSTTuple_bool_BSPreCulledObjects(TargetStruct* self, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & auiHashValue);
    result <<= 5;
    result += apTable;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSTTuple_bool_BSPreCulledObjects

// @f4 0x14280cf60  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSTTuple_bool_BSPreCulledObjects_2 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSTTuple_bool_BSPreCulledObjects_2(TargetStruct* self, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & auiHashValue);
    result <<= 5;
    result += apTable;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSTTuple_bool_BSPreCulledObjects_2

// @f4 0x14280cf80  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_BSTTuple_BSPreCulledObjects {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_BSTTuple_BSPreCulledObjects(TargetStruct* self, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & auiHashValue);
    result <<= 5;
    result += apTable;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_BSTTuple_BSPreCulledObjects

// @f4 0x14280cfa0  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_BSTTuple_BSPreCulledObjects_2 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_BSTTuple_BSPreCulledObjects_2(TargetStruct* self, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & auiHashValue);
    result <<= 5;
    result += apTable;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_BSTTuple_BSPreCulledObjects_2

// @f4 0x14280cfc0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSTTuple_bool_BSTScatterTableHeapAllocator(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x14280cfd0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_NiAVObject_BSTTuple_bool(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x14280cfe0  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_BSTTuple_bool {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable_BSTTuple_bool(char* apThis, Entry20* apTable)
{
	if (!apTable)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apTable)
		apTable->pD = 0;
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSTTuple_bool

// @f4 0x14280d000  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_NiAVObject_bool {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable_NiAVObject_bool(char* apThis, Entry20* apTable)
{
	if (!apTable)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apTable)
		apTable->pD = 0;
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_NiAVObject_bool

// @f4 0x14280d020  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTTuple_bool {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTTuple_bool()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTTuple_bool

// @f4 0x14280d030  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTTuple {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTTuple()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTTuple

// @f4 0x14280d040  bscore/BSTObjectArena.h:68
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT_BSPreCulledObjects(Obj* self) { return (Obj*)(self + 0x2000); }

// @f4 0x14280d050  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_BSTTuple_bool {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_BSTTuple_bool(void*);

void BSTHashMapBase_QContainsKey_BSTTuple_bool(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_BSTTuple_bool(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BSTTuple_bool

// @f4 0x14280d060  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_NiAVObject_BSTTuple {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_NiAVObject_BSTTuple(void*);

void BSTHashMapBase_QContainsKey_NiAVObject_BSTTuple(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_NiAVObject_BSTTuple(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_NiAVObject_BSTTuple

// @f4 0x14280d070  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_BSTTuple_bool {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev



template <class T>
struct BSTScatterTableDefaultHashPolicy {};

struct BSTScatterTableEntry {
    uint32_t key;
    uint8_t pad04[0x14];
    BSTScatterTableEntry* next;
};


template <class Traits>
struct BSTScatterTableKernel {
    uint8_t pad00[0x4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;

    bool QContainsKey(BSTScatterTableEntry const* apTable, uint32_t auiHashValue, uint32_t const& aKey) const;
};

// src: PC_PDB_2019 0x14280d070
bool BSTScatterTableKernel<int>::QContainsKey(BSTScatterTableEntry const* apTable, uint32_t auiHashValue, uint32_t const& aKey) const
{
    BSTScatterTableEntry const* found = 0;
    if (apTable) {
        BSTScatterTableEntry const* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_BSTTuple_bool

// @f4 0x14280d0c0  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_NiAVObject_BSTTuple {
struct ScatterEntry {
    NiAVObject* m_key;
    void* m_value[2];
    ScatterEntry* m_pkNext;
};
struct ScatterKernel {
    uint32_t m_uiUnk0;
    uint32_t m_uiTableSize;
    uint64_t m_uiUnk8;
    ScatterEntry* m_pEnd;
};
bool BSTScatterTableKernel_QContainsKey_NiAVObject_BSTTuple(const ScatterKernel* aThis, const ScatterEntry* apTable, uint32_t auiHashValue, NiAVObject* const& aKey)
{
    const ScatterEntry* pFound = nullptr;
    if (apTable)
    {
        const ScatterEntry* pEntry = apTable + (auiHashValue & (aThis->m_uiTableSize - 1));
        if (pEntry && pEntry->m_pkNext)
        {
            do
            {
                if (pEntry->m_key == aKey) { pFound = pEntry; break; }
                pEntry = pEntry->m_pkNext;
            } while (pEntry && pEntry != aThis->m_pEnd);
        }
    }
    return pFound ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_NiAVObject_BSTTuple

// @f4 0x14280d110  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSTTuple_bool {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry
{
    uint32_t key;
    uint8_t pad04[0x14];
    ScatterEntry* next;
};

struct ScatterTableBase
{
    uint8_t pad00[0x4];
    uint32_t capacity;
    uint8_t pad08[0x8];
    ScatterEntry* sentinel;
    uint8_t pad18[0x8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint32_t& key) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry* result = 0;
        ScatterEntry* block = entries;
        if (block) {
            ScatterEntry* entry = block + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019 0x14280d110
bool BSTScatterTableBase_QContainsKeyImpl_BSTTuple_bool(const ScatterTableBase* table, const uint32_t& aKey)
{
    return table->find(aKey) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSTTuple_bool

// @f4 0x14280d190  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_NiAVObject_BSTTuple {
// src: PC_PDB_2019 0x14280d190
// BSShader/BSPreCulledObjects.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}


template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};


template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool QContainsKeyImpl(const key_type& kKey) const;

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

typedef BSTScatterTableTraits<NiAVObject*, BSTTuple<void (*)(void*, bool), void*>, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<NiAVObject*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject*, BSTTuple<void (*)(void*, bool), void*>,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    PreCulledTraits;

template <class Traits>
bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& aKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(aKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == aKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template bool BSTScatterTableBase<PreCulledTraits>::QContainsKeyImpl(const key_type& kKey) const;
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_NiAVObject_BSTTuple

// @f4 0x14280d2d0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSTTuple_bool {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSTTuple_bool
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    void* value2;
    Entry_BSTScatterTableBase_Rehash_BSTTuple_bool* next;
};

struct Table_BSTScatterTableBase_Rehash_BSTTuple_bool
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSTTuple_bool* entries;
};

void BSTScatterTableKernel_SetAt_BSTTuple_bool_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BSTTuple_bool* table, Entry_BSTScatterTableBase_Rehash_BSTTuple_bool* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSTTuple_bool* source);

void BSTScatterTableBase_Rehash_BSTTuple_bool(Table_BSTScatterTableBase_Rehash_BSTTuple_bool* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSTTuple_bool* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSTTuple_bool* entries = (Entry_BSTScatterTableBase_Rehash_BSTTuple_bool*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSTTuple_bool), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_BSTTuple_bool* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSTTuple_bool_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTTuple_bool

// @f4 0x14280d3e0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiAVObject_BSTTuple {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_NiAVObject_BSTTuple
{
    unsigned __int64 key;
    void* value;
    void* value2;
    Entry_BSTScatterTableBase_Rehash_NiAVObject_BSTTuple* next;
};

struct Table_BSTScatterTableBase_Rehash_NiAVObject_BSTTuple
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_NiAVObject_BSTTuple* entries;
};

void BSTScatterTableKernel_SetAt_NiAVObject_BSTTuple_bool_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_NiAVObject_BSTTuple* table, Entry_BSTScatterTableBase_Rehash_NiAVObject_BSTTuple* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_NiAVObject_BSTTuple* source);

void BSTScatterTableBase_Rehash_NiAVObject_BSTTuple(Table_BSTScatterTableBase_Rehash_NiAVObject_BSTTuple* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_NiAVObject_BSTTuple* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_NiAVObject_BSTTuple* entries = (Entry_BSTScatterTableBase_Rehash_NiAVObject_BSTTuple*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_NiAVObject_BSTTuple), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_NiAVObject_BSTTuple* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_NiAVObject_BSTTuple_bool_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiAVObject_BSTTuple

// @f4 0x14280d4f0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_uint_BSTTuple_bool {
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
bool BSTScatterTableKernel_ConditionalRemoveAt_BSTTuple_bool_AlwaysMatchFunctor(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_uint_BSTTuple_bool(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTTuple_bool_AlwaysMatchFunctor(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_uint_BSTTuple_bool

// @f4 0x14280d540  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_NiPointer_NiAVObject {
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
bool BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchFunctor(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_NiPointer_NiAVObject(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchFunctor(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_NiPointer_NiAVObject

// @f4 0x14280d590  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_NiAVObject_BSTTuple_bool {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTTuple_bool(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_NiAVObject_BSTTuple_bool(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTTuple_bool(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_NiAVObject_BSTTuple_bool

// @f4 0x14280d5e0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSTTuple_bool_BSTScatterTableDefaultKVStorage {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSTTuple_bool_AlwaysMatchFunctor(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSTTuple_bool_BSTScatterTableDefaultKVStorage(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTTuple_bool_AlwaysMatchFunctor(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSTTuple_bool_BSTScatterTableDefaultKVStorage

// @f4 0x14280d600  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_NiPointer_NiAVObject {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchFunctor(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_NiPointer_NiAVObject(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchFunctor(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_NiPointer_NiAVObject

// @f4 0x14280d620  bscore/BSTScatterTable.h:691
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTTuple_bool(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_NiAVObject_BSTTuple_bool(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTTuple_bool(self, a, b, c, scratch);
}

// @f4 0x14280d640  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSPreCulledObjects {
struct Page
{
    uint8_t data[8192];
    Page* next;
};

struct PageAllocator;
struct PagePool
{
    PageAllocator* allocator;
    Page* active;
    Page** tailLink;
    Page* tail;
    Page* spare;
    size_t readOffset;
    Page* readPage;
};

void BSTObjectArenaScrapAlloc_Deallocate(PagePool* pool, Page* page);

void BSTObjectArena_RemoveHeadPage_BSPreCulledObjects(PagePool* pool, bool abFreeMemory)
{
    Page*& active = pool->active;
    Page* page = active;
    Page* next = page->next;
    if (page == pool->tail)
    {
        pool->tailLink = &active;
        pool->readOffset = 0;
        pool->readPage = 0;
        pool->tail = 0;
    }
    else
    {
        pool->readPage = next;
    }

    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(pool, page);
        active = next;
    }
    else
    {
        page->next = pool->spare;
        Page* recycled = active;
        active = next;
        pool->spare = recycled;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSPreCulledObjects

// @f4 0x14280d6c0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_uint_BSTTuple_bool {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BSTTuple_bool_AlwaysMatchFunctor(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BSTTuple_bool(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTTuple_bool_AlwaysMatchFunctor(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_uint_BSTTuple_bool

// @f4 0x14280d710  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_NiPointer_NiAVObject {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchFunctor(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_NiPointer_NiAVObject(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchFunctor(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_NiPointer_NiAVObject

// @f4 0x14280d760  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_NiAVObject_BSTTuple_bool {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTTuple_bool(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_NiAVObject_bool(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTTuple_bool(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_NiAVObject_BSTTuple_bool

// @f4 0x14280d820  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTTuple_bool_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint32_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTTuple_bool_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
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
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTTuple_bool_BSTScatterTableHeapAllocator

// @f4 0x14280d9b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BSTTuple_bool_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_NiAVObject_BSTTuple_bool_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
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
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BSTTuple_bool_BSTScatterTableHeapAllocator

// @f4 0x14280db50  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTTuple_bool_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTTuple_bool_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSTTuple_bool(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BSTTuple_bool_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTTuple_bool_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSTTuple_bool(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTTuple_bool_BSTScatterTableHeapAllocator

// @f4 0x14280dbe0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BSTTuple_bool_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiAVObject_BSTTuple_bool_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_NiAVObject_BSTTuple(HashMap* map);

void BSTScatterTableBase_SetAtImpl_NiAVObject_BSTTuple_bool_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiAVObject_BSTTuple_bool_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_NiAVObject_BSTTuple(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BSTTuple_bool_BSTScatterTableHeapAllocator

// @f4 0x14280dd10  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_BSPreCulledObjects {
struct Page
{
    unsigned char data[0x2000];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x2000 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_begin_BSPreCulledObjects(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_begin_BSPreCulledObjects(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_BSPreCulledObjects

// @f4 0x142b4b2c0  bsshader/BSPreCulledObjects.cpp:58
namespace ns_init_BSPreCulledObjects_CallbackMapsLock {
extern int BSPreCulledObjects_CallbackMapsLock_uiLockCount;

void init_BSPreCulledObjects_CallbackMapsLock()
{
    BSPreCulledObjects_CallbackMapsLock_uiLockCount = 0;
}
}   // namespace ns_init_BSPreCulledObjects_CallbackMapsLock

// @f4 0x142b4b2d0  bsshader/BSPreCulledObjects.cpp:33
namespace ns_init_BSPreCulledObjects_IDMapLock {
extern int BSPreCulledObjects_IDMapLock_uiLockCount;

void init_BSPreCulledObjects_IDMapLock()
{
    BSPreCulledObjects_IDMapLock_uiLockCount = 0;
}
}   // namespace ns_init_BSPreCulledObjects_IDMapLock

// @f4 0x142b4b2e0  bsshader/BSPreCulledObjects.cpp:31
namespace ns_init_BSPreCulledObjects_IDto3Dmap {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

extern uint32_t BSPreCulledObjects_IDto3Dmap_uiSize;
extern uint32_t BSPreCulledObjects_IDto3Dmap_uiFree;
extern uint32_t BSPreCulledObjects_IDto3Dmap_uiLastFree;
extern void* BSPreCulledObjects_IDto3Dmap_pTable;

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Target;
extern Target atexit_BSPreCulledObjects_IDto3Dmap;
void atexit_atonexit(Target* target);

void init_BSPreCulledObjects_IDto3Dmap()
{
    uint32_t size = 1;
    uint32_t count = 0x1f;
    do {
        if (count-- == 0)
            break;
        size += size;
    } while (size < 0x4000);

    BSPreCulledObjects_IDto3Dmap_uiSize = size;
    BSPreCulledObjects_IDto3Dmap_uiFree = size;
    BSPreCulledObjects_IDto3Dmap_uiLastFree = size;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* buffer = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (uint64_t)size * sizeof(Object), 0, false);
    BSPreCulledObjects_IDto3Dmap_pTable = buffer;
    if (buffer != 0) {
        uint32_t remaining = BSPreCulledObjects_IDto3Dmap_uiSize;
        if (remaining != 0) {
            Object* entry = (Object*)buffer;
            do {
                entry->unk10 = 0;
                ++entry;
            } while (--remaining != 0);
        }
    }

    atexit_atonexit(&atexit_BSPreCulledObjects_IDto3Dmap);
}
}   // namespace ns_init_BSPreCulledObjects_IDto3Dmap

// @f4 0x142b4b390  bsshader/BSPreCulledObjects.cpp:54
namespace ns_init_BSPreCulledObjects_IDtoCallbackMap {
void atexit_atonexit(void (*)());
void atexit_BSPreCulledObjects_IDtoCallbackMap();

void init_BSPreCulledObjects_IDtoCallbackMap()
{
    atexit_atonexit(atexit_BSPreCulledObjects_IDtoCallbackMap);
}
}   // namespace ns_init_BSPreCulledObjects_IDtoCallbackMap

// @f4 0x142b4b3a0  bsshader/BSPreCulledObjects.cpp:56
namespace ns_init_BSPreCulledObjects_ObjToCallbackMap {
void atexit_atonexit(void (*)());
void atexit_BSPreCulledObjects_ObjToCallbackMap();

void init_BSPreCulledObjects_ObjToCallbackMap()
{
    atexit_atonexit(atexit_BSPreCulledObjects_ObjToCallbackMap);
}
}   // namespace ns_init_BSPreCulledObjects_ObjToCallbackMap

// @f4 0x142b4b3b0  bsshader/BSPreCulledObjects.cpp:38
namespace ns_init_BSPreCulledObjects_PreCulledIDA {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char BSPreCulledObjects_PreCulledIDA[];
extern unsigned char BSPreCulledObjects_PreCulledIDA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSPreCulledObjects_PreCulledIDA();

void init_BSPreCulledObjects_PreCulledIDA()
{
    BSTArrayHeapAllocator_ctor(BSPreCulledObjects_PreCulledIDA);
    BSTArrayBase_ctor(BSPreCulledObjects_PreCulledIDA_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = BSPreCulledObjects_PreCulledIDA;
        BSTArrayBase_InitialReserve(BSPreCulledObjects_PreCulledIDA_iSize, &tmp, 0x1000, 4);
    }
    atexit_atonexit(atexit_BSPreCulledObjects_PreCulledIDA);
}
}   // namespace ns_init_BSPreCulledObjects_PreCulledIDA

// @f4 0x142b4b410  bsshader/BSPreCulledObjects.cpp:48
namespace ns_init_BSPreCulledObjects_PreCulledRainIDA {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator); // BSTArrayHeapAllocator constructor
void BSTArrayBase_ctor(BSTArrayBase* base);               // BSTArrayBase constructor
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
void atexit_BSPreCulledObjects_PreCulledRainIDA();                                 // destroys the array at exit
int  atexit_atonexit(void (*function)());               // atexit

// src: modding community (BSTArray of 4-byte elements)
struct LocalBSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

extern BSTArrayHeapAllocator BSPreCulledObjects_PreCulledRainIDA; // the array's block
extern BSTArrayBase          BSPreCulledObjects_PreCulledRainIDA_iSize; // the array's size

// Start-up initialiser: constructs the global array with room for 4096 elements and registers its destructor.
int init_BSPreCulledObjects_PreCulledRainIDA()
{
    BSTArrayHeapAllocator_ctor(&BSPreCulledObjects_PreCulledRainIDA);
    BSTArrayBase_ctor(&BSPreCulledObjects_PreCulledRainIDA_iSize);
    BSTArrayBase_InitialReserve(&BSPreCulledObjects_PreCulledRainIDA_iSize, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&BSPreCulledObjects_PreCulledRainIDA), 0x1000, 4);
    return atexit_atonexit(atexit_BSPreCulledObjects_PreCulledRainIDA);
}
}   // namespace ns_init_BSPreCulledObjects_PreCulledRainIDA

// @f4 0x142b4b470  bsshader/BSPreCulledObjects.cpp:43
extern "C" char BSPreCulledObjects_PreCulledShadowIDA[];
extern "C" char BSPreCulledObjects_PreCulledShadowIDA_iSize[];
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" char BSTArrayBase_InitialReserve(void* self,
                               const BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>& functor,
                               uint32_t capacity, uint32_t itemSize);
extern "C" void atexit_BSPreCulledObjects_PreCulledShadowIDA();
extern "C" int atexit_atonexit(void (*fn)());

// Dynamic initialiser of the engine's shared 4-byte BSTArray: it constructs the
// heap allocator and the array base, reserves 0x1000 elements, and registers the
// array's destructor with the CRT.  src: reasoned name
void init_BSPreCulledObjects_PreCulledShadowIDA()
{
    BSTArrayHeapAllocator* allocator = (BSTArrayHeapAllocator*)BSPreCulledObjects_PreCulledShadowIDA;
    BSTArrayHeapAllocator_ctor(allocator);

    BSTArrayBase* array = (BSTArrayBase*)BSPreCulledObjects_PreCulledShadowIDA_iSize;
    BSTArrayBase_ctor(array);

    BSTArrayBase_InitialReserve(array, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(allocator),
                  0x1000, 4);

    atexit_atonexit(&atexit_BSPreCulledObjects_PreCulledShadowIDA);
}

// @f4 0x142b4b4d0  bsshader/BSPreCulledObjects.cpp:61
namespace ns_init_BSPreCulledObjects_VisibleTrackedIDSet {
void atexit_atonexit(void (*)());
void atexit_BSPreCulledObjects_VisibleTrackedIDSet();

void init_BSPreCulledObjects_VisibleTrackedIDSet()
{
    atexit_atonexit(atexit_BSPreCulledObjects_VisibleTrackedIDSet);
}
}   // namespace ns_init_BSPreCulledObjects_VisibleTrackedIDSet

// @f4 0x142b4b4e0  bsshader/BSPreCulledObjects.cpp:63
namespace ns_init_BSPreCulledObjects_VisibleTrackedObjSet {
void atexit_atonexit(void (*)());
void atexit_BSPreCulledObjects_VisibleTrackedObjSet();

void init_BSPreCulledObjects_VisibleTrackedObjSet()
{
    atexit_atonexit(atexit_BSPreCulledObjects_VisibleTrackedObjSet);
}
}   // namespace ns_init_BSPreCulledObjects_VisibleTrackedObjSet

// @f4 0x142b4b4f0  bsshader/BSPreCulledObjects.cpp:23
namespace ns_init_BSPreCulledObjects_bUsePreCulledObjects {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSPreCulledObjects_bUsePreCulledObjects;   // INISetting "bUsePreCulledObjects:Display"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSPreCulledObjects_bUsePreCulledObjects();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUsePreCulledObjects:Display": registers it with the INISettingCollection.
// src: STRING "bUsePreCulledObjects:Display" (the key of the setting at BSPreCulledObjects_bUsePreCulledObjects)
void InitINISetting_bUsePreCulledObjects_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSPreCulledObjects_bUsePreCulledObjects);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSPreCulledObjects_bUsePreCulledObjects);
}
}   // namespace ns_init_BSPreCulledObjects_bUsePreCulledObjects

// @f4 0x142c08df0
namespace ns_atexit_BSPreCulledObjects_IDto3Dmap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPreCulledObjects_IDto3Dmap_at_8;
void BSTScatterTableBase_dtor_NiPointer_NiAVObject(void *object);

void atexit_BSPreCulledObjects_IDto3Dmap() { BSTScatterTableBase_dtor_NiPointer_NiAVObject(&BSPreCulledObjects_IDto3Dmap_at_8); }
}   // namespace ns_atexit_BSPreCulledObjects_IDto3Dmap

// @f4 0x142c08e00
namespace ns_atexit_BSPreCulledObjects_IDtoCallbackMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPreCulledObjects_IDtoCallbackMap_at_8;
void BSTScatterTableBase_dtor_BSTTuple_bool(void *object);

void atexit_BSPreCulledObjects_IDtoCallbackMap() { BSTScatterTableBase_dtor_BSTTuple_bool(&BSPreCulledObjects_IDtoCallbackMap_at_8); }
}   // namespace ns_atexit_BSPreCulledObjects_IDtoCallbackMap

// @f4 0x142c08e10
namespace ns_atexit_BSPreCulledObjects_ObjToCallbackMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPreCulledObjects_ObjToCallbackMap_at_8;
void BSTScatterTableBase_dtor_NiAVObject_BSTTuple(void *object);

void atexit_BSPreCulledObjects_ObjToCallbackMap() { BSTScatterTableBase_dtor_NiAVObject_BSTTuple(&BSPreCulledObjects_ObjToCallbackMap_at_8); }
}   // namespace ns_atexit_BSPreCulledObjects_ObjToCallbackMap

// @f4 0x142c08e20
namespace ns_atexit_BSPreCulledObjects_PreCulledIDA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSPreCulledObjects_PreCulledIDA;
void BSTArray_unsigned_int_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSPreCulledObjects_PreCulledIDA()
{
    if (BSPreCulledObjects_PreCulledIDA.heap.data) {
        BSTArray_unsigned_int_BSTArrayHeapAllocator_DestructItems(&BSPreCulledObjects_PreCulledIDA, 0, BSPreCulledObjects_PreCulledIDA.base.size);
        BSPreCulledObjects_PreCulledIDA.heap.Deallocate();
        BSPreCulledObjects_PreCulledIDA.base.size = 0;
    }
    BSTArrayBase_dtor(&BSPreCulledObjects_PreCulledIDA.base);
    BSTArrayHeapAllocator_dtor(&BSPreCulledObjects_PreCulledIDA.heap);
}
}   // namespace ns_atexit_BSPreCulledObjects_PreCulledIDA

// @f4 0x142c08e80
namespace ns_atexit_BSPreCulledObjects_PreCulledRainIDA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSPreCulledObjects_PreCulledRainIDA;
void BSTArray_unsigned_int_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSPreCulledObjects_PreCulledRainIDA()
{
    if (BSPreCulledObjects_PreCulledRainIDA.heap.data) {
        BSTArray_unsigned_int_BSTArrayHeapAllocator_DestructItems(&BSPreCulledObjects_PreCulledRainIDA, 0, BSPreCulledObjects_PreCulledRainIDA.base.size);
        BSPreCulledObjects_PreCulledRainIDA.heap.Deallocate();
        BSPreCulledObjects_PreCulledRainIDA.base.size = 0;
    }
    BSTArrayBase_dtor(&BSPreCulledObjects_PreCulledRainIDA.base);
    BSTArrayHeapAllocator_dtor(&BSPreCulledObjects_PreCulledRainIDA.heap);
}
}   // namespace ns_atexit_BSPreCulledObjects_PreCulledRainIDA

// @f4 0x142c08ee0
namespace ns_atexit_BSPreCulledObjects_PreCulledShadowIDA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSPreCulledObjects_PreCulledShadowIDA;
void BSTArray_unsigned_int_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSPreCulledObjects_PreCulledShadowIDA()
{
    if (BSPreCulledObjects_PreCulledShadowIDA.heap.data) {
        BSTArray_unsigned_int_BSTArrayHeapAllocator_DestructItems(&BSPreCulledObjects_PreCulledShadowIDA, 0, BSPreCulledObjects_PreCulledShadowIDA.base.size);
        BSPreCulledObjects_PreCulledShadowIDA.heap.Deallocate();
        BSPreCulledObjects_PreCulledShadowIDA.base.size = 0;
    }
    BSTArrayBase_dtor(&BSPreCulledObjects_PreCulledShadowIDA.base);
    BSTArrayHeapAllocator_dtor(&BSPreCulledObjects_PreCulledShadowIDA.heap);
}
}   // namespace ns_atexit_BSPreCulledObjects_PreCulledShadowIDA

// @f4 0x142c08f40
namespace ns_atexit_BSPreCulledObjects_VisibleTrackedIDSet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPreCulledObjects_VisibleTrackedIDSet_at_8;
void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(void *object);

void atexit_BSPreCulledObjects_VisibleTrackedIDSet() { BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(&BSPreCulledObjects_VisibleTrackedIDSet_at_8); }
}   // namespace ns_atexit_BSPreCulledObjects_VisibleTrackedIDSet

// @f4 0x142c08f50
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPreCulledObjects_VisibleTrackedObjSet_at_8;
void BSTScatterTableBase_dtor_NiAVObject_BSTSetKeyValuePolicy(void *object);

void atexit_BSPreCulledObjects_VisibleTrackedObjSet() { BSTScatterTableBase_dtor_NiAVObject_BSTSetKeyValuePolicy(&BSPreCulledObjects_VisibleTrackedObjSet_at_8); }

// @f4 0x142c08f60
namespace ns_atexit_BSPreCulledObjects_bUsePreCulledObjects {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSPreCulledObjects_bUsePreCulledObjects;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUsePreCulledObjects:Display" (the key of the setting at BSPreCulledObjects_bUsePreCulledObjects)
void DestroyINISetting_bUsePreCulledObjects_Display()
{
	BSPreCulledObjects_bUsePreCulledObjects = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSPreCulledObjects_bUsePreCulledObjects));
	Setting_dtor(&BSPreCulledObjects_bUsePreCulledObjects);
}
}   // namespace ns_atexit_BSPreCulledObjects_bUsePreCulledObjects
