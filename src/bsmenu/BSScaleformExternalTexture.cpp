// Functions of bsmenu/BSScaleformExternalTexture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include <new>
#include "Setting.h"
#include <string.h>
#include "fields/BSScaleformExternalTexture.h"
#include "fields/BSScaleformManager.h"

// @f4 0x142114320  bsmenu/BSScaleformExternalTexture.cpp:17
void BSFixedString_ctor(void*);

void* BSScaleformExternalTexture_ctor(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int *)&((fields::BSScaleformExternalTexture *)apArg1)->uiRenderTarget = 0;
    BSFixedString_ctor((uint8_t*)apArg1 + 0x10);
    return apArg1;
}

// @f4 0x142114350  bsmenu/BSScaleformExternalTexture.cpp:22
namespace ns_BSScaleformExternalTexture_dtor {
struct BSScaleformExternalTexture;
struct Object2;
struct NiTexture;

struct BSScaleformExternalTexture
{
    NiTexture* spGamebryoTexture; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct NiTexture
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern Object2* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
void* BSFixedString_dtor(void*);
void* BSFixedString_operator_shl(void*, int);
int BSFixedString_QLength(void*);
void* BSScaleformImageLoader_RemoveTexture(void*, BSScaleformExternalTexture*);

void BSScaleformExternalTexture_dtor(BSScaleformExternalTexture* apArg1)
{
    int result;
    void* result2;
    NiTexture* value3;
    void* result3;
    void* result4;
    void* result5;
    NiTexture* value7;
    void* result6;
    if (apArg1->spGamebryoTexture == 0)
    {
        result = BSFixedString_QLength(&apArg1->m10);
        if (result == 0)
        {
            goto L_38;
        }
    }
    result2 = BSScaleformImageLoader_RemoveTexture(BSTSingletonSDMBase_pinstanceS_BSScaleformManager->m28, apArg1);
    L_38: ;
    if (apArg1->spGamebryoTexture != 0)
    {
        value3 = apArg1->spGamebryoTexture;
        apArg1->spGamebryoTexture = 0;
        long count0 = _InterlockedDecrement((long*)&value3->m_uiRefCount);
        if (count0 == 0)
        {
            result3 = value3->DeleteThis();
        }
    }
    result4 = BSFixedString_operator_shl(&apArg1->m10, 0);
    result5 = BSFixedString_dtor(&apArg1->m10);
    if (apArg1->spGamebryoTexture != 0)
    {
        value7 = apArg1->spGamebryoTexture;
        if (_InterlockedDecrement((long*)&apArg1->spGamebryoTexture->m_uiRefCount) == 0)
        {
            result6 = value7->DeleteThis();
        }
    }
}
}   // namespace ns_BSScaleformExternalTexture_dtor

// @f4 0x1421143f0  bsmenu/BSScaleformExternalTexture.cpp:31
namespace ns_BSScaleformExternalTexture_ReleaseTexture {
extern "C" int BSFixedString_QLength(void* self);
extern "C" void BSScaleformImageLoader_RemoveTexture(void* globalData, void* self);
extern "C" void BSFixedString_operator_shl(void* self, const char* str);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

struct NiTexture {
    void** vtable;
    volatile long refCount;
};

struct BSScaleformExternalTexture {
    NiTexture* spGamebryoTexture;
    uint8_t unk08[8];
    uint8_t bsfixedstring[0x10];
};

extern "C" void BSScaleformExternalTexture_ReleaseTexture(BSScaleformExternalTexture* self)
{
    if (self->spGamebryoTexture == nullptr) {
        if (BSFixedString_QLength(&self->bsfixedstring) == 0) {
            goto cleanup;
        }
    }
    {
        void* global = BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
        BSScaleformImageLoader_RemoveTexture(*reinterpret_cast<void**>(static_cast<uint8_t*>(global) + 0x28), self);
    }
cleanup:
    {
        NiTexture* obj = self->spGamebryoTexture;
        if (obj != nullptr) {
            self->spGamebryoTexture = nullptr;
            if (_InterlockedDecrement(&obj->refCount) == 0) {
                typedef void (*DtorFn)(NiTexture*);
                DtorFn dtor = reinterpret_cast<DtorFn>(obj->vtable[1]);
                dtor(obj);
            }
        }
    }
    BSFixedString_operator_shl(&self->bsfixedstring, nullptr);
}
}   // namespace ns_BSScaleformExternalTexture_ReleaseTexture

// @f4 0x142114450  bsmenu/BSScaleformExternalTexture.cpp:46
namespace ns_BSScaleformExternalTexture_SetTexture {
struct BSScaleformExternalTexture;
struct Object2;
struct NiTexture;
struct Object4;

struct BSScaleformExternalTexture
{
    NiTexture* spGamebryoTexture; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    bool SetTexture(Object4* apArg2);
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct NiTexture
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


extern Object2* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
void* BSFixedString_operator_shl(void*, int);
int BSFixedString_QLength(void*);
bool BSScaleformImageLoader_AddTexture(void*, BSScaleformExternalTexture*);
void* BSScaleformImageLoader_RemoveTexture(void*, BSScaleformExternalTexture*);

bool BSScaleformExternalTexture::SetTexture(Object4* apNewTexture)
{
    int result;
    void* __restrict result2;
    NiTexture* value3;
    long result3;
    void* result4;
    void* result5;
    void* value7;
    NiTexture* value8;
    void* result6;
    if (spGamebryoTexture != (void*)apNewTexture)
    {
        if (spGamebryoTexture == 0)
        {
            result = BSFixedString_QLength(&m10);
            if (0 == result)
            {
                goto L_46;
            }
        }
        result2 = BSScaleformImageLoader_RemoveTexture(BSTSingletonSDMBase_pinstanceS_BSScaleformManager->m28, this);
        L_46: ;
        if (spGamebryoTexture != 0)
        {
            value3 = spGamebryoTexture;
            spGamebryoTexture = 0;
            result3 = _InterlockedExchangeAdd((long*)&value3->m_uiRefCount, -1);
            if ((result3 - 1) == 0)
            {
                result4 = value3->DeleteThis();
            }
        }
        result5 = BSFixedString_operator_shl(&m10, 0);
        if (spGamebryoTexture != (void*)apNewTexture)
        {
            value8 = spGamebryoTexture;
            if (0 != apNewTexture)
            {
                value7 = spGamebryoTexture;
                _InterlockedIncrement((long*)&apNewTexture->m8);
                value8 = (NiTexture*)value7;
            }
            (&spGamebryoTexture)[0] = (NiTexture*)apNewTexture;
            if (0 != value8)
            {
                long count0;
                count0 = _InterlockedDecrement((long*)&value8->m_uiRefCount);
                if (count0 == 0)
                {
                    result6 = value8->DeleteThis();
                }
            }
        }
        if (spGamebryoTexture != 0)
        {
            auto t1 = BSTSingletonSDMBase_pinstanceS_BSScaleformManager->m28;
            return BSScaleformImageLoader_AddTexture(t1, this);
        }
    }
    return false;
}
}   // namespace ns_BSScaleformExternalTexture_SetTexture

// @f4 0x142114530  bsmenu/BSScaleformExternalTexture.cpp:65
uint64_t BSFixedString_operator_assign(uint64_t);
uint64_t BSScaleformImageLoader_AddTexture(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

uint64_t BSScaleformExternalTexture_SetTextureRenderTarget(uint64_t self, uint64_t arName, uint64_t auiTarget)
{
    *reinterpret_cast<uint32_t*>(self + 0x8) = static_cast<uint32_t>(auiTarget);
    BSFixedString_operator_assign((self + 16));
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x28);
    return BSScaleformImageLoader_AddTexture(value4, self);
}

// @f4 0x142114570  bsmenu/BSScaleformExternalTexture.cpp:77
struct BSScaleformExternalTexture
{
    uint64_t spGamebryoTexture; // 0x00
    uint64_t QGamebryoTexture() const;
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSScaleformExternalTexture::QGamebryoTexture() const
{
    return spGamebryoTexture;
}

// @f4 0x142114580  bsmenu/BSScaleformExternalTexture.cpp:86
namespace ns_BSScaleformExternalTexture_LoadPNG {
struct NiTexture;

struct NiTextureVtbl
{
    void* unk00;
    void (*Release)(NiTexture* texture);
};

struct NiTexture
{
    NiTextureVtbl* vtbl;
    long refCount;
};

class BSScaleformExternalTexture
{
public:
    bool LoadPNG(BSFixedString const& arTexturePath);

