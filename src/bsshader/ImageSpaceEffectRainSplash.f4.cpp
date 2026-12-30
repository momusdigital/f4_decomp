// Functions of bsshader/ImageSpaceEffectRainSplash in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include "types/ImageSpaceTexture.h"
#include "types/ImageSpaceEffectParam.h"

// @f4 0x14287c730  bsshader/ImageSpaceEffectRainSplash.cpp:48
namespace ns_ImageSpaceEffectRainSplash_ctor {
// src: PC_PDB_2019 0x14287c730
// ImageSpaceEffectRainSplash::ImageSpaceEffectRainSplash: three texture slots, three options, no splash sizes yet.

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

// The constructors of the array bases are not declared in BSTArray.h yet; they are called by placeholder.
struct BSTArrayHeapAllocatorInit : BSTArrayHeapAllocator
{
    void BSTArrayHeapAllocator_ctor();  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
};

struct BSTArrayBaseInit : BSTArrayBase
{
    void BSTArrayBase_ctor();  // BSTArrayBase::BSTArrayBase
};

template <class T>
class BSTArray : public BSTArrayHeapAllocatorInit, public BSTArrayBaseInit
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocatorInit::BSTArrayHeapAllocator_ctor();
        BSTArrayBaseInit::BSTArrayBase_ctor();
    }
};

class ImageSpaceEffectRainSplash : public ImageSpaceEffectOption
{
public:
    struct SplashSize
    {
        float fSize;
    };

    ImageSpaceEffectRainSplash();
    virtual ~ImageSpaceEffectRainSplash();

    BSTArray<BSTArray<SplashSize> > SplashSizes;
    __m128 RainDir;
    unsigned int NextSlot;
};

ImageSpaceEffectRainSplash::ImageSpaceEffectRainSplash() : NextSlot(0)
{
    m_kTextures.SetSize(3);
    m_kOptions.SetSize(3);
}
}   // namespace ns_ImageSpaceEffectRainSplash_ctor

// @f4 0x14287c7d0  bsshader/ImageSpaceEffectRainSplash.cpp:57
namespace ns_ImageSpaceEffectRainSplash_dtor {
// src: PC_PDB_2019 0x141b3d920
void NiFree(void* memory);

// src: RTTI (NiTArray<bool, NiTMallocInterface<bool> >)
template <class T> class NiTMallocInterface
{
public:
    static void Deallocate(T* memory) { NiFree(memory); }
};

// src: RTTI
template <class T, class TAlloc> class NiTArray
{
public:
    virtual ~NiTArray() { TAlloc::Deallocate(m_pBase); }

    T GetAt(unsigned short index) const { return m_pBase[index]; }

    void SetAt(unsigned short index, const T& element)
    {
        if (index >= m_usSize)
        {
            m_usSize = index + 1;
            if (element != T(0))
                m_usESize++;
        }
        else
        {
            if (element != T(0))
            {
                if (m_pBase[index] == T(0))
                    m_usESize++;
            }
            else
            {
                if (m_pBase[index] != T(0))
                    m_usESize--;
            }
        }
        m_pBase[index] = element;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: RTTI
template <class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
};

// src: RTTI (class key)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();
};



// src: RTTI
class ImageSpaceEffect
{
public:
    // src: PC_PDB_2019 0x1428ce190
    virtual ~ImageSpaceEffect();

    bool m_bIsActive;                                          // src: modding community
    bool m_bParamsChanged;                                     // src: modding community
    NiTPrimitiveArray<ImageSpaceEffect*> m_EffectList;         // src: modding community
    NiTPrimitiveArray<ImageSpaceEffectParam*> m_EffectParamList; // src: modding community
    NiTPrimitiveArray<ImageSpaceTexture*> m_Textures;          // src: modding community
    uint64_t unk58;
    uint64_t pVSTextures_m_pBase;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t pEffectInputs_m_pBase;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t pEffectOutput_m_pBase;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
};

// src: RTTI
class ImageSpaceEffectRainSplash : public ImageSpaceEffect
{
public:
    struct SplashSize;

    // src: PC_PDB_2019 0x14287c7d0
    virtual ~ImageSpaceEffectRainSplash();

    NiTPrimitiveArray<bool> unkB0;
    BSTArray<BSTArray<SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> unkC8;
};

// src: PC_PDB_2019 0x14287c7d0
ImageSpaceEffectRainSplash::~ImageSpaceEffectRainSplash()
{
    if (m_EffectParamList.GetAt(0))
    {
        delete m_EffectParamList.GetAt(0);
        m_EffectParamList.SetAt(0, 0);
    }
    if (m_EffectParamList.GetAt(1))
    {
        delete m_EffectParamList.GetAt(1);
        m_EffectParamList.SetAt(1, 0);
    }
    if (m_EffectParamList.GetAt(2))
    {
        delete m_EffectParamList.GetAt(2);
        m_EffectParamList.SetAt(2, 0);
    }
}
}   // namespace ns_ImageSpaceEffectRainSplash_dtor

// @f4 0x142b4df30  bsshader/ImageSpaceEffectRainSplash.cpp:34
namespace ns_init_bRainSplash {
// src: PC_PDB_2019 0x142b4df30: bRainSplash. One definition, two functions: its dynamic initializer 0x142b4df30 and its atexit
// destructor 0x142c0ac30.
SettingT<INISettingCollection> bRainSplash("bRainSplash", false);
}   // namespace ns_init_bRainSplash

// @f4 0x142b4e0e0  bsshader/ImageSpaceEffectRainSplash.cpp:35
namespace ns_init_uMaxRainSplashPerFrame {
// src: PC_PDB_2019 0x142b4e0e0: uMaxRainSplashPerFrame. One definition, two functions: its dynamic initializer 0x142b4e0e0 and its atexit
// destructor 0x142c0ad30.
SettingT<INISettingCollection> uMaxRainSplashPerFrame("uMaxRainSplashPerFrame", 32u);
}   // namespace ns_init_uMaxRainSplashPerFrame

// @f4 0x142b4e140  bsshader/ImageSpaceEffectRainSplash.cpp:36
namespace ns_init_uRainSplashBufferSize {
// src: PC_PDB_2019 0x142b4e140: uRainSplashBufferSize. One definition, two functions: its dynamic initializer 0x142b4e140 and its atexit
// destructor 0x142c0ad70.
SettingT<INISettingCollection> uRainSplashBufferSize("uRainSplashBufferSize", 16u);
}   // namespace ns_init_uRainSplashBufferSize

// @f4 0x142c0ac30
// src: PC_PDB_2019 0x142b4df30: bRainSplash. One definition, two functions: its dynamic initializer 0x142b4df30 and its atexit
// destructor 0x142c0ac30.
SettingT<INISettingCollection> bRainSplash("bRainSplash", false);

// @f4 0x142c0ac70
// src: PC_PDB_2019 0x142b4df90: fDensityDistModifier. One definition, two functions: its dynamic initializer 0x142b4df90 and its atexit
// destructor 0x142c0ac70.
SettingT<INISettingCollection> fDensityDistModifier("fDensityDistModifier", 0.089f);

// @f4 0x142c0acb0
// src: PC_PDB_2019 0x142b4e000: fMaxSplashSize. One definition, two functions: its dynamic initializer 0x142b4e000 and its atexit
// destructor 0x142c0acb0.
SettingT<INISettingCollection> fMaxSplashSize("fMaxSplashSize", 8.0f);

// @f4 0x142c0acf0
// src: PC_PDB_2019 0x142b4e070: fMinSplashSize. One definition, two functions: its dynamic initializer 0x142b4e070 and its atexit
// destructor 0x142c0acf0.
SettingT<INISettingCollection> fMinSplashSize("fMinSplashSize", 3.0f);

// @f4 0x142c0ad30
// src: PC_PDB_2019 0x142b4e0e0: uMaxRainSplashPerFrame. One definition, two functions: its dynamic initializer 0x142b4e0e0 and its atexit
// destructor 0x142c0ad30.
SettingT<INISettingCollection> uMaxRainSplashPerFrame("uMaxRainSplashPerFrame", 32u);

// @f4 0x142c0ad70
namespace ns_atexit_uRainSplashBufferSize {
// src: PC_PDB_2019 0x142b4e140: uRainSplashBufferSize. One definition, two functions: its dynamic initializer 0x142b4e140 and its atexit
// destructor 0x142c0ad70.
SettingT<INISettingCollection> uRainSplashBufferSize("uRainSplashBufferSize", 16u);
}   // namespace ns_atexit_uRainSplashBufferSize
