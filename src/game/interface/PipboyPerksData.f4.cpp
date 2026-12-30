// Functions of game/interface/PipboyPerksData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "BSTEventSink.h"
#include "shared/PipboyDataGroup.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSPerk.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/TESDescription.h"
#include "types/TESConditionItem.h"

// @f4 0x140c334d0  game/interface/PipboyPerksData.cpp:78
namespace ns_PipboyPerksData_Populate {
// PipboyPerksData::Populate (0x140c334d0): listens for perk changes, empties the Pip-Boy perk data and refills it from
// every perk the game defines.

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The thread's current task, restored on scope exit.
extern __declspec(thread) uint32_t etMemContextS;

struct TaskScope
{
    explicit TaskScope(uint32_t auiTask) : uiSaved(etMemContextS) { etMemContextS = auiTask; }
    ~TaskScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it)
            {
                if (!arFunctor(*it))
                    break;
            }
        }
    }

    void Clear()
    {
        if (data)
            size = 0;
    }
};


template <class K, class V, class E, class A, int BLOCK, int FLAGS>
class BSTBTreePolicy
{
public:
    struct Node
    {
        K Keys[6];              // 00
        Node* pChildren[7];     // 30
        uint32_t uiCount;       // 68
        uint32_t uiPad6c;
        uint64_t uiPad70[2];
    };

    BSTBTreePolicy() : uiSize(0), uiOrder(6), pRoot(0), pCache(0) { pRoot = NewNode(); }
    ~BSTBTreePolicy();

    Node* NewNode()
    {
        Node* pNode = (Node*)kAllocator.Allocate(sizeof(Node));
        pNode->uiCount = 0;
        pNode->pChildren[0] = 0;
        return pNode;
    }

    A kAllocator;
    uint32_t uiSize;
    uint32_t uiOrder;
    Node* pRoot;            // 10
    void* pCache;
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry;

    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;
};


class TESDataHandler
{
public:
    char cPad000[0x950];
    BSTArray<BGSPerk*> Perks;   // 950
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;


template <class Event>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<Event>* apSink);
};

namespace PerkValueEvents
{
    struct PerkValueChangedEvent;
}

class PlayerCharacter
{
public:
    char cPad000[0x1c8];
    BSTEventSource<PerkValueEvents::PerkValueChangedEvent> PerkValueChangedSource;    // 1c8
};
extern PlayerCharacter* pPlayer_2;

class PipboyArray
{
public:
    void Clear();
};


class PipboyPerksData : public PipboyDataGroup, public BSTEventSink<PerkValueEvents::PerkValueChangedEvent>
{
public:
    virtual void Populate(bool abForce);

    PipboyArray* pPerksArray;           // a0
    BSTArray<const BGSPerk*> PerkA;     // a8
    BSTArray<const BGSPerk*> RankA;     // c0
};

// Adds each perk the player can see to the Pip-Boy perk data.
struct AddPerkFunctor
{
    AddPerkFunctor(BSTScrapSet<const BGSPerk*>& arAdded, PipboyPerksData* apData) : rAdded(arAdded), pData(apData) {}
    __forceinline BSContainer::ForEachResult operator()(BGSPerk* apPerk) const { return PipboyPerksData_lambda_81c2fc9a_operator_call(apPerk); }
    BSContainer::ForEachResult PipboyPerksData_lambda_81c2fc9a_operator_call(BGSPerk* apPerk) const;

    BSTScrapSet<const BGSPerk*>& rAdded;
    PipboyPerksData* pData;
};

// src: PC_PDB_2019 0x140c334d0
void PipboyPerksData::Populate(bool)
{
    TaskScope kScope(0x42);
    pPlayer_2->PerkValueChangedSource.RegisterSink(this);
    pPerksArray->Clear();
    PerkA.Clear();
    RankA.Clear();
    BSTScrapSet<const BGSPerk*> processedPerkChainRoots;
    {
        AddPerkFunctor kFunctor(processedPerkChainRoots, this);
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->Perks.ForEach(kFunctor);
    }
}
}   // namespace ns_PipboyPerksData_Populate

