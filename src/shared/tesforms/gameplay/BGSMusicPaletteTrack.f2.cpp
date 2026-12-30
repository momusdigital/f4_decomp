// Functions of shared/tesforms/gameplay/BGSMusicPaletteTrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1404b6b60  shared/tesforms/gameplay/BGSMusicPaletteTrack.cpp:275
class TESForm;
class BSIMusicTrack;

// The engine's dynamic array of layer tracks.  src: PDB 1.10.155
struct LayerTrackArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    bool empty() const { return base.size == 0; }
    BSIMusicTrack** data() const { return static_cast<BSIMusicTrack**>(allocator.data); }
};

// Iteration guard the original loop kept in memory.  src: reasoned
struct IterState
{
    volatile unsigned int marker;
};

// Base of the music tracks.  src: PDB 1.10.155
class BGSMusicTrack
{
public:
    virtual void InitItem(TESForm* apOwner);
    uint8_t unk08[0x10];
};

// src: PDB 1.10.155
class BGSMusicPaletteTrack : public BGSMusicTrack
{
public:
    virtual void InitItem(TESForm* apOwner);
    LayerTrackArray pLayersA[3];
    int pPlayingIndexA[3];
    float fDuration;
    float fFadeOutTime;
    uint64_t uiPlayTime;
    uint64_t uiPauseTime;
};

// The track initialiser handed to ForEachSubTrack.  src: PDB 1.10.155
struct InitTrackFunctor
{
    TESForm* pOwner;
};

void BGSMusicPaletteTrack_ForEachSubTrack_InitTrackFunctor(BGSMusicPaletteTrack* apTrack, InitTrackFunctor* apFunctor);

// src: PC_PDB_2019 0x1404b6b60
void BGSMusicPaletteTrack::InitItem(TESForm* apOwner)
{
    unsigned int iterFlags = 0;
    IterState state;
    state.marker = 0;

    InitTrackFunctor initTracks;
    initTracks.pOwner = apOwner;
    BGSMusicPaletteTrack_ForEachSubTrack_InitTrackFunctor(this, &initTracks);

    LayerTrackArray* pLayers = pLayersA;
    for (__int64 i = 3; i != 0; --i)
    {
        BSIMusicTrack** pCursor;
        if (pLayers->empty())
            pCursor = nullptr;
        else
            pCursor = pLayers->data();

        for (;;)
        {
            iterFlags |= 1u;
            unsigned int size = pLayers->base.size;
            BSIMusicTrack** pEnd;
            if (size == 0)
                pEnd = nullptr;
            else
                pEnd = pLayers->data() + size;
            bool bNotAtEnd = pCursor != pEnd;
            if ((iterFlags & 1u) != 0)
                iterFlags &= ~1u;
            if (!bNotAtEnd)
                break;

            if (pCursor[0] == nullptr)
            {
                unsigned int index = static_cast<unsigned int>(pCursor - pLayers->data());
                if (size == 1)
                {
                    if (pLayers->allocator.data != nullptr)
                    {
                        pLayers->base.size = 0;
                        pCursor = nullptr;
                        continue;
                    }
                }
                else
                {
                    pLayers->base.MoveItems(pLayers->allocator.data, index, index + 1, size - index - 1, 8);
                    --pLayers->base.size;
                }
                if (pLayers->base.size == 0)
                {
                    pCursor = nullptr;
                    continue;
                }
                pCursor = pLayers->data() + index;
                continue;
            }

            ++pCursor;
        }

        ++pLayers;
    }

    BGSMusicTrack::InitItem(apOwner);

    float fTrackDuration = fDuration;
    if (fTrackDuration < fFadeOutTime)
        fFadeOutTime = fTrackDuration;
}
