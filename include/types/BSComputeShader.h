// BSComputeShader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiRefObject.h"
#include "types/BSReloadShaderI.h"

class BSIStream;

class BSComputeShader : public NiRefObject, public BSReloadShaderI
{
public:
    virtual ~BSComputeShader();
    virtual void Run(unsigned int, unsigned int, unsigned int, unsigned int);
    unsigned int LoadTechniquesFromStream(BSIStream *);
    virtual void ReloadShaders(BSIStream *);
    void FreeComputeShaders();

    const char *pFXPFilename;   // 0x18
    __declspec(align(8)) uint8_t ComputeShaderMap[0x30];   // BSShaderTechniqueIDMap::MapType<BSGraphics::ComputeShader *>, 0x20
};   // 0x50
