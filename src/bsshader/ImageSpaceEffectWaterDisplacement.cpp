// Functions of bsshader/ImageSpaceEffectWaterDisplacement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "types/MemoryManager.h"

// @f4 0x14288ee50  bsshader/ImageSpaceEffectWaterDisplacement.cpp:85
namespace ns_ImageSpaceEffectWaterDisplacement_dtor {
// An effect parameter; its deleting destructor lives in virtual slot 0.
// src: PDB 1.10.155
struct ImageSpaceEffectParam {
    virtual void dtr_ImageSpaceEffectParam(int flags) = 0;
};

// Reference-counted shape; slot 1 releases the object when the count reaches zero.
// src: PDB 1.10.155
struct BSTriShape {
    virtual void dtr_BSTriShape() = 0;
    virtual void DeleteThis() = 0;
    volatile long m_uiRefCount;
};

struct EffectParamArray {
    void* vftable;
    ImageSpaceEffectParam** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

struct ImageSpaceEffectWaterDisplacement {
    void* vftable;
    bool bIsActive;
    bool bParamsChanged;
    char pad0[6];
    EffectParamArray pEffectList;
    EffectParamArray pEffectParamList;
    char pad1[0x70];
    BSTriShape* spPartialScreenTriShape;

    ~ImageSpaceEffectWaterDisplacement();  // src: PDB 1.10.155
};

extern "C" unsigned char ImageSpaceEffectWaterDisplacement_vftable[];
extern "C" void ImageSpaceEffect_dtor(void* thisPtr);

ImageSpaceEffectWaterDisplacement::~ImageSpaceEffectWaterDisplacement()
{
    vftable = ImageSpaceEffectWaterDisplacement_vftable;

    for (unsigned int i = 0; i < 9; ++i) {
        ImageSpaceEffectParam* param = pEffectParamList.m_pBase[i];
        if (param != nullptr) {
            param->dtr_ImageSpaceEffectParam(1);
            if (i >= pEffectParamList.m_usSize) {
                pEffectParamList.m_usSize = static_cast<uint16_t>(i + 1);
            } else {
                if (pEffectParamList.m_pBase[i] != nullptr) {
                    --pEffectParamList.m_usESize;
                }
            }
            pEffectParamList.m_pBase[i] = nullptr;
        }
    }

    BSTriShape* shape = spPartialScreenTriShape;
    if (shape != nullptr) {
        uint32_t newRefCount = _InterlockedDecrement(&shape->m_uiRefCount);
        if (newRefCount == 0) {
            shape->DeleteThis();
        }
    }

    ImageSpaceEffect_dtor(this);
}
}   // namespace ns_ImageSpaceEffectWaterDisplacement_dtor

// @f4 0x14288ef10  bsshader/ImageSpaceEffectWaterDisplacement.cpp:98
namespace ns_ImageSpaceEffectWaterDisplacement_Setup {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int* state);
void* MemoryManager_Allocate(MemoryManager*, size_t size, unsigned alignment, bool aligned);

struct ShaderPass { char passState[0xc]; bool useRenderTarget; };
struct ShaderBase {
    char shaderState[0x118];
};
struct ImageSpaceEffect { const void* dispatch; };
struct ImageShader : ShaderBase, ImageSpaceEffect {
    char effectState[0xa0];
    bool enabled;
    char textureState[0x2f];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
struct ImageSpaceManager {
    char managerState[0x18];
    ImageSpaceEffect** pEffectList_m_pBase;
};
struct PassArray {
    ShaderPass** entries;
    unsigned short capacity, size, occupied, growBy;

    void SetAt(unsigned short index, ShaderPass* pass) {
        if (index >= size) {
            size = index + 1;
            if (pass) ++occupied;
        } else if (pass) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = pass;
    }
};
struct RenderTargets {
    const void* dispatch;
    void** entries;
    unsigned short capacity, size, occupied, growBy;
};
struct ImageSpaceEffectWaterDisplacement {
    char effectState[0x30];
    PassArray passes;
    RenderTargets pTextures;
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*, unsigned textures, unsigned targets);
void ImageSpaceEffect_SetEffectCount(ImageSpaceEffectWaterDisplacement*, unsigned passCount);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(RenderTargets*, unsigned count);
void ImageSpaceEffect_SetEffect(ImageSpaceEffectWaterDisplacement*, unsigned index, ImageSpaceEffect& shader, ShaderPass* pass, unsigned flags);

static inline ShaderPass* NewShaderPass() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x90, 0, false);
    return storage ? ImageSpaceShaderParam_ctor(storage) : 0;
}

