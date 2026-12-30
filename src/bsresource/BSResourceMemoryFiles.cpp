// Functions of bsresource/BSResourceMemoryFiles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <windows.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/OwnedObject.h"
#include "shared/BGSObjectInstance.h"
#include "enums/BSResource.h"

// @f4 0x141b8ced0  bsresource/BSResourceMemoryFiles.cpp:236
namespace ns_BSResource_MemoryFileLocation_ctor {
extern unsigned char BSResource_MemoryFileLocation_vftable[];
extern unsigned char BSTScatterTableKernel_deadbeef_MemoryFileBuffer[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
__int64 MemoryManager_Allocate(__int64, __int64, int, int);
void MemoryManager_UpdateInitState(__int64, __int64, int);
__int64 BSReadWriteLock_ctor(__int64);
void BSFixedString_ctor_char(__int64, __int64);

struct VolPointer
{
    void* volatile value; // +0x0
};

__int64 BSResource_MemoryFileLocation_ctor(__int64 self, __int64 apName)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    __int64 v1027;
    unsigned int v1028;
    __int64 v1029;
    unsigned int v1030;
    __int64 allocate;
    unsigned int v1044;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1052;
    __int64 v1061;
    __int64 v1062;
    __int64 v1079;
    v1004 = (__int64)((__int64)BSResource_MemoryFileLocation_vftable);
    v1005 = (__int64)((__int64)(apName));
    v1006 = (__int64)((__int64)(self));
    *(unsigned char*)((char*)((__int64)(self)) + 8) = (unsigned char)((unsigned char)0);
    v1007 = (unsigned int)((int)1);
    v1008 = (unsigned int)((int)31);
    *(__int64*)((char*)((__int64)(self))) = (__int64)(v1004);
    LocalL:;
    v1009 = (unsigned int)(v1008);
    v1008 = (unsigned int)(v1008 - (unsigned int)1);
    if (v1009 != (unsigned int)0) {
        v1007 = (unsigned int)(v1007 + v1007);
        if (v1007 < (unsigned int)16) goto LocalL;
    }
    v1010 = (__int64)((__int64)BSTScatterTableKernel_deadbeef_MemoryFileBuffer);
    *(int*)((char*)((__int64)(self)) + 28) = (int)(v1007);
    *(int*)((char*)((__int64)(self)) + 32) = (int)(v1007);
    *(__int64*)((char*)((__int64)(self)) + 40) = (__int64)(v1010);
    *(int*)((char*)((__int64)(self)) + 36) = (int)(v1007);
    if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
        v1011 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
        v1012 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
        MemoryManager_UpdateInitState((__int64)(v1012), (__int64)(v1011), (int)((int)(v1008)));
    }
    v1026 = (unsigned int)(v1007);
    v1027 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
    v1028 = (unsigned int)((unsigned int)0);
    v1029 = (__int64)(v1026 << (unsigned char)5);
    v1030 = (unsigned int)((unsigned int)0);
    allocate = (__int64)MemoryManager_Allocate((__int64)(v1027), (__int64)(v1029), (int)((int)(v1030)), (int)((int)(v1028)));
    *(__int64*)((char*)(v1006) + 56) = (__int64)(allocate);
    if (allocate != (__int64)0) {
        v1044 = (unsigned int)(*(int*)((char*)(v1006) + 28));
        if (v1044 != (unsigned int)0) {
            v1045 = (__int64)(allocate + (__int64)24);
            v1046 = (unsigned int)((unsigned int)0);
            do {
                *(__int64*)((char*)(v1045)) = (__int64)(v1046);
                v1045 = (__int64)(v1045 + (__int64)32);
                v1044 = (unsigned int)(v1044 - (unsigned int)1);
            } while (v1044 != (unsigned int)0);
        }
    }
    v1047 = (__int64)(v1006 + (__int64)64);
    v1052 = (__int64)BSReadWriteLock_ctor((__int64)(v1047));
    v1061 = (__int64)(v1006 + (__int64)72);
    v1062 = (__int64)(v1005);
    ((VolPointer*)v1052)->value;
    BSFixedString_ctor_char((__int64)(v1061), (__int64)(v1062));
    v1079 = (__int64)(v1006);
    return (__int64)(v1079);
}
}   // namespace ns_BSResource_MemoryFileLocation_ctor

// @f4 0x141b8cfb0  bsresource/BSResourceMemoryFiles.cpp:238
namespace ns_BSResource_MemoryFileLocation_dtor {
extern "C" void* BSResource_MemoryFileLocation_vftable;
extern "C" void* BSResource_Location_vftable;
extern "C" void* lambda_b53adc36_operator_call_data;
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTScatterTableBase_KillTable_MemoryFileBuffer(void* self, void* fn, bool flag);
extern "C" void BSTScatterTableKernel_NoOpFunctor_MemoryFileBuffer(void);

struct MemoryFileLocation {
    void* vtable;
    uint8_t bMounted;
    uint8_t unk09[0x0f];
    uint8_t unk18[0x30];
};

extern "C" void BSResource_MemoryFileLocation_dtor(MemoryFileLocation* self)
{
    self->vtable = &BSResource_MemoryFileLocation_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x48);
    BSTScatterTableBase_KillTable_MemoryFileBuffer(reinterpret_cast<uint8_t*>(self) + 0x18, &BSTScatterTableKernel_NoOpFunctor_MemoryFileBuffer, true);
    bool flag = self->bMounted != 0;
    self->vtable = &BSResource_Location_vftable;
    if (flag) {
        reinterpret_cast<void(*)(void*)>(lambda_b53adc36_operator_call_data)(self);
    }
}
}   // namespace ns_BSResource_MemoryFileLocation_dtor

// @f4 0x141b8d3f0  bsresource/BSResourceMemoryFiles.cpp:277
typedef uint64_t vfunc_t(...);

