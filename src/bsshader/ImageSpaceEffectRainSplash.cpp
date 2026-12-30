// Functions of bsshader/ImageSpaceEffectRainSplash in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <new>
#include "shared/ImageSpaceEffectParam.h"
#include "types/BSTriShape.h"
#include "types/ImageSpaceEffectRainSplash.h"

// @f4 0x14287c900  bsshader/ImageSpaceEffectRainSplash.cpp:81
namespace ns_ImageSpaceEffectRainSplash_Setup {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);

struct ImageSpaceShaderParam : ImageSpaceEffectParam {};
ImageSpaceShaderParam* ImageSpaceShaderParam_ctor(void*);
void ImageSpaceShaderParam_ResizeConstantGroup(ImageSpaceShaderParam*, int, int);

inline ImageSpaceShaderParam* CreateShaderParam() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x90, 0, false);
    return memory ? ImageSpaceShaderParam_ctor(memory) : 0;
}

template<class T>
struct EffectArray {
    void* vtable;
    T* data;
    unsigned short capacity, size, used, growBy;

    void SetAt(unsigned short index, T value) {
        if (index >= size) {
            size = index + 1;
            if (value)
                ++used;
        } else if (value) {
            if (!data[index])
                ++used;
        } else if (data[index]) {
            --used;
        }
        data[index] = value;
    }
};

struct ImageSpaceManager;
class ImageSpaceEffect {
public:
    void SetEffectCount(unsigned);
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
    bool bIsActive, bParamsChanged;
    EffectArray<ImageSpaceEffect*> pEffectList;
    EffectArray<ImageSpaceEffectParam*> pEffectParamList;
    char textureAndOutputState[112];
};
struct ImageSpaceEffectOption : ImageSpaceEffect {
    EffectArray<bool> pEffectOn;
};
struct ShaderBase { virtual void Bind(); char shaderState[0x110]; };
struct RainShader : ShaderBase, ImageSpaceEffect {
    char constantGroupState[0x1f0 - 0x118 - 176];
    int vertexConstants;
    char pixelGroupState[0x14];
    int pixelConstants;
};
struct ImageSpaceManager {
    int ScissorRect[4];
    EffectArray<ImageSpaceEffect*> pEffectList;
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator*, unsigned, unsigned);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator*, unsigned, unsigned, unsigned, unsigned, unsigned);
struct SplashArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetSize(unsigned count) {
        if (!count) {
            if (data)
                size = 0;
        } else if (count != size && count > capacity) {
            bool resized;
            if (!capacity)
                resized = BSTArrayHeapAllocator_Allocate(this, count, 8);
            else
                resized = BSTArrayHeapAllocator_Reallocate(this, count, size, 0, 0, 8);
            if (!resized)
                return;
        }
        size = count;
    }
};
struct SplashArrayList : BSTArrayHeapAllocator, BSTArrayBase {};
void BSTArray_SetSize_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash_2(SplashArrayList*, unsigned);
extern unsigned uRainSplashBufferSize_uValue_str, uMaxRainSplashPerFrame_uValue_str;

class ImageSpaceEffectRainSplash : public ImageSpaceEffectOption {
public:
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*);
    SplashArrayList SplashSizes;
    __m128 RainDir;
    unsigned NextSlot;
};
void ImageSpaceEffect_SetEffect(ImageSpaceEffect*, unsigned, ImageSpaceEffect*, ImageSpaceShaderParam*, unsigned);

// src: PC_PDB_2019 0x14287c900
void ImageSpaceEffectRainSplash::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*) {
    SetEffectCount(3);
    {
        ImageSpaceShaderParam* param = CreateShaderParam();
        RainShader* shader = static_cast<RainShader*>(apManager->pEffectList.data[200]);
        ImageSpaceShaderParam_ResizeConstantGroup(param, shader->vertexConstants - 1, shader->pixelConstants);
        pEffectParamList.SetAt(0, param);
        ImageSpaceEffect_SetEffect(this, 0, shader, param, 0);
    }
    {
        ImageSpaceShaderParam* param = CreateShaderParam();
        RainShader* shader = static_cast<RainShader*>(apManager->pEffectList.data[201]);
        ImageSpaceShaderParam_ResizeConstantGroup(param, shader->vertexConstants - 1, shader->pixelConstants);
        pEffectParamList.SetAt(1, param);
        ImageSpaceEffect_SetEffect(this, 1, shader, param, 0);
    }
    {
        ImageSpaceShaderParam* param = CreateShaderParam();
        RainShader* shader = static_cast<RainShader*>(apManager->pEffectList.data[202]);
        ImageSpaceShaderParam_ResizeConstantGroup(param, shader->vertexConstants - 1, shader->pixelConstants);
        pEffectParamList.SetAt(2, param);
        ImageSpaceEffect_SetEffect(this, 2, shader, param, 0);
    }
    NextSlot = 0;
    unsigned slots = uRainSplashBufferSize_uValue_str;
    unsigned count = uMaxRainSplashPerFrame_uValue_str;
    BSTArray_SetSize_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash_2(&SplashSizes, slots);
    for (unsigned i = 0; i < slots; ++i)
        static_cast<SplashArray*>(SplashSizes.data)[i].SetSize(count);
}
}   // namespace ns_ImageSpaceEffectRainSplash_Setup

// @f4 0x14287cc70  bsshader/ImageSpaceEffectRainSplash.cpp:123
class ImageSpaceEffectParam;


// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectRainSplash::Render(BSTriShape* geometry, ImageSpaceEffectParam* parameters)
{
}

// @f4 0x14287cc80  bsmain/BSQueuedResourceCollection.h:216
// A 32-bit handle value.
struct Handle32
{
    uint32_t value;

