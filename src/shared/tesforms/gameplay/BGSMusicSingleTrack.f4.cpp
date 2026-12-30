// Functions of shared/tesforms/gameplay/BGSMusicSingleTrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "shared/TESCondition.h"

// @f4 0x1404b8e30  shared/tesforms/gameplay/BGSMusicSingleTrack.cpp:107
// Constructor of a music track that plays a single sound, with its list of cue points.

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator& allocator);
void BSTArrayBase_ctor(BSTArrayBase& base);
void BSTArrayBase_InitialReserve(BSTArrayBase& base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);

struct BSSoundHandle {
    uint32_t iSoundID;
    uint16_t flags;
};

struct CueArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ID {
    void* a;
    void* b;
    ID() : a(0), b(0) {}
};

class BGSMusicTrack {
public:
    BGSMusicTrack();
    virtual ~BGSMusicTrack();
    void* unk08;
    TESCondition* pConditions;
};

class BGSMusicSingleTrack : public BGSMusicTrack {
public:
    BGSMusicSingleTrack();
    virtual ~BGSMusicSingleTrack();

    ID unk18;
    void* unk28;
    CueArray cues;
    void* unk48;
    uint32_t uiLastKnownPlaybackPosition;
    void* pLoopData;
    BSSoundHandle first;
    BSSoundHandle second;
};

static inline void Reset(BSSoundHandle* t)
{
    t->flags = 0;
    t->iSoundID = 0xffffffff;
}

// src: RTTI (class name and vtable)
BGSMusicSingleTrack::BGSMusicSingleTrack()
{
    unk28 = 0;
    CueArray* c = &cues;
    BSTArrayHeapAllocator_ctor(c->allocator);
    BSTArrayBase_ctor(c->base);
    c->base.size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&c->allocator);
    BSTArrayBase_InitialReserve(c->base, &functor, 0, 4);
    unk48 = 0;
    uiLastKnownPlaybackPosition = 0;
    pLoopData = 0;
    Reset(&first);
    Reset(&second);
}
