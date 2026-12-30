// Functions of shared/tesforms/gameplay/TESConditionFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "types/ScrapHeap.h"

// @f4 0x1404d66a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:11106
// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pAllocator(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    ScrapHeap* pAllocator;
    void* data;
    uint32_t capacity;
};

// The BSTArrayBase constructor and destructor.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A BSTArray on the scrap heap.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray {
public:
    BSScrapArray() { BSTArrayBase_ctor(&base); }
    ~BSScrapArray()
    {
        if (allocator.data) {
            T* item = static_cast<T*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 BSUntypedPointerHandle
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->iBits = 0; }
    BSPointerHandle(const BSPointerHandle& other) { this->iBits = other.iBits; }
};

class Actor;

// src: PC_PDB_2019 TESForm, TESObjectREFR (the members this function reads)
class TESFileArray;
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    Actor* AsActor();

    TESFileArray* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019 Actor, f4decomp_symbols.json
class Actor : public TESObjectREFR {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// src: PC_PDB_2019 ProcessLists, f4decomp_symbols.json
class ProcessLists {
public:
    bool AreHostileActorsNear(BSScrapArray<BSPointerHandle<Actor> >* apHostileActorsArray);
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// src: PC_PDB_2019 ConditionCheckParams
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
};

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool IsLastHostileActorConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404d66a0
bool Script::IsLastHostileActorConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    Actor* pActor = arData.pActionRef ? arData.pActionRef->AsActor() : nullptr;
    if (pActor) {
        BSScrapArray<BSPointerHandle<Actor> > HostileActorArray;
        if (!BSTSingletonSDMBase_pinstanceS_ProcessLists->AreHostileActorsNear(&HostileActorArray)) {
            afReturnValue = 1.0f;
        } else if (HostileActorArray.base.size == 1 && HostileActorArray[0].iBits == pActor->GetActorHandle().iBits) {
            afReturnValue = 1.0f;
        }
    }
    return true;
}