void ImageSpaceEffectWaterDisplacement_Setup(ImageSpaceEffectWaterDisplacement* effect, ImageSpaceManager* apManager)
{
    ImageSpaceEffect_SetEffectCount(effect, 9);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&effect->pTextures, 2);
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[141]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(0, pass);
        ImageSpaceEffect_SetEffect(effect, 0, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[142]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(1, pass);
        ImageSpaceEffect_SetEffect(effect, 1, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[143]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(2, pass);
        ImageSpaceEffect_SetEffect(effect, 2, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[144]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(3, pass);
        ImageSpaceEffect_SetEffect(effect, 3, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[145]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(4, pass);
        ImageSpaceEffect_SetEffect(effect, 4, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[146]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(5, pass);
        ImageSpaceEffect_SetEffect(effect, 5, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[147]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(6, pass);
        ImageSpaceEffect_SetEffect(effect, 6, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[148]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(7, pass);
        ImageSpaceEffect_SetEffect(effect, 7, *shader, pass, 0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(apManager->pEffectList_m_pBase[149]);
        shader->enabled = false;
        ImageSpaceShaderParam_ResizeConstantGroup(pass, shader->textureCount - 1, shader->targetCount);
        pass->useRenderTarget = false;
        effect->passes.SetAt(8, pass);
        ImageSpaceEffect_SetEffect(effect, 8, *shader, pass, 0);
    }
}
}   // namespace ns_ImageSpaceEffectWaterDisplacement_Setup

// @f4 0x14288ff60  bscore/BSTArray.inl:56
namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_ctor_uint {

// The functor handed to BSTArrayBase::InitialReserve: the allocator functor's vtable pointer and
// the allocator whose heap block gets reserved.  src: PDB 1.10.155
struct AllocatorFunctor {
    const void* vftable;               // 0x00
    BSTArrayHeapAllocator* allocator;  // 0x08
};

// BSTArray<NiPoint2, BSTArrayHeapAllocator>: the allocator's block first, the element count at 0x10.
// src: PDB 1.10.155
struct BSTArrayNiPoint2 {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   unsigned int aiReserveSize, unsigned int aiItemSize);

// BSTArray<NiPoint2, BSTArrayHeapAllocator>::BSTArray(unsigned int aiReserveSize)
// src: PDB 1.10.155
BSTArrayNiPoint2* BSTArray_NiPoint2_BSTArrayHeapAllocator_ctor_uint(BSTArrayNiPoint2* array, unsigned int aiReserveSize)
{
    AllocatorFunctor functor;

    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &array->allocator;
    BSTArrayBase_InitialReserve(&array->base, (BSTArrayBase::IAllocatorFunctor*)&functor, aiReserveSize, 8);
    return array;
}
}   // namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_ctor_uint

// @f4 0x14288ffc0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectWaterDisplacement_dtor(void*, int);

void* ImageSpaceEffectWaterDisplacement_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectWaterDisplacement_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x142890030  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_NiPoint2_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_NiPoint2_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_InitialReserve

// @f4 0x142890070  bsshader/ImageSpaceEffectWaterDisplacement.h:76
class ImageSpaceEffectWaterDisplacement;

bool ImageSpaceEffectWaterDisplacement_IsActive(const ImageSpaceEffectWaterDisplacement*)
{
    return true;
}

// @f4 0x142890080  bsshader/ImageSpaceEffectWaterDisplacement.h:73
namespace ns_ImageSpaceEffectWaterDisplacement_Shutdown {
class ImageSpaceEffectWaterDisplacement {
public:
    virtual void Shutdown();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectWaterDisplacement::Shutdown()
{
}
}   // namespace ns_ImageSpaceEffectWaterDisplacement_Shutdown

// @f4 0x142b4e400  bsshader/ImageSpaceEffectWaterDisplacement.cpp:48
extern int NiColorA_BLACK;
extern int NiColorA_BLACK_g;
extern int NiColorA_BLACK_b;
extern int NiColorA_BLACK_a;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowOne;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowOne_g;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowOne_b;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowOne_a;

int init_ImageSpaceEffectWaterDisplacement_TransMatrixRowOne()
{
    ImageSpaceEffectWaterDisplacement_TransMatrixRowOne = NiColorA_BLACK;
    ImageSpaceEffectWaterDisplacement_TransMatrixRowOne_g = NiColorA_BLACK_g;
    ImageSpaceEffectWaterDisplacement_TransMatrixRowOne_b = NiColorA_BLACK_b;
    ImageSpaceEffectWaterDisplacement_TransMatrixRowOne_a = NiColorA_BLACK_a;
    return NiColorA_BLACK_a;
}

// @f4 0x142b4e440  bsshader/ImageSpaceEffectWaterDisplacement.cpp:49
extern int NiColorA_BLACK;
extern int NiColorA_BLACK_g;
extern int NiColorA_BLACK_b;
extern int NiColorA_BLACK_a;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo_g;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo_b;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo_a;

int init_ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo()
{
    ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo = NiColorA_BLACK;
    ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo_g = NiColorA_BLACK_g;
    ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo_b = NiColorA_BLACK_b;
    ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo_a = NiColorA_BLACK_a;
    return NiColorA_BLACK_a;
}

// @f4 0x142b4e480  bsshader/ImageSpaceEffectWaterDisplacement.cpp:40
namespace ns_init_ImageSpaceEffectWaterDisplacement_fDisplaceOffset {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char ImageSpaceEffectWaterDisplacement_fDisplaceOffset[];
extern unsigned char ImageSpaceEffectWaterDisplacement_fDisplaceOffset_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ImageSpaceEffectWaterDisplacement_fDisplaceOffset();

void init_ImageSpaceEffectWaterDisplacement_fDisplaceOffset()
{
    BSTArrayHeapAllocator_ctor(ImageSpaceEffectWaterDisplacement_fDisplaceOffset);
    BSTArrayBase_ctor(ImageSpaceEffectWaterDisplacement_fDisplaceOffset_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = ImageSpaceEffectWaterDisplacement_fDisplaceOffset;
        BSTArrayBase_InitialReserve(ImageSpaceEffectWaterDisplacement_fDisplaceOffset_iSize, &tmp, 8 + 0x18, 8);
    }
    atexit_atonexit(atexit_ImageSpaceEffectWaterDisplacement_fDisplaceOffset);
}
}   // namespace ns_init_ImageSpaceEffectWaterDisplacement_fDisplaceOffset

// @f4 0x142b4e4e0  bsshader/ImageSpaceEffectWaterDisplacement.cpp:41
namespace ns_init_ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset[];
extern unsigned char ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset();

void init_ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset()
{
    BSTArrayHeapAllocator_ctor(ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset);
    BSTArrayBase_ctor(ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset;
        BSTArrayBase_InitialReserve(ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset_iSize, &tmp, 8 + 0x18, 8);
    }
    atexit_atonexit(atexit_ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset);
}
}   // namespace ns_init_ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset

// @f4 0x142c0af00
namespace ns_atexit_ImageSpaceEffectWaterDisplacement_fDisplaceOffset {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ManagedArray
{
    ArrayStorage storage;
    uint32_t count;
};

extern ManagedArray ImageSpaceEffectWaterDisplacement_fDisplaceOffset;

void BSTArray_NiPoint2_BSTArrayHeapAllocator_DestructItems(ManagedArray* array, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

void atexit_ImageSpaceEffectWaterDisplacement_fDisplaceOffset()
{
    if (ImageSpaceEffectWaterDisplacement_fDisplaceOffset.storage.entries)
    {
        BSTArray_NiPoint2_BSTArrayHeapAllocator_DestructItems(&ImageSpaceEffectWaterDisplacement_fDisplaceOffset, 0, ImageSpaceEffectWaterDisplacement_fDisplaceOffset.count);
        BSTArrayHeapAllocator_Deallocate(&ImageSpaceEffectWaterDisplacement_fDisplaceOffset.storage);
        ImageSpaceEffectWaterDisplacement_fDisplaceOffset.count = 0;
    }
    BSTArrayBase_dtor(&ImageSpaceEffectWaterDisplacement_fDisplaceOffset.count);
    return BSTArrayHeapAllocator_dtor(&ImageSpaceEffectWaterDisplacement_fDisplaceOffset.storage);
}
}   // namespace ns_atexit_ImageSpaceEffectWaterDisplacement_fDisplaceOffset

// @f4 0x142c0af60
namespace ns_atexit_ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    void BSTArray_NiPoint2_BSTArrayHeapAllocator_DestructItems(uint32_t first, uint32_t count) throw();

    ~LocalBSTArray() throw()
    {
        if (data)
        {
            BSTArray_NiPoint2_BSTArrayHeapAllocator_DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
};

extern LocalBSTArray<void*> ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset;

void atexit_ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset()
{
    ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset.~LocalBSTArray();
}
}   // namespace ns_atexit_ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset
