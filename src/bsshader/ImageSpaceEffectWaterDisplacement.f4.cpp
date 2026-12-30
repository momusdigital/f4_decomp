// Functions of bsshader/ImageSpaceEffectWaterDisplacement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPointer.h"
#include "shared/ImageSpaceEffectParam.h"
#include "shared/NiTMallocInterface.h"
#include "types/BSTriShape.h"
#include "types/ImageSpaceTexture.h"

// @f4 0x14288ed40  bsshader/ImageSpaceEffectWaterDisplacement.cpp:56




template <class T, class Allocator> class NiTArray
{
public:
    virtual ~NiTArray();
    void SetSize(unsigned int uiSize);
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

template <class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {};

class ImageSpaceEffect
{
public:
    ImageSpaceEffect();
    virtual ~ImageSpaceEffect();
    class EffectInput;

    // Member names in this base are inferred from their types and use.
    bool uiUnknown08; // meaning unknown
    bool uiUnknown09; // meaning unknown
    NiTPrimitiveArray<ImageSpaceEffect*> effects;
    NiTPrimitiveArray<ImageSpaceEffectParam*> parameters;
    NiTPrimitiveArray<ImageSpaceTexture*> textures;
    NiTPrimitiveArray<ImageSpaceTexture*> unknownTextures; // second texture array, meaning unknown
    NiTPrimitiveArray<EffectInput*> inputs;
    NiTPrimitiveArray<int*> indices;
    bool uiUnknownA0; // meaning unknown
    unsigned int uiUnknownA4; // meaning unknown
    bool uiUnknownA8; // meaning unknown
};

class ImageSpaceEffectWaterDisplacement : public ImageSpaceEffect
{
public:
    ImageSpaceEffectWaterDisplacement();
    NiPointer<BSTriShape> spPartialScreenTriShape;
    float fTime, fLastTime;
    float fTimeBetweenRipples, fTimeFromLastRipple;
    float fTimeBetweenSimulations, fTimeFromLastSimulation;
};

extern ImageSpaceEffectWaterDisplacement* ImageSpaceEffectWaterDisplacement_pInstance;
extern float ImageSpaceEffectWaterDisplacement_fBlendAmount;
extern float ImageSpaceEffectWaterDisplacement_RainVariables, ImageSpaceEffectWaterDisplacement_RainVariables_g, ImageSpaceEffectWaterDisplacement_RainVariables_b, ImageSpaceEffectWaterDisplacement_RainVariables_a;
extern float ImageSpaceEffectWaterDisplacement_WadingVariables, ImageSpaceEffectWaterDisplacement_WadingVariables_g, ImageSpaceEffectWaterDisplacement_WadingVariables_b, ImageSpaceEffectWaterDisplacement_WadingVariables_a;

// src: PC_PDB_2019 0x14288ed40
ImageSpaceEffectWaterDisplacement::ImageSpaceEffectWaterDisplacement()
{
    textures.SetSize(2);
    ImageSpaceEffectWaterDisplacement_pInstance = this;
    fTime = fLastTime = 0.0f;
    fTimeBetweenRipples = 0.1f;
    fTimeFromLastRipple = 0.1f;
    fTimeBetweenSimulations = 1.0f;
    fTimeFromLastSimulation = 0.0f;
    ImageSpaceEffectWaterDisplacement_fBlendAmount = 0.0f;
    ImageSpaceEffectWaterDisplacement_RainVariables = 0.1f;
    ImageSpaceEffectWaterDisplacement_RainVariables_g = 0.6f;
    ImageSpaceEffectWaterDisplacement_RainVariables_b = 0.985f;
    ImageSpaceEffectWaterDisplacement_RainVariables_a = 0.01f;
    ImageSpaceEffectWaterDisplacement_WadingVariables = 0.4f;
    ImageSpaceEffectWaterDisplacement_WadingVariables_g = 0.6f;
    ImageSpaceEffectWaterDisplacement_WadingVariables_b = 0.985f;
    ImageSpaceEffectWaterDisplacement_WadingVariables_a = 0.05f;
    spPartialScreenTriShape = 0;
}
