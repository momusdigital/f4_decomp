#include "f4_common.h"

// MemoryManager singleton and its init-state flags.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* memoryManager, int32_t* flags);
void* MemoryManager_Allocate(void* memoryManager, uint64_t size, uint32_t alignment, bool flag);
void CombatInventoryItem_ctor(void* dest, const void* src);

// The engine's allocation path behind the item's operator new.
inline void* operator new(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}
inline void operator delete(void*) {}

// src: RTTI.
struct __declspec(novtable) CombatInventoryItem {
    virtual void Unk00() {}

    uint8_t unk08[0x30];

    CombatInventoryItem() {}
    CombatInventoryItem(const CombatInventoryItem& other) {
        CombatInventoryItem_ctor(this, &other);
    }
};

struct CombatInventoryItemMelee : CombatInventoryItem {
    uint32_t fMaxRange;

    virtual void Unk00() {}
};

CombatInventoryItemMelee* CombatInventoryItemMelee_Clone(const CombatInventoryItemMelee* other) {
    return new CombatInventoryItemMelee(*other);
}