    Handle32& ImageSpaceEffectRainSplash_lambda_5141b553_ctor(const Handle32& other);
};

// Copy assignment.
Handle32& Handle32::ImageSpaceEffectRainSplash_lambda_5141b553_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}

// @f4 0x14287cc90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ImageSpaceEffectRainSplash_lambda_5141b553_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool ImageSpaceEffectRainSplash_lambda_5141b553_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ImageSpaceEffectRainSplash_lambda_5141b553_operator_call

// @f4 0x14287cd20  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ImageSpaceEffectRainSplash_lambda_3938c51d_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x14287cd40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ImageSpaceEffectRainSplash_lambda_3938c51d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool ImageSpaceEffectRainSplash_lambda_3938c51d_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_ImageSpaceEffectRainSplash_lambda_3938c51d_helper_func_cdecl

// @f4 0x14287cd70  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash

// @f4 0x14287cd90  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x14287cdb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_dtor_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash

// @f4 0x14287cdf0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash_2 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray on the game heap.
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
    // Frees the block, empties the count, then destroys the base and the allocator.
    void Destroy()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// BSTArray of BSTArrays.
struct NestedArray : BSTArrayHeapAllocator, BSTArrayBase
{
    HeapArray* items() const { return static_cast<HeapArray*>(data); }

    void BSTArray_dtor_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash_2();
};

// Destroys every inner array, then frees the outer block and destroys the outer array.
void NestedArray::BSTArray_dtor_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash_2()
{
    HeapArray* inner = items();
    if (inner)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
            inner[i].Destroy();
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash_2

// @f4 0x14287ce90
namespace ns_BSTArray_scalar_deleting_dtor_ImageSpaceEffectRainSplash {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_dtor_ImageSpaceEffectRainSplash(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_ImageSpaceEffectRainSplash

// @f4 0x14287cf10
namespace ns_ImageSpaceEffectRainSplash_scalar_deleting_dtor {
struct ImageSpaceEffectRainSplash_scalar_deleting_dtor_Object;

void ImageSpaceEffectRainSplash_dtor(ImageSpaceEffectRainSplash_scalar_deleting_dtor_Object* object);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Scalar deleting destructor: runs the destructor body and releases the object on request.
ImageSpaceEffectRainSplash_scalar_deleting_dtor_Object* ImageSpaceEffectRainSplash_scalar_deleting_dtor(ImageSpaceEffectRainSplash_scalar_deleting_dtor_Object* object, uint32_t flags)
{
    ImageSpaceEffectRainSplash_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ImageSpaceEffectRainSplash_scalar_deleting_dtor

// @f4 0x14287cf70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash {
struct ImageSpaceEffectRainSplash_SplashSize;  // ImageSpaceEffectRainSplash::SplashSize

// BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>
struct ImageSpaceEffectRainSplash_SplashSizeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ImageSpaceEffectRainSplash_SplashSizeArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash

// @f4 0x14287cfa0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash_2 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct InnerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct InnerArrayArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_Clear_ImageSpaceEffectRainSplash(bool freeMemory);
};

// Destroys every inner array, optionally frees the block, and empties the array.
void InnerArrayArray::BSTArray_Clear_ImageSpaceEffectRainSplash(bool abFreeMemory)
{
    InnerArray* items = static_cast<InnerArray*>(data);
    if (items)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
            items[i].Destroy();
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash_2

// @f4 0x14287d040  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_ImageSpaceEffectRainSplash {
struct ArraySlot24 { char bytes[0x18]; };
void BSTArrayHeapAllocator_ctor(void* p); void BSTArrayBase_ctor(void* p);
struct ArraySlotArray { ArraySlot24* data; void ConstructRange(uint32_t index, uint32_t count); };
void ArraySlotArray::ConstructRange(uint32_t aiStartIndex, uint32_t aiCount) { ArraySlot24* p = data + aiStartIndex; for (uint32_t i = 0; i < aiCount; i++) { ArraySlot24* e = &p[i]; if (e) { BSTArrayHeapAllocator_ctor(e); BSTArrayBase_ctor(e->bytes + 0x10); } } }
}   // namespace ns_BSTArray_ConstructDefaultItems_ImageSpaceEffectRainSplash

// @f4 0x14287d0a0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ImageSpaceEffectRainSplash {
class ImageSpaceEffectRainSplash {
public:
    struct SplashSize;
};

extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator> SplashSizes;

template <>
// src: PC_PDB_2019 0x14287d0a0
void BSTArray<SplashSizes, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    SplashSizes* next = static_cast<SplashSizes*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~SplashSizes();
}
}   // namespace ns_BSTArray_DestructItems_ImageSpaceEffectRainSplash

// @f4 0x14287d110  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash

// @f4 0x14287d1a0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash_2 {
namespace ImageSpaceEffectRainSplash { struct SplashSize { float v[2]; }; }

void BSTArrayBase_dtor(BSTArrayBase* a);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a);
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    void DestructItems(uint32_t index, uint32_t count);
};

typedef BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> SplashArray;

// src: PC_PDB_2019 0x14287d1a0
template <>
bool BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    typedef BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator> Inner;
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            Inner* it = (Inner*)data;
            uint32_t n = size;
            if (n) {
                for (size_t i = n; i; --i, ++it)
                    it->~Inner();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(Inner));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(Inner));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_SetSize_ImageSpaceEffectRainSplash_SplashSize_ImageSpaceEffectRainSplash_2

// @f4 0x142b4df20  bsresource/bsresourcestreamer.h:162
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void atexit_atonexit(void (*callback)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectRainSplash();

void init_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectRainSplash()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectRainSplash);
}

// @f4 0x142c0ac20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectRainSplash {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectRainSplash()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectRainSplash
