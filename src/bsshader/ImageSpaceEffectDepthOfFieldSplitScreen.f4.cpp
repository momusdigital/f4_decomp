// Functions of bsshader/ImageSpaceEffectDepthOfFieldSplitScreen in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/NiTMallocInterface.h"
#include "shared/ImageSpaceEffectParam.h"
#include "types/BSTriShape.h"

// @f4 0x1428d1680  bsshader/ImageSpaceEffectDepthOfFieldSplitScreen.cpp:39

template <class T, class Alloc>
class NiTArray {
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
    {
        m_usMaxSize = static_cast<unsigned short>(uiMaxSize);
        m_usGrowBy = static_cast<unsigned short>(uiGrowBy);
        m_usSize = 0;
        m_usESize = 0;
        if (m_usGrowBy == 0)
            m_usGrowBy = 1;
        m_pBase = 0;
    }
    virtual ~NiTArray();
    void SetSize(unsigned int uiMaxSize);

    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
        : NiTArray<T, NiTMallocInterface<T> >(uiMaxSize, uiGrowBy) {}
    virtual ~NiTPrimitiveArray();
};

class ImageSpaceManager;
class ImageSpaceEffect;

class NiTexture;
class ImageSpaceTexture {
public:
    bool bForceAniso;
    NiTexture* pTexture;
    int iRenderTarget, iDepthBuffer, iStencilBuffer;
    unsigned int iFilterMode, iClampMode;
    bool bAcquiredTarget;
    ImageSpaceTexture()
        : bForceAniso(false), pTexture(0), iRenderTarget(-1), iDepthBuffer(-1), iStencilBuffer(-1),
          iFilterMode(0), iClampMode(0), bAcquiredTarget(false) {}
};

class ImageSpaceEffect {
public:
    struct EffectInput { int index, mode; };
    ImageSpaceEffect();
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);

    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures, pVSTextures;
    NiTPrimitiveArray<EffectInput*> pEffectInputs;
    NiTPrimitiveArray<int*> pEffectOutput;
    bool bIsComputeShader;
    unsigned int iNbOutput;
    bool bUseDynamicResolution;
};

class ImageSpaceEffectOption : public ImageSpaceEffect {
public:
    ImageSpaceEffectOption() {}
    virtual ~ImageSpaceEffectOption();
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);

    NiTPrimitiveArray<bool> pEffectOn;
};

class ImageSpaceEffectDepthOfFieldSplitScreen : public ImageSpaceEffectOption {
public:
    ImageSpaceEffectDepthOfFieldSplitScreen();
    virtual ~ImageSpaceEffectDepthOfFieldSplitScreen();
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
    void DoStandard();

    ImageSpaceTexture MaskBuffer;
    ImageSpaceTexture pBufferA[5];
};

// src: PC_PDB_2019 0x1428d1680
ImageSpaceEffectDepthOfFieldSplitScreen::ImageSpaceEffectDepthOfFieldSplitScreen()
{
    pTextures.SetSize(8);
    pEffectOn.SetSize(7);
    DoStandard();
}
