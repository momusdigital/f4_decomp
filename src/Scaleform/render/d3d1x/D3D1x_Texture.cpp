// Functions of Scaleform/render/d3d1x/D3D1x_Texture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <stddef.h>
#include <d3d11.h>
#include "shared/ArrData.h"
#include "shared/ObjectSlot.h"

// @f4 0x142142490  Scaleform/kernel/sf_array.h:430
namespace ns_Scaleform_ArrayBase_ctor_ID3D11Resource {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayBase_ctor_ID3D11Resource(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayBase_ctor_ID3D11Resource

// @f4 0x1421424b0  Scaleform/kernel/sf_array.h:430
namespace ns_Scaleform_ArrayBase_ctor_ID3D11View {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayBase_ctor_ID3D11View(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayBase_ctor_ID3D11View

// @f4 0x1421424d0  Scaleform/kernel/sf_array.h:61
namespace ns_Scaleform_ArrayConstPolicy_8_8_0_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* Scaleform_ArrayConstPolicy_8_8_0_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayConstPolicy_8_8_0_ctor

// @f4 0x1421424e0  Scaleform/kernel/sf_array.h:219
namespace ns_Scaleform_ArrayData_ctor_ID3D11Resource {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayData_ctor_ID3D11Resource(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayData_ctor_ID3D11Resource

// @f4 0x142142500  Scaleform/kernel/sf_array.h:219
namespace ns_Scaleform_ArrayData_ctor_ID3D11View {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayData_ctor_ID3D11View(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayData_ctor_ID3D11View

// @f4 0x142142520  Scaleform/kernel/sf_array.h:88
namespace ns_Scaleform_ArrayDataBase_ctor_ID3D11Resource {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayDataBase_ctor_ID3D11Resource(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayDataBase_ctor_ID3D11Resource

// @f4 0x142142540  Scaleform/kernel/sf_array.h:88
namespace ns_Scaleform_ArrayDataBase_ctor_ID3D11View {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayDataBase_ctor_ID3D11View(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayDataBase_ctor_ID3D11View

// @f4 0x142142560  Scaleform/kernel/sf_array.h:873
namespace ns_Scaleform_ArrayLH_ctor_ID3D11Resource {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayLH_ctor_ID3D11Resource(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayLH_ctor_ID3D11Resource

// @f4 0x142142580  Scaleform/kernel/sf_array.h:873
namespace ns_Scaleform_ArrayLH_ID3D11View_72_Scaleform_ArrayConstPolicy_8_8_0_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayLH_ID3D11View_72_Scaleform_ArrayConstPolicy_8_8_0_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayLH_ID3D11View_72_Scaleform_ArrayConstPolicy_8_8_0_ctor

// @f4 0x1421425a0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_ID3D11Device_ctor {
struct ID3D11Device
{
    virtual void QueryInterface();
    virtual void AddRef();
};


ObjectSlot* Scaleform_Ptr_ID3D11Device_ctor(ObjectSlot* slot, ID3D11Device* pobj)
{
    if (pobj)
        pobj->AddRef();
    slot->object = pobj;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_ID3D11Device_ctor

// @f4 0x1421425e0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_ID3D11DeviceContext_ctor {
struct IUnknown {
    virtual long __stdcall QueryInterface(const void* riid, void** ppv) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};
struct ID3D11DeviceChild : IUnknown {};
struct ID3D11DeviceContext : ID3D11DeviceChild {};
namespace Scaleform {
template <class C>
class Ptr {
public:
    Ptr(C* pobj);
    C* pObject;
};
}

// src: PC_PDB_2019 0x1421425e0
template <>
Scaleform::Ptr<ID3D11DeviceContext>::Ptr(ID3D11DeviceContext* pobj) {
    if (pobj)
        pobj->AddRef();
    pObject = pobj;
}
}   // namespace ns_Scaleform_Ptr_ID3D11DeviceContext_ctor

// @f4 0x142142670  Scaleform/render/d3d1x/D3D1x_Texture.cpp:437
namespace ns_Scaleform_Render_D3D1x_DepthStencilSurface_ctor {
struct DepthStencilSurface;
struct Object2;

struct DepthStencilSurface
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x14]; // +0xc
    void* pManagerLocks; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    uint8_t pad34[0x4]; // +0x34
    void* pDepthStencilSurface; // +0x38
    void* pDepthStencilSurfaceView; // +0x40
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

extern "C" unsigned char Scaleform_RefCountImplCore_vftable[];
extern "C" unsigned char Scaleform_Render_DepthStencilSurface_vftable[];
extern "C" unsigned char Scaleform_Render_D3D1x_DepthStencilSurface_vftable[];
extern "C" void Scaleform_RefCountImpl_AddRef(void*, void*);

DepthStencilSurface* Scaleform_Render_D3D1x_DepthStencilSurface_ctor(DepthStencilSurface* apArg1, void* pmanagerLocks, Object2* size)
{
    apArg1->m0 = Scaleform_RefCountImplCore_vftable;
    apArg1->m0 = Scaleform_Render_DepthStencilSurface_vftable;
    apArg1->m8 = 1;
    if (pmanagerLocks != 0)
    {
        Scaleform_RefCountImpl_AddRef(pmanagerLocks, pmanagerLocks);
    }
    apArg1->pManagerLocks = pmanagerLocks;
    apArg1->m28 = 0;
    int value = size->m4;
    apArg1->m2c = size->m0;
    (&apArg1->m30)[0] = value;
    apArg1->pDepthStencilSurface = 0;
    apArg1->pDepthStencilSurfaceView = 0;
    apArg1->m0 = Scaleform_Render_D3D1x_DepthStencilSurface_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_D3D1x_DepthStencilSurface_ctor

// @f4 0x1421427a0  Scaleform/render/d3d1x/D3D1x_Texture.cpp:48
namespace ns_Scaleform_Render_D3D1x_Texture_ctor_ID3D11Texture2D {
struct Texture;
struct ID3D11Texture2D;
struct Object3;
struct HWTextureDesc;
struct Object5;

struct Texture
{
    void* m0;
    uint8_t pad8[0x38];
    unsigned char m40;
    uint8_t pad41[0x17];
    HWTextureDesc* m58;
    uint8_t m60;
};

struct ID3D11Texture2D
{
    virtual void QueryInterface();
    virtual void AddRef();
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
};

struct HWTextureDesc
{
    int m0;
    int m4;
    uint8_t pad8[0x8];
    void* m10;
    void* m18;
};

struct Object5
{
    int m0;
    int m4;
};

extern "C" unsigned char Scaleform_Render_D3D1x_Texture_vftable[];
extern "C" char str_Texture_CTOR_user_alloc[];
extern "C" void Scaleform_Render_Texture_BGS_OnTextureConstructed(void*, const char*);
extern "C" void Scaleform_Render_Texture_ctor(void*, void*, void*, uint32_t, unsigned short, void*, __int64);

void* Scaleform_Render_D3D1x_Texture_ctor(Texture* apArg1, void* __restrict pmanagerLocks, ID3D11Texture2D* ptexture, Object5* size, void* image)
{
    Scaleform_Render_Texture_ctor(apArg1, pmanagerLocks, size, 0, 0, image, 0);
    apArg1->m0 = Scaleform_Render_D3D1x_Texture_vftable;
    Scaleform_Render_Texture_BGS_OnTextureConstructed(apArg1, str_Texture_CTOR_user_alloc);
    apArg1->m40 |= 4;
    ptexture->AddRef();
    unsigned char* hoist0;
    hoist0 = &apArg1->m60;
    apArg1->m58 = (HWTextureDesc*)hoist0;
    Object3* sub;
    sub = (Object3*)hoist0;
    (&sub->m8)[0] = ptexture;
    apArg1->m58->m10 = 0;
    auto t1 = apArg1->m58;
    int value3 = size->m4;
    apArg1->m58->m0 = size->m0;
    (t1)->m4 = value3;
    (&apArg1->m58->m18)[0] = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_D3D1x_Texture_ctor_ID3D11Texture2D

// @f4 0x142142da0  Scaleform/render/d3d1x/D3D1x_Texture.cpp:441
namespace ns_Scaleform_Render_D3D1x_DepthStencilSurface_dtor {
struct DepthStencilSurface;
struct ID3D11Texture2D;
struct ID3D11DepthStencilView;

struct DepthStencilSurface
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* pManagerLocks; // +0x20
    uint8_t pad28[0x10];
    ID3D11Texture2D* m38; // +0x38
    ID3D11DepthStencilView* m40; // +0x40
};

struct ID3D11Texture2D
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct ID3D11DepthStencilView
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

extern unsigned char Scaleform_Render_D3D1x_DepthStencilSurface_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Render_D3D1x_DepthStencilSurface_dtor(DepthStencilSurface* apArg1)
{
    apArg1->m0 = Scaleform_Render_D3D1x_DepthStencilSurface_vftable;
    if (apArg1->m38 != 0)
    {
        apArg1->m38->Release();
    }
    if (apArg1->m40 != 0)
    {
        apArg1->m40->Release();
    }
    if (apArg1->pManagerLocks != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pManagerLocks);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_D3D1x_DepthStencilSurface_dtor

// @f4 0x142142df0
namespace ns_Scaleform_Render_DepthStencilSurface_dtor {
struct DepthStencilSurface;

struct DepthStencilSurface
{
    uint8_t pad0[0x20];
    void* pManagerLocks; // +0x20
};

void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Render_DepthStencilSurface_dtor(DepthStencilSurface* apArg1)
{
    if (apArg1->pManagerLocks != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pManagerLocks);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_DepthStencilSurface_dtor

// @f4 0x142142e20  Scaleform/render/d3d1x/D3D1x_Texture.cpp:63
namespace ns_Scaleform_Render_D3D1x_Texture_dtor {
extern const void* const Scaleform_Render_D3D1x_Texture_vftable[];   // Scaleform::Render::D3D1x::Texture vtable
extern const void* const Scaleform_Render_Texture_vftable[];   // Scaleform::Render::Texture vtable

namespace Scaleform
{
    // src: Scaleform SDK (MemoryHeap, reduced to Free)
    class MemoryHeap
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Free(void* ptr);   // slot 12
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

void Scaleform_RefCountImplCore_dtor(void* apObject) throw();    // Scaleform::RefCountImplCore::~RefCountImplCore (src: Scaleform SDK)
void Scaleform_RefCountImpl_Release(void* apObject) throw();    // Scaleform::RefCountImpl::Release (src: Scaleform SDK)

namespace Scaleform
{
    // src: Scaleform SDK (Mutex)
    class Mutex
    {
    public:
        void DoLock() throw();
        void Unlock() throw();

        class Locker
        {
        public:
            Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
            ~Locker() { pMutex->Unlock(); }

            Mutex* pMutex;
        };
    };

    // src: Scaleform SDK (RefCountImplCore, reduced; its destructor is called by address)
    class __declspec(novtable) RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore() throw() { Scaleform_RefCountImplCore_dtor(this); }

        int RefCount;           // 08
    };

    // src: Scaleform SDK (ListNode)
    template <class T>
    struct ListNode
    {
        union
        {
            T* pPrev;
            void* pVoidPrev;
        };
        union
        {
            T* pNext;
            void* pVoidNext;
        };

        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = (T*)(size_t)-1;
            pNext = (T*)(size_t)-1;
        }
    };

namespace Render
{
    // src: Scaleform SDK (TextureManagerLocks, reduced)
    class TextureManagerLocks
    {
    public:
        char unk00[0x40];
        Mutex TextureMutex;     // 40
    };

    // src: Scaleform SDK (Ptr<TextureManagerLocks>)
    class TextureManagerLocksPtr
    {
    public:
        ~TextureManagerLocksPtr()
        {
            if (pObject)
                Scaleform_RefCountImpl_Release(pObject);
        }

        TextureManagerLocks* operator->() const { return pObject; }

        TextureManagerLocks* pObject;
    };

    // src: Scaleform SDK (Render::Texture, reduced)
    class __declspec(novtable) Texture : public RefCountImplCore, public ListNode<Texture>
    {
    public:
        enum CreateState
        {
            State_InitPending = 0,
            State_InitFailed = 1,
            State_Valid = 2,
            State_Lost = 3,
            State_Dead = 4
        };

        // The class's vtable is not named in the symbol map: it is stored by address.
        virtual ~Texture() throw() { *reinterpret_cast<const void* const**>(this) = Scaleform_Render_Texture_vftable; }

        TextureManagerLocksPtr pManagerLocks;   // 20
        char unk28[0x10];
        CreateState State;                      // 38
        char unk3c[0x58 - 0x3c];
    };

namespace D3D1x
{
    // src: Scaleform SDK (D3D1x::Texture, reduced)
    class __declspec(novtable) Texture : public Render::Texture
    {
    public:
        struct HWTextureDesc
        {
            char data[0x20];
        };

        virtual ~Texture() throw();
        virtual void ReleaseHWTextures(bool staging = true);

        HWTextureDesc* pTextures;   // 58
        HWTextureDesc Texture0;     // 60
    };
}
}
}

void Scaleform_Render_Texture_BGS_OnTextureDestructed(Scaleform::Render::D3D1x::Texture* apTexture) throw();   // empty

// src: PC_PDB_2019 0x142142e20 (Scaleform SDK)
Scaleform::Render::D3D1x::Texture::~Texture() throw()
{
    *reinterpret_cast<const void* const**>(this) = Scaleform_Render_D3D1x_Texture_vftable;
    Scaleform_Render_Texture_BGS_OnTextureDestructed(this);
    Mutex::Locker lock(&pManagerLocks->TextureMutex);

    if (State == State_Valid || State == State_Lost)
    {
        // Texture still in a list, remove it.
        RemoveNode();
        pPrev = 0;
        pNext = 0;
        Texture::ReleaseHWTextures();
    }

    if (pTextures != &Texture0 && pTextures)
        Scaleform_Memory_pGlobalHeap->Free(pTextures);
}
}   // namespace ns_Scaleform_Render_D3D1x_Texture_dtor

// @f4 0x142142ee0  Scaleform/render/Render_Image.h:858
namespace ns_Scaleform_Render_Texture_dtor {
struct Texture;

struct Texture
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

extern unsigned char Scaleform_Render_Texture_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Render_Texture_dtor(Texture* apArg1)
{
    apArg1->m0 = Scaleform_Render_Texture_vftable;
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_Texture_dtor

// @f4 0x142142f30  Scaleform/render/d3d1x/D3D1x_Texture.cpp:659
namespace ns_Scaleform_Render_D3D1x_TextureManager_dtor {
struct TextureManager;
struct TextureManagerLocks;
struct MemoryHeap;
struct Palette;

struct TextureManager
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0x30];
    TextureManagerLocks* m48;
    uint8_t pad50[0x70];
    void* mc0;
    uint8_t padc8[0x10];
    unsigned char md8;
    uint8_t padd9[0x17];
    Palette* mf0;
    uint8_t padf8[0xa0];
    void* m198;
    uint8_t pad1a0[0x10];
    void* m1b0;

    void Scaleform_Render_D3D1x_TextureManager_dtor();
};

struct TextureManagerLocks
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x28];
    unsigned char m40;
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

struct Palette
{
    int RefCount;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_MappedTextureBase_vftable[];
extern unsigned char Scaleform_Render_D3D1x_TextureManager_vftable_RefCountBase[];
extern unsigned char Scaleform_Render_D3D1x_TextureManager_vftable_ImageUpdateSync[];
void Scaleform_Mutex_DoLock(void*);
void Scaleform_Mutex_Unlock(void*);
void Scaleform_Render_TextureManager_dtor(TextureManager*);
void Scaleform_Render_ImageData_freePlanes(void*);
void Scaleform_Render_D3D1x_TextureManager_Reset(TextureManager*);

void TextureManager::Scaleform_Render_D3D1x_TextureManager_dtor()
{
    m0 = Scaleform_Render_D3D1x_TextureManager_vftable_RefCountBase;
    m10 = Scaleform_Render_D3D1x_TextureManager_vftable_ImageUpdateSync;
    TextureManagerLocks* value = m48;
    Scaleform_Mutex_DoLock(&value->m40);
    Scaleform_Render_D3D1x_TextureManager_Reset(this);
    m48->m10 = 0;
    Scaleform_Mutex_Unlock(&value->m40);
    Scaleform_Memory_pGlobalHeap->Free(m1b0);
    Scaleform_Memory_pGlobalHeap->Free(m198);
    mc0 = Scaleform_Render_MappedTextureBase_vftable;
    Scaleform_Render_ImageData_freePlanes(&md8);
    if (mf0 != 0)
    {
        void* value8 = mf0;
        if (_InterlockedDecrement((long*)&mf0->RefCount) == 0)
        {
            Scaleform_Memory_pGlobalHeap->Free(value8);
        }
    }
    Scaleform_Render_TextureManager_dtor(this);
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_dtor

// @f4 0x142143050
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_DepthStencilSurface {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_DepthStencilSurface(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_DepthStencilSurface

// @f4 0x142143090
namespace ns_Scaleform_RefCountBase_Scaleform_Render_Texture_72_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_Scaleform_Render_Texture_72_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_Render_Texture_72_scalar_deleting_dtor

// @f4 0x1421430d0
namespace ns_Scaleform_Render_D3D1x_DepthStencilSurface_scalar_deleting_dtor {
struct DepthStencilSurface;
struct ID3D11Texture2D;
struct ID3D11DepthStencilView;
struct MemoryHeap;

struct DepthStencilSurface
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* pManagerLocks; // +0x20
    uint8_t pad28[0x10];
    ID3D11Texture2D* m38; // +0x38
    ID3D11DepthStencilView* m40; // +0x40
};

struct ID3D11Texture2D
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release(int);
};

struct ID3D11DepthStencilView
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void CreateHeap();
    virtual void ArenaIsEmpty();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Realloc();
    virtual void vf10();
    virtual void vf11();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_D3D1x_DepthStencilSurface_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Render_D3D1x_DepthStencilSurface_scalar_deleting_dtor(DepthStencilSurface* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_D3D1x_DepthStencilSurface_vftable;
    if (apArg1->m38 != 0)
    {
        apArg1->m38->Release(apArg2);
    }
    if (apArg1->m40 != 0)
    {
        apArg1->m40->Release();
    }
    if (apArg1->pManagerLocks != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pManagerLocks);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_D3D1x_DepthStencilSurface_scalar_deleting_dtor

// @f4 0x142143150
namespace ns_Scaleform_Render_DepthStencilSurface_scalar_deleting_dtor {
struct DepthStencilSurface;
struct MemoryHeap;

struct DepthStencilSurface
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_Render_DepthStencilSurface_scalar_deleting_dtor(DepthStencilSurface* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20, apArg2);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DepthStencilSurface_scalar_deleting_dtor

// @f4 0x1421431a0
namespace ns_Scaleform_Render_D3D1x_Texture_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_D3D1x_Texture_dtor(void*, int);

void* Scaleform_Render_D3D1x_Texture_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_D3D1x_Texture_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_D3D1x_Texture_scalar_deleting_dtor

// @f4 0x1421431e0
namespace ns_Scaleform_Render_Texture_scalar_deleting_dtor {
struct Texture;
struct MemoryHeap;

struct Texture
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_Texture_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_Render_Texture_scalar_deleting_dtor(Texture* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_Texture_vftable;
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20, apArg2);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Texture_scalar_deleting_dtor

// @f4 0x142143240
namespace ns_Scaleform_Render_D3D1x_TextureFormat_scalar_deleting_dtor {
struct TextureFormat;
struct MemoryHeap;

struct TextureFormat
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_TextureFormat_vftable[];

void* Scaleform_Render_D3D1x_TextureFormat_scalar_deleting_dtor(TextureFormat* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_Render_TextureFormat_vftable;
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureFormat_scalar_deleting_dtor

// @f4 0x142143280
namespace ns_Scaleform_Render_TextureFormat_scalar_deleting_dtor {
struct TextureFormat;
struct MemoryHeap;

struct TextureFormat
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_TextureFormat_vftable[];

void* Scaleform_Render_TextureFormat_scalar_deleting_dtor(TextureFormat* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_Render_TextureFormat_vftable;
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_TextureFormat_scalar_deleting_dtor

// @f4 0x1421432c0
namespace ns_Scaleform_Render_D3D1x_TextureManager_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_D3D1x_TextureManager_dtor(void*, int);

void* Scaleform_Render_D3D1x_TextureManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_D3D1x_TextureManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_scalar_deleting_dtor

// @f4 0x142143300  Scaleform/render/d3d1x/D3D1x_Texture.cpp:389
namespace ns_Scaleform_Render_D3D1x_Texture_ApplyTexture {
namespace Scaleform {
namespace Render {

struct ImageFillMode
{
    unsigned char Fill;
};

class Texture
{
public:
    virtual void ApplyTexture(unsigned int stageIndex, const ImageFillMode& fm);
};

namespace D3D1x {

class DeviceContext
{
public:
    void* vtable;
};

class TextureManagerContext
{
public:
    void* pad00[0x17];
    DeviceContext* pDeviceContext;
    void* padB8[0x21];
    void* SamplerStates[4];
    void* CurrentSamplers[4];
    void* CurrentTextures[4];

    void SetSamplerState(unsigned int stage, unsigned int viewCount, void** views, void* state);
};

class TextureManagerLocks
{
public:
    void* pad00[2];
    TextureManagerContext* pManager;
};

class DeviceContextVTable
{
public:
    void* pad00[8];
    void (*PSSetShaderResources)(void*, unsigned int, unsigned int, void**);
    void* pad48[1];
    void (*PSSetSamplers)(void*, unsigned int, unsigned int, void**);
};

class Texture : public Render::Texture
{
public:
    virtual void ApplyTexture(unsigned int stageIndex, const ImageFillMode& fm);

private:
    struct HWTextureDesc
    {
        void* pad00[2];
        void* pView;
        void* pad18[1];
    };

    unsigned char pad20[0x18];
    TextureManagerLocks* pManagerLocks;
    unsigned char pad28[0x15];
    unsigned char TextureCount;
    unsigned char pad3e[0x1a];
    HWTextureDesc* pTextures;
    HWTextureDesc Texture0;

    TextureManagerContext* GetManager() const { return pManagerLocks->pManager; }
};

inline void TextureManagerContext::SetSamplerState(unsigned int stage, unsigned int viewCount, void** views, void* state)
{
    bool loadSamplers = false;
    bool loadTextures = false;
    void* states[16];
    for (unsigned int i = 0; i < viewCount; ++i)
    {
        states[i] = state;
        if (CurrentSamplers[i + stage] != state)
            loadSamplers = true;
        if (CurrentTextures[i + stage] != views[i])
            loadTextures = true;
    }
    if (loadSamplers)
    {
        void* dc = pDeviceContext;
        DeviceContextVTable* vtable = *(DeviceContextVTable**)dc;
        vtable->PSSetSamplers(dc, stage, viewCount, states);
        memcpy(CurrentSamplers + stage, states, viewCount * sizeof(void*));
    }
    if (loadTextures)
    {
        void* dc = pDeviceContext;
        DeviceContextVTable* vtable = *(DeviceContextVTable**)dc;
        vtable->PSSetShaderResources(dc, stage, viewCount, views);
        memcpy(CurrentTextures + stage, views, viewCount * sizeof(void*));
    }
}

// src: PC_PDB_2019 0x142143300
void Texture::ApplyTexture(unsigned int stageIndex, const ImageFillMode& fm)
{
    Render::Texture::ApplyTexture(stageIndex, fm);

    TextureManagerContext* pmanager = GetManager();
    void* sampler = pmanager->SamplerStates[fm.Fill];
    void* views[4];
    for (unsigned int view = 0; view < TextureCount; ++view)
        views[view] = pTextures[view].pView;

    pmanager->SetSamplerState(stageIndex, TextureCount, views, sampler);
}

}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_Texture_ApplyTexture

// @f4 0x142143460  Scaleform/render/d3d1x/D3D1x_Texture.cpp:726
namespace ns_Scaleform_Render_D3D1x_TextureManager_BeginScene {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_Render_D3D1x_TextureManager_BeginScene(int64_t self)
{
  uint64_t states[8];

  *(uint64_t *)(self + 0x1e8) = 0;
  *(uint64_t *)(self + 0x1f0) = 0;
  *(uint64_t *)(self + 0x1f8) = 0;
  *(uint64_t *)(self + 0x200) = 0;
  *(uint64_t *)(self + 0x208) = 0;
  *(uint64_t *)(self + 0x210) = 0;
  *(uint64_t *)(self + 0x218) = 0;
  *(uint64_t *)(self + 0x220) = 0;
  states[4] = 0;
  states[5] = 0;
  states[6] = 0;
  states[7] = 0;
  states[0] = 0;
  states[1] = 0;
  states[2] = 0;
  states[3] = 0;
  ((Callback4V)(*(uint64_t *)(**(int64_t **)(self + 0xb8) + 0x50)))((uint64_t)(*(int64_t **)(self + 0xb8)), (uint64_t)(0), (uint64_t)(4), (uint64_t)(states));
  ((Callback4V)(*(uint64_t *)(**(int64_t **)(self + 0xb8) + 0x40)))((uint64_t)(*(int64_t **)(self + 0xb8)), (uint64_t)(0), (uint64_t)(4), (uint64_t)(&states[4]));
  return;
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_BeginScene

// @f4 0x142143500  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_ID3D11Resource {
// Scaleform array (SF_Array.h): clearing an array (resize to zero; the buffer shrinks to the policy minimum).

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

}
struct ID3D11Resource;
namespace Scaleform {

// src: PC_PDB_2019 0x142143500
template void ArrayBase<ArrayData<ID3D11Resource*, AllocatorLH<ID3D11Resource*, 72>, ArrayConstPolicy<8, 8, 0> > >::Clear();

}
}   // namespace ns_Scaleform_ArrayBase_Clear_ID3D11Resource

// @f4 0x142143580  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_ID3D11View {
struct ID3D11View;

namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	template <int MinCap, int Gran, int NoShrink>
	struct ArrayConstPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return MinCap; }
		UPInt GetGranularity() const { return Gran; }
		bool NeverShrinking() const { return NoShrink != 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity)
		{
			if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
				return;
			if (newCapacity < Policy.GetMinCapacity())
				newCapacity = Policy.GetMinCapacity();
			if (newCapacity == 0) {
				if (Data) {
					Allocator::Free(Data);
					Data = 0;
				}
				Policy.SetCapacity(0);
			} else {
				UPInt gran = Policy.GetGranularity();
				UPInt capacity = (newCapacity + gran - 1) / gran * gran;
				if (Data)
					Data = (T*)Allocator::Realloc(Data, sizeof(T) * capacity);
				else
					Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * capacity);
				Policy.SetCapacity(capacity);
			}
		}

		void Resize(UPInt newSize)
		{
			UPInt oldSize = Size;
			if (newSize < oldSize && newSize < (Policy.GetCapacity() >> 1))
				Reserve(this, newSize);
			Size = newSize;
		}
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {};

	template <class ArrayDataType>
	class ArrayBase {
	public:
		void Clear();
		ArrayDataType Data;
	};

	// src: PC_PDB_2019 0x142143580
	template <class ArrayDataType>
	void ArrayBase<ArrayDataType>::Clear()
	{
		Data.Resize(0);
	}

	template class ArrayBase<ArrayData<ID3D11View*, AllocatorLH<ID3D11View*, 72>, ArrayConstPolicy<8, 8, 0> > >;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_ID3D11View

// @f4 0x142143660  Scaleform/render/d3d1x/D3D1x_Texture.cpp:940
namespace ns_Scaleform_Render_D3D1x_TextureManager_CreateDepthStencilSurface_Size {
struct TextureManager;
struct MemoryHeap;

struct TextureManager
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
    uint8_t pad50[0x60];
    void* mb0; // +0xb0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf4();
    virtual void vf3();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf10() throw();
    virtual void vf11();
    virtual void vf9();
    virtual void vf12();
    virtual void vf13();
    virtual void* vf14(TextureManager*, int, void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
int Scaleform_Render_TextureManager_postCreateDepthStencilSurface(TextureManager*, void*);
void* Scaleform_Render_D3D1x_DepthStencilSurface_ctor(void*, void*, void*);

int32_t Scaleform_Render_D3D1x_TextureManager_CreateDepthStencilSurface(TextureManager* apArg1, void* size)
{
    if (apArg1->mb0 == 0)
    {
        return 0;
    }
    void* __restrict result;
    {
        uint32_t tmp;
        tmp = 0x48;
        result = Scaleform_Memory_pGlobalHeap->vf14(apArg1, 0x48, &tmp);
    }
    void* value3;
    value3 = result;
    if (result)
    {
        value3 = (Scaleform_Render_D3D1x_DepthStencilSurface_ctor(result, apArg1->m48, size));
    }
    return Scaleform_Render_TextureManager_postCreateDepthStencilSurface(apArg1, value3);
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_CreateDepthStencilSurface_Size

// @f4 0x1421438a0  Scaleform/render/d3d1x/D3D1x_Texture.cpp:895
namespace ns_Scaleform_Render_D3D1x_TextureManager_CreateTexture_ImageFormat {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    unsigned StatId;
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;     // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

class Memory
{
public:
    static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
};

namespace Render {

enum ImageFormat { Image_None };

template <class T>
class Size
{
public:
    T Width, Height;
};

class ImageBase;
class MemoryManager;
class TextureManagerLocks;
struct TextureFormat { char data[0x10]; };

class Texture
{
public:
    char data[0x60];
};

class TextureManager
{
public:
    virtual void Dummy0();
    virtual Texture* CreateTexture(ImageFormat format, unsigned mipLevels, const Size<unsigned long>& size, unsigned use, ImageBase* pimage, MemoryManager* allocManager);

    char pad08[0x48 - 0x08];
    TextureManagerLocks* pManagerLocks;     // 0x48
    char pad50[0xb0 - 0x50];

protected:
    const TextureFormat* precreateTexture(ImageFormat format, unsigned use, ImageBase* pimage) throw();
    Texture* postCreateTexture(Texture* ptexture, unsigned use);
};

namespace D3D1x {

struct TextureFormat : public Render::TextureFormat {};

class Texture : public Render::Texture
{
public:
    char data2[0x20];
    Texture(TextureManagerLocks* pmanagerLocks, const TextureFormat* pformat, unsigned mipLevels, const Size<unsigned long>& size, unsigned use, ImageBase* pimage) throw();
};

class TextureManager : public Render::TextureManager
{
public:
    virtual Render::Texture* CreateTexture(ImageFormat format, unsigned mipLevels, const Size<unsigned long>& size, unsigned use, ImageBase* pimage, MemoryManager* allocManager);

    void* pDevice;                          // 0xb0
};

// src: PC_PDB_2019 0x1421438a0
Render::Texture* TextureManager::CreateTexture(ImageFormat format, unsigned mipLevels, const Size<unsigned long>& size, unsigned use, ImageBase* pimage, MemoryManager* allocManager)
{
    if (!pDevice)
        return 0;
    const Render::TextureFormat* pformat = precreateTexture(format, use, pimage);
    if (!pformat)
        return 0;
    void* memory = Memory::AllocAutoHeap(this, sizeof(Texture), AllocInfo(0x48));
    Texture* ptexture = new (memory) Texture(pManagerLocks, (const TextureFormat*)pformat, mipLevels, size, use, pimage);
    return postCreateTexture(ptexture, use);
}

}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_CreateTexture_ImageFormat

// @f4 0x142143af0  Scaleform/render/d3d1x/D3D1x_Texture.h:111
namespace ns_Scaleform_Render_D3D1x_Texture_GetFormat {
struct Texture {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void Scaleform_Render_D3D1x_Texture_GetFormat(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((Texture*)((__int64)(self)))->s5();
    return;
}
}   // namespace ns_Scaleform_Render_D3D1x_Texture_GetFormat

// @f4 0x142143b00  Scaleform/kernel/sf_array.h:65
namespace ns_Scaleform_ArrayConstPolicy_8_8_0_GetGranularity {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int Scaleform_ArrayConstPolicy_8_8_0_GetGranularity()
{
    return 8;
}
}   // namespace ns_Scaleform_ArrayConstPolicy_8_8_0_GetGranularity

// @f4 0x142143b10  Scaleform/render/d3d1x/D3D1x_Texture.h:110
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t Scaleform_Render_D3D1x_Texture_GetImage(Word28Holder* object)
{
    return object->unk28;
}

// @f4 0x142143b20  Scaleform/render/Render_Image.h:1864
namespace ns_Scaleform_Render_Texture_GetImageFormat {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace Render
{
enum ImageFormat
{
    imageFormatNone = 0
};

struct TextureManager
{
    virtual ImageFormat unknown000();
    virtual ImageFormat unknown008();
};

struct Texture
{
    uint8_t unknown000[0x50];
    TextureManager* manager;
};
}
}

Scaleform::Render::ImageFormat Scaleform_Render_Texture_GetImageFormat(const Scaleform::Render::Texture* object)
{
    Scaleform::Render::TextureManager* manager = object->manager;
    if (manager != nullptr)
        return manager->unknown008();
    return Scaleform::Render::imageFormatNone;
}
}   // namespace ns_Scaleform_Render_Texture_GetImageFormat

// @f4 0x142143b40  Scaleform/render/d3d1x/D3D1x_Texture.h:61
namespace ns_Scaleform_Render_D3D1x_TextureFormat_GetImageFormat {
// src: PC_PDB_2019 0x142143b40

namespace Scaleform
{
    namespace Render
    {
        enum ImageFormat
        {
            kImageFormatNone = 0
        };

        namespace D3D1x
        {
            struct TextureFormat
            {
                struct Mapping
                {
                    ImageFormat Format;  // 0x00
                };

                virtual ImageFormat GetImageFormat() const;

                const Mapping* pMapping;  // 0x08
                unsigned long  D3DUsage;  // 0x10
            };

            ImageFormat TextureFormat::GetImageFormat() const
            {
                return pMapping->Format;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureFormat_GetImageFormat

// @f4 0x142143b50  Scaleform/render/d3d1x/D3D1x_Texture.h:98
namespace ns_Scaleform_Render_D3D1x_Texture_GetManager {
struct Texture;
struct TextureManagerLocks;

struct Texture
{
    uint8_t pad0[0x20];
    TextureManagerLocks* m20; // +0x20
    void* GetManager();
};

struct TextureManagerLocks
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* Texture::GetManager()
{
    return m20->m10;
}
}   // namespace ns_Scaleform_Render_D3D1x_Texture_GetManager

// @f4 0x142143b60  Scaleform/kernel/sf_array.h:64
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int Scaleform_ArrayConstPolicy_8_8_0_GetMinCapacity()
{
    return 8;
}

// @f4 0x142143b70  Scaleform/render/Render_Image.h:1859
namespace ns_Scaleform_Render_Texture_GetPlaneCount {
typedef uint64_t (*Callback0R)(void);
extern uint64_t Scaleform_Render_ImageData_GetFormatPlaneCount(uint64_t);

int Scaleform_Render_Texture_GetPlaneCount(int64_t *self)
{
  uint32_t value1;
  int formatPlaneCount;
  uint32_t value3;

  value3 = 1;
  if ((*(uint8_t *)((int64_t)self + 0x3e) & 2) == 0) {
    value3 = (uint32_t)*(uint8_t *)((int64_t)self + 0x3c);
  }
  value1 = (uint32_t)(((Callback0R)(*(uint64_t *)(*self + 0x20)))());
  formatPlaneCount = (int)Scaleform_Render_ImageData_GetFormatPlaneCount((uint64_t)(value1));
  return formatPlaneCount * value3;
}
}   // namespace ns_Scaleform_Render_Texture_GetPlaneCount

// @f4 0x142143ba0  Scaleform/render/Render_Image.h:1855
namespace ns_Scaleform_Render_TextureFormat_GetPlaneCount {
typedef uint64_t (*Callback0R)(void);
extern void Scaleform_Render_ImageData_GetFormatPlaneCount(uint64_t);

void Scaleform_Render_TextureFormat_GetPlaneCount(int64_t *self)
{
  uint32_t value1;

  value1 = (uint32_t)(((Callback0R)(*(uint64_t *)(*self + 8)))());
  Scaleform_Render_ImageData_GetFormatPlaneCount((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_Render_TextureFormat_GetPlaneCount

// @f4 0x142143bc0  Scaleform/render/d3d1x/D3D1x_Texture.h:62
namespace ns_Scaleform_Render_D3D1x_TextureFormat_GetScanlineCopyFn {
struct TextureFormat;
struct Mapping;

struct TextureFormat
{
    uint8_t pad0[0x8];
    Mapping* m8; // +0x8
};

struct Mapping
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* Scaleform_Render_D3D1x_TextureFormat_GetScanlineCopyFn(TextureFormat* apArg1)
{
    return apArg1->m8->m10;
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureFormat_GetScanlineCopyFn

// @f4 0x142143bd0  Scaleform/render/d3d1x/D3D1x_Texture.h:63
namespace ns_Scaleform_Render_D3D1x_TextureFormat_GetScanlineUncopyFn {
struct TextureFormat;
struct Mapping;

struct TextureFormat
{
    uint8_t pad0[0x8];
    Mapping* m8; // +0x8
};

struct Mapping
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};


void* Scaleform_Render_D3D1x_TextureFormat_GetScanlineUncopyFn(TextureFormat* apArg1)
{
    return apArg1->m8->m18;
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureFormat_GetScanlineUncopyFn

// @f4 0x142143be0  Scaleform/render/Render_Image.h:1852
namespace ns_Scaleform_Render_TextureFormat_GetScanlineUncopyFn {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_TextureFormat_GetScanlineUncopyFn();
};

int BGSActionData::Scaleform_Render_TextureFormat_GetScanlineUncopyFn() {
    return 0;
}
}   // namespace ns_Scaleform_Render_TextureFormat_GetScanlineUncopyFn

// @f4 0x142143bf0  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_ID3D11Resource {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_ID3D11Resource();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_ID3D11Resource()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_ID3D11Resource

// @f4 0x142143c00  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_ID3D11View {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_ID3D11View();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_ID3D11View()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_ID3D11View

// @f4 0x142143c10  Scaleform/render/Render_Image.h:1019
namespace ns_Scaleform_Render_DepthStencilSurface_GetSize {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x2c];
    int m2c; // +0x2c
    int m30; // +0x30
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};


Object2* Scaleform_Render_DepthStencilSurface_GetSize(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m2c;
    apArg2->m4 = apArg1->m30;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_DepthStencilSurface_GetSize

// @f4 0x142143c20  Scaleform/render/d3d1x/D3D1x_Texture.h:112
namespace ns_Scaleform_Render_D3D1x_Texture_GetTextureFormat {
namespace Scaleform {
namespace Render {

struct TextureFormat {
    int Format;
};

namespace D3D1x {

struct TextureFormat : public Scaleform::Render::TextureFormat {
    int D3DFormat;
};

class Texture {
public:
    Scaleform::Render::D3D1x::TextureFormat const* GetTextureFormat() const;

private:
    unsigned char reserved[0x50];
    Scaleform::Render::D3D1x::TextureFormat const* pTextureFormat;
};

} // namespace D3D1x
} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x142143c20
Scaleform::Render::D3D1x::TextureFormat const*
Scaleform::Render::D3D1x::Texture::GetTextureFormat() const
{
    return pTextureFormat;
}
}   // namespace ns_Scaleform_Render_D3D1x_Texture_GetTextureFormat

// @f4 0x142143c30  Scaleform/render/Render_Image.h:1018
namespace ns_Scaleform_Render_DepthStencilSurface_GetTextureManager {
struct TextureManagerLocks
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct DepthStencilSurface
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TextureManagerLocks* unk20;
};

void* Scaleform_Render_DepthStencilSurface_GetTextureManager(DepthStencilSurface* obj)
{
    TextureManagerLocks* inner = obj->unk20;
    if (inner != 0)
        return inner->unk10;
    return inner;
}
}   // namespace ns_Scaleform_Render_DepthStencilSurface_GetTextureManager

// @f4 0x142143c40  Scaleform/render/d3d1x/D3D1x_Texture.h:97
uint32_t * Scaleform_Render_D3D1x_Texture_GetTextureSize(int64_t argument1,uint32_t *argument2,uint32_t argument3)
{
  uint32_t *value1;

  value1 = (uint32_t *)((uint64_t)argument3 * 0x20 + *(int64_t *)(argument1 + 0x58));
  *argument2 = *value1;
  argument2[1] = value1[1];
  return argument2;
}

// @f4 0x142143c60  Scaleform/render/d3d1x/D3D1x_Texture.cpp:925
namespace ns_Scaleform_Render_D3D1x_TextureManager_GetTextureUseCaps {
namespace Scaleform
{
namespace Render
{
    enum ImageFormat { Image_None = 0 };
namespace D3D1x
{
    class TextureManager
    {
    public:
        virtual unsigned int GetTextureUseCaps(ImageFormat format);
    };

    // src: PC_PDB_2019 0x142143c60
    unsigned int TextureManager::GetTextureUseCaps(ImageFormat format)
    {
        const unsigned int baseFormat = static_cast<unsigned int>(format) & 0xfff;
        unsigned int caps = 0x110;
        if (baseFormat < 50 || baseFormat > 65)
            caps = 0x132;
        typedef const void* (*GetFormat)(TextureManager*, ImageFormat);
        const GetFormat* formatMethods = *reinterpret_cast<const GetFormat* const*>(this);
        const void* textureFormat = formatMethods[18](this, format);
        if (!textureFormat)
            return 0;
        typedef bool (*CanMapFormat)(TextureManager*, const void*);
        const CanMapFormat* mappingMethods = *reinterpret_cast<const CanMapFormat* const*>(this);
        if (mappingMethods[19](this, textureFormat))
            caps |= 0x80;
        return caps;
    }
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_GetTextureUseCaps

// @f4 0x142143cd0  Scaleform/render/d3d1x/D3D1x_Texture.cpp:88
namespace ns_Scaleform_Render_D3D1x_Texture_GetUVGenMatrix {
namespace Scaleform { namespace Render {

template <class T>
class Matrix2x4
{
public:
    void SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty)
    {
        M[0][1] = v1_ShX;
        M[0][0] = v0_Sx;
        M[0][2] = 0;
        M[0][3] = v2_Tx;
        M[1][0] = v3_Shy;
        M[1][1] = v4_Sy;
        M[1][2] = 0;
        M[1][3] = v5_Ty;
    }
    T M[2][4];
};

struct ImageSize
{
    unsigned Width, Height;
};

class Texture
{
public:
    virtual void GetUVGenMatrix(Matrix2x4<float>* mat) const;
    enum { TF_Rescale = 1 };
    char pad08[0x30 - 8];
    ImageSize ImgSize;          // 0x30
    char pad38[0x40 - 0x38];
    unsigned char TextureFlags; // 0x40
};

namespace D3D1x {

struct HWTextureDesc
{
    ImageSize Size;
};

class Texture : public Render::Texture
{
public:
    virtual void GetUVGenMatrix(Matrix2x4<float>* mat) const;
    char pad48[0x58 - 0x48];
    HWTextureDesc* pTextures;   // 0x58
};

// src: PC_PDB_2019 0x142143cd0
void Texture::GetUVGenMatrix(Matrix2x4<float>* mat) const
{
    const ImageSize& sz = (TextureFlags & TF_Rescale) ? ImgSize : pTextures[0].Size;
    float sx = 1.0f / (float)sz.Width;
    float sy = 1.0f / (float)sz.Height;
    mat->SetMatrix(sx, 0, 0, 0, sy, 0);
}

}}}
}   // namespace ns_Scaleform_Render_D3D1x_Texture_GetUVGenMatrix

// @f4 0x142143d20  Scaleform/render/Render_Image.h:886
namespace ns_Scaleform_Render_Texture_GetUVGenMatrix {
struct Mat
{
    float M[2][4];
};

class Texture
{
public:
    virtual void Scaleform_Render_Texture_GetUVGenMatrix(Mat* mat) const;
    char unk08[0x28];
    unsigned long Width;
    unsigned long Height;
};

void Texture::Scaleform_Render_Texture_GetUVGenMatrix(Mat* mat) const
{
    float sx = 1.0f / (float)Width;
    float sy = 1.0f / (float)Height;
    mat->M[0][1] = 0.0f;
    mat->M[0][2] = 0.0f;
    mat->M[0][3] = 0.0f;
    mat->M[1][0] = 0.0f;
    mat->M[1][2] = 0.0f;
    mat->M[1][3] = 0.0f;
    mat->M[0][0] = sx;
    mat->M[1][1] = sy;
}
}   // namespace ns_Scaleform_Render_Texture_GetUVGenMatrix

// @f4 0x142143d70  Scaleform/render/Render_Image.h:894
namespace ns_Scaleform_Render_Texture_ImageLost {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

void Scaleform_Render_Texture_ImageLost(int64_t self)
{
  int64_t value1;

  value1 = *(int64_t *)(self + 0x20);
  EnterCriticalSection((void *)(value1 + 0x18));
  *(uint64_t *)(self + 0x28) = 0;
                     LeaveCriticalSection((void *)(value1 + 0x18));
  return;
}
}   // namespace ns_Scaleform_Render_Texture_ImageLost

// @f4 0x1421442b0  Scaleform/render/d3d1x/D3D1x_Texture.cpp:122
namespace ns_Scaleform_Render_D3D1x_IsD3DFormatMipGenCompatible {
bool Scaleform_Render_D3D1x_IsD3DFormatMipGenCompatible(int format)
{
    switch (format)
    {
    case 2: case 10: case 11: case 13: case 16: case 24: case 26: case 28:
    case 29: case 31: case 34: case 35: case 37: case 41: case 49: case 51:
    case 54: case 56: case 58: case 61: case 63: case 65:
        return true;
    case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 12:
    case 14: case 15: case 17: case 18: case 19: case 20: case 21: case 22:
    case 23: case 25: case 27: case 30: case 32: case 33: case 36: case 38:
    case 39: case 40: case 42: case 43: case 44: case 45: case 46: case 47:
    case 48: case 50: case 52: case 53: case 55: case 57: case 59: case 60:
    case 62: case 64:
        return false;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_D3D1x_IsD3DFormatMipGenCompatible

// @f4 0x142144330  Scaleform/render/d3d1x/D3D1x_Texture.cpp:99
namespace ns_Scaleform_Render_D3D1x_IsD3DFormatRescaleCompatible {
// addr: 0x142144330
// src: reasoned from disassembly

bool Scaleform_Render_D3D1x_IsD3DFormatRescaleCompatible(int format, int* ptargetImageFormat, int* presizeType)
{
    switch (format)
    {
    case 0x1c:
    case 0x57:
        *ptargetImageFormat = 1;
        *presizeType = 2;
        return true;
    case 0x41:
        *ptargetImageFormat = 9;
        *presizeType = 4;
        return true;
    default:
        return false;
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_IsD3DFormatRescaleCompatible

// @f4 0x142144370  Scaleform/kernel/sf_list.h:151
namespace ns_Scaleform_List_IsEmpty_DepthStencilSurface {
namespace Scaleform
{
    template <class T>
    class ListNode
    {
    public:
        ListNode* pPrev;
        ListNode* pNext;
    };

    namespace Render
    {
        struct Texture;
    }

    template <class C, class B>
    class List
    {
    public:
        ListNode<B> Root;

        bool IsEmpty() const;
    };

    template <class C, class B>
    bool List<C, B>::IsEmpty() const
    {
        return Root.pNext == (this ? (const ListNode<B>*)((const char*)this - 0x10) : 0);
    }
}

namespace Scaleform
{
    namespace Render
    {
        struct Texture : public Scaleform::ListNode<Texture>
        {
        };
    }
}

template bool Scaleform::List<Scaleform::Render::Texture, Scaleform::Render::Texture>::IsEmpty() const;
}   // namespace ns_Scaleform_List_IsEmpty_DepthStencilSurface

// @f4 0x142144390  Scaleform/kernel/sf_list.h:151
namespace ns_Scaleform_List_Scaleform_Render_Texture_Scaleform_Render_Texture_IsEmpty {
namespace Scaleform {
namespace Render {
class Texture;
}

template <class T, class S = T>
class ListNode {
public:
    ListNode* pPrev;   // +0x00
    ListNode* pNext;   // +0x08
};

// A circular list: the root node is embedded in the list object.
template <class T, class S = T>
class List {
public:
    bool IsEmpty() const;

private:
    ListNode<T, S> Root;   // +0x00
};

} // namespace Scaleform

// src: PC_PDB_2019 0x142144390
template <class T, class S>
bool Scaleform::List<T, S>::IsEmpty() const
{
    return Root.pNext == (this ? (Scaleform::ListNode<T, S>*)this - 1 : 0);
}

template bool Scaleform::List<Scaleform::Render::Texture, Scaleform::Render::Texture>::IsEmpty() const;
}   // namespace ns_Scaleform_List_Scaleform_Render_Texture_Scaleform_Render_Texture_IsEmpty

// @f4 0x1421443b0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_ID3D11Resource_IsMovable()
{
    return true;
}

// @f4 0x1421443c0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_ID3D11View_IsMovable()
{
    return true;
}

// @f4 0x1421443d0  Scaleform/render/d3d1x/D3D1x_Texture.h:99
namespace ns_Scaleform_Render_D3D1x_Texture_IsValid {
struct Texture;

struct Texture
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
};


bool Scaleform_Render_D3D1x_Texture_IsValid(Texture* apArg1)
{
    return (apArg1->m58 != 0);
}
}   // namespace ns_Scaleform_Render_D3D1x_Texture_IsValid

// @f4 0x142144800  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_ID3D11Resource {
struct ID3D11Resource;

namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat>
struct AllocatorLH {};

template <int MinCap, int Gran, int NoShrink>
struct ArrayConstPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    UPInt Size;             // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void PushBack(const T& val);
};

// src: PC_PDB_2019 0x142144800
template <>
void ArrayData<ID3D11Resource*, AllocatorLH<ID3D11Resource*, 72>, ArrayConstPolicy<8, 8, 0> >::PushBack(ID3D11Resource* const& val)
{
    ResizeNoConstruct(this, Size + 1);
    new (Data + Size - 1) (ID3D11Resource*)(val);
}

}
}   // namespace ns_Scaleform_ArrayData_PushBack_ID3D11Resource

// @f4 0x142144880  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_ID3D11View {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

struct ID3D11View;

namespace Scaleform {
// src: PC_PDB_2019 0x142144880
template <>
void ArrayData<ID3D11View*, AllocatorLH<ID3D11View*, 72>, ArrayConstPolicy<8, 8, false>>::PushBack(ID3D11View* const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace ns_Scaleform_ArrayData_PushBack_ID3D11View

// @f4 0x142144900  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_TextureFormat {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace Render { struct TextureFormat; }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = p;
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x142144900
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<Render::TextureFormat*, AllocatorLH<Render::TextureFormat*, 2>, ArrayDefaultPolicy>::PushBack(Render::TextureFormat* const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_TextureFormat

// @f4 0x142144980  Scaleform/render/d3d1x/D3D1x_Texture.cpp:350
namespace ns_Scaleform_Render_D3D1x_Texture_ReleaseHWTextures {
struct IUnknown {
    virtual long QueryInterface(const void*, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};
struct ID3D11Resource : IUnknown {};
struct ID3D11View : IUnknown {};
extern void Scaleform_ArrayDataBase_Reserve_ID3D11Resource(void*, const void*, size_t);
extern void Scaleform_ArrayDataBase_Reserve_ID3D11View(void*, const void*, size_t);
namespace Scaleform {
void* GetCurrentThreadId();
template<class T> struct KillList {
    T* Data;
    size_t Size, Capacity;
    void Reserve(size_t n);
    void PushBack(T value) {
        size_t n = Size + 1;
        if (n < Size) {
            if (n < (Capacity >> 1)) Reserve(n);
        } else if (n > Capacity) Reserve(n + (n >> 2));
        Size = n;
        new (Data + n - 1) T(value);
    }
};
template<> inline void KillList<ID3D11Resource*>::Reserve(size_t n) { Scaleform_ArrayDataBase_Reserve_ID3D11Resource(this,this,n); }
template<> inline void KillList<ID3D11View*>::Reserve(size_t n) { Scaleform_ArrayDataBase_Reserve_ID3D11View(this,this,n); }
namespace Render {
struct TextureManager {
    char managerState[48];
    void* RenderThreadId;
    char deviceAndTextures[352];
    KillList<ID3D11Resource*> D3DTextureKillList;
    KillList<ID3D11View*> D3DViewKillList;
};
struct TextureManagerLocks { char lockState[16]; TextureManager* pManager; };
class Texture {
public:
    virtual void ReleaseHWTextures(bool);
    char refAndList[24];
    TextureManagerLocks* pManagerLocks;
    char imageAndFormat[21];
    unsigned char TextureCount;
    char textureState[26];
};
namespace D3D1x {
class Texture : public Render::Texture {
    struct HWTextureDesc {
        unsigned Width, Height;
        ID3D11Resource* pTexture;
        ID3D11View* pView;
        ID3D11Resource* pStaging;
    };
    HWTextureDesc* pTextures;
    HWTextureDesc Texture0;
public:
    virtual void ReleaseHWTextures(bool staging);
};
// src: PC_PDB_2019 0x142144980
void Texture::ReleaseHWTextures(bool staging) {
    Render::Texture::ReleaseHWTextures(staging);
    TextureManager* manager = pManagerLocks->pManager;
    bool deferred = !manager->RenderThreadId || GetCurrentThreadId() != manager->RenderThreadId;
    for (unsigned i = 0; i < TextureCount; ++i) {
        ID3D11Resource* texture = pTextures[i].pTexture;
        ID3D11View* view = pTextures[i].pView;
        ID3D11Resource* stage = staging ? pTextures[i].pStaging : 0;
        if (texture) {
            if (deferred) {
                manager->D3DTextureKillList.PushBack(texture);
                manager->D3DViewKillList.PushBack(view);
                if (stage) manager->D3DTextureKillList.PushBack(stage);
            } else {
                texture->Release();
                view->Release();
                if (stage) stage->Release();
            }
        }
        pTextures[i].pTexture = 0;
        pTextures[i].pView = 0;
        if (staging) pTextures[i].pStaging = 0;
    }
}
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_Texture_ReleaseHWTextures

// @f4 0x142144bf0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_ID3D11Resource {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

struct ID3D11Resource;

namespace Scaleform {
// src: PC_PDB_2019 0x142144bf0
template <>
void ArrayDataBase<ID3D11Resource*, AllocatorLH<ID3D11Resource*, 72>, ArrayConstPolicy<8, 8, false>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<ID3D11Resource*, 72> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (ID3D11Resource**)Allocator::Realloc(Data, sizeof(ID3D11Resource*) * newCapacity);
        } else {
            Data = (ID3D11Resource**)Allocator::Alloc(pheapAddr, sizeof(ID3D11Resource*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_ID3D11Resource

// @f4 0x142144ca0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_ID3D11View {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

struct ID3D11View;

namespace Scaleform {
// src: PC_PDB_2019 0x142144ca0
template <>
void ArrayDataBase<ID3D11View*, AllocatorLH<ID3D11View*, 72>, ArrayConstPolicy<8, 8, false>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<ID3D11View*, 72> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (ID3D11View**)Allocator::Realloc(Data, sizeof(ID3D11View*) * newCapacity);
        } else {
            Data = (ID3D11View**)Allocator::Alloc(pheapAddr, sizeof(ID3D11View*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_ID3D11View

// @f4 0x142144e30  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_ID3D11Resource {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize);
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

struct ID3D11Resource;

namespace Scaleform {
// src: PC_PDB_2019 0x142144e30
template <>
void ArrayData<ID3D11Resource*, AllocatorLH<ID3D11Resource*, 72>, ArrayConstPolicy<8, 8, false>>::Resize(UPInt newSize)
{
    UPInt oldSize = this->Size;
    BaseType::ResizeNoConstruct(this, newSize);
    if (newSize > oldSize)
        AllocatorType::ConstructArray(this->Data + oldSize, newSize - oldSize);
}
}
}   // namespace ns_Scaleform_ArrayData_Resize_ID3D11Resource

// @f4 0x142144eb0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_ID3D11View {
struct ID3D11View;
namespace Scaleform {
template <int S, int G, bool NS> struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID> struct AllocatorLH {};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    T* Data;              // 00
    size_t Size;          // 08
    SizePolicy Policy;    // 10
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void Resize(size_t newSize);
};
}

using namespace Scaleform;
typedef ArrayData<ID3D11View*, AllocatorLH<ID3D11View*, 72>, ArrayConstPolicy<8, 8, false> > ViewData;

// src: PC_PDB_2019 0x142144eb0
template <>
void ViewData::Resize(size_t newSize) {
    size_t oldSize = this->Size;
    if (newSize < oldSize) {
        if (newSize < (this->Policy.GetCapacity() >> 1))
            this->Reserve(this, newSize);
    } else if (newSize > this->Policy.GetCapacity()) {
        this->Reserve(this, newSize + (newSize >> 2));
    }
    this->Size = newSize;
}
}   // namespace ns_Scaleform_ArrayData_Resize_ID3D11View

// @f4 0x142144f30  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ID3D11Resource {
extern "C" void Scaleform_ArrayDataBase_Reserve_ID3D11Resource(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_ID3D11Resource(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_ID3D11Resource(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ID3D11Resource

// @f4 0x142144f90  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ID3D11View {
extern "C" void Scaleform_ArrayDataBase_Reserve_ID3D11View(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_ID3D11View(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_ID3D11View(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ID3D11View

// @f4 0x142145040  Scaleform/render/d3d1x/D3D1x_Texture.cpp:696
namespace ns_Scaleform_Render_D3D1x_TextureManager_SetSamplerState {
// src: PC_PDB_2019 0x142145040 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        namespace D3D1x
        {
            // src: PDB 1.10.155 (class TextureManager: the context at +0xb8 and the two caches of the bound sampler states and views)
            class TextureManager
            {
            public:
                void SetSamplerState(unsigned stage, unsigned viewCount, ID3D11ShaderResourceView** views, ID3D11SamplerState* state);

                unsigned char unknown000[0xb8];
                ID3D11DeviceContext* pDeviceContext;
                unsigned char unknown0c0[0x128];
                enum { MaximumStages = 4 };
                ID3D11SamplerState* CurrentSamplers[MaximumStages];
                ID3D11View* CurrentTextures[MaximumStages];
            };

            void TextureManager::SetSamplerState(unsigned stage, unsigned viewCount, ID3D11ShaderResourceView** views, ID3D11SamplerState* state)
            {
                bool loadSamplers = false;
                bool loadTextures = false;
                ID3D11SamplerState* states[16];
                for (unsigned i = 0; i < viewCount; ++i)
                {
                    states[i] = state;
                    if (CurrentSamplers[i + stage] != state)
                    {
                        loadSamplers = true;
                    }

                    if (CurrentTextures[i + stage] != views[i])
                    {
                        loadTextures = true;
                    }
                }
                if (loadSamplers)
                {
                    pDeviceContext->PSSetSamplers(stage, viewCount, states);
                    memcpy(&CurrentSamplers[stage], states, viewCount * sizeof(ID3D11SamplerState*));
                }
                if (loadTextures)
                {
                    pDeviceContext->PSSetShaderResources(stage, viewCount, views);
                    memcpy(&CurrentTextures[stage], views, viewCount * sizeof(ID3D11ShaderResourceView*));
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_SetSamplerState

// @f4 0x142145380  Scaleform/render/d3d1x/D3D1x_Texture.cpp:403
namespace ns_Scaleform_Render_D3D1x_Texture_Update {
// src: PC_PDB_2019 0x142145380 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        class Palette;
        class Texture;

        // src: PDB 1.10.155 (enum type)
        enum ImageFormat
        {
        };

        typedef void (*ScanlineCopyFn)(unsigned char* dest, const unsigned char* source, unsigned __int64 size,
                                       Palette* palette, void* arg);

        // src: PDB 1.10.155 (members)
        template <class T>
        class Size
        {
        public:
            Size(T width, T height) : Width(width), Height(height) {}

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (members, GetSize)
        template <class T>
        class Rect
        {
        public:
            Size<T> GetSize() const { return Size<T>(x2 - x1, y2 - y1); }

            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (members, constructors, SetSize)
        struct ImagePlane
        {
            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}
            ImagePlane(const ImagePlane& other)
                : Width(other.Width), Height(other.Height), Pitch(other.Pitch), DataSize(other.DataSize),
                  pData(other.pData)
            {
            }

            void SetSize(const Size<unsigned long>& size)
            {
                Width = size.Width;
                Height = size.Height;
            }

            unsigned long Width;
            unsigned long Height;
            unsigned __int64 Pitch;
            unsigned __int64 DataSize;
            unsigned char* pData;
        };

        // src: PDB 1.10.155 (GetPlane, layout)
        class ImageData
        {
        public:
            void GetPlane(unsigned int index, ImagePlane* plane) const;

            uint8_t unknown000[0x40];
        };

        void ConvertImagePlane(const ImagePlane& dest, const ImagePlane& source, ImageFormat format,
                               unsigned int formatPlaneIndex, ScanlineCopyFn copyScanline, Palette* palette,
                               void* arg);

        // src: PDB 1.10.155 (slot 0, member)
        class MappedTextureBase
        {
        public:
            virtual ~MappedTextureBase();

            uint8_t unknown008[0x10];
            ImageData Data;
        };

        // src: PDB 1.10.155 (slot 0, mapTexture's and unmapTexture's slots)
        class TextureManager
        {
        public:
            virtual ~TextureManager();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual MappedTextureBase* mapTexture(Texture* texture, unsigned int mipLevel, unsigned int levelCount);
            virtual void unmapTexture(Texture* texture, bool applyUpdate);
        };

        // src: PDB 1.10.155 (members)
        class TextureManagerLocks
        {
        public:
            uint8_t unknown000[0x10];
            TextureManager* pManager;
        };

        // src: PDB 1.10.155 (slots)
        struct TextureFormat
        {
            virtual ~TextureFormat();
            virtual ImageFormat GetImageFormat() const = 0;
            virtual ScanlineCopyFn GetScanlineCopyFn() const = 0;
        };

        // src: PDB 1.10.155 (slots, members, UpdateDesc)
        class Texture
        {
        public:
            struct UpdateDesc
            {
                ImagePlane SourcePlane;
                Rect<unsigned long> DestRect;
                unsigned int PlaneIndex;
            };

            virtual ~Texture();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual ImageFormat GetImageFormat() const;

            uint8_t unknown008[0x18];
            Ptr<TextureManagerLocks> pManagerLocks;
            uint8_t unknown028[0x20];
            MappedTextureBase* pMap;
            const TextureFormat* pFormat;
            uint8_t unknown058[0x8];
        };

        namespace D3D1x
        {
            class TextureManager : public Render::TextureManager
            {
            };

            // src: PDB 1.10.155 (base, members)
            struct TextureFormat : public Render::TextureFormat
            {
                // src: PDB 1.10.155 (members)
                struct Mapping
                {
                    ImageFormat Format;
                    int D3DFormat;
                    unsigned char BytesPerPixel;
                };

                const Mapping* pMapping;
            };

            // src: PDB 1.10.155 (base, Update, GetManager, GetTextureFormat)
            class Texture : public Render::Texture
            {
            public:
                TextureManager* GetManager() const { return static_cast<TextureManager*>(pManagerLocks->pManager); }
                const TextureFormat* GetTextureFormat() const { return static_cast<const TextureFormat*>(pFormat); }

                virtual bool Update(const UpdateDesc* updates, unsigned int count, unsigned int mipLevel);
            };

            bool Texture::Update(const UpdateDesc* updates, unsigned int count, unsigned int mipLevel)
            {
                if (!GetManager()->mapTexture(this, mipLevel, 1))
                {
                    return false;
                }

                ImageFormat imageFormat = GetImageFormat();
                ImagePlane dplane;

                // copy each update's source plane into its rectangle of the mapped texture
                for (unsigned int index = 0; index < count; index++)
                {
                    const UpdateDesc& update = updates[index];
                    ImagePlane splane(update.SourcePlane);

                    pMap->Data.GetPlane(update.PlaneIndex, &dplane);
                    dplane.pData += update.DestRect.y1 * dplane.Pitch +
                                    update.DestRect.x1 * GetTextureFormat()->pMapping->BytesPerPixel;

                    splane.SetSize(update.DestRect.GetSize());
                    dplane.SetSize(update.DestRect.GetSize());
                    ConvertImagePlane(dplane, splane, imageFormat, update.PlaneIndex, pFormat->GetScanlineCopyFn(), 0, 0);
                }

                GetManager()->unmapTexture(this, true);
                return true;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_Texture_Update

// @f4 0x142145500  Scaleform/render/Render_Image.h:949
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_Texture_UpdateRenderTargetData()
{
    return false;
}

// @f4 0x142145510  Scaleform/render/Render_Image.h:950
namespace ns_Scaleform_Render_Texture_UpdateStagingData {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_Texture_UpdateStagingData()
{
    return false;
}
}   // namespace ns_Scaleform_Render_Texture_UpdateStagingData

// @f4 0x142145520  Scaleform/render/d3d1x/D3D1x_Texture.cpp:340
namespace ns_Scaleform_Render_D3D1x_Texture_computeUpdateConvertRescaleFlags {
// src: PC_PDB_2019 0x142145520
// Scaleform/Render/D3D1x/D3D1x_Texture.cpp: picks the rescale filter and buffer format for the texture's DXGI
// format, and asks for a conversion when the format can't be rescaled or mip-mapped in software directly.

// Whether software mip generation handles this DXGI format.
bool Scaleform_Render_D3D1x_IsD3DFormatMipGenCompatible(unsigned int d3dFormat);

namespace Scaleform
{
namespace Render
{
    enum ImageFormat
    {
        Image_None = 0,
        Image_R8G8B8A8 = 1,
        Image_A8 = 9
    };

    enum ResizeImageType
    {
        ResizeNone = 0,
        ResizeRgbToRgb = 1,
        ResizeRgbaToRgba = 2,
        ResizeRgbToRgba = 3,
        ResizeGray = 4
    };

    // src: Scaleform (TextureFormat, reduced)
    struct TextureFormat
    {
        virtual ~TextureFormat();
    };

    // src: Scaleform (Render::Texture, reduced)
    class Texture
    {
    public:
        virtual ~Texture();

        char m_pad[0x48];
        const TextureFormat* pFormat;   // 50
    };

namespace D3D1x
{
    enum DXGI_FORMAT
    {
        DXGI_FORMAT_R8G8B8A8_UNORM = 28,
        DXGI_FORMAT_A8_UNORM = 65,
        DXGI_FORMAT_B8G8R8A8_UNORM = 87
    };

    // src: Scaleform (D3D1x::TextureFormat::Mapping, reduced)
    struct TextureFormatMapping
    {
        ImageFormat Format;             // 00
        DXGI_FORMAT D3DFormat;          // 04
    };

    // src: Scaleform (D3D1x::TextureFormat, reduced)
    struct TextureFormat : public Render::TextureFormat
    {
        const TextureFormatMapping* pMapping;   // 08
    };

    // src: PC_PDB_2019 (Scaleform::Render::D3D1x::Texture, reduced)
    class Texture : public Render::Texture
    {
    public:
        const TextureFormat* GetTextureFormat() const { return static_cast<const TextureFormat*>(pFormat); }

        virtual void computeUpdateConvertRescaleFlags(bool rescale, bool swMipGen, ImageFormat inputFormat,
                                                      ResizeImageType& rescaleType, ImageFormat& rescaleBuffFromat,
                                                      bool& convert);
    };

    void Texture::computeUpdateConvertRescaleFlags(bool rescale, bool swMipGen, ImageFormat inputFormat,
                                                   ResizeImageType& rescaleType, ImageFormat& rescaleBuffFromat,
                                                   bool& convert)
    {
        if (rescale)
        {
            switch (GetTextureFormat()->pMapping->D3DFormat)
            {
            case DXGI_FORMAT_R8G8B8A8_UNORM:
            case DXGI_FORMAT_B8G8R8A8_UNORM:
                rescaleBuffFromat = Image_R8G8B8A8;
                rescaleType = ResizeRgbaToRgba;
                break;
            case DXGI_FORMAT_A8_UNORM:
                rescaleBuffFromat = Image_A8;
                rescaleType = ResizeGray;
                break;
            default:
                convert = true;
                break;
            }
        }
        if (swMipGen && !Scaleform_Render_D3D1x_IsD3DFormatMipGenCompatible(GetTextureFormat()->pMapping->D3DFormat))
        {
            convert = true;
        }
    }
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_Texture_computeUpdateConvertRescaleFlags

// @f4 0x1421455a0  Scaleform/render/d3d1x/D3D1x_Texture.cpp:813
namespace ns_Scaleform_Render_D3D1x_TextureManager_initTextureFormats {
extern const void* Scaleform_Render_D3D1x_TextureFormat_vftable[];
namespace Scaleform {
class MemoryHeap {
public:
    void* AllocAutoHeap(const void* owner, size_t bytes, const unsigned int* stat) {
        typedef void* (*Allocate)(MemoryHeap*, const void*, size_t, const unsigned int*);
        return reinterpret_cast<Allocate>((*reinterpret_cast<void***>(this))[14])(this, owner, bytes, stat);
    }
};
template<class T, int Stat> struct AllocatorLH {};
struct ArrayDefaultPolicy {};
template<class T, class Allocator, class Policy> struct ArrayDataBase {
    T* Data;
    size_t Size, Capacity;
    void Reserve(const void* heapAddress, size_t capacity);
    void PushBack(T value) {
        size_t size = Size + 1;
        if (size < Size) {
            if (size < Capacity / 2) Reserve(this, size);
        } else if (size > Capacity) {
            Reserve(this, size + size / 4);
        }
        Size = size;
        new (Data + size - 1) T(value);
    }
};
namespace Render {
struct TextureFormat;
namespace D3D1x {
struct FormatMapping {
    unsigned int Format;
    DXGI_FORMAT D3DFormat;
    unsigned int BytesPerPixel;
    D3D_FEATURE_LEVEL FeatureLevel;
    void* CopyFunction;
    void* UncopyFunction;
};
struct NativeTextureFormat {
    const void* VTable;
    const FormatMapping* pMapping;
    unsigned int Flags;
    NativeTextureFormat(const FormatMapping* mapping) : VTable(Scaleform_Render_D3D1x_TextureFormat_vftable), pMapping(mapping), Flags(0) {}
};
class TextureManager {
    void initTextureFormats();
    ID3D11Device* Device() const { return *reinterpret_cast<ID3D11Device* const*>(reinterpret_cast<const char*>(this) + 0xb0); }
    ArrayDataBase<TextureFormat*,AllocatorLH<TextureFormat*,2>,ArrayDefaultPolicy>& Formats() { return *reinterpret_cast<ArrayDataBase<TextureFormat*,AllocatorLH<TextureFormat*,2>,ArrayDefaultPolicy>*>(this + 0x68); }
};
}}}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern Scaleform::Render::D3D1x::FormatMapping Scaleform_Render_D3D1x_TextureFormatMapping[];
extern const void* Scaleform_Render_D3D1x_TextureFormat_vftable[];
// src: PC_PDB_2019 0x1421455a0
void Scaleform::Render::D3D1x::TextureManager::initTextureFormats()
{
    D3D_FEATURE_LEVEL level = Device()->GetFeatureLevel();
    for (FormatMapping* mapping = Scaleform_Render_D3D1x_TextureFormatMapping; mapping->Format; ++mapping) {
        if (level < mapping->FeatureLevel) continue;
        unsigned int formatSupport;
        if (FAILED(Device()->CheckFormatSupport(mapping->D3DFormat, &formatSupport))) continue;
        if (!(formatSupport & D3D11_FORMAT_SUPPORT_TEXTURE2D)) continue;
        unsigned int stat = 72;
        void* memory = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(NativeTextureFormat), &stat);
        NativeTextureFormat* format = new (memory) NativeTextureFormat(mapping);
        ArrayDataBase<TextureFormat*,AllocatorLH<TextureFormat*,2>,ArrayDefaultPolicy>& formats = Formats();
        size_t size = formats.Size + 1;
        if (size < formats.Size) {
            if (size < formats.Capacity / 2) formats.Reserve(&formats, size);
        } else if (size > formats.Capacity) {
            formats.Reserve(&formats, size + size / 4);
        }
        formats.Size = size;
        new (formats.Data + size - 1) TextureFormat*(reinterpret_cast<TextureFormat*>(format));
        while ((mapping + 1)->Format == mapping->Format) ++mapping;
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_initTextureFormats

// @f4 0x142145700  Scaleform/render/d3d1x/D3D1x_Texture.cpp:866
namespace ns_Scaleform_Render_D3D1x_TextureManager_processInitTextures {
namespace Scaleform {
class WaitCondition {
public:
    void NotifyAll();
};

class RefCountImpl {
public:
    virtual ~RefCountImpl();

private:
    int RefCount;
};

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(-1);
        pNext = reinterpret_cast<T*>(-1);
    }
};

template <class T>
class List {
public:
    bool IsEmpty() const { return Root.pNext == static_cast<const T*>(&Root); }
    T* GetFirst() const { return Root.pNext; }

    void PushBack(T* node)
    {
        node->pPrev = Root.pPrev;
        node->pNext = static_cast<T*>(&Root);
        Root.pPrev->pNext = node;
        Root.pPrev = node;
    }

private:
    ListNode<T> Root;
};

namespace Render {
class Texture : public RefCountImpl, public ListNode<Texture> {
public:
    virtual bool Initialize();
};

class DepthStencilSurface : public RefCountImpl, public ListNode<DepthStencilSurface> {
public:
    virtual void GetSize() const;
    virtual void LoseManager();
    virtual bool Initialize();
};

class TextureManagerLocks {
    char lockState[0x68];

public:
    WaitCondition TextureInitWC;
};

class TextureManager : public RefCountImpl {
protected:
    virtual void processInitTextures();

    char managerState[0x38];
    TextureManagerLocks* pLocks;
    char textureState[0x30];
    List<Texture> Textures;
    List<Texture> TextureInitQueue;
    List<DepthStencilSurface> DepthStencilInitQueue;
};

namespace D3D1x {
class TextureManager : public Render::TextureManager {
private:
    virtual void processInitTextures();
};

// src: PC_PDB_2019 0x142145700
void TextureManager::processInitTextures()
{
    if (TextureInitQueue.IsEmpty() && DepthStencilInitQueue.IsEmpty())
        return;

    while (!TextureInitQueue.IsEmpty()) {
        Texture* texture = TextureInitQueue.GetFirst();
        texture->RemoveNode();
        texture->pPrev = texture->pNext = 0;
        if (texture->Initialize())
            Textures.PushBack(texture);
    }

    while (!DepthStencilInitQueue.IsEmpty()) {
        DepthStencilSurface* surface = DepthStencilInitQueue.GetFirst();
        surface->RemoveNode();
        surface->pPrev = surface->pNext = 0;
        surface->Initialize();
    }

    pLocks->TextureInitWC.NotifyAll();
}
} // namespace D3D1x
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_processInitTextures

// @f4 0x142145850  Scaleform/render/d3d1x/D3D1x_Texture.cpp:856
namespace ns_Scaleform_Render_D3D1x_TextureManager_processTextureKillList {
namespace Scaleform {
class SysAllocPaged;

class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;
    struct AllocInfo { unsigned int StatId; };

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* allocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* allocation, size_t size);
    virtual void Free(void* allocation);
    virtual MemoryHeap* GetAllocHeap(const void* address);
    virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <unsigned Minimum, unsigned Granularity, bool NeverShrink> struct ArrayConstPolicy {
    enum { MinCapacity = Minimum };
    size_t Capacity;
};

template <class T, int Stat, class Policy> class ArrayLH {
public:
    size_t GetSize() const { return Size; }
    T operator[](size_t index) const { return Data[index]; }

    void Clear() {
        if (Size > 0 && PolicyData.Capacity / 2 > 0)
            Reserve(Policy::MinCapacity);
        Size = 0;
    }

private:
    void Reserve(size_t capacity) {
        const size_t bytes = capacity * sizeof(T);
        if (Data) {
            Data = static_cast<T*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, bytes));
        } else {
            const MemoryHeap::AllocInfo info = {Stat};
            Data = static_cast<T*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, bytes, &info));
        }
        PolicyData.Capacity = capacity;
    }

    T* Data;
    size_t Size;
    Policy PolicyData;
};

namespace Render {
namespace D3D1x {
class TextureManager {
    virtual void processTextureKillList();

    typedef ArrayConstPolicy<8, 8, false> KillListPolicy;
    char TextureManagerState[0x190];
    ArrayLH<ID3D11Resource*, 72, KillListPolicy> D3DTextureKillList;
    ArrayLH<ID3D11View*, 72, KillListPolicy> D3DTexViewKillList;
};

// src: PC_PDB_2019 0x142145850
void TextureManager::processTextureKillList() {
    for (unsigned int i = 0; i < D3DTexViewKillList.GetSize(); ++i)
        D3DTexViewKillList[i]->Release();
    for (unsigned int i = 0; i < D3DTextureKillList.GetSize(); ++i)
        D3DTextureKillList[i]->Release();
    D3DTexViewKillList.Clear();
    D3DTextureKillList.Clear();
}
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_processTextureKillList

// @f4 0x142145980  Scaleform/render/Render_Image.h:977
namespace ns_Scaleform_Render_Texture_uploadImage {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Texture_uploadImage() {
}
}   // namespace ns_Scaleform_Render_Texture_uploadImage
