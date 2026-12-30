#pragma once
#include "f4_common.h"

class BSGeometry;
class BSIStream;
class BSShaderProperty;
class NiAlphaProperty;
class NiTexture;
class BSShader { public: virtual ~BSShader(); char shaderState[0x110];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int GetAlphaBlendMode(const NiAlphaProperty *, BSShaderProperty *);
    void SetupGeometryAlphaBlending(const NiAlphaProperty *, BSShaderProperty *);
    void SetupBoneMatrices(const BSGeometry &, float *, float *, unsigned int);
    void FlushBoneMatrices(const BSGeometry &);
    void Load(BSIStream *);
    static void *QBSGraphicsTexture(NiTexture *);
    void DeleteShaders();
    bool BeginTechnique(unsigned int, unsigned int, unsigned int, unsigned int);
    bool BeginTechniqueCS(unsigned int);
    void EndTechnique() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void InvalidateSkinInstance();
};
