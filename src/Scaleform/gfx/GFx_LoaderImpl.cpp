// Functions of Scaleform/gfx/GFx_LoaderImpl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include "shared/ObjectSlot.h"

// @f4 0x14212a1a0  Scaleform/kernel/SF_RefCount.h:409
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_ResourceWeakLib_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}

// @f4 0x14212a2b0  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_File_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x14212a2f0  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_ImageFileHandlerRegistry_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x14212a350  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_LoadStates_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x14212a3b0  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_GFx_Resource_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_MovieDataDef_ctor_GFx_LoaderImpl(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_GFx_Resource_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x14212a490  Scaleform/gfx/GFx_LoaderImpl.h:90
namespace ns_Scaleform_GFx_ExporterInfoImpl_ctor {
struct ExporterInfoImpl;

struct ExporterInfoImpl
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    unsigned short m18; // +0x18
    uint8_t pad1a[0x2];
    int m1c; // +0x1c
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
};

void Scaleform_String_ctor_SF_String_2(void*);

void* Scaleform_GFx_ExporterInfoImpl_ctor(ExporterInfoImpl* apArg1)
{
    Scaleform_String_ctor_SF_String_2(&apArg1->m20);
    Scaleform_String_ctor_SF_String_2(&apArg1->m28);
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m0 = 0;
    apArg1->m10 = 0;
    apArg1->m8 = 0;
    apArg1->m1c = 0;
    apArg1->m18 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ExporterInfoImpl_ctor

// @f4 0x14212a500  Scaleform/gfx/GFx_ImageResource.h:104
namespace ns_Scaleform_GFx_ImageResource_ctor_ImageSource {
// src: PC_PDB_2019 0x14212a500
// Scaleform::GFx::ImageResource::ImageResource(Render::ImageSource* pimageSrc, Resource::ResourceUse use)
// (Scaleform/GFx/GFx_LoaderImpl.cpp): an image resource made from an image source; the source is kept and the
// delegate image is left empty until the image is created.

extern const void* const Scaleform_GFx_Resource_vftable[];   // Scaleform::GFx::Resource vtable
extern const void* const Scaleform_GFx_ImageResource_vftable[];   // Scaleform::GFx::ImageResource vtable
extern const void* const Scaleform_GFx_ImageResource_ImageDelegate_vftable[];   // Scaleform::GFx::ImageResource::ImageDelegate vtable

namespace Scaleform
{
    // src: Scaleform SDK (AtomicInt: a volatile value)
    template <class T>
    class AtomicInt
    {
    public:
        // Reads the previous value (kept for its volatile access), then stores the new one.
        void Store_Release(T val)
        {
            T old = Value;
            old = Value;
            Value = val;
        }

        volatile T Value;
    };

    // src: Scaleform SDK (AtomicPtr: a volatile pointer)
    template <class T>
    class AtomicPtr
    {
    public:
        AtomicPtr() { Store_Release(0); }

        // Stores the pointer, then reads it back.
        void Store_Release(T* val)
        {
            Value = val;
            T* check = Value;
        }

        T* volatile Value;
    };

    // src: Scaleform SDK (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    // src: Scaleform SDK (RefCountVImpl: virtual AddRef/Release)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        virtual void AddRef();
        virtual void Release();
    };

    // src: Scaleform SDK (Ptr<C>, reduced)
    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

namespace Render
{
    // src: Scaleform SDK (Render::ImageBase)
    class ImageBase : public RefCountVImpl
    {
    };

    class Texture;

    // src: Scaleform SDK (Render::Image, reduced)
    class Image : public ImageBase
    {
    public:
        Image() : pUpdateSync(0), pInverseMatrix(0) {}
        virtual ~Image();

        AtomicPtr<Texture> pTexture;   // 10
        void* pUpdateSync;          // 18
        void* pInverseMatrix;       // 20
    };

    class ImageSource : public ImageBase
    {
    };
}

namespace GFx
{
    // src: Scaleform SDK (ResourceKey)
    class ResourceKey
    {
    public:
        ResourceKey();

        void* pKeyInterface;   // 00
        void* hKeyData;        // 08
    };

    // src: Scaleform SDK (Resource: ref count and owning library)
    class Resource
    {
    public:
        enum ResourceUse
        {
            Use_None = 0,
            Use_Bitmap = 1
        };

        // The derived class passes its vtable: the base one is in place while the count is set.
        Resource(const void* const* pvtable)
        {
            vfptr = Scaleform_GFx_Resource_vftable;
            RefCount.Store_Release(1);
            pLib = 0;
            vfptr = pvtable;
        }

        const void* const* vfptr;   // 00
        AtomicInt<int> RefCount;    // 08
        void* pLib;                 // 10
    };

    // src: Scaleform SDK (ImageResource)
    class ImageResource : public Resource
    {
    public:
        // src: Scaleform SDK (ImageResource::ImageDelegate)
        class ImageDelegate : public Render::Image
        {
        public:
            ImageDelegate()
            {
                *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_ImageResource_ImageDelegate_vftable;
            }

            Ptr<Render::Image> pImage;   // 28
        };

        ImageResource(Render::ImageSource* pimageSrc, ResourceUse use) throw();

        void SetImageSource(Render::ImageSource* pimageSrc)
        {
            if (pImage && pImage != &Delegate)
                pImage->Release();
            pImage = pimageSrc;
            Delegate.pImage = 0;
            if (pImage)
                pImage->AddRef();
        }

        Render::ImageBase* pImage;   // 18
        ImageDelegate Delegate;      // 20
        ResourceKey Key;             // 50
        ResourceUse UseType;         // 60
    };

    ImageResource::ImageResource(Render::ImageSource* pimageSrc, ResourceUse use) throw()
        : Resource(Scaleform_GFx_ImageResource_vftable), pImage(0)
    {
        SetImageSource(pimageSrc);
        UseType = use;
    }
}
}
}   // namespace ns_Scaleform_GFx_ImageResource_ctor_ImageSource

