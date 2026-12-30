#include "f4_common.h"
#include <new>
#include "shared/TableType.h"

extern void Scaleform_RefCountImpl_AddRef(void* p);
extern void Scaleform_RefCountImpl_Release(void* p);

struct StatePtr {
    void* pObject;
    __forceinline StatePtr() {}
    __forceinline StatePtr(const StatePtr& o) {
        if (o.pObject) { Scaleform_RefCountImpl_AddRef(o.pObject); }
        pObject = o.pObject;
    }
    __forceinline StatePtr& operator=(const StatePtr& o) {
        if (o.pObject) { Scaleform_RefCountImpl_AddRef(o.pObject); }
        if (pObject) { Scaleform_RefCountImpl_Release(pObject); }
        pObject = o.pObject;
        return *this;
    }
};

struct LocalEntry {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    StatePtr Value;

    __forceinline LocalEntry(const LocalEntry& e)
        : NextInChain(e.NextInChain), CachedHash(e.CachedHash), Value(e.Value) {}
    __forceinline LocalEntry(const StatePtr& v, intptr_t next)
        : NextInChain(next), Value(v) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void SetCachedHash(uintptr_t h) { CachedHash = h; }
};


struct HashSetBase {
    TableType* pTable;

    __forceinline LocalEntry& E(uintptr_t index) {
        return *(((LocalEntry*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, const StatePtr& key, uintptr_t hashValue);
};

extern void Scaleform_HashSetBase_setRawCapacity_StateBagImpl(HashSetBase* self, void* pmemAddr, uintptr_t newSize);

// src: PC_PDB_2019 0x1420f5df0
void HashSetBase::add(void* pmemAddr, const StatePtr& key, uintptr_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_StateBagImpl(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_StateBagImpl(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    LocalEntry* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) LocalEntry(key, -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        LocalEntry* blankEntry = &E((uintptr_t)blankIndex);
        if (naturalEntry->CachedHash == (uintptr_t)index) {
            new (blankEntry) LocalEntry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)naturalEntry->CachedHash;
            for (;;) {
                LocalEntry* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) LocalEntry(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
    naturalEntry->SetCachedHash(hashValue);
}
