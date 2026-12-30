// Functions of bsshader/ImageSpaceEffectBokehDepthOfField in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142874c80  bsshader/ImageSpaceEffectBokehDepthOfField.cpp:36
// src: PC_PDB_2019 0x142874c80
// ImageSpaceEffectBokehDepthOfField::ImageSpaceEffectBokehDepthOfField: four texture slots and five options.

template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int uiNumElements);
};

template <class T, class TAlloc>
class NiTArray
{
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
    {
        m_usMaxSize = (unsigned short)uiMaxSize;
        m_usGrowBy = (unsigned short)uiGrowBy;
        m_usSize = 0;
        m_usESize = 0;
        if (m_usMaxSize > 0)
            m_pBase = TAlloc::Allocate(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual ~NiTArray();

    void SetSize(unsigned int uiMaxSize);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
        : NiTArray<T, NiTMallocInterface<T> >(uiMaxSize, uiGrowBy)
    {
    }
};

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

class ImageSpaceEffectOption : public ImageSpaceEffect
{
public:
    NiTPrimitiveArray<bool> m_kOptions;
};

class ImageSpaceEffectBokehDepthOfField : public ImageSpaceEffectOption
{
public:
    ImageSpaceEffectBokehDepthOfField();
    virtual ~ImageSpaceEffectBokehDepthOfField();
};

ImageSpaceEffectBokehDepthOfField::ImageSpaceEffectBokehDepthOfField()
{
    m_kTextures.SetSize(4);
    m_kOptions.SetSize(5);
}

// @f4 0x142b4d820  bsshader/ImageSpaceEffectBokehDepthOfField.cpp:30
namespace ns_init_bScreenSpaceBokeh {
// src: PC_PDB_2019 0x142b4d820: bScreenSpaceBokeh. One definition, two functions: its dynamic initializer 0x142b4d820 and its atexit
// destructor 0x142c0a830.
SettingT<INIPrefSettingCollection> bScreenSpaceBokeh("bScreenSpaceBokeh:ImageSpace", true);
}   // namespace ns_init_bScreenSpaceBokeh

// @f4 0x142c0a830
// src: PC_PDB_2019 0x142b4d820: bScreenSpaceBokeh. One definition, two functions: its dynamic initializer 0x142b4d820 and its atexit
// destructor 0x142c0a830.
SettingT<INIPrefSettingCollection> bScreenSpaceBokeh("bScreenSpaceBokeh:ImageSpace", true);
