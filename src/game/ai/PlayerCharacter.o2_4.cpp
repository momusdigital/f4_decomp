// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include <intrin.h>
#include "shared/ArrayCount.h"

// @f4 0x142be10c0
namespace ns_atexit_FinePaid_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_8;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_8;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_9;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_FinePaid_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_8);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_8);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_9);
}
}   // namespace ns_atexit_FinePaid_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be11b0
namespace ns_atexit_FirstThirdPersonSwitch_anonymous_namespace_QEventSource_evtSource {
extern BSTArrayHeapAllocator evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_36;
extern uint32_t evtSource_pPendingUnregistersA_iSize_PlayerCharacter_2;
extern BSTArrayHeapAllocator evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_36;
extern uint32_t evtSource_pPendingRegistersA_iSize_PlayerCharacter_2;
extern BSTArrayHeapAllocator evtSource_pSinksA_pBuffer_PlayerCharacter_37;
extern uint32_t evtSource_pSinksA_iSize_PlayerCharacter_2;

extern void BSTArray_DestructItems_FirstThirdPersonSwitch(BSTArrayHeapAllocator*, int, uint32_t);
extern void BSTArrayBase_dtor(uint32_t*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

void atexit_FirstThirdPersonSwitch_anonymous_namespace_QEventSource_evtSource()
{
    if (evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_36.data != 0) {
        BSTArray_DestructItems_FirstThirdPersonSwitch(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_36, 0, evtSource_pPendingUnregistersA_iSize_PlayerCharacter_2);
        evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_36.Deallocate();
        evtSource_pPendingUnregistersA_iSize_PlayerCharacter_2 = 0;
    }
    BSTArrayBase_dtor(&evtSource_pPendingUnregistersA_iSize_PlayerCharacter_2);
    BSTArrayHeapAllocator_dtor(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_36);
    if (evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_36.data != 0) {
        BSTArray_DestructItems_FirstThirdPersonSwitch(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_36, 0, evtSource_pPendingRegistersA_iSize_PlayerCharacter_2);
        evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_36.Deallocate();
        evtSource_pPendingRegistersA_iSize_PlayerCharacter_2 = 0;
    }
    BSTArrayBase_dtor(&evtSource_pPendingRegistersA_iSize_PlayerCharacter_2);
    BSTArrayHeapAllocator_dtor(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_36);
    if (evtSource_pSinksA_pBuffer_PlayerCharacter_37.data != 0) {
        BSTArray_DestructItems_FirstThirdPersonSwitch(&evtSource_pSinksA_pBuffer_PlayerCharacter_37, 0, evtSource_pSinksA_iSize_PlayerCharacter_2);
        evtSource_pSinksA_pBuffer_PlayerCharacter_37.Deallocate();
        evtSource_pSinksA_iSize_PlayerCharacter_2 = 0;
    }
    BSTArrayBase_dtor(&evtSource_pSinksA_iSize_PlayerCharacter_2);
    BSTArrayHeapAllocator_dtor(&evtSource_pSinksA_pBuffer_PlayerCharacter_37);
}
}   // namespace ns_atexit_FirstThirdPersonSwitch_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be12a0
namespace ns_atexit_FusionCoreConsumed_anonymous_namespace_QEventSource_evtSource {
struct ArrayStorage
{
    void* entries;
};

extern ArrayStorage evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_9;
extern ArrayStorage evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_9;
extern ArrayStorage evtSource_pSinksA_pBuffer_PlayerCharacter_10;
extern ArrayCount evtSource_pPendingUnregistersA_iSize_PlayerCharacter;
extern ArrayCount evtSource_pPendingRegistersA_iSize_PlayerCharacter;
extern ArrayCount evtSource_pSinksA_iSize_PlayerCharacter;

void BSTArray_DestructItems_FusionCoreConsumed(ArrayStorage* storage, uint32_t start, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(ArrayCount* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

inline void DestroyArray(ArrayStorage& storage, ArrayCount& count)
{
    if (storage.entries)
    {
        BSTArray_DestructItems_FusionCoreConsumed(&storage, 0, count.size);
        BSTArrayHeapAllocator_Deallocate(&storage);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
    BSTArrayHeapAllocator_dtor(&storage);
}

void atexit_FusionCoreConsumed_anonymous_namespace_QEventSource_evtSource()
{
    DestroyArray(evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_9, evtSource_pPendingUnregistersA_iSize_PlayerCharacter);
    DestroyArray(evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_9, evtSource_pPendingRegistersA_iSize_PlayerCharacter);
    DestroyArray(evtSource_pSinksA_pBuffer_PlayerCharacter_10, evtSource_pSinksA_iSize_PlayerCharacter);
}
}   // namespace ns_atexit_FusionCoreConsumed_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1390
namespace ns_atexit_FusionCoreEjected_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_FusionCoreEjected(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_10;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_10;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_11;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_FusionCoreEjected(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_FusionCoreEjected_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_10);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_10);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_11);
}


}   // namespace ns_atexit_FusionCoreEjected_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1480
namespace ns_atexit_HolotapeStateChanged_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_HolotapeStateChanged(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_11;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_11;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_12;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_HolotapeStateChanged(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_HolotapeStateChanged_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_11);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_11);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_12);
}


}   // namespace ns_atexit_HolotapeStateChanged_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1570
namespace ns_atexit_InvestmentMade_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_InvestmentMade(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_12;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_12;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_13;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_InvestmentMade(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_InvestmentMade_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_12);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_12);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_13);
}


}   // namespace ns_atexit_InvestmentMade_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1660
namespace ns_atexit_ItemCrafted_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_ItemCrafted(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_13;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_13;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_14;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_ItemCrafted(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_ItemCrafted_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_13);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_13);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_14);
}


}   // namespace ns_atexit_ItemCrafted_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1750
namespace ns_atexit_ItemPickpocketed_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_ItemPickpocketed(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_14;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_14;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_15;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_ItemPickpocketed(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_ItemPickpocketed_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_14);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_14);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_15);
}


}   // namespace ns_atexit_ItemPickpocketed_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1840
namespace ns_atexit_ItemSteal_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_ItemSteal(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_15;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_15;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_16;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_ItemSteal(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_ItemSteal_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_15);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_15);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_16);
}


}   // namespace ns_atexit_ItemSteal_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1930
namespace ns_atexit_JailEscape_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_JailEscape(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_16;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_16;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_17;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_JailEscape(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_JailEscape_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_16);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_16);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_17);
}


}   // namespace ns_atexit_JailEscape_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1a20
namespace ns_atexit_Jailing_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_17;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_17;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_18;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_Jailing_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_17);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_17);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_18);
}


}   // namespace ns_atexit_Jailing_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1b10
namespace ns_atexit_JunkItemFound_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_JunkItemFound(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_18;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_18;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_19;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_JunkItemFound(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_JunkItemFound_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_18);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_18);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_19);
}


}   // namespace ns_atexit_JunkItemFound_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1c00
namespace ns_atexit_LevelIncrease_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_LevelIncrease(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_19;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_19;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_20;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_LevelIncrease(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_LevelIncrease_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_19);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_19);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_20);
}


}   // namespace ns_atexit_LevelIncrease_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1cf0
namespace ns_atexit_LocationMarkerArrayUpdate_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_LocationMarkerArrayUpdate(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_20;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_20;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_21;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_LocationMarkerArrayUpdate(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_LocationMarkerArrayUpdate_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_20);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_20);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_21);
}


}   // namespace ns_atexit_LocationMarkerArrayUpdate_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1de0
namespace ns_atexit_MineDisarmed_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_MineDisarmed(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_21;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_21;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_22;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_MineDisarmed(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_MineDisarmed_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_21);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_21);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_22);
}


}   // namespace ns_atexit_MineDisarmed_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1ed0
namespace ns_atexit_MysteriousStrangerVisits_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_MysteriousStrangerVisits(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_22;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_22;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_23;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_MysteriousStrangerVisits(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_MysteriousStrangerVisits_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_22);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_22);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_23);
}


}   // namespace ns_atexit_MysteriousStrangerVisits_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1fc0
namespace ns_atexit_PlayerActiveEffectChanged_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerActiveEffectChanged(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_37;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_37;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_38;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerActiveEffectChanged(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_PlayerActiveEffectChanged_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_37);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_37);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_38);
}


}   // namespace ns_atexit_PlayerActiveEffectChanged_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be20b0
namespace ns_atexit_PlayerAddicted_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerAddicted(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_23;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_23;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_24;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerAddicted(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_PlayerAddicted_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_23);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_23);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_24);
}
}   // namespace ns_atexit_PlayerAddicted_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be21a0
namespace ns_atexit_PlayerCharacterQuestEvent_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacterQuestEvent(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_35;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_35;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_36;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacterQuestEvent(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_PlayerCharacterQuestEvent_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_35);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_35);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_36);
}
}   // namespace ns_atexit_PlayerCharacterQuestEvent_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2290
namespace ns_atexit_PlayerDifficultySettingChanged_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerDifficultySettingChanged(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_24;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_24;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_25;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerDifficultySettingChanged(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_PlayerDifficultySettingChanged_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_24);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_24);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_25);
}
}   // namespace ns_atexit_PlayerDifficultySettingChanged_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2380
namespace ns_atexit_PlayerInDialogueChanged_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerInDialogueChanged(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_25;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_25;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_26;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerInDialogueChanged(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_PlayerInDialogueChanged_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_25);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_25);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_26);
}
}   // namespace ns_atexit_PlayerInDialogueChanged_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2470
namespace ns_atexit_PlayerLifeStateChanged_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerLifeStateChanged(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_26;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_26;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_27;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerLifeStateChanged(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_PlayerLifeStateChanged_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_26);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_26);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_27);
}
}   // namespace ns_atexit_PlayerLifeStateChanged_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2560
namespace ns_atexit_PoisonedWeapon_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PoisonedWeapon(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_27;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_27;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_28;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PoisonedWeapon(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_PoisonedWeapon_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_27);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_27);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_28);
}
}   // namespace ns_atexit_PoisonedWeapon_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2650
namespace ns_atexit_RelationshipChange_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_RelationshipChange(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_28;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_28;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_29;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_RelationshipChange(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_RelationshipChange_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_28);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_28);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_29);
}
}   // namespace ns_atexit_RelationshipChange_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2740
namespace ns_atexit_RicochetHit_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_RicochetHit(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_29;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_29;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_30;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_RicochetHit(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_RicochetHit_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_29);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_29);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_30);
}
}   // namespace ns_atexit_RicochetHit_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2830
namespace ns_atexit_SandmanKill_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_SandmanKill(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_30;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_30;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_31;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_SandmanKill(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_SandmanKill_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_30);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_30);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_31);
}
}   // namespace ns_atexit_SandmanKill_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2920
namespace ns_atexit_SpeechChallengeSucceeded_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_SpeechChallengeSucceeded(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_31;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_31;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_32;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_SpeechChallengeSucceeded(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_SpeechChallengeSucceeded_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_31);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_31);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_32);
}
}   // namespace ns_atexit_SpeechChallengeSucceeded_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2a10
namespace ns_atexit_TerminalHacked_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_TerminalHacked(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_32;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_32;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_33;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_TerminalHacked(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_TerminalHacked_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_32);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_32);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_33);
}
}   // namespace ns_atexit_TerminalHacked_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2b00
namespace ns_atexit_TravelMarkerStateChange_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_TravelMarkerStateChange(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_34;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_34;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_35;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_TravelMarkerStateChange(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_TravelMarkerStateChange_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_34);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_34);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_35);
}
}   // namespace ns_atexit_TravelMarkerStateChange_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2bf0
namespace ns_atexit_WeaponAttack_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_WeaponAttack(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_33;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_33;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_34;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_WeaponAttack(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_WeaponAttack_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_33);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_33);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_34);
}
}   // namespace ns_atexit_WeaponAttack_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2e60
namespace ns_atexit_fFirstPersonLookAtVertOffset {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fFirstPersonLookAtVertOffset".
extern SettingT<GameSettingCollection> fFirstPersonLookAtVertOffset;

// Exit-time destructor of the game setting "fFirstPersonLookAtVertOffset".  src: STRING "fFirstPersonLookAtVertOffset" (the setting's key)
void DestroyGameSetting_fFirstPersonLookAtVertOffset()
{
    fFirstPersonLookAtVertOffset.~SettingT();
}
}   // namespace ns_atexit_fFirstPersonLookAtVertOffset

