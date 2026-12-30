#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <string.h>
#include "BSExtraData.h"

class TESBoundObject;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

class ExtraDataList {
public:
    ObjectRefHandle GetOriginalReference() const;
    void SetOwnership(TESForm *apOwner, bool abNoCrime);
    bool CompareList(const ExtraDataList &arCompare, bool (*apQualifyingFn)(const BSExtraData *)) const;
};
extern bool ContainerExcludeOriginalRefQualifier(const BSExtraData *);

class BGSInventoryItem {
public:
    class Stack {
    public:
        uint8_t referenceState[0x10];
        Stack *spNextStack;
        ExtraDataList *spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };
    static BGSInventoryItem &GetScratchItem();
    const Stack *GetStackAt(unsigned auiIndex) const;
    TESBoundObject *pObject;
    Stack *spStackData;
};
class TESContainer;
class BGSInventoryList {
public:
    uint8_t eventSource[0x58];
    BGSInventoryItem *items;
    unsigned capacity;
    unsigned allocatorPadding;
    unsigned count;
    unsigned arrayPadding;
    float fCachedWeight;
    ObjectRefHandle hOwner;
    BSReadWriteLock RWLock;
    bool empty() const { return count == 0; }
    BGSInventoryItem *begin() { return empty() ? 0 : items; }
    BGSInventoryItem *end() { return empty() ? 0 : items + count; }
};

struct RemoveItemData;
// The reference dispatches removal through slot 109, beyond the base form methods.
class InventoryReference : public TESObjectREFR {
public:
    virtual void ReferenceSlot74();
    virtual void ReferenceSlot75();
    virtual void ReferenceSlot76();
    virtual void ReferenceSlot77();
    virtual void ReferenceSlot78();
    virtual void ReferenceSlot79();
    virtual void ReferenceSlot80();
    virtual void ReferenceSlot81();
    virtual void ReferenceSlot82();
    virtual void ReferenceSlot83();
    virtual void ReferenceSlot84();
    virtual void ReferenceSlot85();
    virtual void ReferenceSlot86();
    virtual void ReferenceSlot87();
    virtual void ReferenceSlot88();
    virtual void ReferenceSlot89();
    virtual void ReferenceSlot90();
    virtual void ReferenceSlot91();
    virtual void ReferenceSlot92();
    virtual void ReferenceSlot93();
    virtual void ReferenceSlot94();
    virtual void ReferenceSlot95();
    virtual void ReferenceSlot96();
    virtual void ReferenceSlot97();
    virtual void ReferenceSlot98();
    virtual void ReferenceSlot99();
    virtual void ReferenceSlot100();
    virtual void ReferenceSlot101();
    virtual void ReferenceSlot102();
    virtual void ReferenceSlot103();
    virtual void ReferenceSlot104();
    virtual void ReferenceSlot105();
    virtual void ReferenceSlot106();
    virtual void ReferenceSlot107();
    virtual void ReferenceSlot108();
    virtual ObjectRefHandle RemoveItem(RemoveItemData &arData);
};
// The player dispatches pickup through slot 236.
class PlayerCharacter : public InventoryReference {
public:
    virtual void ReferenceSlot110();
    virtual void ReferenceSlot111();
    virtual void ReferenceSlot112();
    virtual void ReferenceSlot113();
    virtual void ReferenceSlot114();
    virtual void ReferenceSlot115();
    virtual void ReferenceSlot116();
    virtual void ReferenceSlot117();
    virtual void ReferenceSlot118();
    virtual void ReferenceSlot119();
    virtual void ReferenceSlot120();
    virtual void ReferenceSlot121();
    virtual void ReferenceSlot122();
    virtual void ReferenceSlot123();
    virtual void ReferenceSlot124();
    virtual void ReferenceSlot125();
    virtual void ReferenceSlot126();
    virtual void ReferenceSlot127();
    virtual void ReferenceSlot128();
    virtual void ReferenceSlot129();
    virtual void ReferenceSlot130();
    virtual void ReferenceSlot131();
    virtual void ReferenceSlot132();
    virtual void ReferenceSlot133();
    virtual void ReferenceSlot134();
    virtual void ReferenceSlot135();
    virtual void ReferenceSlot136();
    virtual void ReferenceSlot137();
    virtual void ReferenceSlot138();
    virtual void ReferenceSlot139();
    virtual void ReferenceSlot140();
    virtual void ReferenceSlot141();
    virtual void ReferenceSlot142();
    virtual void ReferenceSlot143();
    virtual void ReferenceSlot144();
    virtual void ReferenceSlot145();
    virtual void ReferenceSlot146();
    virtual void ReferenceSlot147();
    virtual void ReferenceSlot148();
    virtual void ReferenceSlot149();
    virtual void ReferenceSlot150();
    virtual void ReferenceSlot151();
    virtual void ReferenceSlot152();
    virtual void ReferenceSlot153();
    virtual void ReferenceSlot154();
    virtual void ReferenceSlot155();
    virtual void ReferenceSlot156();
    virtual void ReferenceSlot157();
    virtual void ReferenceSlot158();
    virtual void ReferenceSlot159();
    virtual void ReferenceSlot160();
    virtual void ReferenceSlot161();
    virtual void ReferenceSlot162();
    virtual void ReferenceSlot163();
    virtual void ReferenceSlot164();
    virtual void ReferenceSlot165();
    virtual void ReferenceSlot166();
    virtual void ReferenceSlot167();
    virtual void ReferenceSlot168();
    virtual void ReferenceSlot169();
    virtual void ReferenceSlot170();
    virtual void ReferenceSlot171();
    virtual void ReferenceSlot172();
    virtual void ReferenceSlot173();
    virtual void ReferenceSlot174();
    virtual void ReferenceSlot175();
    virtual void ReferenceSlot176();
    virtual void ReferenceSlot177();
    virtual void ReferenceSlot178();
    virtual void ReferenceSlot179();
    virtual void ReferenceSlot180();
    virtual void ReferenceSlot181();
    virtual void ReferenceSlot182();
    virtual void ReferenceSlot183();
    virtual void ReferenceSlot184();
    virtual void ReferenceSlot185();
    virtual void ReferenceSlot186();
    virtual void ReferenceSlot187();
    virtual void ReferenceSlot188();
    virtual void ReferenceSlot189();
    virtual void ReferenceSlot190();
    virtual void ReferenceSlot191();
    virtual void ReferenceSlot192();
    virtual void ReferenceSlot193();
    virtual void ReferenceSlot194();
    virtual void ReferenceSlot195();
    virtual void ReferenceSlot196();
    virtual void ReferenceSlot197();
    virtual void ReferenceSlot198();
    virtual void ReferenceSlot199();
    virtual void ReferenceSlot200();
    virtual void ReferenceSlot201();
    virtual void ReferenceSlot202();
    virtual void ReferenceSlot203();
    virtual void ReferenceSlot204();
    virtual void ReferenceSlot205();
    virtual void ReferenceSlot206();
    virtual void ReferenceSlot207();
    virtual void ReferenceSlot208();
    virtual void ReferenceSlot209();
    virtual void ReferenceSlot210();
    virtual void ReferenceSlot211();
    virtual void ReferenceSlot212();
    virtual void ReferenceSlot213();
    virtual void ReferenceSlot214();
    virtual void ReferenceSlot215();
    virtual void ReferenceSlot216();
    virtual void ReferenceSlot217();
    virtual void ReferenceSlot218();
    virtual void ReferenceSlot219();
    virtual void ReferenceSlot220();
    virtual void ReferenceSlot221();
    virtual void ReferenceSlot222();
    virtual void ReferenceSlot223();
    virtual void ReferenceSlot224();
    virtual void ReferenceSlot225();
    virtual void ReferenceSlot226();
    virtual void ReferenceSlot227();
    virtual void ReferenceSlot228();
    virtual void ReferenceSlot229();
    virtual void ReferenceSlot230();
    virtual void ReferenceSlot231();
    virtual void ReferenceSlot232();
    virtual void ReferenceSlot233();
    virtual void ReferenceSlot234();
    virtual void ReferenceSlot235();

    virtual void PickUpObject(TESObjectREFR *apObject, unsigned aiCount, bool abPlaySound);
};

extern TESObjectREFR *TESDataHandler_spBarterContainer;
extern PlayerCharacter *pPlayer_2;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];

extern TESContainer *TESObjectREFR_HasContainer(const TESObjectREFR *self);

// The embedded array base is constructed and destroyed at its own address.
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
struct SmallArray;
// The allocator occupies the beginning of the inline stack array.
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray *self);
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    operator T *() const { return ptr; }
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> ObjectHandle;
    explicit NiPointer(const ObjectHandle &handle);
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    NiPointer &operator=(T *p) {
        if (ptr != p) {
            T *old = ptr;
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
template <class T, class H>
static __forceinline bool ResolveHandle(const H &handle, NiPointer<T> &out, unsigned *mutableBits) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out = static_cast<T *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index) {
            if (mutableBits)
                *mutableBits = 0;
            out = 0;
        }
    } else
        out.reset();
    return out.ptr != 0;
}
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const Handle &handle, NiPointer<TESObjectREFR> &out) {
    return ResolveHandle(handle, out, 0);
}
template <class T> inline NiPointer<T>::NiPointer(const ObjectHandle &handle) : ptr(0) {
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this);
}
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

struct NoOpPreviousValueFunctor {
    void operator()(unsigned int &) {}
};
template <class K, class V> struct ScatterTable {
    struct Entry {
        K key;
        V value;
        Entry *pNext;
    };
    unsigned int uiPad;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry *pEOL;
    void *pAllocatorPad;
    Entry *pTable;
};
extern void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(ScatterTable<unsigned int, unsigned int> *self);
inline unsigned int HashOf(unsigned int aKey) {
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, aKey, 0);
    return uiCRC;
}
typedef ScatterTable<unsigned int, unsigned int> UIntTable;
extern UIntTable::Entry *BSTScatterTableKernel_GetNewEntry_BGSAnimationSubGraphDataSingleton(UIntTable *self, UIntTable::Entry *apTable);

// @f4-second-body 0x1400345a0
bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(UIntTable *self, UIntTable::Entry *apTable, unsigned int auiHashValue, const unsigned int &aKey,
                   const unsigned int &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler) {
    typedef UIntTable::Entry Entry;
    bool bResult = false;
    if (apTable) {
        Entry *home = apTable + (static_cast<size_t>(auiHashValue) & (self->uiSize - 1));
        if (!home->pNext) {
            Entry *next = self->pEOL;
            home->key = aKey;
            home->value = aValue;
            home->pNext = next;
            --self->uiFree;
            bResult = true;
        } else {
            Entry *p = home;
            do {
                if (p->key == aKey) {
                    arPreviousValueHandler(p->value);
                    p->value = aValue;
                    bResult = true;
                    // A key hit exits the search and skips the free-entry lookup.
                    goto done;
                }
                p = p->pNext;
            } while (p != self->pEOL);
            Entry *slot = BSTScatterTableKernel_GetNewEntry_BGSAnimationSubGraphDataSingleton(self, apTable);
            if (slot) {
                unsigned int hash = HashOf(home->key);
                Entry *prev = apTable + (static_cast<size_t>(hash) & (self->uiSize - 1));
                if (home == prev) {
                    Entry *next = home->pNext;
                    slot->key = aKey;
                    slot->value = aValue;
                    slot->pNext = next;
                    home->pNext = slot;
                } else {
                    while (prev->pNext != home)
                        prev = prev->pNext;
                    memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
                    prev->pNext = slot;
                    Entry *next = self->pEOL;
                    home->key = aKey;
                    home->value = aValue;
                    home->pNext = next;
                }
                bResult = true;
            } else {
                bResult = false;
            }
        }
    }
done:
    return bResult;
}

__forceinline void SetAt(ScatterTable<unsigned int, unsigned int> &arTable, const unsigned int &aKey,
                         const unsigned int &aValue) {
    unsigned int uiHash = HashOf(aKey);
    NoOpPreviousValueFunctor kPrev;
    while (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(&arTable, arTable.pTable, uiHash, aKey, aValue, kPrev))
        BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(&arTable);
}
struct StackTable {
    typedef UIntTable::Entry StackEntry;
    uint64_t head;
    UIntTable kernel;
    __forceinline StackEntry *Find(unsigned key) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        StackEntry *match = 0;
        if (kernel.pTable) {
            StackEntry *e = &kernel.pTable[hash & (kernel.uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->key == key) {
                        match = e;
                        break;
                    }
                    e = e->pNext;
                } while (e && e != kernel.pEOL);
            }
        }
        return match;
    }
    __forceinline bool Get(unsigned key, unsigned &out) {
        StackEntry *e = Find(key);
        bool hit = e != 0;
        if (hit)
            out = e->value;
        return hit;
    }
    __forceinline void Set(const unsigned &key, const unsigned &value) { SetAt(kernel, key, value); }
};

struct SmallFunctor {
    const void *const *vtable;
    void *allocator;
};
struct SmallArray {
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void *data;
        unsigned inlineStorage[4];
    };
    BSTArrayBase base;
    SmallArray() {
        capacity = 0;
        local = 1;
        BSTArrayBase_ctor(&base);
    }
    ~SmallArray() {
        if (local || data) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
    __forceinline unsigned *Elements() { return local ? inlineStorage : static_cast<unsigned *>(data); }
    __forceinline void Add(unsigned value) {
        SmallFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable;
        functor.allocator = this;
        unsigned index =
            base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 4);
        if (index != 0xffffffff) {
            unsigned *p = &Elements()[index];
            if (p)
                *p = value;
        }
    }
};
struct RemoveItemData {
    SmallArray StackDataA;
    TESBoundObject *pObject;
    int iNumber;
    int eReason;
    TESObjectREFR *pOtherContainer;
    const NiPoint3 *pDropLoc;
    const NiPoint3 *pRotate;
    RemoveItemData(TESBoundObject *apObject, int aiCount, int aeReason, TESObjectREFR *apOther)
        : pObject(apObject), iNumber(aiCount), eReason(aeReason), pOtherContainer(apOther), pDropLoc(0),
          pRotate(0) {}
};

struct StackLookup {
    TESBoundObject *&pobj;
    const BGSInventoryItem::Stack *&pstack;
    bool &bfound;
    RemoveItemData &data;
    __forceinline void Visit(const BGSInventoryItem::Stack *s) {
        struct StackFlagComparison {
            unsigned short source, current;
        } flags = {pstack->usFlags, s->usFlags};
        if (((flags.source ^ flags.current) & 0xffe8) == 0 &&
            !pstack->spExtra->CompareList(*s->spExtra, ContainerExcludeOriginalRefQualifier)) {
            bfound = true;
        } else {
            ++data.StackDataA.Elements()[0];
        }
    }
};
struct ReadGuard {
    BSReadWriteLock *pLock;
    ReadGuard(BSReadWriteLock &l) : pLock(&l) { pLock->LockForRead(); }
    ~ReadGuard() {
        if (pLock)
            pLock->UnlockRead();
    }
};
struct StackVisitor {
    BGSInventoryItem &scratch;
    StackLookup *ctx;
};
extern void TESContainer_ForEachContainerObject_lambda_3f65c370(TESContainer *self, StackVisitor *apFunctor);

// The unnamed closure takes the stack index and quantity and returns a 32-bit continuation code.
struct lambda_4dacbd488d03addc31733c2f876cb7be {
    const BGSInventoryItem *&item;
    TESObjectREFR *&sourceRef;
    TESBoundObject *&pobj;
    TESObjectREFR *&destinationRef;
    StackTable &stackToStackMap;
    unsigned &maxSourceStack;
    int &amountRemainingToTrade;
    int operator()(unsigned aStackID, unsigned aQuantity) const;
};

// src: PC_PDB_2019 0x140afdcf0
int lambda_4dacbd488d03addc31733c2f876cb7be::operator()(unsigned aStackID, unsigned aQuantity) const {
    const BGSInventoryItem::Stack *pstack = item ? item->GetStackAt(aStackID) : 0;
    if (pstack) {
        TESObjectREFR *orig = 0;
        if (sourceRef == TESDataHandler_spBarterContainer) {
            orig = NiPointer<TESObjectREFR>(pstack->spExtra->GetOriginalReference());
            if (orig) {
                TESObjectREFR *r = orig;
                if (r->data.pObjectReference == pobj) {
                    r->spExtraList.pPtr->SetOwnership(0, false);
                    pPlayer_2->PickUpObject(r, aQuantity, false);
                } else {
                    RemoveItemData data(pobj, aQuantity, 2, pPlayer_2);
                    data.StackDataA.Add(0);
                    bool bfound = false;
                    StackLookup ctx = {pobj, pstack, bfound, data};
                    BGSInventoryList *list = r->pInventoryList;
                    if (list) {
                        ReadGuard guard(list->RWLock);
                        struct InventoryIterator {
                            BGSInventoryItem *p;
                        } it = {list->begin()};
                        BGSInventoryItem *last = list->end();
                        for (; it.p != last; ++it.p) {
                            if (ctx.pobj == it.p->pObject) {
                                BGSInventoryItem &entry = *it.p;
                                StackLookup lookup = {ctx.pobj, ctx.pstack, ctx.bfound, ctx.data};
                                const BGSInventoryItem::Stack *s = entry.spStackData;
                                do {
                                    if (!s)
                                        break;
                                    lookup.Visit(s);
                                    s = s->spNextStack;
                                } while (!lookup.bfound);
                                break;
                            }
                        }

                    } else {
                        TESContainer *c = TESObjectREFR_HasContainer(r);
                        if (c) {
                            StackVisitor v = {BGSInventoryItem::GetScratchItem(), &ctx};
                            TESContainer_ForEachContainerObject_lambda_3f65c370(c, &v);
                        }
                    }
                    if (bfound)
                        static_cast<InventoryReference *>(r)->RemoveItem(data);
                }
            }
        }
        if (orig != destinationRef) {
            unsigned idx = 0;
            stackToStackMap.Get(aStackID, idx);
            if (aQuantity == item->GetStackAt(idx)->uiCount) {
                for (unsigned i = 0; i < maxSourceStack; ++i) {
                    unsigned v;
                    if (stackToStackMap.Get(i, v) && v > idx) {
                        unsigned nv = v - 1;
                        stackToStackMap.Set(i, nv);
                    }
                }
            }
            RemoveItemData data2(pobj, aQuantity, 2, 0);
            if (idx != 0xffffffff)
                data2.StackDataA.Add(idx);
            static_cast<InventoryReference *>(destinationRef)->RemoveItem(data2);
        }
    } else if (item)
        amountRemainingToTrade = 0;
    return 1;
}