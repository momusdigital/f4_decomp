// Functions of game/magic/NonActorMagicTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"

// @f4 0x140c782e0  game/magic/NonActorMagicTarget.cpp:27
namespace ns_NonActorMagicTarget_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ActiveEffectList {
    ActiveEffectList() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// Something magic effects can be applied to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MagicTarget {
public:
    MagicTarget() : effects(0), dirty(false) {}
    virtual ~MagicTarget();

    void* effects;
    bool dirty;
};


// Magic effects on an object that is not an actor.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NonActorMagicTarget : public BSExtraData, public MagicTarget {
public:
    NonActorMagicTarget();

    ~NonActorMagicTarget();
    TESObjectREFR* ref;
    ActiveEffectList effectList;
    bool processing;
};

// src: modding community (Buffout 4 PDB)
NonActorMagicTarget::NonActorMagicTarget() : BSExtraData(0x32), processing(false)
{
    ref = 0;
}
}   // namespace ns_NonActorMagicTarget_ctor

// @f4 0x140c78350  game/magic/NonActorMagicTarget.cpp:33
namespace ns_NonActorMagicTarget_ctor_TESObjectREFR {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ActiveEffectList {
    ActiveEffectList() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// Something magic effects can be applied to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MagicTarget {
public:
    MagicTarget() : effects(0), dirty(false) {}
    virtual ~MagicTarget();

    void* effects;
    bool dirty;
};


// Magic effects on an object that is not an actor.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NonActorMagicTarget : public BSExtraData, public MagicTarget {
public:
    NonActorMagicTarget(TESObjectREFR* ref);

    ~NonActorMagicTarget();
    TESObjectREFR* ref;
    ActiveEffectList effectList;
    bool processing;
};

// src: modding community (Buffout 4 PDB)
NonActorMagicTarget::NonActorMagicTarget(TESObjectREFR* apTargetObject) : BSExtraData(0x32), processing(false)
{
    this->ref = apTargetObject;
}
}   // namespace ns_NonActorMagicTarget_ctor_TESObjectREFR
