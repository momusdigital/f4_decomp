// BGSAudioEffectChain: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "shared/BSIAudioEffectChain.h"
#include "shared/BSIAudioEffectParameters.h"

class TESFile;

class BGSAudioEffectChain : public TESForm, public BSIAudioEffectChain
{
public:
    virtual ~BGSAudioEffectChain();
    virtual void ClearData();
    virtual bool Load(TESFile *);

    BSTArray<BSIAudioEffectParameters *,BSTArrayHeapAllocator> EffectA;   // 0x28
};   // 0x40