// @f4 0x140c33930  game/interface/PipboyPerksData.cpp:89
namespace ns_PipboyPerksData_lambda_81c2fc9a_operator_call {
class BSFixedStringCS {
  public:
    BSFixedStringCS(const char*);
    ~BSFixedStringCS();
    BSStringPool::Entry* pData;
};
class PipboyObject;
class PipboyArray;
class BGSPerk : public TESForm {
  public:
    void* fullNameComponent;
    void* strFullName;
    TESDescription description;
    void* iconComponent;
    const char* iconPath;
    struct PerkData {
        char trait, level, numRanks, playable, hidden;
    } Data;
    TESConditionItem* PerkConditions;
    BSTArray<void*, BSTArrayHeapAllocator> PerkEntries;
    BGSPerk* pNextPerk;
    BGSSoundDescriptorForm* pSound;
    BSFixedStringCS SWFFile;
};
class PipboyPerksData {
  public:
    char dataGroupAndEventSink[0xa0];
    PipboyArray& rPerkChains;
    BSTArray<const BGSPerk*, BSTArrayHeapAllocator> PerkChainRoots;
    BSTArray<PipboyObject*, BSTArrayHeapAllocator> PerksArray;
};
extern Actor* pPlayer_2;
extern BSFixedString PipboyPerksData_PerkChainNameKeySC, PipboyPerksData_PerkChainRankKeySC, PipboyPerksData_PerkChainMaxRankKeySC, PipboyPerksData_PerkChainClipKeySC, PipboyPerksData_PerkChainSWFFileKeySC,
    PipboyPerksData_PerkChainPerksKeySC, PipboyPerksData_PerkChainListVisibilityKeySC, PipboyPerksData_PerkDescriptionKeySC;
extern const char str_empty[];
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
class ActorValueInfo;
extern unsigned char Actor_GetPerkRank(Actor*, const BGSPerk*);
extern bool BGSPerk_IsPerkAttainable(const BGSPerk*, TESObjectREFR*);
extern PipboyObject& PipboyArray_CreateElement_PipboyObject(PipboyArray*);
extern void BGSPerk_GetSPECIALForPerk(const BGSPerk*, ActorValueInfo*&, unsigned&);
extern unsigned UIUtils_GetSPECIALIndex(const ActorValueInfo*);
extern const char* PipboyPerksData_GetPerkChainName(const BGSPerk*);
template <class T> class PipboyPrimitiveValue;
extern PipboyPrimitiveValue<BSFixedStringCS>& PipboyObject_CreateMember_BSFixedStringCS(PipboyObject*, const BSFixedString&,
                                                            const BSFixedStringCS&);
class PipboyValue {
  public:
    // The constructor takes its parent as a pointer-sized integer.
    explicit PipboyValue(uint64_t parent);
    virtual ~PipboyValue();
    unsigned id;
    PipboyObject* parent;
};
template <class T> class PipboyPrimitiveValue : public PipboyValue {
  public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    PipboyPrimitiveValue(PipboyObject* owner, T value)
        : PipboyValue(reinterpret_cast<uint64_t>(owner)), value(value) {}
    T value;
};
extern void PipboyObject_AddMember(PipboyObject*, const BSFixedString&, PipboyValue*);

// The allocation failure path returns null, so expose the reference result as a pointer.
// @f4-second-body 0x140c15550
PipboyPrimitiveValue<unsigned>* PipboyObject_CreateMember_unsigned_int(PipboyObject* self, const BSFixedString& arName,
                                              const unsigned& aValue) {
    auto* member = new PipboyPrimitiveValue<unsigned>(self, aValue);
    PipboyObject_AddMember(self, arName, member);
    return member;
}
extern PipboyPrimitiveValue<bool>& PipboyObject_CreateMember_bool_PipboyInventoryData(PipboyObject*, const BSFixedString&, const bool&);
extern PipboyArray& PipboyObject_CreateMember_PipboyArray(PipboyObject*, const BSFixedString&);
struct PerkDescription;
extern void TESDescription_GetDescription(const TESDescription*, PerkDescription*, const TESForm*);
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(PerkDescription*, const char*, unsigned __int64);
extern PipboyPrimitiveValue<PerkDescription>& PipboyObject_CreateMember_BSStringT_char_1_DynamicMemoryManagementPol(PipboyObject*, const BSFixedString&,
                                                            const PerkDescription&);
struct PerkDescription {
    char* pString;
    unsigned short sLen, sMaxLen;
    PerkDescription() : pString(0), sLen(0), sMaxLen(0) {}
    explicit PerkDescription(const char* text) : pString(0), sLen(0), sMaxLen(0) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(this, text, 0);
    }
    ~PerkDescription() {
        char* buffer = pString;
        if (buffer) {
            MemoryManager::Instance().Deallocate(buffer, false);
            pString = 0;
        }
    }
};
struct PerkSet {
    struct Node {
        const BGSPerk* keys[6];
        Node* children[7];
        unsigned count;
    };
    void* arena[2];
    Node* root;
    __forceinline bool contains(const BGSPerk* perk) const {
        for (Node* node = root; node;) {
            unsigned lo = 0, hi = node->count;
            if (hi) {
                do {
                    unsigned mid = (lo + hi) >> 1;
                    if (perk <= node->keys[mid])
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < node->count && node->keys[hi] == perk)
                    return true;
            }
            node = node->children[hi];
        }
        return false;
    }
};
extern bool BSTBTreePolicy_SetAtImpl_BGSPerk_BSTScrapSet(PerkSet*, const BGSPerk* const&, const BGSPerk* const&);