// @f4 0x14212ab50  Scaleform/gfx/GFx_LoaderImpl.cpp:286
namespace ns_Scaleform_GFx_LoaderTask_ctor {
struct LoaderTask;
struct LoadStates;

struct LoaderTask
{
    void* m0;
    volatile int m8;
    uint8_t padc[0x4];
    int ThisTaskId;
    volatile int m14;
    void* pLoadStates;
};

struct LoadStates
{
    uint8_t pad0[0x60];
    void* pLoaderImpl;
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern bool Scaleform_GFx_Task_vftable[];
extern unsigned char Scaleform_GFx_LoaderTask_vftable[];
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_GFx_LoaderImpl_RegisterLoadProcess(void*, LoaderTask*);

LoaderTask* Scaleform_GFx_LoaderTask_ctor(LoaderTask* apArg1, LoadStates* pls, int id)
{
    (&apArg1->m0)[0] = Scaleform_RefCountImplCore_vftable;
    apArg1->ThisTaskId = id;
    (&apArg1->m8)[0] = 1;
    (&apArg1->m0)[0] = Scaleform_GFx_Task_vftable;
    apArg1->m14 = 0;
    apArg1->m0 = Scaleform_GFx_LoaderTask_vftable;
    if (pls != 0)
    {
        Scaleform_RefCountImpl_AddRef(pls);
    }
    (&apArg1->pLoadStates)[0] = pls;
    Scaleform_GFx_LoaderImpl_RegisterLoadProcess(pls->pLoaderImpl, apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_LoaderTask_ctor

// @f4 0x14212abc0  Scaleform/gfx/GFx_LoaderImpl.h:134
namespace ns_Scaleform_GFx_MovieHeaderData_ctor {
struct MovieHeaderData;

struct MovieHeaderData
{
    int m0; // +0x0
    unsigned int m4; // +0x4
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    uint8_t pad2c[0x4];
    int m30; // +0x30
    uint8_t pad34[0x4];
    void* m38; // +0x38
    void* m40; // +0x40
    unsigned short m48; // +0x48
    uint8_t pad4a[0x2];
    int m4c; // +0x4c
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0x7];
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
};

void Scaleform_String_ctor_SF_String_2(void*);

MovieHeaderData* Scaleform_GFx_MovieHeaderData_ctor(MovieHeaderData* apArg1)
{
    apArg1->m4 = 0xffffffff;
    apArg1->m0 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0x3f800000;
    apArg1->m28 = 0;
    Scaleform_String_ctor_SF_String_2(&apArg1->m50);
    Scaleform_String_ctor_SF_String_2(&apArg1->m58);
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    apArg1->m30 = 0;
    apArg1->m40 = 0;
    apArg1->m38 = 0;
    apArg1->m4c = 0;
    apArg1->m48 = 0;
    apArg1->m24 = 1;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieHeaderData_ctor

// @f4 0x14212ac30  Scaleform/gfx/GFx_LoaderImpl.cpp:607
namespace ns_Scaleform_GFx_MovieImageLoadTask_ctor {
namespace Scaleform
{
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

private:
    volatile int RefCount;
};

class RefCountVImpl : public RefCountImplCore
{
public:
    void AddRef();
};

class File : public RefCountVImpl
{};

template <class T>
class Ptr
{
public:

    Ptr() : pObject(nullptr) {}

    explicit Ptr(T* object)
    {
        if (object)
        {
            object->AddRef();
        }
        pObject = object;
    }

    T* operator->() const { return pObject; }

private:
    T* pObject;
};

namespace GFx
{
class Resource
{
public:
    void AddRef();
};

class MovieDataDef : public Resource
{};
class MovieDefImpl : public Resource
{};

class ImageResource;
class MovieDefBindStates;
class LogState;
class ParseControl;
class ProgressHandler;
class TaskManager;
class ImageFileHandlerRegistry;
class ZlibSupportBase;
class ASSupport;
class ResourceWeakLib;
class LoaderTask;

class LoaderImpl
{
public:
    void RegisterLoadProcess(LoaderTask* task);
};

// src: PC_PDB_2019 type layout
class LoadStates : public RefCountVImpl
{
public:
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
    Ptr<ParseControl> pParseControl;
    Ptr<ProgressHandler> pProgressHandler;
    Ptr<TaskManager> pTaskManager;
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
    Ptr<ZlibSupportBase> pZlibSupport;
    Ptr<ASSupport> pAS2Support;
    Ptr<ASSupport> pAS3Support;
    Ptr<ResourceWeakLib> pWeakResourceLib;
    Ptr<LoaderImpl> pLoaderImpl;
};

class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unknown
    };
};

extern const void* const Scaleform_RefCountImplCore_vftable[];
extern const void* const Scaleform_GFx_Task_vftable[];
extern const void* const Scaleform_GFx_LoaderTask_vftable[];
extern const void* const Scaleform_GFx_MovieImageLoadTask_vftable[];

// src: PC_PDB_2019 type layout
class MovieImageLoadTask
{
public:
    MovieImageLoadTask(MovieDataDef* pdef, MovieDefImpl* pdefImpl, File* pin,
                       FileTypeConstants::FileFormatType format, LoadStates* pls);

private:
    void InitializeTask();


    // src: Reference-count base layout
    struct RefCountStorage
    {
        const void* const* DispatchTable;
        volatile int RefCount;
    };

    // src: Task initialization and the movie image task type
    enum TaskId
    {
        Task_MovieImage = 0x20002
    };

    enum TaskState
    {
        State_Idle
    };

    RefCountStorage RefCountBase;
    TaskId Id;
    volatile TaskState State;
    Ptr<LoadStates> pLoadStates;
    Ptr<MovieDataDef> pDef;
    Ptr<MovieDefImpl> pDefImpl;
    Ptr<File> pImageFile;
    FileTypeConstants::FileFormatType ImageFormat;
    Ptr<ImageResource> pImageRes;
};

inline void MovieImageLoadTask::InitializeTask()
{
    RefCountBase.DispatchTable = Scaleform_RefCountImplCore_vftable;
    Id = Task_MovieImage;
    RefCountBase.RefCount = 1;
    RefCountBase.DispatchTable = Scaleform_GFx_Task_vftable;
    State = State_Idle;
}

// src: PC_PDB_2019 0x14212ac30
MovieImageLoadTask::MovieImageLoadTask(MovieDataDef* pdef, MovieDefImpl* pdefImpl, File* pin,
                                       FileTypeConstants::FileFormatType format, LoadStates* pls)
    : pLoadStates((InitializeTask(), RefCountBase.DispatchTable = Scaleform_GFx_LoaderTask_vftable, pls))
    , pDef((pls->pLoaderImpl->RegisterLoadProcess(reinterpret_cast<LoaderTask*>(this)),
            RefCountBase.DispatchTable = Scaleform_GFx_MovieImageLoadTask_vftable, pdef))
    , pDefImpl(pdefImpl)
    , pImageFile(pin)
    , ImageFormat(format)
    , pImageRes()
{
}
}
}
}   // namespace ns_Scaleform_GFx_MovieImageLoadTask_ctor

// @f4 0x14212ad20  Scaleform/gfx/GFx_LoaderImpl.h:178
extern void Scaleform_GFx_MovieHeaderData_ctor(uint64_t);
extern void Scaleform_GFx_Stream_ctor_File(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

int64_t Scaleform_GFx_SWFProcessInfo_ctor(int64_t self,uint64_t pheap)
{
  Scaleform_GFx_Stream_ctor_File((uint64_t)(self), (uint64_t)(0), (uint64_t)(pheap), (uint64_t)(0), (uint64_t)(0));
  Scaleform_GFx_MovieHeaderData_ctor((uint64_t)(self + 0x280));
  *(uint16_t *)(self + 0x300) = 0;
  return self;
}

// @f4 0x14212ae30  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_LoaderImpl {
struct Object;

class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

extern Object* Scaleform_Memory_pGlobalHeap;

struct RefBlock {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct Slot {
    int64_t key;
    uint64_t unk08;
    uint64_t refPtr;
    void* unk28;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

void Scaleform_RefCountImpl_Release(void* ptr);

void Scaleform_HashSetBase_dtor_LoaderImpl(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                void* ptr = slot.unk28;
                if (ptr)
                    Scaleform_RefCountImpl_Release(ptr);

                RefBlock* block = (RefBlock*)(slot.refPtr & 0xfffffffffffffffc);
                if (_InterlockedDecrement(&block->refCount) == 0)
                    ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(block);

                slot.key = -2;
            }
        }
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_LoaderImpl

// @f4 0x14212afa0
namespace ns_Scaleform_StringLH_HashNode_dtor_LoaderImpl {
struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* ptr);

struct Block
{
    uint64_t unk00;
    long refCount;
};

struct Owner
{
    uint64_t tagged;
    void* ptr;
};

void Scaleform_StringLH_HashNode_dtor_LoaderImpl(Owner* owner)
{
    if (owner->ptr != 0)
        Scaleform_RefCountImpl_Release(owner->ptr);

    Block* block = (Block*)(owner->tagged & ~(uint64_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->unk60(block);
}
}   // namespace ns_Scaleform_StringLH_HashNode_dtor_LoaderImpl

// @f4 0x14212b000
namespace ns_Scaleform_GFx_ExporterInfoImpl_dtor {
struct Object;

struct MemoryHeap {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* block);
};

extern Object* Scaleform_Memory_pGlobalHeap;

struct RefBlock {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct ExporterInfoImpl {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

void Scaleform_GFx_ExporterInfoImpl_dtor(ExporterInfoImpl* object)
{
    if (object->unk30 != 0)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free((void*)object->unk30);

    RefBlock* block28 = (RefBlock*)(object->unk28 & ~(uint64_t)3);
    if (_InterlockedDecrement(&block28->refCount) == 0)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(block28);

    RefBlock* block20 = (RefBlock*)(object->unk20 & ~(uint64_t)3);
    if (_InterlockedDecrement(&block20->refCount) == 0)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(block20);
}
}   // namespace ns_Scaleform_GFx_ExporterInfoImpl_dtor

// @f4 0x14212b070  Scaleform/gfx/GFx_LoaderImpl.cpp:359
namespace ns_Scaleform_GFx_LoaderImpl_dtor {
struct LoaderImpl;

struct LoaderImpl
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
    uint8_t pad41[0x2f];
    unsigned char m70; // +0x70
};

extern unsigned char Scaleform_GFx_StateBag_vftable[];
extern unsigned char Scaleform_GFx_LogBase_Scaleform_GFx_LoaderImpl_vftable[];
extern unsigned char Scaleform_GFx_LoaderImpl_vftable_RefCountBase[];
extern unsigned char Scaleform_GFx_LoaderImpl_vftable_StateBag[];
extern unsigned char Scaleform_GFx_LoaderImpl_vftable_LogBase[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_Lock_dtor(void*);
void Scaleform_HashSetBase_dtor_LoaderImpl(void*);
void Scaleform_GFx_LoaderImpl_CancelLoading(LoaderImpl*);

void Scaleform_GFx_LoaderImpl_dtor(LoaderImpl* apArg1)
{
    apArg1->m0 = Scaleform_GFx_LoaderImpl_vftable_RefCountBase;
    apArg1->m10 = Scaleform_GFx_LoaderImpl_vftable_StateBag;
    apArg1->m18 = Scaleform_GFx_LoaderImpl_vftable_LogBase;
    Scaleform_GFx_LoaderImpl_CancelLoading(apArg1);
    Scaleform_HashSetBase_dtor_LoaderImpl(&apArg1->m70);
    Scaleform_Lock_dtor(&apArg1->m40);
    if (apArg1->m28 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m28);
    }
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20);
    }
    apArg1->m18 = Scaleform_GFx_LogBase_Scaleform_GFx_LoaderImpl_vftable;
    apArg1->m10 = Scaleform_GFx_StateBag_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_LoaderImpl_dtor

// @f4 0x14212b0f0  Scaleform/gfx/GFx_LoaderImpl.cpp:291
namespace ns_Scaleform_GFx_LoaderTask_dtor {
struct LoaderTask;
struct LoadStates;

struct LoaderTask
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    LoadStates* pLoadStates; // +0x18
};

struct LoadStates
{
    uint8_t pad0[0x60];
    void* pLoaderImpl; // +0x60
};

extern unsigned char Scaleform_GFx_Task_vftable[];
extern unsigned char Scaleform_GFx_LoaderTask_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_GFx_LoaderImpl_UnRegisterLoadProcess(void*, void*);

void Scaleform_GFx_LoaderTask_dtor(LoaderTask* apArg1)
{
    apArg1->m0 = Scaleform_GFx_LoaderTask_vftable;
    Scaleform_GFx_LoaderImpl_UnRegisterLoadProcess(apArg1->pLoadStates->pLoaderImpl, apArg1);
    if (apArg1->pLoadStates != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pLoadStates);
    }
    apArg1->m0 = Scaleform_GFx_Task_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_LoaderTask_dtor

// @f4 0x14212b140
namespace ns_Scaleform_GFx_MovieHeaderData_dtor {
// src: PC_PDB_2019 0x14212b140

namespace Scaleform {
namespace GFx {

struct Heap {
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void ReleaseInstance(void* object) = 0;
};

extern Heap* Scaleform_Memory_pGlobalHeap;

struct RefObject {
    void* vtable;
    volatile long RefCount;
};

struct ExporterInfoImpl {
    char head[0x20];
    uintptr_t mFirst;
    uintptr_t mSecond;
    void* mThird;
    char tail[0x10];
};

struct MovieHeaderData {
    unsigned long FileLength;
    int Version;
    char pad0[8];
    float FrameRect[4];
    float FPS;
    unsigned int FrameCount;
    unsigned int SWFFlags;
    char pad1[4];
    ExporterInfoImpl mExporterInfo;

    ~MovieHeaderData();
};

MovieHeaderData::~MovieHeaderData() {
    void* plain = mExporterInfo.mThird;
    if (plain)
        Scaleform_Memory_pGlobalHeap->ReleaseInstance(plain);

    RefObject* second = reinterpret_cast<RefObject*>(mExporterInfo.mSecond & ~static_cast<uintptr_t>(3));
    if (_InterlockedDecrement(&second->RefCount) == 0)
        Scaleform_Memory_pGlobalHeap->ReleaseInstance(second);

    RefObject* first = reinterpret_cast<RefObject*>(mExporterInfo.mFirst & ~static_cast<uintptr_t>(3));
    if (_InterlockedDecrement(&first->RefCount) == 0)
        Scaleform_Memory_pGlobalHeap->ReleaseInstance(first);
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_MovieHeaderData_dtor

// @f4 0x14212b1b0
namespace ns_Scaleform_GFx_MovieImageLoadTask_dtor {
struct MovieImageLoadTask;
struct LoadStates;

struct MovieImageLoadTask
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    LoadStates* pLoadStates; // +0x18
    void* pDef; // +0x20
    void* pDefImpl; // +0x28
    void* pImageFile; // +0x30
    uint8_t pad38[0x8];
    void* pImageRes; // +0x40
};

struct LoadStates
{
    uint8_t pad0[0x60];
    void* pLoaderImpl; // +0x60
};

extern unsigned char Scaleform_GFx_Task_vftable[];
extern unsigned char Scaleform_GFx_LoaderTask_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_GFx_Resource_Release(void*);
void Scaleform_GFx_LoaderImpl_UnRegisterLoadProcess(void*, void*);

void Scaleform_GFx_MovieImageLoadTask_dtor(MovieImageLoadTask* apArg1)
{
    if (apArg1->pImageRes != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->pImageRes);
    }
    if (apArg1->pImageFile != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pImageFile);
    }
    if (apArg1->pDefImpl != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->pDefImpl);
    }
    if (apArg1->pDef != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->pDef);
    }
    LoadStates* value = apArg1->pLoadStates;
    apArg1->m0 = Scaleform_GFx_LoaderTask_vftable;
    Scaleform_GFx_LoaderImpl_UnRegisterLoadProcess(value->pLoaderImpl, apArg1);
    if (apArg1->pLoadStates != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pLoadStates);
    }
    apArg1->m0 = Scaleform_GFx_Task_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_MovieImageLoadTask_dtor

// @f4 0x14212b230
namespace ns_Scaleform_GFx_SWFProcessInfo_dtor {
namespace Scaleform {

class SysAllocBase {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 0x60
};

}

extern Scaleform::SysAllocBase* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct StringNode {
    char pad00[8];
    volatile long RefCount;     // 0x08
};

class String {
public:
    ~String() throw()
    {
        StringNode* node = (StringNode*)(pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&node->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(node);
    }
    uintptr_t pData;
};

namespace GFx {

class Stream
{
public:
    virtual ~Stream();
    char pad08[0x268];
};

struct HeapBuffer
{
    ~HeapBuffer() throw()
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
    void* p;
};

struct MovieHeaderData
{
    char pad00[0x50];
    String name;            // 0x50 (0x2d0)
    String path;            // 0x58 (0x2d8)
    HeapBuffer buffer;      // 0x60 (0x2e0)
    char pad68[0x18];
};

struct SWFProcessInfo
{
    ~SWFProcessInfo();

    Stream stream;                  // 0x000
    uint32_t FileStartPos;          // 0x270
    uint32_t FileEndPos;
    uint32_t NextActionBlock;
    uint32_t pad27c;
    MovieHeaderData Header;         // 0x280
    uint16_t FileAttributes;        // 0x300
};

// src: PC_PDB_2019 0x14212b230
SWFProcessInfo::~SWFProcessInfo()
{
}

} }
}   // namespace ns_Scaleform_GFx_SWFProcessInfo_dtor

// @f4 0x14212b2c0  Scaleform/kernel/sf_array.h:807
struct IntArray {
    uint32_t* data;
    uint64_t size;
};

void Scaleform_ArrayData_Resize_ulong(IntArray* dest, uint64_t count);

IntArray* Scaleform_Array_operator_assign(IntArray* dest, IntArray* source)
{
    Scaleform_ArrayData_Resize_ulong(dest, source->size);

    for (uint64_t i = 0; i < dest->size; ++i) {
        dest->data[i] = source->data[i];
    }

    return dest;
}

// @f4 0x14212b310  Scaleform/kernel/sf_array.h:548
namespace ns_Scaleform_ArrayBase_operator_assign_AllocatorGH {
// src: PC_PDB_2019 0x14212b310

namespace Scaleform {

template <typename T, int SID>
struct AllocatorGH {};

struct ArrayDefaultPolicy {};

template <typename T, typename Allocator, typename SizePolicy>
struct ArrayData {
    T* Data;
    size_t Size;

    void Resize(size_t newSize);
};

template <typename ArrayDataT>
class ArrayBase {
public:
    ArrayDataT Data;

    const ArrayBase& operator=(const ArrayBase& a) {
        Data.Resize(a.Data.Size);
        for (size_t i = 0; i < Data.Size; i++) {
            Data.Data[i] = a.Data.Data[i];
        }
        return *this;
    }
};

template const ArrayBase<ArrayData<unsigned long, AllocatorGH<unsigned long, 2>, ArrayDefaultPolicy>>&
ArrayBase<ArrayData<unsigned long, AllocatorGH<unsigned long, 2>, ArrayDefaultPolicy>>::operator=(
    const ArrayBase<ArrayData<unsigned long, AllocatorGH<unsigned long, 2>, ArrayDefaultPolicy>>& a);

} // namespace Scaleform
}   // namespace ns_Scaleform_ArrayBase_operator_assign_AllocatorGH

// @f4 0x14212b370  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_File_operator_assign_GFx_LoaderImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_File_operator_assign_GFx_LoaderImpl(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_File_operator_assign_GFx_LoaderImpl

// @f4 0x14212b3b0  Scaleform/kernel/SF_RefCount.h:462
struct RefTarget {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct RefHolder {
    RefTarget* target;
};

RefHolder* Scaleform_Ptr_Scaleform_Render_ImageSource_operator_assign(RefHolder* holder, RefTarget* value)
{
    RefTarget* current = holder->target;
    if (current)
        current->unk10();
    holder->target = value;
    return holder;
}

// @f4 0x14212b3f0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadProcess_operator_assign_GFx_LoaderImpl {
// src: PC_PDB_2019 0x14212b3f0
namespace Scaleform
{
	namespace GFx
	{
		class LoadProcess;
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::LoadProcess>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadProcess_operator_assign_GFx_LoaderImpl

// @f4 0x14212b430  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadProcess_operator_assign_GFx_LoaderImpl_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_LoadProcess_operator_assign(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadProcess_operator_assign_GFx_LoaderImpl_2

// @f4 0x14212b470  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieBindProcess_operator_assign {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_MovieBindProcess_operator_assign(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieBindProcess_operator_assign

// @f4 0x14212b4b0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_operator_assign_GFx_LoaderImpl {
// src: PC_PDB_2019 0x14212b4b0
namespace Scaleform
{
	namespace GFx
	{
		class MovieDataDef;
	}
	void Scaleform_GFx_Resource_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_GFx_Resource_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::MovieDataDef>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_operator_assign_GFx_LoaderImpl

// @f4 0x14212b4f0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_operator_assign_GFx_LoaderImpl_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_Resource_AddRef(void*, void*);
void Scaleform_GFx_Resource_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_MovieDataDef_operator_assign(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_GFx_Resource_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_operator_assign_GFx_LoaderImpl_2

// @f4 0x14212b530  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_Resource_operator_assign_GFx_LoaderImpl {
// src: PC_PDB_2019 0x14212b530
namespace Scaleform
{
	namespace GFx
	{
		class Resource;
	}
	void Scaleform_GFx_Resource_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_GFx_Resource_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::Resource>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Resource_operator_assign_GFx_LoaderImpl

// @f4 0x14212b7d0
namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_LoaderImpl_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_LogBase_Scaleform_GFx_LoaderImpl_vftable[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_LogBase_Scaleform_GFx_LoaderImpl_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_LogBase_Scaleform_GFx_LoaderImpl_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_LoaderImpl_scalar_deleting_dtor

// @f4 0x14212b800
namespace ns_Scaleform_RefCountBase_Scaleform_GFx_LoaderImpl_2_scalar_deleting_dtor {
struct MemoryHeap;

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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_Scaleform_GFx_LoaderImpl_2_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_GFx_LoaderImpl_2_scalar_deleting_dtor

// @f4 0x14212b840
namespace ns_Scaleform_RefCountBase_Scaleform_GFx_Task_2_scalar_deleting_dtor {
struct MemoryHeap;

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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_Scaleform_GFx_Task_2_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_GFx_Task_2_scalar_deleting_dtor

// @f4 0x14212b880
namespace ns_Scaleform_StringLH_HashNode_scalar_deleting_dtor_LoaderImpl {
struct Object;
struct Object2;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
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
    virtual void Free(Object2*);
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_StringLH_HashNode_scalar_deleting_dtor_Ptr(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m8, apArg2);
    }
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m0) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_HashNode_scalar_deleting_dtor_LoaderImpl

// @f4 0x14212b8e0
namespace ns_Scaleform_GFx_LoaderImpl_scalar_deleting_dtor {
struct MemoryHeap;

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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_LoaderImpl_dtor(void*, int);

void* Scaleform_GFx_LoaderImpl_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_LoaderImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_LoaderImpl_scalar_deleting_dtor

// @f4 0x14212b920
namespace ns_Scaleform_GFx_LoaderTask_scalar_deleting_dtor {
struct LoaderTask;
struct LoadStates;
struct MemoryHeap;

struct LoaderTask
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    LoadStates* pLoadStates; // +0x18
};

struct LoadStates
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_Task_vftable[];
extern unsigned char Scaleform_GFx_LoaderTask_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_GFx_LoaderImpl_UnRegisterLoadProcess(void*, void*);

void* Scaleform_GFx_LoaderTask_scalar_deleting_dtor(LoaderTask* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_LoaderTask_vftable;
    Scaleform_GFx_LoaderImpl_UnRegisterLoadProcess(apArg1->pLoadStates->m60, apArg1);
    if (apArg1->pLoadStates != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pLoadStates);
    }
    apArg1->m0 = Scaleform_GFx_Task_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_LoaderTask_scalar_deleting_dtor

// @f4 0x14212b990
namespace ns_Scaleform_GFx_MovieImageLoadTask_scalar_deleting_dtor {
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
void Scaleform_GFx_MovieImageLoadTask_dtor(void*, int);

void* Scaleform_GFx_MovieImageLoadTask_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_MovieImageLoadTask_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieImageLoadTask_scalar_deleting_dtor

// @f4 0x14212b9d0
namespace ns_Scaleform_GFx_Task_scalar_deleting_dtor {
struct Task;
struct MemoryHeap;

struct Task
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
extern unsigned char Scaleform_GFx_Task_vftable[];
void Scaleform_RefCountImplCore_dtor(Task*, int);

void* Scaleform_GFx_Task_scalar_deleting_dtor(Task* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_Task_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_Task_scalar_deleting_dtor

// @f4 0x14212ba30  Scaleform/kernel/sf_hash.h:220
namespace ns_Scaleform_HashSetBase_Assign_StateBagImpl {
// src: PC_PDB_2019 0x14212ba30
// Scaleform/GFx/GFx_LoaderImpl.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return (pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    HashsetEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    struct ConstIterator
    {
        const C& operator*() const { return pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            else
                return (pHash == it.pHash) && (Index == it.Index);
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }

        bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask); }

        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const SelfType* h, SPInt index) : pHash(h), Index(index) {}

        const SelfType* pHash;
        SPInt Index;
    };

    void Clear();
    void CheckExpand(void* pheapAddr);

    bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }
    UPInt GetSize() const { return pTable == 0 ? 0 : (UPInt)pTable->EntryCount; }

    void SetCapacity(void* pheapAddr, UPInt newSize)
    {
        UPInt newRawSize = (newSize * 5) / 4;
        if (newRawSize <= GetSize())
            return;
        setRawCapacity(pheapAddr, newRawSize);
    }

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);

        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return ConstIterator(this, i0);
    }
    ConstIterator End() const { return ConstIterator(0, 0); }

    void Assign(void* pmemAddr, const SelfType& src);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }
    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
    namespace GFx
    {
    }

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    namespace GFx
    {
        class State : public RefCountImplCore
        {
        public:
            enum StateType
            {
                State_None
            };

            StateType SType;
        };

        class StateBagImpl
        {
        public:
            struct StatePtr
            {
                State* pState;
            };

            struct StatePtrHashOp
            {
                UPInt operator()(const StatePtr& p) const { return (UPInt)p.pState->SType; }
            };
        };
    }
}

typedef Scaleform::GFx::StateBagImpl::StatePtr NodeType;
typedef Scaleform::HashSetBase<NodeType, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<NodeType, 2>,
                               Scaleform::HashsetCachedEntry<NodeType, Scaleform::GFx::StateBagImpl::StatePtrHashOp> > HashSetType;

template <>
void HashSetType::Assign(void* pmemAddr, const SelfType& src)
{
    Clear();
    if (src.IsEmpty() == false)
    {
        SetCapacity(pmemAddr, src.GetSize());

        ConstIterator it;
        for (it = src.Begin(); it != src.End(); ++it)
        {
            Add(pmemAddr, *it);
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_Assign_StateBagImpl

// @f4 0x14212be30  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_ulong_AllocatorGH {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_ulong_AllocatorGH(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_ulong_AllocatorGH

// @f4 0x14212be90  Scaleform/kernel/sf_hash.h:1244
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_LoaderImpl {
struct Object;

struct MemoryManagerVtbl;

struct MemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager* self, void* block);
};

struct DataDesc
{
    uint64_t Size;
    long RefCount;
};

struct Handle
{
    uint64_t marker;
    uint64_t unk08;
    DataDesc* block;
    void* child;
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* ptr);

void Scaleform_HashsetCachedNodeEntry_Clear_LoaderImpl(Handle* handle)
{
    void* child = handle->child;
    if (child != 0)
        Scaleform_RefCountImpl_Release(child);

    DataDesc* block = (DataDesc*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->RefCount) == 0)
        (*reinterpret_cast<MemoryManager**>(&Scaleform_Memory_pGlobalHeap))->vtbl->unk60((*reinterpret_cast<MemoryManager**>(&Scaleform_Memory_pGlobalHeap)), block);

    handle->marker = 0xfffffffffffffffe;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_LoaderImpl

// @f4 0x14212cff0  Scaleform/gfx/GFx_LoaderImpl.cpp:1395
namespace ns_Scaleform_GFx_LoaderImpl_CreateMovie_LoadState_MovieDataDef {
namespace Scaleform {
class RefCountVImpl;
namespace GFx {
class LoadStates;
class LoaderImpl;
class MovieBindProcess;
class MovieDataDef;
class MovieDefImpl;
}
}
uint8_t * Scaleform_GFx_LoaderImpl_CreateMovie_LoadState(uint8_t *a1,uint8_t *a2,uint32_t a3,uint64_t a4);
namespace Scaleform {
namespace GFx {
class LoadStates {
public:
    void SetRelativePathForDataDef(Scaleform::GFx::MovieDataDef *);
};
class LoaderImpl {
public:
    struct LoadStackItem;
public:
    static Scaleform::GFx::MovieDefImpl * BindMovieAndWait(Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::MovieBindProcess *, Scaleform::GFx::LoadStates *, unsigned int, Scaleform::GFx::LoaderImpl::LoadStackItem *);
};
}
class RefCountVImpl {
public:
    void Release();
};
}

uint8_t * Scaleform_GFx_LoaderImpl_CreateMovieDefImpl(uint8_t *, uint8_t *, uint32_t, uint8_t * *, bool, uint8_t *, uint64_t);

uint8_t * Scaleform_GFx_LoaderImpl_CreateMovie_LoadState(uint8_t *pls,uint8_t *pmd,uint32_t loadConstants,uint64_t memoryArena)
{
    struct { uint8_t *v; } w_v1;
    uint8_t *createMovieDefImpl;
    uint8_t *v3;
    uint8_t *pbp;

    if (pmd != (uint8_t *)0x0) {
        ((Scaleform::GFx::LoadStates *)(pls))->SetRelativePathForDataDef((Scaleform::GFx::MovieDataDef *)(pmd));
    }
    v3 = (uint8_t *)0x0;
    pbp = (uint8_t *)0x0;
    createMovieDefImpl = Scaleform_GFx_LoaderImpl_CreateMovieDefImpl(pls,pmd,loadConstants,&pbp,false,(uint8_t *)0x0, memoryArena);
    w_v1.v = pbp;
    if (createMovieDefImpl != (uint8_t *)0x0) {
        v3 = ((uint8_t *)(Scaleform::GFx::LoaderImpl::BindMovieAndWait((Scaleform::GFx::MovieDefImpl *)(createMovieDefImpl), (Scaleform::GFx::MovieBindProcess *)(pbp), (Scaleform::GFx::LoadStates *)(pls), loadConstants, (Scaleform::GFx::LoaderImpl::LoadStackItem *)((uint8_t *)0x0))));
    }
    if (w_v1.v != (uint8_t *)0x0) {
        ((Scaleform::RefCountVImpl *)(w_v1.v))->Release();
    }
    return v3;
}
}   // namespace ns_Scaleform_GFx_LoaderImpl_CreateMovie_LoadState_MovieDataDef

// @f4 0x14212d0b0  Scaleform/gfx/GFx_LoaderImpl.cpp:1500
namespace ns_Scaleform_GFx_LoaderImpl_DetectFileFormat {
extern "C" char* strrchr(const char*, int);

namespace Scaleform {
class File {
public:
    virtual ~File();
    virtual const char* GetFilePath();
    virtual bool IsValid();
    virtual bool IsWritable();
    virtual int Tell();
    virtual __int64 LTell();
    virtual int GetLength();
    virtual __int64 LGetLength();
    virtual int GetErrorCode();
    virtual int Write(const unsigned char*, int);
    virtual int Read(unsigned char*, int);
    virtual int SkipBytes(int);
    virtual int BytesAvailable();
    virtual bool Flush();
    virtual int Seek(int, int);
};
class String {
public:
    static int CompareNoCase(const char*, const char*);
};
namespace GFx {
struct FileTypeConstants {
    enum FileFormatType { File_Unopened, File_Unknown, File_SWF, File_GFX,
        File_JPEG = 10, File_PNG, File_GIF, File_TGA, File_DDS, File_PVR = 21,
        File_GXT = 24, File_KTX = 27 };
};
class LoaderImpl : public FileTypeConstants {
public:
    static FileFormatType DetectFileFormat(File* pfile);
};

// src: PC_PDB_2019 0x14212d0b0
FileTypeConstants::FileFormatType LoaderImpl::DetectFileFormat(File* pfile) {
    if (!pfile) return File_Unopened;
    int position = pfile->Tell();
    unsigned char buffer[4] = {0, 0, 0, 0};
    FileFormatType format = File_Unknown;
    if (pfile->Read(buffer, 4) > 0) {
        switch (buffer[0]) {
        case 'C':
        case 'F':
            if (buffer[1] == 'W' && buffer[2] == 'S') format = File_SWF;
            else if (buffer[1] == 'F' && buffer[2] == 'X') format = File_GFX;
            break;
        case 0xff:
            if (buffer[1] == 0xd8) format = File_JPEG;
            break;
        case 0x89:
            if (buffer[1] == 'P' && buffer[2] == 'N' && buffer[3] == 'G') format = File_PNG;
            break;
        case 0xab:
            if (buffer[1] == 'K' && buffer[2] == 'T' && buffer[3] == 'X') format = File_KTX;
            break;
        case 'G':
            if (buffer[1] == 'I' && buffer[2] == 'F' && buffer[3] == '8') format = File_GIF;
            else if (buffer[1] == 'F' && buffer[2] == 'X') format = File_GFX;
            else if (buffer[1] == 'X' && buffer[2] == 'T' && buffer[3] == 0) format = File_GXT;
            break;
        case 'D':
            if (buffer[1] == 'D' && buffer[2] == 'S') format = File_DDS;
            break;
        case 0x34:
            pfile->Seek(44, 0);
            if (pfile->Read(buffer, 3) == 3 && buffer[0] == 'P' && buffer[1] == 'V' && buffer[2] == 'R') format = File_PVR;
            break;
        }
        pfile->Seek(position, 0);
        if (format == File_Unknown) {
            const char* path = pfile->GetFilePath();
            if (path) {
                const char* ext = strrchr(path, '.');
                if (ext && !String::CompareNoCase(ext, ".tga")) format = File_TGA;
            }
        }
    }
    return format;
}
}
}
}   // namespace ns_Scaleform_GFx_LoaderImpl_DetectFileFormat

// @f4 0x14212d5f0  Scaleform/gfx/GFx_LoaderImpl.cpp:1412
namespace ns_Scaleform_GFx_LoaderImpl_FileFormat2RenderImageFile {
// src: PC_PDB_2019 0x14212d5f0
// Scaleform::GFx::LoaderImpl::FileFormat2RenderImageFile

namespace Scaleform {

namespace Render {
enum ImageFileFormat {
    IFF_Unknown = 0,
    IFF_1 = 1,
    IFF_2 = 2,
    IFF_3 = 3,
    IFF_4 = 4,
    IFF_5 = 5,
    IFF_6 = 6,
    IFF_7 = 7,
    IFF_8 = 8,
    IFF_9 = 9,
    IFF_10 = 10,
    IFF_11 = 11
};
}

namespace GFx {

namespace FileTypeConstants {
enum FileFormatType {
    FFT_0 = 0,
    FFT_10 = 10, FFT_11 = 11, FFT_12 = 12, FFT_13 = 13,
    FFT_14 = 14, FFT_15 = 15, FFT_16 = 16, FFT_17 = 17,
    FFT_18 = 18, FFT_19 = 19, FFT_20 = 20, FFT_21 = 21,
    FFT_22 = 22, FFT_23 = 23, FFT_24 = 24, FFT_25 = 25,
    FFT_26 = 26, FFT_27 = 27
};
}

class LoaderImpl {
public:
    static Scaleform::Render::ImageFileFormat FileFormat2RenderImageFile(
        Scaleform::GFx::FileTypeConstants::FileFormatType format);
};

}
}

using namespace Scaleform;

Render::ImageFileFormat GFx::LoaderImpl::FileFormat2RenderImageFile(
    GFx::FileTypeConstants::FileFormatType format)
{
    switch (format)
    {
    case GFx::FileTypeConstants::FFT_13: return Render::IFF_5;
    case GFx::FileTypeConstants::FFT_14: return Render::IFF_3;
    case GFx::FileTypeConstants::FFT_10: return Render::IFF_2;
    case GFx::FileTypeConstants::FFT_11: return Render::IFF_4;
    case GFx::FileTypeConstants::FFT_23: return Render::IFF_11;
    case GFx::FileTypeConstants::FFT_24: return Render::IFF_8;
    case GFx::FileTypeConstants::FFT_21: return Render::IFF_6;
    case GFx::FileTypeConstants::FFT_27: return Render::IFF_7;
    case GFx::FileTypeConstants::FFT_12: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_15: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_16: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_17: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_18: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_19: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_20: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_22: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_25: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_26: return Render::IFF_1;
    default: return Render::IFF_1;
    }
}
}   // namespace ns_Scaleform_GFx_LoaderImpl_FileFormat2RenderImageFile

// @f4 0x14212db40  Scaleform/gfx/GFx_LoaderImpl.h:142
struct MovieInfo {
    unsigned int Version; // +0x00
    unsigned int Flags; // +0x04
    int Width; // +0x08
    int Height; // +0x0c
    float FPS; // +0x10
    unsigned int FrameCount; // +0x14
    unsigned int TagCount; // +0x18
    unsigned short ExporterVersion; // +0x1c
    unsigned short pad1e;
    unsigned int ExporterFlags; // +0x20
};

struct ExporterInfo {
    unsigned int Format; // +0x00
    char pad04[0x14];
    unsigned short Version; // +0x18
    unsigned short pad1a;
    unsigned int Flags; // +0x1c
};

struct HeaderInfo {
    char pad00[4];
    unsigned int Version; // +0x04
    char pad08[8];
    float X1; // +0x10
    float Y1; // +0x14
    float X2; // +0x18
    float Y2; // +0x1c
    float FPS; // +0x20
    unsigned int FrameCount; // +0x24
    unsigned int Flags; // +0x28
    unsigned int pad2c;
    ExporterInfo ExpInfo; // +0x30

    const ExporterInfo* GetExporterInfo() const {
        return ExpInfo.Format ? &ExpInfo : 0;
    }

    void GetMovieInfo(MovieInfo* pinfo) const;
};

void HeaderInfo::GetMovieInfo(MovieInfo* pinfo) const {
    pinfo->Version = Version;
    pinfo->Flags = Flags;
    pinfo->FPS = FPS;
    pinfo->FrameCount = FrameCount;
    pinfo->Width = static_cast<int>((X2 - X1) / 20.0f + 0.5f);
    pinfo->Height = static_cast<int>((Y2 - Y1) / 20.0f + 0.5f);
    const ExporterInfo* pei = GetExporterInfo();
    if (pei) {
        pinfo->ExporterVersion = pei->Version;
        pinfo->ExporterFlags = pei->Flags;
    } else {
        pinfo->ExporterVersion = 0;
        pinfo->ExporterFlags = 0;
    }
}

// @f4 0x14212dbc0  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageResource_GetPtr {
struct Obj
{
    __int64 f;
};

__int64 Scaleform_Ptr_Scaleform_GFx_ImageResource_GetPtr(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageResource_GetPtr

// @f4 0x14212dbd0  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_MemoryHeap_GetPtr {
namespace Scaleform {
namespace GFx {
class MovieDataDef;
}

template <class T>
class Ptr {
public:
    T* pObject;

    T* GetPtr() const;
};

// src: PC_PDB_2019 0x14212dbd0
template <class T>
T* Ptr<T>::GetPtr() const {
    return pObject;
}

template GFx::MovieDataDef* Ptr<GFx::MovieDataDef>::GetPtr() const;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_MemoryHeap_GetPtr

// @f4 0x14212dbe0  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieBindProcess_GetPtr {
struct Obj
{
    void* f;
    void* Scaleform_Ptr_Scaleform_GFx_MovieBindProcess_GetPtr();
};

void* Obj::Scaleform_Ptr_Scaleform_GFx_MovieBindProcess_GetPtr()
{
    return f;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieBindProcess_GetPtr

// @f4 0x14212dbf0  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_GetPtr {
struct Obj
{
    __int64 f;
};

__int64 Scaleform_Ptr_Scaleform_GFx_MovieDataDef_GetPtr(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_GetPtr

// @f4 0x14212dc00  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_GFx_ResourceWeakLib_GetPtr {
struct Obj
{
    void* f;
    void* Scaleform_Ptr_Scaleform_GFx_ResourceWeakLib_GetPtr();
};

void* Obj::Scaleform_Ptr_Scaleform_GFx_ResourceWeakLib_GetPtr()
{
    return f;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ResourceWeakLib_GetPtr

// @f4 0x14212dc10  Scaleform/kernel/SF_RefCount.h:527
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieBindProcess_GetRawRef {
struct Obj
{
    void* Scaleform_Ptr_Scaleform_GFx_MovieBindProcess_GetRawRef();
};

void* Obj::Scaleform_Ptr_Scaleform_GFx_MovieBindProcess_GetRawRef()
{
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieBindProcess_GetRawRef

// @f4 0x14212dc20  Scaleform/gfx/GFx_Resource.h:759
namespace ns_Scaleform_GFx_ResourceLib_BindHandle_GetResolveError {
// src: PC_PDB_2019 0x14212dc20
// Scaleform::GFx::ResourceLib::BindHandle::GetResolveError

namespace Scaleform { namespace GFx {

class Resource;

enum ResolveState
{
    RS_Unresolved = 0,
    RS_Resolving = 1,
    RS_Resolved = 2
};

class ResourceLib
{
public:
    class ResourceSlot
    {
    public:
        const char* GetError() const;
    };

    class BindHandle
    {
    public:
        const char* GetResolveError() const;

    private:
        ResolveState State;     // 0x00
        unsigned int m_pad;     // 0x04

        union
        {
            Resource* pResource;        // 0x08
            ResourceSlot* pSlot;        // 0x08
        };
    };
};

} } // namespace Scaleform::GFx

const char* Scaleform::GFx::ResourceLib::BindHandle::GetResolveError() const
{
    if (State >= RS_Resolved)
        return pSlot->GetError();
    return "";
}
}   // namespace ns_Scaleform_GFx_ResourceLib_BindHandle_GetResolveError

// @f4 0x14212dc40  Scaleform/kernel/sf_array.h:451
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_ulong();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_ulong()
{
    return form;
}

// @f4 0x14212dc50  Scaleform/kernel/sf_hash.h:406
namespace ns_Scaleform_HashSetBase_GetSize_GFx {
// src: PC_PDB_2019 0x14212dc50
//
// HashSetBase::GetSize: the hash table keeps its element count in the header the
// table pointer points at, so an empty table reports zero.

namespace Scaleform
{
namespace GFx
{
namespace StateBagImpl
{
struct StatePtr
{
};

struct StatePtrHashOp
{
};
}
}

template <class T, int N>
struct AllocatorGH
{
};

template <class T, class HashOp>
class HashsetCachedEntry
{
};

template <class T, class HashOp1, class HashOp2, class Allocator, class CachedEntry>
class HashSetBase
{
public:
	class TableType
	{
	public:
		unsigned __int64 Size;   // +0
	};

	unsigned __int64 GetSize() const
	{
		if (!pTable)
			return 0;
		return pTable->Size;
	}

	TableType* pTable;   // +0
};

template class HashSetBase<GFx::StateBagImpl::StatePtr, GFx::StateBagImpl::StatePtrHashOp,
                           GFx::StateBagImpl::StatePtrHashOp, AllocatorGH<GFx::StateBagImpl::StatePtr, 2>,
                           HashsetCachedEntry<GFx::StateBagImpl::StatePtr, GFx::StateBagImpl::StatePtrHashOp> >;
}
}   // namespace ns_Scaleform_HashSetBase_GetSize_GFx

// @f4 0x14212dc60  Scaleform/gfx/GFx_LoaderImpl.h:428
struct Child
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Target
{
    uint8_t unknown000[0x10];
    Child* unknown10Pointer;
};

uint8_t* Scaleform_GFx_LoaderImpl_GetStateBagImpl(Target* object)
{
    Child* target = object->unknown10Pointer;
    if (target != nullptr)
        return &target->unknown010;
    return nullptr;
}

// @f4 0x14212dc70  Scaleform/gfx/GFx_MovieDef.h:864
struct Inner
{
    uint8_t unk00[0xF0];
    uint32_t value;
};

struct Outer
{
    uint8_t unk00[0x40];
    Inner* inner;
};

uint32_t Scaleform_GFx_MovieDataDef_GetTagCount(Outer* self)
{
    return self->inner->value;
}

// @f4 0x14212dc80  Scaleform/gfx/GFx_MovieDef.h:1645
namespace ns_Scaleform_GFx_MovieBindProcess_GetTempBindData {
struct MovieBindProcess
{
    char pad[88];
    __int64 pTempBindData;
    __int64 GetTempBindData();
};

__int64 MovieBindProcess::GetTempBindData()
{
    return pTempBindData;
}
}   // namespace ns_Scaleform_GFx_MovieBindProcess_GetTempBindData

// @f4 0x14212dc90  Scaleform/gfx/GFx_MovieDef.h:1120
namespace ns_Scaleform_GFx_LoadStates_GetZlibSupport {
struct LoadStates
{
    char pad[64];
    void* pZlibSupport;
    void* Scaleform_GFx_LoadStates_GetZlibSupport();
};

void* LoadStates::Scaleform_GFx_LoadStates_GetZlibSupport()
{
    return pZlibSupport;
}
}   // namespace ns_Scaleform_GFx_LoadStates_GetZlibSupport

// @f4 0x14212e580  Scaleform/gfx/GFx_Log.h:183
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_LogBase_Scaleform_GFx_LoaderImpl_IsVerboseActionErrors()
{
    return true;
}

// @f4 0x14212e590  Scaleform/gfx/GFx_Loader.h:680
namespace ns_Scaleform_GFx_ParseControl_IsVerboseParse {
// src: PC_PDB_2019 0x14212e590
// Scaleform::GFx::ParseControl::IsVerboseParse
// The 24-byte State base occupies offsets 0..0x17; ParseFlags lives at 0x18.
namespace Scaleform {
namespace GFx {

class State {
    char _pad[24];
};

class ParseControl : public State {
public:
    unsigned int ParseFlags; // offset 0x18

    bool IsVerboseParse() const;
};

bool ParseControl::IsVerboseParse() const
{
    return (ParseFlags & 1u) != 0;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ParseControl_IsVerboseParse

// @f4 0x14212e5a0  Scaleform/render/text/Text_WWHelper.h:121
namespace ns_Scaleform_Render_Text_WordWrapHelper_IsVowel {
namespace Scaleform
{
	int SFtowlower(wchar_t c);

	namespace Render
	{
		namespace Text
		{
			class WordWrapHelper
			{
			public:
				static bool IsVowel(wchar_t c);
			};
		}
	}
}

// src: PC_PDB_2019 0x14212e5a0
bool Scaleform::Render::Text::WordWrapHelper::IsVowel(wchar_t c)
{
	wchar_t lower = (wchar_t)Scaleform::SFtowlower(c);

	if (lower == L'a' || lower == L'e' || lower == L'i' || lower == L'o' || lower == L'u')
		return true;
	return false;
}
}   // namespace ns_Scaleform_Render_Text_WordWrapHelper_IsVowel

// @f4 0x14212e700  Scaleform/gfx/GFx_Log.h:244
namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogError {
namespace Scaleform
{
// src: PC_PDB_2019 0x1421afb00
class LogMessageId
{
public:
    explicit LogMessageId(unsigned id) : Id(id) {}
    LogMessageId(const LogMessageId& other) : Id(other.Id) {}

private:
    // src: reasoned name for the message identifier.
    unsigned Id;
};

// src: RTTI
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    // src: reasoned name for the object's reference count.
    int RefCount;
};

// src: RTTI
class RefCountImpl : public RefCountImplCore
{
};

// src: RTTI
template <class Base, int Stat>
class RefCountBaseStatImpl : public Base
{
};

// src: RTTI
template <class T, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};

// src: PC_PDB_2019 0x1421af8f0
class Log : public RefCountBase<Log, 2>
{
public:
    virtual ~Log();
    // src: PC_PDB_2019 0x1421afb00
    virtual void LogMessageVarg(LogMessageId messageId, const char* pfmt, va_list args);
};

extern "C" void* Scaleform_Log_GetGlobalLog();

namespace GFx
{
// src: RTTI
class State : public RefCountBase<State, 2>
{
public:
    virtual ~State();

private:
    // src: reasoned name for the state discriminator.
    unsigned Type;
};

// src: PC_PDB_2019 0x14212e700
template <class T>
class LogBase
{
public:
    void LogError(const char* pfmt, ...) const;

protected:
    // src: PC_PDB_2019 0x14212a040
    virtual bool IsVerboseActionErrors() const;
};

// src: PC_PDB_2019 0x142129bb0
class LogState : public State, public LogBase<LogState>
{
public:
    // src: PC_PDB_2019 0x1420a7dd0
    Log* GetLog() const
    {
        if (!pLog)
            return static_cast<Log*>(Scaleform_Log_GetGlobalLog());
        return pLog;
    }

private:
    // src: reasoned name for the logger held by this state.
    Log* pLog;
};

// src: PC_PDB_2019 0x14212e700
template <>
void LogBase<LogState>::LogError(const char* pfmt, ...) const
{
    va_list args;
    va_start(args, pfmt);

    const void* stateAddress = this;
    if (this)
        stateAddress = &static_cast<const LogState&>(*this);

    const LogState* state = static_cast<const LogState*>(stateAddress);
    Log* log = state->GetLog();

    // src: reasoned name for the general error message identifier.
    const LogMessageId logError(0x31000);
    log->LogMessageVarg(logError, pfmt, args);

    va_end(args);
}
}
}
}   // namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogError

// @f4 0x14212e760  Scaleform/kernel/SF_Log.h:188
struct Formatter
{
    virtual void unk00();
    virtual void format(void* out, const char* format, void* args);
};

void Scaleform_Log_LogMessage(Formatter* self, const char* format, ...)
{
    void* args = &format + 1;
    uint32_t flags = 0x1000;
    self->format(&flags, format, args);
}

// @f4 0x14212e7a0  Scaleform/gfx/GFx_Log.h:252
namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_Stream_LogParse {
// src: PC_PDB_2019 0x14212e7a0

namespace Scaleform
{
    namespace GFx
    {
        class Stream
        {
        };

        // A log sink; the parse log takes printf-style arguments.
        template <class T>
        class LogBase
        {
        public:
            void LogParse(char const* pfmt, ...) const;
        };

        template <class T>
        void LogBase<T>::LogParse(char const* pfmt, ...) const
        {
            va_list argList;
            va_start(argList, pfmt);
            va_end(argList);
        }

        template class LogBase<Stream>;
    }
}
}   // namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_Stream_LogParse

// @f4 0x14212e7c0  Scaleform/gfx/GFx_LoaderImpl.cpp:670
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_MovieImageLoadTask_OnAbandon() {
}

// @f4 0x14212e7d0  Scaleform/gfx/gfx_taskmanager.h:119
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_Task_OnAbandon() {
}

// @f4 0x14212e7e0  Scaleform/gfx/GFx_LoaderImpl.cpp:1799
namespace ns_Scaleform_GFx_Translator_OnBidirectionalText {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_LoaderImpl.cpp, Translator::OnBidirectionalText
// src: PC_PDB_2019 0x14212e7e0

extern const unsigned short Scaleform_UnicodeDirectionNeutralBits[];   // UnicodeDirectionNeutralBits
extern const unsigned short Scaleform_UnicodeRightToLeftBits[];   // UnicodeRightToLeftBits

typedef size_t UPInt;

inline int UnicodeCharIs(const unsigned short* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0) return 0;
    if (offset == 1) return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}
inline int SFisRightToLeft(wchar_t charCode) { return UnicodeCharIs(Scaleform_UnicodeRightToLeftBits, charCode); }
inline int SFisDirNeutral(wchar_t charCode) { return UnicodeCharIs(Scaleform_UnicodeDirectionNeutralBits, charCode); }

namespace Scaleform { namespace GFx {

class Translator
{
public:
    virtual bool OnBidirectionalText(const wchar_t* text, UPInt textLen, wchar_t* newText,
                                     unsigned* indexMap, bool* mirrorBits);
};

bool Translator::OnBidirectionalText(const wchar_t* text, UPInt textLen, wchar_t* newText,
                                     unsigned* indexMap, bool* mirrorBits)
{
    bool retv = false;
    int prevR2L = false;
    for (UPInt i = 0, j = textLen - 1; i < textLen; )
    {
        int r2l = SFisRightToLeft(text[i]);
        retv = r2l || retv;
        int neut = SFisDirNeutral(text[i]);
        int nextR2L = r2l;
        if (i + 1 < textLen)
            nextR2L = SFisRightToLeft(text[i + 1]);
        if (r2l || neut)
        {
            if ((prevR2L || nextR2L) && neut)
            {
                switch(text[i])
                {
                case '(': newText[j] = ')'; break;
                case ')': newText[j] = '('; break;
                case '[': newText[j] = ']'; break;
                case ']': newText[j] = '['; break;
                case '<': newText[j] = '>'; break;
                case '>': newText[j] = '<'; break;
                case '{': newText[j] = '}'; break;
                case '}': newText[j] = '{'; break;
                default:
                    newText[j] = text[i];
                }
            }
            else
                newText[j] = text[i];
            indexMap[j] = (unsigned)i;
            mirrorBits[j] = false;
            --j; ++i;
        }
        else
        {
            UPInt lrTxtLen = 1;
            UPInt trailingNeutrals = 0;
            for (UPInt k = i + 1; k < textLen && !SFisRightToLeft(text[k]); ++k, ++lrTxtLen)
            {
                if (SFisDirNeutral(text[k]))
                    ++trailingNeutrals;
                else
                    trailingNeutrals = 0;
            }
            lrTxtLen -= trailingNeutrals;
            for (UPInt jj = j - lrTxtLen + 1; jj <= j; ++jj, ++i)
            {
                newText[jj] = text[i];
                indexMap[jj] = (unsigned)i;
                mirrorBits[jj] = false;
            }
            j -= lrTxtLen;
        }
        if (!neut)
            prevR2L = r2l;
    }
    return retv;
}

}}
}   // namespace ns_Scaleform_GFx_Translator_OnBidirectionalText

// @f4 0x14212ebf0  Scaleform/gfx/GFx_LoaderImpl.cpp:1706
namespace ns_Scaleform_GFx_Translator_OnWordWrapping {
// src: PC_PDB_2019 0x14212ebf0
// virtual bool Scaleform::GFx::Translator::OnWordWrapping(Scaleform::GFx::Translator::LineFormatDesc* pdesc)

namespace Scaleform
{
int SFtowlower(wchar_t c); // SFtowlower
int SFiswspace(wchar_t c); // SFiswspace

namespace Render
{
namespace Text
{
class WordWrapHelper
{
public:
    // FindWordWrapPos
    static size_t FindWordWrapPos(unsigned wwMode, size_t wordWrapPos, const wchar_t* pparaText, size_t paraLen,
                                size_t lineStartPos, size_t lineLen);
};
}
}

namespace GFx
{
class Translator
{
public:
    enum WordWrappingType
    {
        WWT_Default = 0,
        WWT_Asian = 1,
        WWT_Prohibition = 2,
        WWT_NoHangulWrap = 4,
        WWT_Hyphenation = 8
    };

    struct LineFormatDesc
    {
        const wchar_t* pParaText;
        size_t ParaTextLen;
        const float* pWidths;
        size_t LineStartPos;
        size_t NumCharsInLine;
        float VisibleRectWidth;
        float CurrentLineWidth;
        float LineWidthBeforeWordWrap;
        float DashSymbolWidth;
        uint8_t Alignment;
        size_t ProposedWordWrapPoint;
        bool UseHyphenation;
    };

    bool OnWordWrapping(LineFormatDesc* pdesc);

    void* pStateVtable;
    int32_t RefCount;
    int32_t StateType;
    void* pStateData;
    unsigned WWMode;
};

bool Translator::OnWordWrapping(LineFormatDesc* pdesc)
{
    if (WWMode == WWT_Default)
        return false;

    if ((WWMode & (WWT_Asian | WWT_Prohibition | WWT_NoHangulWrap)) && pdesc->NumCharsInLine > 0)
    {
        const size_t wordWrapPos = Render::Text::WordWrapHelper::FindWordWrapPos(
            WWMode, pdesc->ProposedWordWrapPoint, pdesc->pParaText, pdesc->ParaTextLen, pdesc->LineStartPos,
            pdesc->NumCharsInLine);
        if (wordWrapPos != size_t(-1))
        {
            pdesc->ProposedWordWrapPoint = wordWrapPos;
            return true;
        }
        return false;
    }
    if ((WWMode & WWT_Hyphenation) && pdesc->ProposedWordWrapPoint > 0)
    {
        const size_t proposedPos = pdesc->ProposedWordWrapPoint;
        const wchar_t* pstr = pdesc->pParaText + pdesc->LineStartPos;
        size_t i = pdesc->NumCharsInLine;
        const size_t wordStartPos = SFiswspace(pstr[proposedPos - 1]) ? proposedPos : 0;
        for (; i > wordStartPos; --i)
        {
            const wchar_t c = static_cast<wchar_t>(SFtowlower(pstr[i - 1]));
            if (c == L'a' || c == L'e' || c == L'i' || c == L'o' || c == L'u')
            {
                if (pdesc->VisibleRectWidth > pdesc->pWidths[i - 1] + pdesc->DashSymbolWidth)
                {
                    pdesc->ProposedWordWrapPoint = i;
                    pdesc->UseHyphenation = true;
                    return true;
                }
            }
        }
    }
    return false;
}
}
}
}   // namespace ns_Scaleform_GFx_Translator_OnWordWrapping

// @f4 0x14212ed30  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_ulong_AllocatorGH {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorGH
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

        // src: PC_PDB_2019 0x14212ed30
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<unsigned long, AllocatorGH<unsigned long, 2>, ArrayDefaultPolicy>::PushBack(unsigned long const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_ulong_AllocatorGH

// @f4 0x14212f200  Scaleform/gfx/GFx_Stream.h:274
namespace ns_Scaleform_GFx_Stream_ReadU16 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            unsigned short ReadU16();

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a little-endian 16-bit value at the byte-aligned position.
// src: PC_PDB_2019 0x14212f200
unsigned short Scaleform::GFx::Stream::ReadU16()
{
    UnusedBits = 0;
    EnsureBufferSize(2);
    unsigned short val = (unsigned short)(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
    Pos += 2;
    return val;
}
}   // namespace ns_Scaleform_GFx_Stream_ReadU16

// @f4 0x14212f250  Scaleform/gfx/GFx_Stream.h:282
namespace ns_Scaleform_GFx_Stream_ReadU32 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            unsigned long ReadU32();

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a little-endian 32-bit value at the byte-aligned position.
// src: PC_PDB_2019 0x14212f250
unsigned long Scaleform::GFx::Stream::ReadU32()
{
    UnusedBits = 0;
    EnsureBufferSize(4);
    UInt32 val = UInt32(pBuffer[Pos]) | (UInt32(pBuffer[Pos + 1]) << 8) | (UInt32(pBuffer[Pos + 2]) << 16) | (UInt32(pBuffer[Pos + 3]) << 24);
    Pos += 4;
    return val;
}
}   // namespace ns_Scaleform_GFx_Stream_ReadU32

// @f4 0x14212f360  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_ulong_AllocatorGH {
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
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};


	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x14212f360
	template <>
	void ArrayDataBase<unsigned long, AllocatorGH<unsigned long, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<unsigned long, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (unsigned long*)AllocatorGH<unsigned long, 2>::Realloc(Data, sizeof(unsigned long) * newCapacity);
			else
				Data = (unsigned long*)AllocatorGH<unsigned long, 2>::Alloc(pheapAddr, sizeof(unsigned long) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_ulong_AllocatorGH

// @f4 0x14212f410  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_ulong_AllocatorGH {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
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

        // src: PC_PDB_2019 0x14212f410
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<unsigned long, AllocatorGH<unsigned long, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayData_Resize_ulong_AllocatorGH

// @f4 0x14212f490  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ulong_AllocatorGH {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorGH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    void ResizeNoConstructImpl(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
}

using namespace Scaleform;

// src: PC_PDB_2019 0x14212f490
template <>
void ArrayDataBase<unsigned long, AllocatorGH<unsigned long, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
    ResizeNoConstructImpl(pheapAddr, newSize);
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ulong_AllocatorGH

// @f4 0x14212f5a0  Scaleform/kernel/SF_Std.h:400
extern uint16_t Scaleform_UnicodeSpaceBits[];

uint32_t Scaleform_SFiswspace(wchar_t character)
{
    uint32_t kind = Scaleform_UnicodeSpaceBits[character >> 8];
    if (kind == 0)
        return 0;
    if (kind == 1)
        return kind;
    uint32_t field = (character >> 4) & 0xf;
    uint32_t index = character & 0xf;
    uint32_t bits = Scaleform_UnicodeSpaceBits[kind + field];
    return (bits & (1u << index)) != 0;
}

// @f4 0x14212f5f0  Scaleform/gfx/GFx_LoadProcess.h:184
namespace ns_Scaleform_GFx_LoadProcess_SetBindProcess {
struct LoadProcess;

struct LoadProcess
{
    uint8_t pad0[0x30];
    void* pBindProcess; // +0x30
    void SetBindProcess(void* apArg2);
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void LoadProcess::SetBindProcess(void* pbindProcess)
{
    if (pbindProcess != 0)
    {
        Scaleform_RefCountImpl_AddRef(pbindProcess, pbindProcess);
    }
    if (pBindProcess != 0)
    {
        Scaleform_RefCountImpl_Release(pBindProcess);
    }
    pBindProcess = pbindProcess;
}
}   // namespace ns_Scaleform_GFx_LoadProcess_SetBindProcess

// @f4 0x14212f660  Scaleform/gfx/GFx_LoaderImpl.cpp:64
namespace ns_Scaleform_GFx_ExporterInfoImpl_SetData {
// src: PC_PDB_2019 0x14212f660
// Scaleform::GFx::ExporterInfoImpl::SetData

namespace Scaleform {

struct String {
    uint64_t Size;
    void operator=(const char* text);
};

struct ArrayDefaultPolicy {};

template <class T, int Growth>
struct AllocatorGH {};

template <class T, class Allocator, class Policy>
struct ArrayData {
    T* Data;
    uint64_t Size;
    uint64_t Capacity;
    void Resize(uint64_t count);
};

template <class T, int Growth, class Policy>
struct Array {
    ArrayData<T, AllocatorGH<T, Growth>, ArrayDefaultPolicy> Data;
};

struct AllocatorVTable {
    void* Reserved[12];
    void (*Deallocate)(void* instance, void* block);
};

struct AllocatorInstance {
    AllocatorVTable* VTable;
};

extern AllocatorInstance* Scaleform_Memory_pGlobalHeap;

}  // namespace Scaleform

namespace Scaleform {
namespace GFx {
namespace FileTypeConstants {
enum FileFormatType : int {
    SWF = 0,
};
}

class ExporterInfoImpl {
public:
    void SetData(unsigned short version, FileTypeConstants::FileFormatType format,
                 const char* pname, const char* pprefix, unsigned int flags,
                 const Array<unsigned long, 2, ArrayDefaultPolicy>* codeOffsets);

private:
    FileTypeConstants::FileFormatType Format;
    uint64_t PrefixSize;
    uint64_t SWFNameSize;
    unsigned short Version;
    unsigned int Flags;
    String Prefix;
    String SWFName;
    Array<unsigned long, 2, ArrayDefaultPolicy> CodeOffsets;
};

void ExporterInfoImpl::SetData(unsigned short version, FileTypeConstants::FileFormatType format,
                               const char* pname, const char* pprefix, unsigned int flags,
                               const Array<unsigned long, 2, ArrayDefaultPolicy>* codeOffsets) {
    Version = version;
    Format = format;
    Prefix = pprefix ? pprefix : "";
    SWFName = pname ? pname : "";
    SWFNameSize = (SWFName.Size & ~3ull) + 12;
    PrefixSize = (Prefix.Size & ~3ull) + 12;
    Flags = flags;
    if (codeOffsets) {
        CodeOffsets.Data.Resize(codeOffsets->Data.Size);
        for (uint64_t i = 0; i < CodeOffsets.Data.Size; ++i)
            CodeOffsets.Data.Data[i] = codeOffsets->Data.Data[i];
    } else {
        if (CodeOffsets.Data.Size > 0) {
            if ((CodeOffsets.Data.Capacity & ~1ull) > 0) {
                void* block = CodeOffsets.Data.Data;
                if (block) {
                    AllocatorInstance* allocator = Scaleform_Memory_pGlobalHeap;
                    allocator->VTable->Deallocate(allocator, block);
                    CodeOffsets.Data.Data = nullptr;
                }
                CodeOffsets.Data.Capacity = 0;
            }
        }
        CodeOffsets.Data.Size = 0;
    }
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ExporterInfoImpl_SetData

// @f4 0x14212f770  Scaleform/gfx/GFx_ImageResource.h:144
namespace ns_Scaleform_GFx_ImageResource_SetImageSource {
namespace Scaleform {

namespace Render {

class ImageBase
{
public:
    virtual ~ImageBase();
    virtual void AddRef();
    virtual void Release();
};

template <class T>
struct Ptr
{
    Ptr& operator=(T* p) throw()
    {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
    T* pObject;
};

class ImageSource : public ImageBase
{
public:
    char pad[8];
};

}

namespace GFx {

class ImageResource
{
public:
    class ImageDelegate : public Render::ImageBase
    {
    public:
        char pad08[0x20];
        Render::Ptr<Render::ImageBase> pOther;      // 0x28 in delegate (0x48 in resource)
    };

    void SetImageSource(Render::ImageSource* pimageSrc);

    char pad00[0x18];
    Render::ImageBase* pImage;          // 0x18
    ImageDelegate Delegate;             // 0x20
    char pad50[0x18];
};

// src: PC_PDB_2019 0x14212f770
void ImageResource::SetImageSource(Render::ImageSource* pimageSrc)
{
    if (pImage && pImage != &Delegate)
        pImage->Release();
    pImage = pimageSrc;
    Delegate.pOther = 0;
    if (pImage)
        pImage->AddRef();
}

}
}
}   // namespace ns_Scaleform_GFx_ImageResource_SetImageSource

// @f4 0x14212f7d0  Scaleform/gfx/GFx_LoaderImpl.cpp:1782
extern void Scaleform_UTF8Util_DecodeString(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_UTF8Util_GetLength(uint64_t, uint64_t);
extern void Scaleform_WStringBuffer_Resize(uint64_t, uint64_t);

void Scaleform_GFx_Translator_TranslateInfo_SetResult_char(int64_t self,int64_t presultTextUTF8,int64_t resultUTF8Len)
{
  int length;

  if (presultTextUTF8 != 0) {
    if (resultUTF8Len == -1) {
      resultUTF8Len = -1;
      do {
        resultUTF8Len = resultUTF8Len + 1;
      } while (*(char *)(presultTextUTF8 + resultUTF8Len) != '\0');
    }
    length = (int)Scaleform_UTF8Util_GetLength((uint64_t)(presultTextUTF8), (uint64_t)(0xffffffffffffffff));
    Scaleform_WStringBuffer_Resize((uint64_t)(*(uint64_t *)(self + 8)), (uint64_t)((int64_t)(length + 1)));
    Scaleform_UTF8Util_DecodeString((uint64_t)(**(uint64_t **)(self + 8)), (uint64_t)(presultTextUTF8), (uint64_t)(resultUTF8Len));
    *(uint8_t *)(self + 0x18) = *(uint8_t *)(self + 0x18) | 1;
  }
  return;
}

// @f4 0x14212f840  Scaleform/gfx/GFx_LoaderImpl.cpp:1768
extern uint64_t Scaleform_SFwcslen(uint64_t);
extern void Scaleform_SFwcsncpy(uint64_t, uint64_t, uint64_t, uint64_t);
extern void Scaleform_WStringBuffer_Resize(uint64_t, uint64_t);

void Scaleform_GFx_Translator_TranslateInfo_SetResult_wchar_t(int64_t self,int64_t presultText,int64_t resultLen)
{
  if (presultText != 0) {
    if (resultLen == -1) {
      resultLen = Scaleform_SFwcslen((uint64_t)(presultText));
    }
    Scaleform_WStringBuffer_Resize((uint64_t)(*(uint64_t *)(self + 8)), (uint64_t)(resultLen + 1));
    Scaleform_SFwcsncpy((uint64_t)(**(uint64_t **)(self + 8)), (uint64_t)(resultLen + 1), (uint64_t)(presultText), (uint64_t)(resultLen));
    *(uint8_t *)(self + 0x18) = *(uint8_t *)(self + 0x18) | 1;
  }
  return;
}

// @f4 0x142b15dc0  Scaleform/kernel/SF_RefCount.h:422
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_LoaderImpl()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
