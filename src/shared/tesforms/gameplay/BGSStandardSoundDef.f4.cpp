// Functions of shared/tesforms/gameplay/BGSStandardSoundDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "shared/TESCondition.h"

// @f4 0x1404c1a40  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:91
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BSResource {
struct ID;
}

class BGSSoundOutput;
class BGSSoundCategory;

class BGSSoundDescriptor
{
public:
    BGSSoundDescriptor() : pCategory(0), uiAlternates(0) {}
    virtual ~BGSSoundDescriptor();

    BGSSoundCategory* pCategory;
    unsigned int uiAlternates;
};

class BGSStandardSoundDef : public BGSSoundDescriptor
{
public:
    struct PlaybackData
    {
        PlaybackData() : cFrequencyShift(0), cFrequencyVariance(0), ucPriority(0x80), ucdBVariance(0), usStaticAttenuation(0) {}

        char cFrequencyShift;
        char cFrequencyVariance;
        unsigned char ucPriority;
        unsigned char ucdBVariance;
        unsigned short usStaticAttenuation;
    };

    class SoundPlaybackCharacteristics
    {
    public:
        virtual ~SoundPlaybackCharacteristics();

        PlaybackData Data;
    };

    BGSStandardSoundDef();
    virtual ~BGSStandardSoundDef();

    BSTArray<BSResource::ID> FileA;
    SoundPlaybackCharacteristics Playback;
    TESCondition* pConditions;
    BGSSoundOutput* pOutputModel;
    unsigned int uiFlags;
    unsigned int uiLastResolvedTo;
};

// src: PC_PDB_2019 0x1404c1a40
BGSStandardSoundDef::BGSStandardSoundDef()
    : pConditions(0), pOutputModel(0), uiFlags(0), uiLastResolvedTo(0xFFFFFFFF)
{
}
