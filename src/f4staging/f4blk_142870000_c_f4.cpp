// src/f4staging/f4blk_142870000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14287c1b0
namespace f4m_14287c1b0 {
class NiStream;

// The memory context this thread files its allocations under.  src: PC_PDB_2019 (enum name)
enum MEM_CONTEXT
{
    MC_UNK_5A = 0x5A
};

// Files the thread's allocations under one memory context for the life of the scope.  src: PC_PDB_2019 (class name)
class AutoMemContext
{
public:
    // src: PC_PDB_2019 0x1400078e0
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};
class NiTexture;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiObjectNET {
public:
    virtual void PostLinkObject(NiStream& stream);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

class NiProperty : public NiObjectNET {
};

class NiShadeProperty : public NiProperty {
};

class BSShaderProperty : public NiShadeProperty {
public:
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

class BSShaderManager {
public:
    static void GetTexture(const char* name, bool demand, NiPointer<NiTexture>& texture, bool normalMap, bool srgb, bool mipmaps);
};

class BSSkyShaderProperty : public BSShaderProperty {
public:
    virtual void PostLinkObject(NiStream& stream);

    uint64_t unk70;
    uint64_t unk78;
    NiPointer<NiTexture> spBaseTexture;   // +0x80
    uint64_t unk88;
    uint64_t unk90;
    BSFixedString BaseTextureName;        // +0x98
    uint64_t unkA0;
    uint32_t eSkyObjectType;              // +0xA8
};

// src: PC_PDB_2019 0x14287c1b0
void BSSkyShaderProperty::PostLinkObject(NiStream& stream)
{
    AutoMemContext context(MC_UNK_5A, false, 0, 0);
    NiObjectNET::PostLinkObject(stream);
    if (BaseTextureName.QLength() != 0 && eSkyObjectType != 3) {
        BSShaderManager::GetTexture(BaseTextureName.QString(), true, spBaseTexture, false, true, false);
    }
}
}   // namespace f4m_14287c1b0

// @f4 0x14287c730
namespace f4m_14287c730 {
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

// The constructors of the array bases are not declared in BSTArray.h yet; they are called by placeholder.
struct BSTArrayHeapAllocatorInit : BSTArrayHeapAllocator
{
    void FUN_141b10fd0();  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
};

struct BSTArrayBaseInit : BSTArrayBase
{
    void FUN_141b10d00();  // BSTArrayBase::BSTArrayBase
};

template <class T>
class BSTArray : public BSTArrayHeapAllocatorInit, public BSTArrayBaseInit
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocatorInit::FUN_141b10fd0();
        BSTArrayBaseInit::FUN_141b10d00();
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
}   // namespace f4m_14287c730

// @f4 0x14287c7d0
namespace f4m_14287c7d0 {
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
class ImageSpaceEffectParam
{
public:
    virtual ~ImageSpaceEffectParam();
};

class ImageSpaceTexture;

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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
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
}   // namespace f4m_14287c7d0
