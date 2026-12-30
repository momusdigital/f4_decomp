// BSParticleShaderEmitter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiRefObject.h"

class BSParticleShaderProperty;
class NiAVObject;
class NiPoint3;

class BSParticleShaderEmitter : public NiRefObject
{
public:
    // src: PC_PDB_2019
    enum EMITTER_TYPE
    {
        EMIT_GEOMETRY,
        EMIT_COLLISION,
        EMIT_RAY,
        EMIT_ENVCUBESNOW,
        EMIT_ENVCUBERAIN,
        EMIT_TOTAL,
    };

    virtual ~BSParticleShaderEmitter();
    virtual NiAVObject *GetBoundsObject() const;
    virtual bool Generate(bool, NiPoint3 &, NiPoint3 &);
    void InitParticleData();
    void UpdateParticles(float);
    void InitParticle(unsigned int, NiPoint3 &, NiPoint3 &);

    BSParticleShaderProperty *pProperty;   // 0x10
    unsigned short uiEmitterType;   // 0x18
    unsigned short uiParticleCount;   // 0x1a
    float fAlpha;   // 0x1c
    float fGenerateRemainder;   // 0x20
    float fMaxParticleRatio;   // 0x24
    void *pTextureAnims;   // BSParticleShaderEmitter::TextureAnimInfo *, 0x28
    __declspec(align(8)) uint8_t InstanceDataA[0xea0];   // BSParticleShaderEmitter::ParticleData[3744], 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int QType() const;
};   // 0xed0
