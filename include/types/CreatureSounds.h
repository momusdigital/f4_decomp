// CreatureSounds: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BGSKeyword;
class BGSSoundDescriptorForm;
class BSFixedString;
struct CREATURE_SOUND;
class TESFile;

class TESNPC;
class CreatureSounds
{
public:
    bool LoadCreatureSoundV2(TESFile &, bool &);
    void Copy(CreatureSounds *);
    const BGSSoundDescriptorForm *PickCreatureSound(const BSFixedString &, const BGSKeyword *) const;

    BSTArray<CREATURE_SOUND,BSTArrayHeapAllocator> ConsciousLoopsA;   // 0x0
    bool StopLoopWhenUnconscious;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void InitCreatureSounds(TESNPC *);
    bool QStopLoopWhenUnconscious() const;
    static const BSFixedString &QAwakeTag();
};   // 0x20
