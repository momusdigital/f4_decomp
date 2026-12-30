// Functions of bsshader/ImageSpaceEffectGetHit in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/NiTMallocInterface.h"
#include "shared/NiTArray.h"
#include "shared/NiTPrimitiveArray.h"

// @f4 0x142899600  bsshader/ImageSpaceEffectGetHit.cpp:37
// src: PC_PDB_2019 0x142899600
// ImageSpaceEffectGetHit::ImageSpaceEffectGetHit: no data yet, two empty buffers and four texture slots.




class ImageSpaceTexture;

class ImageSpaceEffect
{
public:
    ImageSpaceEffect();
    virtual ~ImageSpaceEffect();

    char pad08[0x38];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > m_kTextures;
    char pad58[0xb0 - 0x58];
};

class NiTexture;
class ImageSpaceTexture
{
public:
    ImageSpaceTexture()
        : bIsRenderTarget(false), pTexture(0), iRenderTarget(-1), iDepthTarget(-1), iStencilTarget(-1), uiFilter(0),
          uiClamp(0), bAllocated(false)
    {
    }

    bool bIsRenderTarget;
    NiTexture* pTexture;
    int iRenderTarget;
    int iDepthTarget;
    int iStencilTarget;
    unsigned int uiFilter;
    unsigned int uiClamp;
    bool bAllocated;
};

class ImageSpaceEffectGetHit : public ImageSpaceEffect
{
public:
    ImageSpaceEffectGetHit();
    virtual ~ImageSpaceEffectGetHit();

    float* pfData;
    ImageSpaceTexture pBufferA[2];
};

ImageSpaceEffectGetHit::ImageSpaceEffectGetHit() : pfData(0)
{
    m_kTextures.SetSize(4);
}