uint64_t BSResource_ID_ctor_char_BSResourceID(uint8_t *, char *);
uint32_t BSResource_MemoryFileLocation_CreateStream(uint8_t *, uint8_t *, uint8_t *);

uint32_t BSResource_MemoryFileLocation_DoCreateStream(uint8_t *self,char *apPath, uint8_t *arspResult, uint8_t **arpLocation,bool abWriteable,uint8_t *apTraverser)
{
    uint32_t EVar1;
    uint8_t *bSResourceID;
    uint8_t s18[16];

    if (abWriteable) {
        EVar1 = 8;
    }
    else {
        bSResourceID = (uint8_t *)BSResource_ID_ctor_char_BSResourceID(s18,apPath);
        EVar1 = BSResource_MemoryFileLocation_CreateStream(self,bSResourceID,arspResult);
        if (EVar1 == 0) {
            *arpLocation = self;
            if (apTraverser != (uint8_t *)0x0) {
                (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)apTraverser + 8)))(apTraverser,apPath,self);
            }
        }
    }
    return EVar1;
}

// @f4 0x141b8d480  bsresource/BSResourceMemoryFiles.cpp:303
namespace ns_BSResource_MemoryFileLocation_DoCreateAsyncStream {
template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileLocation;
class AsyncStream;
class Location;
class LocationTraverser;

// DoCreateAsyncStream is unsupported for this stream or location.
ErrorCode BSResource_MemoryFileLocation_DoCreateAsyncStream(MemoryFileLocation*, const char*, BSTSmartPointer<AsyncStream>&, Location*&, bool, LocationTraverser*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_MemoryFileLocation_DoCreateAsyncStream

// @f4 0x141b8d490  bsresource/BSResourceMemoryFiles.cpp:306
namespace ns_BSResource_MemoryFileLocation_DoTraversePrefix {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileLocation;
class LocationTraverser;

// DoTraversePrefix is unsupported for this stream or location.
ErrorCode BSResource_MemoryFileLocation_DoTraversePrefix(MemoryFileLocation*, const char*, LocationTraverser&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_MemoryFileLocation_DoTraversePrefix

// @f4 0x141b8d4a0  bsresource/BSResourceMemoryFiles.cpp:309
namespace ns_BSResource_MemoryFileLocation_DoGetInfo_LocationTraverser {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileLocation;
class Info;
class LocationTraverser;

// DoGetInfo is unsupported for this stream or location.
ErrorCode BSResource_MemoryFileLocation_DoGetInfo_LocationTraverser(MemoryFileLocation*, const char*, Info&, LocationTraverser*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_MemoryFileLocation_DoGetInfo_LocationTraverser

// @f4 0x141b8d4b0  bsresource/BSResourceMemoryFiles.cpp:311
namespace ns_BSResource_MemoryFileLocation_DoGetInfo_Location {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileLocation;
class Info;
class Location;

// DoGetInfo is unsupported for this stream or location.
ErrorCode BSResource_MemoryFileLocation_DoGetInfo_Location(MemoryFileLocation*, const char*, Info&, Location*&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_MemoryFileLocation_DoGetInfo_Location

// @f4 0x141b8d4c0  bsresource/BSResourceMemoryFiles.cpp:314
namespace ns_BSResource_MemoryFileLocation_DoDelete {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileLocation;

// DoDelete is unsupported for this stream or location.
ErrorCode BSResource_MemoryFileLocation_DoDelete(MemoryFileLocation*, const char*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_MemoryFileLocation_DoDelete

// @f4 0x141b8d4d0  bsresource/BSResourceMemoryFiles.cpp:317
int BSResource_MemoryFileLocation_DoGetName()
{
    return 0;
}

// @f4 0x141b8d4e0  bsresource/BSResourceMemoryFiles.cpp:45
namespace ns_BSResource_MkBuffer {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_ctor_2(uint64_t, uint64_t);

uint32_t * BSResource_MkBuffer(unsigned __int64 aiSize,uint64_t arName)

{
  uint32_t *destination1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination1 = (uint32_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(aiSize + 0x18),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint32_t *)0x0) {
    *destination1 = 0;
    *(int64_t *)(destination1 + 2) = aiSize;
    BSFixedString_ctor_2((uint64_t)(destination1 + 4),(uint64_t)(arName));
    return destination1;
  }
  return (uint32_t *)0x0;
}
}   // namespace ns_BSResource_MkBuffer

// @f4 0x141b8d570  bscore/BSTScatterTable.h:606
extern "C" {
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    void __fastcall BSFixedString_dtor(void* str);
    void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void __fastcall BSTScatterTableEntry_scalar_deleting_dtor_MemoryFileBuffer(void* entry, uint32_t flags);
}

struct ResID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;

    __forceinline bool operator==(const ResID& o) const {
        uint64_t a = (static_cast<uint64_t>(ext) << 32) | file;
        uint64_t b = (static_cast<uint64_t>(o.ext) << 32) | o.file;
        return (a == b) & (dir == o.dir);
    }
};

struct RefObj {
    volatile long refCount;
    uint8_t pad04[0x0c];
    void* str10;
};

struct SmartPtr {
    RefObj* ptr;

    __forceinline void operator=(const SmartPtr& o) {
        RefObj* np = o.ptr;
        RefObj* op = ptr;
        if (np != op) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    BSFixedString_dtor(&op->str10);
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, op, false);
                }
            }
        }
    }
};

struct RmEntry {
    ResID key;
    uint32_t pad0c;
    SmartPtr val;
    RmEntry* next;
};

struct OutFunctor {
    SmartPtr* outVal;
};

struct RmTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry* sentinel;

    // Removes a matching resource ID entry from the scatter table and extracts its smart-pointer value.
    // src: PC_PDB_2019 0x141b8d570
    bool ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const ResID& key, OutFunctor& out);
};

bool RmTable::ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const ResID& key, OutFunctor& out) {
    bool removed = false;
    if (entries) {
        RmEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ResID k = key;
            RmEntry* prev = 0;
            do {
                if (cur->key == k) {
                    *out.outVal = cur->val;
                    RmEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        BSTScatterTableEntry_scalar_deleting_dtor_MemoryFileBuffer(cur, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_MemoryFileBuffer(cur, 0);
                        memcpy_s(cur, sizeof(RmEntry), next, sizeof(RmEntry));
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

// @f4 0x141b8d700  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles {
// Looks up the object for the first three arguments.  src: reasoned name
extern "C" void* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2(void* a1, void* a2, void* a3);

// Applies the object's sub-record.  src: reasoned name
extern "C" void BSTSmartPointer_operator_assign_MemoryFileBuffer(void* a5, void* aSub);

// Applies the sub-record when the lookup succeeds.
// src: reasoned name
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles(void* self, void* apTable, void* auiHashValue, void* aKey, void* aValue)
{
    void* obj = BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2(self, apTable, auiHashValue);
    bool ok = obj != NULL;
    if (ok)
        BSTSmartPointer_operator_assign_MemoryFileBuffer(aValue, (char*)obj + 0x10);

    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles

// @f4 0x141b8d730  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_MemoryFileBuffer {

struct RefCounted;
struct SlotEntry;
struct SlotTable;
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);
void MemoryManager_UpdateInitState(uint64_t*, int*);
void BSFixedString_dtor(void*);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct RefCounted {
    long refCount;
    uint32_t unk04;
    uint64_t unk08;
    void* unk10;
};

struct SlotEntry {
    uint64_t unk00;
    uint64_t unk08;
    RefCounted* ref;
    int64_t unk18;
};

struct SlotTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    SlotEntry* entries;
};

int BSTScatterTableBase_KillTable_MemoryFileBuffer(SlotTable* self, void (*aFunctor)(SlotEntry*, void*), bool abFreeMemory)
{
    SlotEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk18 != 0)
            {
                aFunctor(entry, &entry->ref);
                RefCounted* ref = entry->ref;
                entry->unk18 = 0;
                if (ref != nullptr)
                {
                    if (_InterlockedDecrement(&ref->refCount) == 0)
                    {
                        BSFixedString_dtor(&ref->unk10);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)ref, 0);
                    }
                }
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            SlotEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_MemoryFileBuffer

// @f4 0x141b8d840  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void __fastcall BSFixedString_dtor(void*);
void __fastcall MemoryManager_UpdateInitState(char*, uint32_t*);
void __fastcall MemoryManager_Deallocate(void*, void*, bool);
}

struct MemBufObj {
    volatile long refCount;
    uint8_t pad04[0xc];
    const char* name;
};
struct SmartBufPtr {
    MemBufObj* ptr;
    __forceinline SmartBufPtr(const SmartBufPtr& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }
    __forceinline SmartBufPtr& operator=(const SmartBufPtr& o) {
        MemBufObj* np = o.ptr;
        MemBufObj* op = ptr;
        if (np != op) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    BSFixedString_dtor(&op->name);
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, op, false);
                }
            }
        }
        return *this;
    }
};
struct ID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
    __forceinline ID(const ID& o) : file(o.file), ext(o.ext), dir(o.dir) {}
};
typedef SmartBufPtr ScatterVal;
struct ScatterEntry {
    ID key;
    uint32_t pad0c;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const ID& k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall BSTScatterTableKernel_GetNewEntry_MemoryFileBuffer(void* table, ScatterEntry* entries);
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, const void* buf, uint32_t len, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x141b8d840
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ID& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const ID& aKey, const ScatterVal& aValue, void* arPreviousValueHandler) {
    (void)arPreviousValueHandler;
    bool result = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            new (slot) ScatterEntry(aKey, aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            uint64_t k01 = (static_cast<uint64_t>(aKey.ext) << 32) | aKey.file;
            uint32_t k2 = aKey.dir;
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if ((static_cast<uint8_t>(((static_cast<uint64_t>(cur->key.ext) << 32) | cur->key.file) == k01) & static_cast<uint8_t>(cur->key.dir == k2))) {
                    cur->val = aValue;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                result = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_MemoryFileBuffer(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, &slot->key, 12, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(aKey, aValue, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(aKey, aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles

// @f4 0x141b8daa0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void BSCRC32_GenerateCRC(void*, void*, int, int);
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_MemoryFileBuffer(void*);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles(Object* apArg1, void* aKey, void* aValue, void* arPreviousValue)
{
    int tmp;
    BSCRC32_GenerateCRC(&tmp, aKey, 0 + 0xc, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles(apArg1, apArg1->m20, tmp, aKey, aValue, arPreviousValue)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_MemoryFileBuffer(apArg1);
        } while ((BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles(apArg1, apArg1->m20, value, aKey, aValue, arPreviousValue)) == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles

// @f4 0x141b8db30  bscore/BSTScatterTable.h:1679
void BSTScatterTableBase_ctor_BSResource(void* apThis);

void* BSTDefaultScatterTable_ctor_BSResource(void* apThis)
{
	BSTScatterTableBase_ctor_BSResource(apThis);
	return apThis;
}

// @f4 0x141b8db50  bscore/bsthashmap.h:455
namespace ns_BSTHashMap_ctor_BSResource {
void BSTScatterTableBase_ctor_BSResource(void*);

void* BSTHashMap_ctor_BSResource(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSResource(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMap_ctor_BSResource

// @f4 0x141b8db70  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSResource {
void BSTScatterTableBase_ctor_BSResource(void*);

void* BSTHashMapBase_ctor_BSResource(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSResource(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSResource

// @f4 0x141b8db90  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_BSResource {
void BSTScatterTableBase_ctor_BSResource(void* apThis);

void* BSTScatterTable_ctor_BSResource(void* apThis)
{
	BSTScatterTableBase_ctor_BSResource(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_BSResource

// @f4 0x141b8dbb0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSResource {

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    uint32_t uiPad14;
    BSTScatterTableEntry* pNext;
};

extern uint32_t BSTScatterTableKernel_deadbeef_MemoryFileBuffer;
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apInitFence);
extern void* MemoryManager_Allocate(void* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline void* AllocateMemory(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, auiSize, 0, false);
}

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint8_t ucPad;

    Entry* Allocate(uint32_t auiSize)
    {
        return static_cast<Entry*>(AllocateMemory(static_cast<size_t>(auiSize) * sizeof(Entry)));
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::entry_type entry_type;

    static uint32_t NextPowerOfTwo(uint32_t auiSize)
    {
        if (auiSize)
        {
            uint32_t uiPower = 1;
            uint32_t uiShift = 31;
            while (uiPower < auiSize && uiShift--)
            {
                uiPower <<= 1;
            }
            return uiPower;
        }
        return 0;
    }

    BSTScatterTableKernel(uint32_t auiSize)
    {
        uint32_t uiCap = NextPowerOfTwo(auiSize);
        uiSize = uiCap;
        uiFreeCount = uiCap;
        uiFreeOffset = uiCap;
        pSentinel = reinterpret_cast<entry_type*>(&BSTScatterTableKernel_deadbeef_MemoryFileBuffer);
    }

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;

protected:
    BSTScatterTableBase(uint32_t auiSize);

    entry_type* pTable;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* p;
};

namespace BSResource
{
    struct ID
    {
        uint32_t uiValue;
    };
    class MemoryFileBuffer;
}

typedef BSTScatterTableTraits<
    BSResource::ID,
    BSTSmartPointer<BSResource::MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSResource::ID>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSTSmartPointer<BSResource::MemoryFileBuffer, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
    8>
    ObjectInstanceTableTraits;

// src: PC_PDB_2019 0x141049ae0
template <>
BSTScatterTableBase<ObjectInstanceTableTraits>::BSTScatterTableBase(unsigned int auiSize)
    : BSTScatterTableKernel<ObjectInstanceTableTraits>(auiSize),
      pTable(auiSize ? Allocate(uiSize) : 0)
{
    if (auiSize && pTable)
    {
        uint32_t uiCount = uiSize;
        entry_type* pEntry = pTable;
        while (uiCount--)
        {
            pEntry->pNext = 0;
            ++pEntry;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSResource

// @f4 0x141b8dda0  bsresource/BSResourceMemoryFiles.cpp:26
// src: reasoned name (builds a form-attribute entry bound to a name).

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& source) throw();

    uint8_t m_auData[0x08];
};

struct AttributeEntry
{
    int32_t m_iType;         // 0x00
    uint8_t m_auGap04[0x04];
    void* m_pOwner;          // 0x08
    BSFixedString m_kName;   // 0x10

    AttributeEntry(void* owner, const BSFixedString& name);
};

AttributeEntry::AttributeEntry(void* owner, const BSFixedString& name)
    : m_iType(0)
    , m_pOwner(owner)
    , m_kName(name)
{
}

// @f4 0x141b8ded0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_MemoryFileBuffer {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x10];
    void* ptr10;
};

struct RefCounted {
    volatile long refCount;
    uint8_t unk04[0xc];
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_MemoryFileBuffer(Cls* self)
{
    RefCounted* obj = static_cast<RefCounted*>(self->ptr10);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_MemoryFileBuffer

// @f4 0x141b8df30  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_MemoryFileBuffer {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x10];
    void* ptr10;
    void* ptr18;
};

struct RefCounted {
    volatile long refCount;
    uint8_t unk04[0xc];
};

extern "C" void BSTScatterTableEntry_dtor_MemoryFileBuffer(Cls* self)
{
    RefCounted* obj = static_cast<RefCounted*>(self->ptr10);
    self->ptr18 = nullptr;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_MemoryFileBuffer

// @f4 0x141b8dfb0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_BSResource {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTSmartPointer_dtor_BSResource(RefCounted** self)
{
    RefCounted* obj = *self;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
}
}   // namespace ns_BSTSmartPointer_dtor_BSResource

// @f4 0x141b8e020  bsresource/BSResourceMemoryFiles.cpp:63
namespace ns_BSResource_MemoryFileStream_dtor {
extern "C" void* BSResource_MemoryFileStream_vftable;
extern "C" void* BSResource_StreamBase_vftable;
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct MemoryFileStream {
    void* vtable;
    uint8_t unk08[8];
    void* unk10;
};

struct RefCounted {
    volatile long refCount;
    uint8_t unk04[0xc];
};

extern "C" void BSResource_MemoryFileStream_dtor(MemoryFileStream* self)
{
    RefCounted* rbx = static_cast<RefCounted*>(self->unk10);
    self->vtable = &BSResource_MemoryFileStream_vftable;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(rbx) + 0x10);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
            self->vtable = &BSResource_StreamBase_vftable;
            return;
        }
    }
    self->vtable = &BSResource_StreamBase_vftable;
}
}   // namespace ns_BSResource_MemoryFileStream_dtor

// @f4 0x141b8e0b0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_MemoryFileBuffer {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" RefCounted** BSTSmartPointer_operator_assign_MemoryFileBuffer(RefCounted** self, RefCounted** aRhs)
{
    RefCounted* incoming = *aRhs;
    RefCounted* current = *self;
    if (incoming != current) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *self = incoming;
        if (current != nullptr) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                BSFixedString_dtor(reinterpret_cast<uint8_t*>(current) + 0x10);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, current, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_MemoryFileBuffer

// @f4 0x141b8e150  bscore/BSTScatterTable.h:137
void BSTSmartPointer_operator_assign_MemoryFileBuffer(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_MemoryFileBuffer(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmartPointer_operator_assign_MemoryFileBuffer(*(void**)apArg1, apArg3);
    return true;
}

// @f4 0x141b8e170
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MemoryFileBuffer {
struct Object;
struct MemoryFileBuffer;

struct Object
{
    uint8_t pad0[0x10];
    MemoryFileBuffer* m10; // +0x10
    void* m18; // +0x18
};

struct MemoryFileBuffer
{
    int uiRefCount; // +0x0
    uint8_t pad4[0xc];
    unsigned char m10; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);

Object* BSTScatterTableEntry_scalar_deleting_dtor_MemoryFileBuffer(Object* apArg1, int apArg2)
{
    MemoryFileBuffer* value = apArg1->m10;
    apArg1->m18 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->uiRefCount) == 0)
        {
            BSFixedString_dtor(&value->m10, apArg2);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
    }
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MemoryFileBuffer

// @f4 0x141b8e220
namespace ns_BSResource_MemoryFileBuffer_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* BSResource_MemoryFileBuffer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x10);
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
}   // namespace ns_BSResource_MemoryFileBuffer_scalar_deleting_dtor

// @f4 0x141b8e280
namespace ns_BSResource_MemoryFileLocation_scalar_deleting_dtor {
extern "C" {

extern const void* const BSResource_MemoryFileLocation_vftable[];
extern const void* const BSResource_Location_vftable[];
extern void BSTScatterTableKernel_NoOpFunctor_MemoryFileBuffer_address();
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern void (*lambda_b53adc36_operator_call_data)(void* object);

void BSFixedString_dtor(void** field);
void BSTScatterTableBase_KillTable_MemoryFileBuffer(void* subobject, void (*callback)(), bool flag);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);

}

struct MemoryFileLocation
{
    const void* const* vtable;
    uint8_t bMounted;
    uint64_t unk10;
    void* unk18;
    uint64_t unk20;
    uint64_t BufferMap_pTerminator;
    uint64_t unk30;
    uint64_t BufferMap_pTable;
    uint64_t MapProtect;
    void* Name;
};

MemoryFileLocation* BSResource_MemoryFileLocation_scalar_deleting_dtor(MemoryFileLocation* object, uint32_t flags)
{
    object->vtable = BSResource_MemoryFileLocation_vftable;
    BSFixedString_dtor(&object->Name);
    BSTScatterTableBase_KillTable_MemoryFileBuffer(&object->unk18, BSTScatterTableKernel_NoOpFunctor_MemoryFileBuffer_address, true);
    object->vtable = BSResource_Location_vftable;
    if (object->bMounted)
        lambda_b53adc36_operator_call_data(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSResource_MemoryFileLocation_scalar_deleting_dtor

// @f4 0x141b8e320
namespace ns_BSResource_MemoryFileStream_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSResource {
    class MemoryFileStream;
}

void BSResource_MemoryFileStream_dtor(BSResource::MemoryFileStream* object);  // BSResource::MemoryFileStream's destructor

// src: RTTI (slot 0 of BSResource::MemoryFileStream's vtable, .?AVMemoryFileStream@BSResource@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::MemoryFileStream* object, unsigned int flags)
{
    BSResource_MemoryFileStream_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSResource_MemoryFileStream_scalar_deleting_dtor

// @f4 0x141b8e390  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_MemoryFileBuffer {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_MemoryFileBuffer(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_MemoryFileBuffer

// @f4 0x141b8e410  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_MemoryFileBuffer {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_MemoryFileBuffer(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_MemoryFileBuffer

// @f4 0x141b8e540  bsresource/BSResourceMemoryFiles.cpp:215
namespace ns_BSResource_MemoryFileStream_DoClose {
namespace BSResource {
    class MemoryFileStream;
}

// src: RTTI (slot 2 of BSResource::MemoryFileStream's vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSResource_MemoryFileStream_DoClose(BSResource::MemoryFileStream* object)
{
}
}   // namespace ns_BSResource_MemoryFileStream_DoClose

// @f4 0x141b8e550  bsresource/BSResourceMemoryFiles.cpp:94
namespace ns_BSResource_MemoryFileStream_DoCreateAsync {
template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileStream;
class AsyncStream;

// DoCreateAsync is unsupported for this stream or location.
ErrorCode BSResource_MemoryFileStream_DoCreateAsync(const MemoryFileStream*, BSTSmartPointer<AsyncStream>&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_MemoryFileStream_DoCreateAsync

// @f4 0x141b8e560  bsresource/BSResourceMemoryFiles.cpp:226
namespace ns_BSResource_MemoryFileStream_DoGetInfo {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileStream;
class Info;

// DoGetInfo is unsupported for this stream or location.
ErrorCode BSResource_MemoryFileStream_DoGetInfo(MemoryFileStream*, Info&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_MemoryFileStream_DoGetInfo

// @f4 0x141b8e570  bsresource/BSResourceMemoryFiles.cpp:218
namespace ns_BSResource_MemoryFileStream_DoGetName {
void BSFixedString_operator_assign(void* target, void* source);

struct MemoryFileBuffer {
    char unk00[0x10];
    char part[8];  // 10
};

struct MemoryFileStream {
    void* unk00;            // 00
    void* unk08;            // 08
    MemoryFileBuffer* inner; // 10
};

// src: reasoned; BSFixedString_operator_assign into the target from the inner +0x10 part; returns true (a visitor). Name unknown.
bool BSResource_MemoryFileStream_DoGetName(const MemoryFileStream* object, void* arResult)
{
    BSFixedString_operator_assign(arResult, object->inner->part);
    return true;
}
}   // namespace ns_BSResource_MemoryFileStream_DoGetName

// @f4 0x141b8e590  bsresource/BSResourceMemoryFiles.cpp:105
namespace ns_BSResource_MemoryFileStream_DoOpen {
namespace BSResource
{
// src: RTTI
class MemoryFileStream
{
public:
    int32_t DoOpen();

    uint8_t unk00[0x18];
    void*   data; // 0x18
};
}

// Virtual slot 1: detaches the data. Always succeeds (0).
int32_t BSResource::MemoryFileStream::DoOpen()
{
    data = NULL;
    return ::BSResource::EC_NONE;
}
}   // namespace ns_BSResource_MemoryFileStream_DoOpen

// @f4 0x141b8e5a0  bsresource/BSResourceMemoryFiles.cpp:115
namespace ns_BSResource_MemoryFileStream_DoRead {
struct Buffer
{
    uint8_t unknown000[0x8];
    size_t capacity;
    uint8_t unknown010[0x8];
    uint8_t unknown018[1];
};

struct MemoryFileStream
{
    uint8_t unknown000[0x10];
    Buffer* buffer;
    size_t position;
};

int BSResource_MemoryFileStream_DoRead(MemoryFileStream* object, void* apBuffer, size_t auiBytes, size_t* auiRead)
{
    size_t position = object->position;
    size_t end = position + auiBytes;
    Buffer* buffer = object->buffer;
    if (end > buffer->capacity)
        end = buffer->capacity;
    size_t copied = end - position;
    if (copied != 0)
        memcpy_s(apBuffer, copied, &buffer->unknown018[position], copied);
    object->position = end;
    *auiRead = copied;
    return BSResource::EC_NONE;
}
}   // namespace ns_BSResource_MemoryFileStream_DoRead

// @f4 0x141b8e610  bsresource/BSResourceMemoryFiles.cpp:139
namespace ns_BSResource_MemoryFileStream_DoReadAt {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct MemoryFileStream {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" int BSResource_MemoryFileStream_DoReadAt(MemoryFileStream* self, void* apBuffer, uint64_t auiBytes, uint64_t auiPos, uint64_t* auiRead)
{
    uint64_t total = auiBytes + auiPos;
    uint8_t* base = reinterpret_cast<uint8_t*>(self->unk10);
    void* destPtr = apBuffer;
    uint64_t limit = *reinterpret_cast<uint64_t*>(base + 8);
    if (total > limit) {
        total = limit;
    }
    uint64_t size = total - auiPos;
    if (size != 0) {
        auiPos += 0x18;
        memcpy_s(destPtr, size, base + auiPos, size);
    }
    *auiRead = size;
    return BSResource::EC_NONE;
}
}   // namespace ns_BSResource_MemoryFileStream_DoReadAt

// @f4 0x141b8e660  bsresource/BSResourceMemoryFiles.cpp:170
namespace ns_BSResource_MemoryFileStream_DoSeek {
// src: RTTI (BSResource::MemoryFileStream). Virtual slot 9 (seek): moves the position relative to the start (0),
// the current position (1) or the end (2) of the memory block, clamped to [0, size]; reports the new position and
// succeeds (0).

namespace BSResource {

struct MemoryBlock
{
    void* data;     // 00
    int64_t size;   // 08
};

// src: RTTI (BSResource::MemoryFileStream)
class MemoryFileStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual uint32_t DoSeek(int64_t offset, uint32_t origin, uint64_t* newPosition);   // slot 9

    char unk08[0x10 - 0x08];
    MemoryBlock* block;   // 10
    int64_t position;              // 18
};

uint32_t MemoryFileStream::DoSeek(int64_t aiOffset, uint32_t aeWhence, uint64_t* auiPos)
{
    int64_t target = position;
    int64_t size = block->size;
    switch (aeWhence) {
    case ::BSResource::SM_SET:
        target = aiOffset;
        break;
    case ::BSResource::SM_CUR:
        target += aiOffset;
        break;
    case ::BSResource::SM_END:
        target = size + aiOffset;
        break;
    }
    if (target < 0)
        target = 0;
    else if (target >= size)
        target = size;
    position = target;
    *auiPos = target;
    return ::BSResource::EC_NONE;
}

}   // BSResource
}   // namespace ns_BSResource_MemoryFileStream_DoSeek

// @f4 0x141b8e6b0  bsresource/BSResourceMemoryFiles.cpp:207
namespace ns_BSResource_MemoryFileStream_DoWrite {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileStream;

// DoWrite is unsupported for this stream or location.
ErrorCode BSResource_MemoryFileStream_DoWrite(const MemoryFileStream*, const void*, uint64_t, uint64_t&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_MemoryFileStream_DoWrite

// @f4 0x141b8e6c0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_MemoryFileBuffer {
struct Obj20 {
    uint8_t unk00[0x20];
    void* ptr20;
};

struct Outer08 {
    uint8_t unk00[8];
    Obj20 sub08;
};

extern void BSCRC32_GenerateCRC(uint32_t* out, void* a2, uint32_t c, uint32_t zero);
extern uint8_t* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2(Obj20* self, void* ptr20, uint32_t val, void* a2);
extern void BSTSmartPointer_operator_assign_MemoryFileBuffer(void* a3, void* sub);

bool lookup_and_copy_08(Outer08* self, void* aKey, void* aValue) {
    Obj20* sub = &self->sub08;
    uint32_t local;
    BSCRC32_GenerateCRC(&local, aKey, 0xc, 0);
    uint8_t* found = BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2(sub, sub->ptr20, local, aKey);
    bool ok = (found != nullptr);
    if (ok) {
        BSTSmartPointer_operator_assign_MemoryFileBuffer(aValue, found + 0x10);
    }
    return ok;
}
}   // namespace ns_BSTHashMapBase_GetAt_MemoryFileBuffer

// @f4 0x141b8e730  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2 {
// 12-byte key: a 64-bit id stored as two dwords, then a 32-bit part.
struct ID {
    uint32_t low;
    uint32_t high;
    uint32_t extra;

    uint64_t GetID() const { return (static_cast<uint64_t>(high) << 32) | low; }
    bool operator==(const ID& other) const { return (GetID() == other.GetID()) & (extra == other.extra); }
};

struct TripleEntry {
    ID key;        // 0x00
    uint32_t unk0C;       // 0x0C
    void* value;          // 0x10
    TripleEntry* next;    // 0x18
};

struct TripleTable {
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint32_t free;        // 0x08
    uint32_t unk0C;
    TripleEntry* sentinel; // 0x10
};

TripleEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2(TripleTable* table, TripleEntry* apTable, uint32_t aHashValue, const ID* aKey)
{
    TripleEntry* result = 0;
    if (apTable) {
        TripleEntry* entry = &apTable[aHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2

// @f4 0x141b8e7b0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_MemoryFileBuffer {
struct Obj20 {
    uint8_t unk00[0x20];
    void* ptr20;
};

extern void BSCRC32_GenerateCRC(uint32_t* out, void* a2, uint32_t c, uint32_t zero);
extern uint8_t* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2(Obj20* self, void* ptr20, uint32_t val, void* a2);
extern void BSTSmartPointer_operator_assign_MemoryFileBuffer(void* a3, void* sub);

bool lookup_and_copy(Obj20* self, void* aKey, void* aValue) {
    uint32_t local;
    BSCRC32_GenerateCRC(&local, aKey, 0xc, 0);
    uint8_t* found = BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2(self, self->ptr20, local, aKey);
    bool ok = (found != nullptr);
    if (ok) {
        BSTSmartPointer_operator_assign_MemoryFileBuffer(aValue, found + 0x10);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_MemoryFileBuffer

// @f4 0x141b8e820  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_MemoryFileBuffer {
// Scatter-table entry: 0x20 bytes, chain link at +0x18.
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    uint64_t unk10;
    ScatterEntry* next;
};

// Scatter-table header: capacity, free count and the last free slot searched.
struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry_MemoryFileBuffer(ScatterEntry* entries);
};

// Walks backwards from the last free slot to the next unused entry and takes it.
ScatterEntry* ScatterTable::BSTScatterTableKernel_GetNewEntry_MemoryFileBuffer(ScatterEntry* apTable)
{
    ScatterEntry* result = 0;
    if (free) {
        uint32_t mask = capacity - 1;
        do {
            lastFree = (lastFree - 1) & mask;
            ScatterEntry* entry = &apTable[lastFree];
            if (!entry->next)
                result = entry;
        } while (!result);
        --free;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_MemoryFileBuffer

// @f4 0x141b8e870  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles(TargetStruct* self, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & auiHashValue);
    result <<= 5;
    result += apTable;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles

// @f4 0x141b8e890  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2(TargetStruct* self, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & auiHashValue);
    result <<= 5;
    result += apTable;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2

// @f4 0x141b8e8b0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_MemoryFileBuffer(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x141b8e8c0  bscore/BSTScatterTable.h:701
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable_BSResource(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}

// @f4 0x141b8e8e0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_MemoryFileBuffer {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_MemoryFileBuffer()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_MemoryFileBuffer

// @f4 0x141b8e8f0  bsresource/BSResourceMemoryFiles.cpp:30
namespace ns_BSResource_MemoryFileBuffer_QData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* BSResource_MemoryFileBuffer_QData(UnkObject* self) {
    return &self->unk18;
}
}   // namespace ns_BSResource_MemoryFileBuffer_QData

// @f4 0x141b8e900  bscore/BSTScatterTable.h:1615
// Returns its argument unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_BSResource(void* object)
{
    return object;
}

// @f4 0x141b8e910  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_MemoryFileBuffer(void* value)
{
    return value;
}

// @f4 0x141b8e920  bsresource/BSResourceMemoryFiles.cpp:34
namespace ns_BSResource_MemoryFileBuffer_QName {
struct MemoryFileBuffer {
    uint64_t unk00;
    uint64_t iSize;
    uint8_t unk10;
    void* QName();
};

void* MemoryFileBuffer::QName() {
    return &unk10;
}
}   // namespace ns_BSResource_MemoryFileBuffer_QName

// @f4 0x141b8e930  bsresource/BSResourceMemoryFiles.cpp:32
namespace ns_BSResource_MemoryFileBuffer_QSize {
struct MemoryFileBuffer {
    uint64_t unk00;
    void* iSize;
    void* QSize();
};

void* MemoryFileBuffer::QSize() {
    return iSize;
}
}   // namespace ns_BSResource_MemoryFileBuffer_QSize

// @f4 0x141b8e940  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_MemoryFileBuffer {
extern char BSTScatterTableKernel_deadbeef_MemoryFileBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_MemoryFileBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_MemoryFileBuffer() const
{
    return &BSTScatterTableKernel_deadbeef_MemoryFileBuffer;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_MemoryFileBuffer

// @f4 0x141b8e950  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_MemoryFileBuffer {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSTScatterTableDefaultKVStorage_QValue_MemoryFileBuffer(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_MemoryFileBuffer

// @f4 0x141b8e960  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_MemoryFileBuffer {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSTScatterTableEntry_QValue_MemoryFileBuffer(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_BSTScatterTableEntry_QValue_MemoryFileBuffer

// @f4 0x141b8e970  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_MemoryFileBuffer {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_MemoryFileBuffer
{
    unsigned int key[3];
    unsigned int padkey[1];
    void* value[1];
    Entry_BSTScatterTableBase_Rehash_MemoryFileBuffer* next;
};

struct Table_BSTScatterTableBase_Rehash_MemoryFileBuffer
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_MemoryFileBuffer* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2(Table_BSTScatterTableBase_Rehash_MemoryFileBuffer* table, Entry_BSTScatterTableBase_Rehash_MemoryFileBuffer* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_MemoryFileBuffer* source);

void BSTScatterTableBase_Rehash_MemoryFileBuffer(Table_BSTScatterTableBase_Rehash_MemoryFileBuffer* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_MemoryFileBuffer* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_MemoryFileBuffer* entries = (Entry_BSTScatterTableBase_Rehash_MemoryFileBuffer*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_MemoryFileBuffer), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_MemoryFileBuffer* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, sizeof(e->key), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_MemoryFileBuffer

// @f4 0x141b8ea90  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BSResource_MemoryFileBuffer_Release {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct MemoryFileBuffer {
    volatile long refCount;
    uint8_t unk04[0xc];
    uint8_t unk10[0x10];
};

extern "C" void BSTSmartPointerIntrusiveRefCount_BSResource_MemoryFileBuffer_Release(MemoryFileBuffer* apPtr)
{
    if (apPtr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&apPtr->refCount) == 0) {
        BSFixedString_dtor(apPtr->unk10);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSResource_MemoryFileBuffer_Release

// @f4 0x141b8eae0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_MemoryFileBuffer {
namespace BSResource {

// src: PC_PDB_2019 (BSResource::ID)
class ID {
public:
    uint32_t m_uiFile;    // +0x00
    uint32_t m_uiExt;     // +0x04
    unsigned int uiDir;   // +0x08
};

}

// src: PC_PDB_2019 (BSTSmartPointer<...>)
class BSTSmartPointer {
public:
    void* pPtr;   // +0x00
};

// src: PC_PDB_2019 (BSTDefaultScatterTable)
class BSTDefaultScatterTable {
public:
    uint8_t m_pad000[0x20];
    void* m_pEntry;   // +0x20
};

// src: PC_PDB_2019 0x141b8eae0 (BSTHashMapBase<...>)
class BSTHashMapBase {
public:
    uint8_t m_pad000[8];
    BSTDefaultScatterTable m_table;   // +0x08

    bool RemoveAt(const BSResource::ID& arKey, BSTSmartPointer& arOut);
};

// BSCRC32::GenerateCRC(hash&, data, size, init).  src: traced callee 0x141b10740
extern "C" void BSCRC32_GenerateCRC(unsigned int& arHash, const void* apData,
                              unsigned int auiSize, unsigned int auiInit);

// BSTScatterTableKernel::ConditionalRemoveAt(entry, hash, key, functor).
// src: traced callee 0x141b8d570
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_MemoryFileBuffer(void* apTable, void* apEntry, unsigned int auiHash,
                              const void* apKey, void* apFunctor);

// src: PC_PDB_2019 (AlwaysMatchExtractValueFunctor)
struct AlwaysMatchExtractValueFunctor {
    BSTSmartPointer* pOut;   // +0x00

    AlwaysMatchExtractValueFunctor(BSTSmartPointer& arOut) : pOut(&arOut) {}
};

// Removes the entry for the id from the map and moves its value into arOut.
//
// The reference local to the scatter table is load-bearing: it makes cl form
// `lea rsi,[rcx+8]` once (the table at this+8) and address everything through
// rsi, instead of using `this` and adding 8 at the call.
bool BSTHashMapBase::RemoveAt(const BSResource::ID& aKey, BSTSmartPointer& arOut)
{
    BSTDefaultScatterTable& rTable = m_table;

    unsigned int uiHash;
    BSCRC32_GenerateCRC(uiHash, &aKey, 12, 0);

    AlwaysMatchExtractValueFunctor functor(arOut);
    return BSTScatterTableKernel_ConditionalRemoveAt_MemoryFileBuffer(&rTable, rTable.m_pEntry, uiHash, &aKey, &functor);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_MemoryFileBuffer

// @f4 0x141b8eb40  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_MemoryFileBuffer {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_MemoryFileBuffer(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_MemoryFileBuffer(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_MemoryFileBuffer(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_MemoryFileBuffer

// @f4 0x141b8eb70  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_MemoryFileBuffer {
struct ID
{
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct TripleEntry;

void BSCRC32_GenerateCRC(uint32_t& crc, const void* data, uint32_t size, uint32_t seed);

struct TripleScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    TripleEntry* sentinel;
    void* unk18;
    TripleEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt_MemoryFileBuffer(TripleEntry* table, uint32_t hash, const ID& key, void* const& value);
    bool BSTScatterTableBase_RemoveAtImpl_MemoryFileBuffer(const ID& key, void* value);
};

bool TripleScatterTable::BSTScatterTableBase_RemoveAtImpl_MemoryFileBuffer(const ID& aKey, void* value)
{
    uint32_t crc;
    BSCRC32_GenerateCRC(crc, &aKey, sizeof(ID), 0);
    void* item = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_MemoryFileBuffer(entries, crc, aKey, item);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_MemoryFileBuffer

// @f4 0x141b8ec10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2 {
struct ScatterEntry {
    uint8_t key[12];
    uint8_t val[12];
    ScatterEntry* next;
};

struct ScatterTable;

extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* data, uint32_t len, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    __forceinline ScatterEntry* GetNewEntry(ScatterEntry* entries) {
        ScatterEntry* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x141b8ec10
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, &entry->key, 12, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2

// @f4 0x141b8edb0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2 {
// Object layout as used here: a pointer at +0x20 is passed on to the helper.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, void* key, uint32_t size, void* extra);
extern void BSTScatterTableBase_Rehash_MemoryFileBuffer(Owner* owner);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// Retries the keyed lookup until it succeeds, resetting the owner between attempts.
bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2(Owner* owner, void* aKey, void* aValue) {
    uint32_t checksum;
    BSCRC32_GenerateCRC(&checksum, aKey, 12, 0);
    uint32_t value = checksum;
    uint8_t result;
    bool done = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles(owner, owner->field_20, value, aKey, aValue, &result);
    while (!done) {
        BSTScatterTableBase_Rehash_MemoryFileBuffer(owner);
        done = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles(owner, owner->field_20, value, aKey, aValue, &result);
    }
    return done;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSResource_ID_BSResourceMemoryFiles_2
