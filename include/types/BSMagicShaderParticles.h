// BSMagicShaderParticles: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"

class NiNode;
class TESObjectREFR;

class BSMagicShaderParticles
{
public:
    void Load(const char *, bool);
    void Apply(NiNode *, unsigned int);
    void Apply(TESObjectREFR *, unsigned int);
    void Remove();
    void Stop();

    __declspec(align(8)) uint8_t spProtoSystem[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo, 0x0
    NiPointer<NiNode> spParticlesRoot;   // 0x8
    bool bHasData;   // 0x10
    bool bAttached;   // 0x11
    bool bStopped;   // 0x12
    bool bUseSizeAdjustments;   // 0x13
    void *pFilter;   // function *, 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QReady() const;
    void Update3D(NiNode &);
    NiNode *QParticleRoot() const;
};   // 0x20