template <class T>
static inline void appendPerk(BSTArray<T, BSTArrayHeapAllocator>& array, T const& item,
                              bool checkIndex) {
    struct AppendFunctor {
        const void** vtable;
        BSTArrayHeapAllocator* allocator;
    };
    AppendFunctor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, &array};
    unsigned index = array.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                            array.capacity, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (!checkIndex || index != ~0u) {
        T* slot = static_cast<T*>(array.data) + index;
        if (slot)
            *slot = item;
    }
}
static inline bool testFormFlag(unsigned flags, unsigned bit) { return ((flags >> bit) & 1) != 0; }
struct PerkVisitor {
    PerkSet& visited;
    PipboyPerksData* data;
    unsigned operator()(BGSPerk* apForm) const;
};

// The closure captures the visited set and the data group in this order.
// src: PC_PDB_2019 0x140c33930
unsigned PerkVisitor::operator()(BGSPerk* apForm) const {
    if (testFormFlag(apForm->iFormFlags, 5))
        return true;
    unsigned highestPlayerPerkRank;
    unsigned rankCount = 0;
    const BGSPerk* prootPerk = 0;
    BGSPerk* next = apForm->pNextPerk;
    while (next && next->Data.level > apForm->Data.level)
        next = next->pNextPerk;
    if (next) {
        // A rank chain closes when the walk returns to its first perk.
        const BGSPerk* first = next;
        prootPerk = first;
        unsigned ownedRank = 0;
        do {
            ++rankCount;
            if (Actor_GetPerkRank(pPlayer_2, next))
                ownedRank = rankCount;
            next = next->pNextPerk;
        } while (next != first);
        highestPlayerPerkRank = ownedRank;
    } else {
        prootPerk = apForm;
        highestPlayerPerkRank = Actor_GetPerkRank(pPlayer_2, apForm);
        rankCount = static_cast<unsigned char>(apForm->Data.numRanks);
    }

    PipboyObject* chain;
    bool basePerk;
    ActorValueInfo* pSPECIALInfo;
    {
        const unsigned maxPerkRank = rankCount;
        if (!prootPerk || !maxPerkRank || prootPerk->Data.hidden || visited.contains(prootPerk) ||
            !BGSPerk_IsPerkAttainable(prootPerk, pPlayer_2))
            return true;
        chain = &PipboyArray_CreateElement_PipboyObject(&data->rPerkChains);
        pSPECIALInfo = 0;
        unsigned SPECIALValue = 0;
        BGSPerk_GetSPECIALForPerk(prootPerk, pSPECIALInfo, SPECIALValue);
        bool invalidIndex = UIUtils_GetSPECIALIndex(pSPECIALInfo) == ~0u;
        basePerk = SPECIALValue == 0 && !invalidIndex;
        PipboyObject_CreateMember_BSFixedStringCS(chain, PipboyPerksData_PerkChainNameKeySC, BSFixedStringCS(PipboyPerksData_GetPerkChainName(prootPerk)));
        PipboyObject_CreateMember_unsigned_int(chain, PipboyPerksData_PerkChainMaxRankKeySC, maxPerkRank);
    }
    PipboyObject_CreateMember_unsigned_int(chain, PipboyPerksData_PerkChainClipKeySC, prootPerk->GetFormID());
    PipboyObject_CreateMember_BSFixedStringCS(chain, PipboyPerksData_PerkChainSWFFileKeySC, prootPerk->SWFFile);
    PipboyObject_CreateMember_bool_PipboyInventoryData(chain, PipboyPerksData_PerkChainListVisibilityKeySC, !basePerk);
    PipboyObject_CreateMember_unsigned_int(chain, PipboyPerksData_PerkChainRankKeySC, highestPlayerPerkRank);

    PipboyArray& ranks = PipboyObject_CreateMember_PipboyArray(chain, PipboyPerksData_PerkChainPerksKeySC);
    const BGSPerk* current = prootPerk;
    for (unsigned rank = 0; rank < rankCount && current; ++rank) {
        PipboyObject& entry = PipboyArray_CreateElement_PipboyObject(&ranks);
        PerkDescription description;
        TESDescription_GetDescription(&current->description, &description, 0);
        PipboyObject_CreateMember_BSStringT_char_1_DynamicMemoryManagementPol(&entry, PipboyPerksData_PerkDescriptionKeySC,
                      PerkDescription(description.pString ? description.pString : str_empty));
        appendPerk(data->PerksArray, &entry, false);
        if (current->pNextPerk)
            current = current->pNextPerk;
    }
    BSTBTreePolicy_SetAtImpl_BGSPerk_BSTScrapSet(&visited, prootPerk, prootPerk);
    appendPerk(data->PerkChainRoots, prootPerk, true);
    return true;
}
}   // namespace ns_PipboyPerksData_lambda_81c2fc9a_operator_call