// @f4 0x142be2f60
namespace ns_atexit_fLowHealthIModInterval {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLowHealthIModInterval:Display".
extern SettingT<INISettingCollection> fLowHealthIModInterval;

// Exit-time destructor of the INI setting "fLowHealthIModInterval:Display".  src: STRING "fLowHealthIModInterval:Display" (the setting's key)
void DestroyINISetting_fLowHealthIModInterval_Display()
{
    fLowHealthIModInterval.~SettingT();
}
}   // namespace ns_atexit_fLowHealthIModInterval

// @f4 0x142be2fa0
namespace ns_atexit_fLowHealthIModStrengthMax {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLowHealthIModStrengthMax:Display".
extern SettingT<INISettingCollection> fLowHealthIModStrengthMax;

// Exit-time destructor of the INI setting "fLowHealthIModStrengthMax:Display".  src: STRING "fLowHealthIModStrengthMax:Display" (the setting's key)
void DestroyINISetting_fLowHealthIModStrengthMax_Display()
{
    fLowHealthIModStrengthMax.~SettingT();
}
}   // namespace ns_atexit_fLowHealthIModStrengthMax

// @f4 0x142be2fe0
namespace ns_atexit_fLowHealthIModStrengthMin {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLowHealthIModStrengthMin:Display".
extern SettingT<INISettingCollection> fLowHealthIModStrengthMin;

// Exit-time destructor of the INI setting "fLowHealthIModStrengthMin:Display".  src: STRING "fLowHealthIModStrengthMin:Display" (the setting's key)
void DestroyINISetting_fLowHealthIModStrengthMin_Display()
{
    fLowHealthIModStrengthMin.~SettingT();
}
}   // namespace ns_atexit_fLowHealthIModStrengthMin

// @f4 0x142be3060
namespace ns_atexit_fMaxCommandTravelShiftMult {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMaxCommandTravelShiftMult:Pathing".
extern SettingT<INISettingCollection> fMaxCommandTravelShiftMult;

// Exit-time destructor of the INI setting "fMaxCommandTravelShiftMult:Pathing".  src: STRING "fMaxCommandTravelShiftMult:Pathing" (the setting's key)
void DestroyINISetting_fMaxCommandTravelShiftMult_Pathing()
{
    fMaxCommandTravelShiftMult.~SettingT();
}
}   // namespace ns_atexit_fMaxCommandTravelShiftMult

// @f4 0x142be30a0
namespace ns_atexit_fMaxDistanceToPathToFurnitureS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMaxDistanceToPathToFurniture:Pathing".
extern SettingT<INISettingCollection> fMaxDistanceToPathToFurnitureS;

// Exit-time destructor of the INI setting "fMaxDistanceToPathToFurniture:Pathing".  src: STRING "fMaxDistanceToPathToFurniture:Pathing" (the setting's key)
void DestroyINISetting_fMaxDistanceToPathToFurniture_Pathing()
{
    fMaxDistanceToPathToFurnitureS.~SettingT();
}
}   // namespace ns_atexit_fMaxDistanceToPathToFurnitureS

// @f4 0x142be3260
namespace ns_atexit_fPlayerDisableSprintingLoadingCellDistance {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerDisableSprintingLoadingCellDistance:GamePlay".
extern SettingT<INISettingCollection> fPlayerDisableSprintingLoadingCellDistance;

// Exit-time destructor of the INI setting "fPlayerDisableSprintingLoadingCellDistance:GamePlay".  src: STRING "fPlayerDisableSprintingLoadingCellDistance:GamePlay" (the setting's key)
void DestroyINISetting_fPlayerDisableSprintingLoadingCellDistance_GamePlay()
{
    fPlayerDisableSprintingLoadingCellDistance.~SettingT();
}
}   // namespace ns_atexit_fPlayerDisableSprintingLoadingCellDistance

// @f4 0x142be32a0
namespace ns_atexit_fPlayerFirstAccelerationDampenTimeS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerFirstAccelerationDampenTime:Controls".
extern SettingT<INISettingCollection> fPlayerFirstAccelerationDampenTimeS;

// Exit-time destructor of the INI setting "fPlayerFirstAccelerationDampenTime:Controls".  src: STRING "fPlayerFirstAccelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerFirstAccelerationDampenTime_Controls()
{
    fPlayerFirstAccelerationDampenTimeS.~SettingT();
}
}   // namespace ns_atexit_fPlayerFirstAccelerationDampenTimeS

// @f4 0x142be32e0
namespace ns_atexit_fPlayerFirstDecelerationDampenTimeS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerFirstDecelerationDampenTime:Controls".
extern SettingT<INISettingCollection> fPlayerFirstDecelerationDampenTimeS;

// Exit-time destructor of the INI setting "fPlayerFirstDecelerationDampenTime:Controls".  src: STRING "fPlayerFirstDecelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerFirstDecelerationDampenTime_Controls()
{
    fPlayerFirstDecelerationDampenTimeS.~SettingT();
}
}   // namespace ns_atexit_fPlayerFirstDecelerationDampenTimeS

// @f4 0x142be3320
namespace ns_atexit_fPlayerFirstPowerArmorAccelerationDampenTimeS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerFirstPowerArmorAccelerationDampenTime:Controls".
extern SettingT<INISettingCollection> fPlayerFirstPowerArmorAccelerationDampenTimeS;

// Exit-time destructor of the INI setting "fPlayerFirstPowerArmorAccelerationDampenTime:Controls".  src: STRING "fPlayerFirstPowerArmorAccelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerFirstPowerArmorAccelerationDampenTime_Controls()
{
    fPlayerFirstPowerArmorAccelerationDampenTimeS.~SettingT();
}
}   // namespace ns_atexit_fPlayerFirstPowerArmorAccelerationDampenTimeS

// @f4 0x142be3360
namespace ns_atexit_fPlayerFirstPowerArmorDecelerationDampenTimeS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerFirstPowerArmorDecelerationDampenTime:Controls".
extern SettingT<INISettingCollection> fPlayerFirstPowerArmorDecelerationDampenTimeS;

// Exit-time destructor of the INI setting "fPlayerFirstPowerArmorDecelerationDampenTime:Controls".  src: STRING "fPlayerFirstPowerArmorDecelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerFirstPowerArmorDecelerationDampenTime_Controls()
{
    fPlayerFirstPowerArmorDecelerationDampenTimeS.~SettingT();
}
}   // namespace ns_atexit_fPlayerFirstPowerArmorDecelerationDampenTimeS

// @f4 0x142be33a0
namespace ns_atexit_fPlayerGrabThrowImpulseBase {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerGrabThrowImpulseBase:Gameplay".
extern SettingT<INISettingCollection> fPlayerGrabThrowImpulseBase;

// Exit-time destructor of the INI setting "fPlayerGrabThrowImpulseBase:Gameplay".  src: STRING "fPlayerGrabThrowImpulseBase:Gameplay" (the setting's key)
void DestroyINISetting_fPlayerGrabThrowImpulseBase_Gameplay()
{
    fPlayerGrabThrowImpulseBase.~SettingT();
}
}   // namespace ns_atexit_fPlayerGrabThrowImpulseBase

// @f4 0x142be33e0
namespace ns_atexit_fPlayerGrabThrowImpulseMax {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerGrabThrowImpulseMax:Gameplay".
extern SettingT<INISettingCollection> fPlayerGrabThrowImpulseMax;

// Exit-time destructor of the INI setting "fPlayerGrabThrowImpulseMax:Gameplay".  src: STRING "fPlayerGrabThrowImpulseMax:Gameplay" (the setting's key)
void DestroyINISetting_fPlayerGrabThrowImpulseMax_Gameplay()
{
    fPlayerGrabThrowImpulseMax.~SettingT();
}
}   // namespace ns_atexit_fPlayerGrabThrowImpulseMax

// @f4 0x142be3420
namespace ns_atexit_fPlayerGrabThrowStrengthMult {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerGrabThrowStrengthMult:Gameplay".
extern SettingT<INISettingCollection> fPlayerGrabThrowStrengthMult;

// Exit-time destructor of the INI setting "fPlayerGrabThrowStrengthMult:Gameplay".  src: STRING "fPlayerGrabThrowStrengthMult:Gameplay" (the setting's key)
void DestroyINISetting_fPlayerGrabThrowStrengthMult_Gameplay()
{
    fPlayerGrabThrowStrengthMult.~SettingT();
}
}   // namespace ns_atexit_fPlayerGrabThrowStrengthMult

// @f4 0x142be3460
namespace ns_atexit_fPlayerHealthSaveOnPauseLimit {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerHealthSaveOnPauseLimit:GamePlay".
extern SettingT<INISettingCollection> fPlayerHealthSaveOnPauseLimit;

// Exit-time destructor of the INI setting "fPlayerHealthSaveOnPauseLimit:GamePlay".  src: STRING "fPlayerHealthSaveOnPauseLimit:GamePlay" (the setting's key)
void DestroyINISetting_fPlayerHealthSaveOnPauseLimit_GamePlay()
{
    fPlayerHealthSaveOnPauseLimit.~SettingT();
}
}   // namespace ns_atexit_fPlayerHealthSaveOnPauseLimit

// @f4 0x142be34a0
namespace ns_atexit_fPlayerThirdAccelerationDampenTimeS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerThirdAccelerationDampenTime:Controls".
extern SettingT<INISettingCollection> fPlayerThirdAccelerationDampenTimeS;

// Exit-time destructor of the INI setting "fPlayerThirdAccelerationDampenTime:Controls".  src: STRING "fPlayerThirdAccelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerThirdAccelerationDampenTime_Controls()
{
    fPlayerThirdAccelerationDampenTimeS.~SettingT();
}
}   // namespace ns_atexit_fPlayerThirdAccelerationDampenTimeS

// @f4 0x142be34e0
namespace ns_atexit_fPlayerThirdDecelerationDampenTimeS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerThirdDecelerationDampenTime:Controls".
extern SettingT<INISettingCollection> fPlayerThirdDecelerationDampenTimeS;

// Exit-time destructor of the INI setting "fPlayerThirdDecelerationDampenTime:Controls".  src: STRING "fPlayerThirdDecelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerThirdDecelerationDampenTime_Controls()
{
    fPlayerThirdDecelerationDampenTimeS.~SettingT();
}
}   // namespace ns_atexit_fPlayerThirdDecelerationDampenTimeS