    NiTexture* spGamebryoTexture;
    uint32_t uiRenderTarget;
    BSFixedString TexturePath;
};

class BSScaleformImageLoader
{
public:
    void RemoveTexture(BSScaleformExternalTexture& texture);
    bool AddTexture(BSScaleformExternalTexture& texture);
};

struct BSScaleformImageLoaderHolder
{
    uint8_t pad00[0x28];
    BSScaleformImageLoader* loader;
};

extern BSScaleformImageLoaderHolder* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

uint32_t BSFixedString_QLength(const BSFixedString* str);
BSFixedString& BSFixedString_operator_shl(BSFixedString* str, const char* text);
BSFixedString& BSFixedString_operator_assign(BSFixedString* str, const BSFixedString& other);

// src: PC_PDB_2019 0x142114580
bool BSScaleformExternalTexture::LoadPNG(BSFixedString const& arTexturePath)
{
    if (spGamebryoTexture != nullptr || BSFixedString_QLength(&TexturePath) != 0)
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager->loader->RemoveTexture(*this);

    NiTexture* texture = spGamebryoTexture;
    if (texture != nullptr)
    {
        spGamebryoTexture = nullptr;
        long count0 = _InterlockedDecrement(&texture->refCount);
        if (count0 == 0)
            texture->vtbl->Release(texture);
    }

    BSFixedString_operator_shl(&TexturePath, nullptr);
    BSFixedString_operator_assign(&TexturePath, arTexturePath);

    BSScaleformImageLoaderHolder* holder = BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
    BSScaleformImageLoader* loader = holder->loader;
    return loader->AddTexture(*this);
}
}   // namespace ns_BSScaleformExternalTexture_LoadPNG

// @f4 0x142114620  bsmenu/BSScaleformExternalTexture.cpp:95
extern "C" {
    extern void BSFixedString_QString(void* rcx);
}

extern "C" void BSScaleformExternalTexture_GetTextureName(void* rcx)
{
    void* vtable = *(void**)rcx;

    if (vtable != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)vtable + 0x10;
        BSFixedString_QString(adjusted_ptr);
    }
    else
    {
        void* fallback_ptr = (uint8_t*)rcx + 0x10;
        BSFixedString_QString(fallback_ptr);
    }
}

// @f4 0x142114640  bsmenu/BSScaleformManager.h:77
// mov rax, qword ptr [rcx + 0x28]. // src: reasoned name

void* BSScaleformManager_QImageLoader(void* self, void* a2)
{
    return *(void* *)&((fields::BSScaleformManager *)self)->spImageLoader_pObject;
}
