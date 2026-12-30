#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "TESObjectREFR.h"
#include "BSReadWriteLock.h"
#include "BSExtraData.h"
#include "types/BGSKeyword.h"
#include "types/BaseExtraList.h"

template<class T, class U> struct BSTTuple {
    T first;
    U second;
};
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned count) {
        this->InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count, sizeof(T));
    }
    ~BSScrapArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};
typedef BSTTuple<TESForm*, unsigned> Component;
typedef BSTArray<Component, BSTArrayHeapAllocator> Components;
typedef BSScrapArray<Component> Counts;

template<class A> static inline bool Empty(const A& a) { return a.size == 0; }
template<class A> static inline Component* Begin(const A& a) {
    return Empty(a) ? 0 : static_cast<Component*>(a.data);
}
template<class A> static inline Component* End(const A& a) {
    return Empty(a) ? 0 : static_cast<Component*>(a.data) + a.size;
}

class TESBoundObject : public TESForm {};
class TESObjectMISC : public TESBoundObject {
public:
    char objectData[0x158 - sizeof(TESBoundObject)];
    Components* components;
};
class BGSComponent : public TESForm {
public:
    char componentData[0x98 - sizeof(TESForm)];
    TESBoundObject* scrapItem;
};
template<int Type> class BGSTypedKeywordValueArray {
public:
    bool HasKeyword(BGSKeyword*) const;
};
class BGSConstructibleObject : public TESForm {
public:
    char recipeData[0x50 - sizeof(TESForm)];
    Components* requiredItems;
    char conditions[0x20];
    BGSTypedKeywordValueArray<9> keywords;
    static BGSConstructibleObject* FindRecipe(const TESForm*);
};
struct ReadGuard {
    BSReadWriteLock* lock;
    ReadGuard(BSReadWriteLock& l) : lock(&l) { lock->LockForRead(); }
    ~ReadGuard() { if (lock) lock->UnlockRead(); }
};
class ExtraDataList {
public:
    unsigned refCount;
    unsigned flags;
    BaseExtraList list;
    BSReadWriteLock ExtraRWLock;
    BSExtraData* Get(unsigned char type) {
        ReadGuard guard(ExtraRWLock);
        return list.GetExtraData(type);
    }
    short GetCount() const;
};

namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned, unsigned); }
struct FormEntry {
    unsigned formID, recipeID;
    FormEntry* next;
};
extern unsigned Workshop_ScrappableItemsMap_uiSize, Workshop_BuildableItemsMap_uiSize;
extern FormEntry *Workshop_ScrappableItemsMap_pTable, *Workshop_ScrappableItemsMap_pTerminator, *Workshop_BuildableItemsMap_pTable, *Workshop_BuildableItemsMap_pTerminator;
extern BGSKeyword* WorkbenchScrappableKeyword_pForm;
extern TESForm* TESForm_GetFormByNumericID(unsigned aiSearchID);
extern TESBoundObject* TESObjectREFR_GetOriginalObjectReference(const TESObjectREFR* self);

static inline TESBoundObject* BaseObject(const TESObjectREFR& ref) {
    const TESObjectREFR* actor = ref.cFormType == 0x41 ? &ref : 0;
    return actor ? TESObjectREFR_GetOriginalObjectReference(&ref) : ref.data.pObjectReference;
}
static inline FormEntry* Find(unsigned id, FormEntry* const& entries, const unsigned& capacity,
                          FormEntry* const& sentinel, unsigned& crc) {
    BSCRC32::GenerateCRC(crc, id, 0);
    FormEntry* found = 0;
    if (entries) {
        FormEntry* entry = entries + ((capacity - 1) & crc);
        if (entry && entry->next) {
            do {
                if (entry->formID == id) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found;
}
static inline bool Lookup(unsigned id, FormEntry* const& entries, const unsigned& capacity,
                          FormEntry* const& sentinel, unsigned& recipe, unsigned& crc) {
    FormEntry* found = Find(id, entries, capacity, sentinel, crc);
    bool success = found != 0;
    if (success) recipe = found->recipeID;
    return success;
}
namespace Workshop {
template<class T> void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, unsigned> >&, T*, unsigned);
bool IsInventoryItem(const TESObjectREFR&);
unsigned AdjustScrapComponentCount(TESBoundObject*, const TESForm&, unsigned);

struct RequirementIterator {
    Component* ptr;
    const Component& operator*() const { return *ptr; }
    RequirementIterator& operator++() { ++ptr; return *this; }
    bool operator!=(Component* end) const { return ptr != end; }
};

struct Accumulator {
    Counts& counts;
    void operator()(const Component& requirement) const {
        AggregateItemAndCount(counts, requirement.first, requirement.second);
    }
};

struct ProcessRecipe {
    Counts& counts;
    void operator()(BGSConstructibleObject* recipe) const {
        Components* items = recipe->requiredItems;
        Accumulator output = {counts};
        if (items) {
            RequirementIterator item = {Begin(*items)};
            Component* end = End(*items);
            for (; item != end; ++item)
                output(*item);
        }
    }
};

struct ProcessMod { const ProcessRecipe& process; };
struct ModVisitor { bool& stop; const ProcessMod& callback; };
struct VisitInstance { const ModVisitor& visitor; };
// The visitor follows three nested captures to reach the recipe callback.
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_b40b585f(BSExtraData*, const VisitInstance&);
struct ScrapReward {
    BSScrapArray<BSTTuple<TESBoundObject*, unsigned> >& rewards;
};

// ScrapReward represents the anonymous callback. The final aggregation reads its sole captured array reference.
template<class Callback>
void ForEachScrapRewardItem(const TESObjectREFR&, bool, const Callback&);

template<>
// src: PC_PDB_2019 0x1402280c0
void ForEachScrapRewardItem<ScrapReward>(const TESObjectREFR& arRef, bool aIgnoreMods, const ScrapReward& arFunc) {
    TESBoundObject* base = BaseObject(arRef);
    unsigned id = base ? base->GetFormID() : 0;
    if (!id) return;

    Counts fullCountsA(32);
    ProcessRecipe _processConstructibleObject = {fullCountsA};
    {
        // The lower bound and recipe hash occupy the same word on separate paths.
        unsigned minimumOrCRC = 0;
        if (base && base->cFormType == 0x23) {
            Components* items = static_cast<TESObjectMISC*>(base)->components;
            if (items) {
                Component* item = Begin(*items);
                Component* end = End(*items);
                for (; item != end; ++item) {
                    unsigned count = item->second;
                    if (item->first->cFormType == 8)
                        AggregateItemAndCount(fullCountsA, item->first, minimumOrCRC > count ? minimumOrCRC : count);
                }
            }
        } else if (BaseObject(arRef)->sInGameFormFlags & 1) {
            unsigned recipeID = 0;
            if (!Lookup(id, Workshop_ScrappableItemsMap_pTable, Workshop_ScrappableItemsMap_uiSize, Workshop_ScrappableItemsMap_pTerminator, recipeID, minimumOrCRC))
                Lookup(id, Workshop_BuildableItemsMap_pTable, Workshop_BuildableItemsMap_uiSize, Workshop_BuildableItemsMap_pTerminator, recipeID, minimumOrCRC);
            TESForm* form = recipeID ? TESForm_GetFormByNumericID(recipeID) : 0;
            BGSConstructibleObject* recipe = form && form->cFormType == 0x8f ?
                static_cast<BGSConstructibleObject*>(form) : 0;
            if (!recipe && !aIgnoreMods && IsInventoryItem(arRef)) {
                recipe = BGSConstructibleObject::FindRecipe(base);
                if (recipe && !recipe->keywords.HasKeyword(WorkbenchScrappableKeyword_pForm))
                    recipe = 0;
            }
            if (recipe) _processConstructibleObject(recipe);
        }
    }
    if (!aIgnoreMods) {
        BSExtraData* extra = arRef.spExtraList.pPtr->Get(0x35);
        if (extra) {
            ProcessMod process = {_processConstructibleObject};
            bool stop = false;
            ModVisitor visitor = {stop, process};
            VisitInstance visit = {visitor};
            BGSObjectInstanceExtra_ForEachModIndexData_lambda_b40b585f(extra, visit);
        }
    }
    Component* item = Empty(fullCountsA) ? 0 : static_cast<Component*>(fullCountsA.data);
    Component* end = fullCountsA.size ? static_cast<Component*>(fullCountsA.data) + fullCountsA.size : 0;
    for (; item != end; ++item) {
        if (!item->first) continue;
        unsigned count = AdjustScrapComponentCount(base, *item->first, item->second);
        count *= arRef.spExtraList.pPtr->GetCount();
        TESBoundObject* reward = item->first->IsBoundObject() ? static_cast<TESBoundObject*>(item->first) : 0;
        if (item->first->cFormType == 8) {
            TESBoundObject* scrap = static_cast<BGSComponent*>(item->first)->scrapItem;
            if (scrap) reward = scrap;
        }
        if (reward && count) AggregateItemAndCount(arFunc.rewards, reward, count);
    }
}
}