// @f4 0x142be3520
namespace ns_atexit_fPlayerThirdPowerArmorAccelerationDampenTimeS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerThirdPowerArmorAccelerationDampenTime:Controls".
extern SettingT<INISettingCollection> fPlayerThirdPowerArmorAccelerationDampenTimeS;

// Exit-time destructor of the INI setting "fPlayerThirdPowerArmorAccelerationDampenTime:Controls".  src: STRING "fPlayerThirdPowerArmorAccelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerThirdPowerArmorAccelerationDampenTime_Controls()
{
    fPlayerThirdPowerArmorAccelerationDampenTimeS.~SettingT();
}
}   // namespace ns_atexit_fPlayerThirdPowerArmorAccelerationDampenTimeS

// @f4 0x142be3560
namespace ns_atexit_fPlayerThirdPowerArmorDecelerationDampenTimeS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerThirdPowerArmorDecelerationDampenTime:Controls".
extern SettingT<INISettingCollection> fPlayerThirdPowerArmorDecelerationDampenTimeS;

// Exit-time destructor of the INI setting "fPlayerThirdPowerArmorDecelerationDampenTime:Controls".  src: STRING "fPlayerThirdPowerArmorDecelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerThirdPowerArmorDecelerationDampenTime_Controls()
{
    fPlayerThirdPowerArmorDecelerationDampenTimeS.~SettingT();
}
}   // namespace ns_atexit_fPlayerThirdPowerArmorDecelerationDampenTimeS

// @f4 0x142be37a0
struct EntryQueue {
    void BSResource_EntryQueue_Push_NiTexture(void* apEntry);
};

struct EntryDB {
    uint8_t pad0[0x22d00];
    uint32_t uiQueueIndex;
};

extern EntryDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void* hPipBoyLightGoboTexture;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);

void atexit_hPipBoyLightGoboTexture()
{
    void* pEntry = hPipBoyLightGoboTexture;
    if (pEntry) {
        EntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 63;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~63u);
            ((EntryQueue*)&((void**)pDB)[uiSlot + uiSlot * 2 + 17632])[0].BSResource_EntryQueue_Push_NiTexture(pEntry);
        }
    }
}

// @f4 0x142be3800
namespace ns_atexit_iActorsDismemberedPerFrame {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iActorsDismemberedPerFrame:GamePlay".
extern SettingT<INISettingCollection> iActorsDismemberedPerFrame;

// Exit-time destructor of the INI setting "iActorsDismemberedPerFrame:GamePlay".  src: STRING "iActorsDismemberedPerFrame:GamePlay" (the setting's key)
void DestroyINISetting_iActorsDismemberedPerFrame_GamePlay()
{
    iActorsDismemberedPerFrame.~SettingT();
}
}   // namespace ns_atexit_iActorsDismemberedPerFrame

// @f4 0x142be3980
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> spContainerOwner;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_spContainerOwner()
{
    spContainerOwner.~NiPointer<ReferenceObject>();
}

// @f4 0x142be39b0
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* PerkUtilities_spGrenadeTrajectoryEffect;

void atexit_PerkUtilities_spGrenadeTrajectoryEffect()
{
    RefObject* object = PerkUtilities_spGrenadeTrajectoryEffect;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}

// @f4 0x142be39d0
struct Object
{
    virtual ~Object();
    unsigned char unknown[0x28];
    volatile long refs;
};
extern Object* PerkUtilities_spGrenadeTrajectoryPreload;

void atexit_PerkUtilities_spGrenadeTrajectoryPreload()
{
    Object* object = PerkUtilities_spGrenadeTrajectoryPreload;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        delete object;
}

// @f4 0x142be3a30
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strRadLevelVar;
void BSFixedString_dtor(void *object);

void atexit_PlayerCharacter_UpdatePipboyRadNeedle_strRadLevelVar() { BSFixedString_dtor(&strRadLevelVar); }
