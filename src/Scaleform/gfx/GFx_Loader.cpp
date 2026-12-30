// Functions of Scaleform/gfx/GFx_Loader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "shared/ObjectSlot.h"

// @f4 0x1420409b0  Scaleform/kernel/SF_RefCount.h:402
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_FileOpenerBase_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}

// @f4 0x142040a00  Scaleform/kernel/SF_RefCount.h:402
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_ZlibSupportBase_ctor_GFx_Loader(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}

// @f4 0x142040a60  Scaleform/gfx/GFx_Loader.cpp:268
namespace ns_Scaleform_GFx_Loader_ctor_LoaderConfig {
struct Loader;

struct Loader
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_Loader_vftable[];
void Scaleform_GFx_Loader_InitLoader(Loader*);

void* Scaleform_GFx_Loader_ctor_LoaderConfig(Loader* apArg1)
{
    apArg1->m0 = Scaleform_GFx_Loader_vftable;
    Scaleform_GFx_Loader_InitLoader(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_Loader_ctor_LoaderConfig

// @f4 0x142040a90  Scaleform/gfx/GFx_Loader.cpp:282
namespace ns_Scaleform_GFx_Loader_ctor {
extern void* Scaleform_GFx_Loader_vftable;
extern void* Scaleform_Memory_pGlobalHeap;

void GFx_ValidateEvaluation(void* object);
void* Scaleform_GFx_LoaderImpl_ctor(void* object, void* arg);
void Scaleform_RefCountImpl_AddRef(void* object);

struct Source
{
    uint64_t unk00;
    void* unk08;
    void* unk10;
};

struct Loader
{
    const void* const* vtable;
    void* unk08;
    void* unk10;
};

Loader* Scaleform_GFx_Loader_ctor(Loader* result, Source* src)
{
    result->vtable = &Scaleform_GFx_Loader_vftable;
    GFx_ValidateEvaluation(result);

    void* manager = Scaleform_Memory_pGlobalHeap;
    void* allocated = (*(void* (__fastcall**)(void*, int, int))(*(uint64_t*)manager + 0x50))(manager, 0x78, 0);

    if (allocated != 0)
        allocated = Scaleform_GFx_LoaderImpl_ctor(allocated, src->unk08);

    result->unk08 = allocated;
    result->unk10 = src->unk10;

    if (result->unk10 != 0)
        Scaleform_RefCountImpl_AddRef(result->unk10);

    return result;
}
}   // namespace ns_Scaleform_GFx_Loader_ctor

// @f4 0x142040b00  Scaleform/gfx/GFx_Loader.cpp:275
namespace ns_Scaleform_GFx_Loader_ctor_Ptr {
extern void* Scaleform_GFx_Loader_vftable;

void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);
void Scaleform_GFx_Loader_InitLoader(void* self, void* args);

struct RefPtr
{
    void* ptr;
};

struct Args
{
    int unk00;
    RefPtr first;
    RefPtr second;
};

void* Scaleform_GFx_Loader_ctor_Ptr(void* self, RefPtr* pfileOpener, RefPtr* pzlib)
{
    *(void**)self = &Scaleform_GFx_Loader_vftable;

    Args config;
    config.unk00 = 0;

    void* firstPtr = pfileOpener->ptr;
    if (firstPtr != 0)
        Scaleform_RefCountImpl_AddRef(firstPtr);

    void* secondPtr = pzlib->ptr;
    void* savedFirst = pfileOpener->ptr;
    config.first.ptr = savedFirst;

    if (secondPtr != 0)
        Scaleform_RefCountImpl_AddRef(secondPtr);

    void* savedSecond = pzlib->ptr;
    config.second.ptr = savedSecond;

    Scaleform_GFx_Loader_InitLoader(self, &config);

    if (savedSecond != 0)
        Scaleform_RefCountImpl_Release(savedSecond);
    if (savedFirst != 0)
        Scaleform_RefCountImpl_Release(savedFirst);

    return self;
}
}   // namespace ns_Scaleform_GFx_Loader_ctor_Ptr

// @f4 0x142040b90  Scaleform/gfx/GFx_Loader.h:1599
namespace ns_Scaleform_GFx_Loader_LoaderConfig_ctor {
namespace Scaleform {
class RefCountVImpl { public: virtual ~RefCountVImpl(); void Scaleform_RefCountImpl_AddRef(); /* AddRef */ };
template <class C>
class Ptr {
public:
    Ptr(const Ptr& src) {
        if (src.pObject)
            src.pObject->Scaleform_RefCountImpl_AddRef();
        pObject = src.pObject;
    }
    C* pObject;
};
namespace GFx {
class FileOpenerBase : public RefCountVImpl {};
class ZlibSupportBase : public RefCountVImpl {};
class Loader {
public:
    struct LoaderConfig {
        LoaderConfig(unsigned loadFlags, const Ptr<FileOpenerBase>& pfileOpener, const Ptr<ZlibSupportBase>& zlib);
        unsigned DefLoadFlags;              // 00
        Ptr<FileOpenerBase> pFileOpener;    // 08
        Ptr<ZlibSupportBase> pZLibSupport;  // 10
    };
};
}}

// src: PC_PDB_2019 0x142040b90
Scaleform::GFx::Loader::LoaderConfig::LoaderConfig(unsigned loadFlags, const Ptr<FileOpenerBase>& pfileOpener, const Ptr<ZlibSupportBase>& pzlib)
    : DefLoadFlags(loadFlags), pFileOpener(pfileOpener), pZLibSupport(pzlib) {
}
}   // namespace ns_Scaleform_GFx_Loader_LoaderConfig_ctor

// @f4 0x142040c70  Scaleform/gfx/GFx_Loader.cpp:436
extern void Scaleform_System_Init_MemoryHeap(uint64_t, uint64_t);

uint64_t Scaleform_GFx_System_ctor(uint64_t self,uint64_t rootHeapDesc,uint64_t psysAlloc)
{
  Scaleform_System_Init_MemoryHeap((uint64_t)(rootHeapDesc), (uint64_t)(psysAlloc));
  return self;
}

// @f4 0x142040c90  Scaleform/gfx/GFx_Loader.cpp:430
namespace ns_Scaleform_GFx_System_ctor_GFx_Loader {
namespace Scaleform
{
    class SysAllocBase;

    namespace MemoryHeap
    {
        struct HeapDesc
        {
            unsigned int Flags;
            size_t MinAlign;
            size_t Granularity;
            size_t Reserve;
            size_t Threshold;
            size_t Limit;
            size_t HeapId;
            size_t Arena;
        };
    }

    class System
    {
    public:
        static void Init(const MemoryHeap::HeapDesc& rootHeapDesc, SysAllocBase* psysAlloc);
    };

    namespace GFx
    {
        class System : public Scaleform::System
        {
        public:
            System(Scaleform::SysAllocBase* psysAlloc);
        };
    }
}

// src: PC_PDB_2019 0x142040c90
Scaleform::GFx::System::System(Scaleform::SysAllocBase* psysAlloc)
{
    MemoryHeap::HeapDesc rootHeapDesc = { 0, 16, 0x4000, 0x4000, 0x40000, 0, 1, 0 };
    Scaleform::System::Init(rootHeapDesc, psysAlloc);
}
}   // namespace ns_Scaleform_GFx_System_ctor_GFx_Loader

// @f4 0x142040d40  Scaleform/gfx/GFx_Loader.cpp:297
namespace ns_Scaleform_GFx_Loader_dtor {
struct Loader;

struct Loader
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

extern unsigned char Scaleform_GFx_StateBag_vftable[];
extern unsigned char Scaleform_GFx_Loader_vftable[];
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_GFx_Loader_dtor(Loader* apArg1)
{
    apArg1->m0 = Scaleform_GFx_Loader_vftable;
    if (apArg1->m8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m8);
    }
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m10);
    }
    apArg1->m0 = Scaleform_GFx_StateBag_vftable;
    return Scaleform_GFx_StateBag_vftable;
}
}   // namespace ns_Scaleform_GFx_Loader_dtor

// @f4 0x142040d80
namespace ns_Scaleform_GFx_Loader_LoaderConfig_dtor {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

void Scaleform_RefCountImpl_Release(void* object);

struct LoaderConfig
{
    uint8_t unknown000[0x08];
    void* pFileOpener_pObject;
    void* pZLibSupport_pObject;
};

void Scaleform_GFx_Loader_LoaderConfig_dtor(LoaderConfig* object)
{
    void* first = object->pZLibSupport_pObject;
    if (first != NULL)
        Scaleform_RefCountImpl_Release(first);
    void* second = object->pFileOpener_pObject;
    if (second != NULL)
        Scaleform_RefCountImpl_Release(second);
}
}   // namespace ns_Scaleform_GFx_Loader_LoaderConfig_dtor

// @f4 0x142040df0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_ResourceWeakLib_operator_assign_GFx_Loader {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_ResourceWeakLib_operator_assign_GFx_Loader(Object* apArg1, void* psrc)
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
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ResourceWeakLib_operator_assign_GFx_Loader

// @f4 0x142040ed0
namespace ns_Scaleform_RefCountBase_Scaleform_GFx_State_2_scalar_deleting_dtor {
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

void* Scaleform_RefCountBase_Scaleform_GFx_State_2_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_GFx_State_2_scalar_deleting_dtor

// @f4 0x142040f10
namespace ns_Scaleform_GFx_Loader_scalar_deleting_dtor {
void Scaleform_RefCountImpl_Release(void* object);
void operator_delete_BGSAIWorldLocation(void* object);

extern void* Scaleform_GFx_Loader_vftable;
extern void* Scaleform_GFx_StateBag_vftable;

struct Loader
{
    void* vftable;
    void* unk08;
    void* unk10;
};

Loader* Scaleform_GFx_Loader_scalar_deleting_dtor(Loader* object, int flags)
{
    object->vftable = &Scaleform_GFx_Loader_vftable;

    if (object->unk08 != 0)
        Scaleform_RefCountImpl_Release(object->unk08);

    if (object->unk10 != 0)
        Scaleform_RefCountImpl_Release(object->unk10);

    object->vftable = &Scaleform_GFx_StateBag_vftable;

    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);

    return object;
}
}   // namespace ns_Scaleform_GFx_Loader_scalar_deleting_dtor

// @f4 0x142040f70
namespace ns_Scaleform_GFx_ParseControl_scalar_deleting_dtor {
struct ParseControl;
struct MemoryHeap;

struct ParseControl
{
    void* m0; // +0x0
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
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(ParseControl*, int);

void* Scaleform_GFx_ParseControl_scalar_deleting_dtor(ParseControl* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ParseControl_scalar_deleting_dtor

// @f4 0x142040fc0
namespace ns_Scaleform_GFx_State_scalar_deleting_dtor {
struct State;
struct MemoryHeap;

struct State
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
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(State*, int);

void* Scaleform_GFx_State_scalar_deleting_dtor(State* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_State_scalar_deleting_dtor

// @f4 0x142041010
namespace ns_Scaleform_GFx_StateBag_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_GFx_StateBag_vftable;

struct StateBag {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
StateBag *Scaleform_GFx_StateBag_scalar_deleting_dtor(StateBag *object, unsigned char flags)
{
    object->vftable = &Scaleform_GFx_StateBag_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_StateBag_scalar_deleting_dtor

// @f4 0x142041040  Scaleform/gfx/GFx_Loader.cpp:49
void Scaleform_GFx_URLBuilder_DefaultBuildURL(void*, void*, void*);

void Scaleform_GFx_URLBuilder_BuildURL(void* apArg1, void* apArg2, void* apArg3)
{
    Scaleform_GFx_URLBuilder_DefaultBuildURL(apArg2, apArg3, apArg3);
}

// @f4 0x142041050  Scaleform/gfx/GFx_Loader.cpp:417
class PinnedArrayAllocator;
void Scaleform_GFx_LoaderImpl_CancelLoading(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void Scaleform_GFx_Loader_CancelLoading();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::Scaleform_GFx_Loader_CancelLoading()
{
    Scaleform_GFx_LoaderImpl_CancelLoading(allocator);
}

// @f4 0x142041060  Scaleform/gfx/GFx_Loader.cpp:340
namespace ns_Scaleform_GFx_Loader_CheckTagLoader {
namespace Scaleform {
template<class T> class Ptr {
    T* pObject;
public:
    T* operator->() const { return pObject; }
    bool operator!=(const T* other) const { return pObject != other; }
};
namespace GFx {
class LoadProcess;
struct TagInfo;
typedef void (*TagLoader)(LoadProcess*, const TagInfo&);
extern "C" TagLoader Scaleform_GFx_SWF_TagLoaderTable[92], Scaleform_GFx_GFx_GFX_TagLoaderTable[10];
class LoaderImpl {
    static TagLoader FindTagLoader(unsigned tag) {
        if (tag < 92)
            return Scaleform_GFx_SWF_TagLoaderTable[tag];
        if (tag >= 1000 && tag < 1010)
            return Scaleform_GFx_GFx_GFX_TagLoaderTable[tag - 1000];
        return 0;
    }
public:
    bool CheckTagLoader(unsigned tag) const { return FindTagLoader(tag) != 0; }
};
class Loader {
    Ptr<LoaderImpl> pImpl;
protected:
    virtual bool CheckTagLoader(int tag) const;
};

// src: PC_PDB_2019 0x142041060
bool Loader::CheckTagLoader(int tag) const
{
    return pImpl != 0 ? pImpl->CheckTagLoader(tag) : 0;
}
}}
}   // namespace ns_Scaleform_GFx_Loader_CheckTagLoader

// @f4 0x1420410c0  Scaleform/gfx/GFx_LoaderImpl.h:514
namespace ns_Scaleform_GFx_LoaderImpl_CheckTagLoader {
namespace Scaleform { namespace GFx {
class LoadProcess;
struct TagInfo;
typedef void (*TagLoader)(LoadProcess*, const TagInfo&);
extern "C" TagLoader Scaleform_GFx_SWF_TagLoaderTable[92], Scaleform_GFx_GFx_GFX_TagLoaderTable[10];
class LoaderImpl {
    static TagLoader FindTagLoader(unsigned tag) {
        if (tag < 92)
            return Scaleform_GFx_SWF_TagLoaderTable[tag];
        if (tag >= 1000 && tag < 1010)
            return Scaleform_GFx_GFx_GFX_TagLoaderTable[tag - 1000];
        return 0;
    }
public:
    bool CheckTagLoader(unsigned tag) const;
};

// src: PC_PDB_2019 0x1420410c0
bool LoaderImpl::CheckTagLoader(unsigned tagType) const
{
    return FindTagLoader(tagType) != 0;
}
}}
}   // namespace ns_Scaleform_GFx_LoaderImpl_CheckTagLoader

// @f4 0x142041120  Scaleform/gfx/GFx_Loader.cpp:387
namespace ns_Scaleform_GFx_Loader_CreateMovie {
namespace Scaleform {
namespace GFx {

class LoaderImpl;
class MovieDef;

// A movie loader: its implementation at 0x8, default load flags at 0x18.  src: modding community (CommonLibF4 Scaleform::GFx::Loader)
class Loader {
public:
    MovieDef* CreateMovie(const char* filename, uint32_t loadConstants, uint64_t memoryArena);

    void* vtable;
    LoaderImpl* impl;
    uint64_t unk10;
    uint32_t defLoadFlags;
};

}
}

Scaleform::GFx::MovieDef* Scaleform_GFx_LoaderImpl_CreateMovie(Scaleform::GFx::LoaderImpl* impl, const char* filename, uint32_t loadConstants, uint64_t memoryArena);

namespace Scaleform {
namespace GFx {

// Loads a movie from a file name with the loader's default flags added; none for an empty name.  src: modding community (CommonLibF4 + Address Library)
MovieDef* Loader::CreateMovie(const char* pfilename, uint32_t loadConstants, uint64_t memoryArena)
{
    if (!pfilename || !*pfilename || !impl) {
        return 0;
    }
    return Scaleform_GFx_LoaderImpl_CreateMovie(impl, pfilename, loadConstants | defLoadFlags, memoryArena);
}

}
}
}   // namespace ns_Scaleform_GFx_Loader_CreateMovie

// @f4 0x142041150  Scaleform/gfx/GFx_Loader.cpp:54
namespace ns_Scaleform_GFx_URLBuilder_DefaultBuildURL {
extern "C" bool Scaleform_GFx_URLBuilder_IsPathAbsolute(void* self);
extern "C" void Scaleform_String_operator_assign_SF_String(void* self, void* other);
extern "C" void Scaleform_String_AppendString_char(void* self, const char* str, int64_t len);
extern "C" void Scaleform_String_operator_add_assign(void* self, void* other);
extern "C" const char str_empty_39[];

struct Cls {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void Scaleform_GFx_URLBuilder_DefaultBuildURL(Cls* ppath, Cls* loc)
{
    uint64_t v = loc->unk08 & 0xFFFFFFFFFFFFFFFCULL;
    if (Scaleform_GFx_URLBuilder_IsPathAbsolute(reinterpret_cast<void*>(v + 0xC))) {
        Scaleform_String_operator_assign_SF_String(ppath, &loc->unk08);
        return;
    }
    uint64_t a = loc->unk10 & 0xFFFFFFFFFFFFFFFCULL;
    uint64_t len = *reinterpret_cast<uint64_t*>(a) & 0x7FFFFFFFFFFFFFFFULL;
    if (len > 0) {
        Scaleform_String_operator_assign_SF_String(ppath, &loc->unk10);
        uint64_t b = loc->unk10 & 0xFFFFFFFFFFFFFFFCULL;
        int c = *reinterpret_cast<signed char*>(b + len + 0xB);
        if (c != 0x5C && c != 0x2F) {
            Scaleform_String_AppendString_char(ppath, str_empty_39, -1);
        }
        Scaleform_String_operator_add_assign(ppath, &loc->unk08);
    } else {
        Scaleform_String_operator_assign_SF_String(ppath, &loc->unk08);
    }
}
}   // namespace ns_Scaleform_GFx_URLBuilder_DefaultBuildURL

// @f4 0x142041220  Scaleform/gfx/GFx_Loader.cpp:460
void Scaleform_System_Destroy();

void Scaleform_GFx_System_Destroy(void)
{
    Scaleform_System_Destroy();
    return;
}

// @f4 0x142041230  Scaleform/gfx/GFx_Loader.cpp:137
namespace ns_Scaleform_GFx_URLBuilder_ExtractFilePath {
// Scaleform::String: 8 bytes, union of DataDesc* or HeapTypeBits // src: PDB 1.10.155
struct DataDesc;
struct String {
  union {
    DataDesc *pData;
    unsigned __int64 HeapTypeBits;
  } ___u0;
};

// DataDesc: Size (8 bytes), RefCount (4 bytes volatile int), Data[1] // src: PDB 1.10.155
struct DataDesc {
  unsigned __int64 Size;
  long RefCount;
  char Data[1];
};


// Callee declarations
unsigned __int64 __fastcall Scaleform_String_GetLength(String *str);
unsigned int __fastcall Scaleform_String_GetCharAt(String *str, __int64 index);
const String *__fastcall Scaleform_String_Substring(String *str, String *result, unsigned int start, unsigned __int64 length);
void __fastcall Scaleform_String_operator_assign_SF_String(String *dst, const String *src);

// Global heap pointer
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

// ExtractFilePath: strip everything after the last '/' or '\' in the path // src: PDB 1.10.155
bool __fastcall Scaleform_GFx_URLBuilder_ExtractFilePath(String *ppath) {
  __int64 index = Scaleform_String_GetLength(ppath) - 1;
  if (index >= 0) {
    while (1) {
      unsigned int ch = Scaleform_String_GetCharAt(ppath, index);
      if (ch == 47 || ch == 92)
        break;
      --index;
      if (index >= 0)
        continue;
      goto done;
    }
    String temp;
    const String *sub = Scaleform_String_Substring(ppath, &temp, 0, index + 1);
    Scaleform_String_operator_assign_SF_String(ppath, sub);
    DataDesc *desc = (DataDesc *)(temp.___u0.HeapTypeBits & ~(unsigned __int64)3);
    if (_InterlockedDecrement(&desc->RefCount) == 0) {
      void *heapPtr = (void *)Scaleform_Memory_pGlobalHeap;
      void **vtable = (void **)*(void **)heapPtr;
      ((void(__fastcall **)(void *, void *))vtable)[0x60 / 8](heapPtr, desc);
    }
  }
done:
  return index >= 0;
}
}   // namespace ns_Scaleform_GFx_URLBuilder_ExtractFilePath

// @f4 0x1420412d0  Scaleform/gfx/GFx_Loader.h:1350
class DispatchInterface_11 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t Scaleform_GFx_StateBag_GetFileOpener(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_11*>(arg1)->Invoke(12);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}

// @f4 0x142041300  Scaleform/gfx/GFx_Loader.cpp:370
namespace ns_Scaleform_GFx_Loader_GetMovieInfo {
struct Target;
bool Scaleform_GFx_LoaderImpl_GetMovieInfo(Target* target, const char* name, void* a, void* b, uint32_t flags) throw();

struct Loader
{
    uint64_t pad;
    Target* target;   // 0x08
    uint64_t pad2;
    uint32_t flags;             // 0x18

    int Send(const char* name, void* a, void* b, uint32_t extra)
    {
        if (target)
            return Scaleform_GFx_LoaderImpl_GetMovieInfo(target, name, a, b, flags | extra);
        return 0;
    }
    uint8_t GetMovieInfo(const char* name, void* a, void* b, uint32_t extra);
};

uint8_t Loader::GetMovieInfo(const char* pfilename, void* pinfo, void* getTagCount, uint32_t loadConstants)
{
    if (pfilename && *pfilename && pinfo)
        return Send(pfilename, pinfo, getTagCount, loadConstants);
    return 0;
}
}   // namespace ns_Scaleform_GFx_Loader_GetMovieInfo

// @f4 0x142041350  Scaleform/gfx/GFx_Loader.cpp:359
struct C {
    long long unk00;
    long long unk08;
    void* unk10;
};

void* Scaleform_GFx_Loader_GetResourceLib(C* self)
{
    return self->unk10;
}

// @f4 0x142041360  Scaleform/kernel/SF_String.h:118
namespace ns_Scaleform_String_DataDesc_GetSize {
struct DataDesc;

struct DataDesc
{
	unsigned __int64 u0;
    unsigned __int64 GetSize();
};

unsigned __int64 DataDesc::GetSize()
{

	return u0 & 0x7fffffffffffffff;
}
}   // namespace ns_Scaleform_String_DataDesc_GetSize

// @f4 0x142041380  Scaleform/kernel/SF_String.h:214
extern "C" uint64_t Scaleform_String_GetSize(void* obj)
{
    struct DataContainer
    {
        uint64_t val00;
        uint64_t val08;
    };

    DataContainer* container = static_cast<DataContainer*>(obj);
    uint64_t masked_ptr = container->val00 & 0xfffffffffffffffcULL;
    uint64_t final_val = *(uint64_t*)masked_ptr;

    return final_val & 0x7fffffffffffffffULL;
}

// @f4 0x1420413a0  Scaleform/gfx/GFx_Loader.h:1271
class StateTarget {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void SetState(uint32_t state);
};

class StateSource {
public:
    virtual StateTarget* GetTarget();
};

// Forwards state to the source's target, when there is one.
void Scaleform_GFx_StateBag_GetStateAddRef(StateSource* source, uint32_t state) {
    StateTarget* target = source->GetTarget();
    if (target) {
        target->SetState(state);
    }
}

// @f4 0x1420413d0  Scaleform/gfx/GFx_Loader.cpp:335
namespace ns_Scaleform_GFx_Loader_GetStateBagImpl {
// src: reasoned name
struct StateBag {
    char unknown000[1];
};

// The part's member at +0x10.  src: reasoned name
struct LoaderImpl {
    char unknown000[0x10];
    StateBag member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Loader {
    char unknown000[0x8];
    LoaderImpl* part;

    StateBag* Scaleform_GFx_Loader_GetStateBagImpl() const;
};

// The part's member, or the default when there is no part.
StateBag* Loader::Scaleform_GFx_Loader_GetStateBagImpl() const
{
    return part ? &part->member : 0;
}
}   // namespace ns_Scaleform_GFx_Loader_GetStateBagImpl

// @f4 0x1420413e0  Scaleform/gfx/GFx_Loader.h:1254
// Returns a null pointer.
void *Scaleform_GFx_StateBag_GetStateBagImpl()
{
    return 0;
}

// @f4 0x1420413f0  Scaleform/gfx/GFx_Loader.h:1280
struct EventReceiver;
struct EventSource;
struct EventData;

struct ReceiverDispatch {
    void* lifecycle[4];
    void (*deliver)(EventReceiver*, const EventSource*, const EventData*, uint32_t);
};

struct EventReceiver {
    const ReceiverDispatch* dispatch;
};

struct ReceiverProvider {
    virtual EventReceiver* GetReceiver();
};

void Scaleform_GFx_StateBag_GetStatesAddRef(ReceiverProvider* provider, const EventSource* source,
    const EventData* event, uint32_t flags)
{
    EventReceiver* receiver = provider->GetReceiver();
    if (receiver)
        receiver->dispatch->deliver(receiver, source, event, flags);
}

// @f4 0x1420414b0  Scaleform/gfx/GFx_Loader.cpp:449
void Scaleform_System_Init_MemoryHeap();

void Scaleform_GFx_System_Init_MemoryHeap(void)
{
    Scaleform_System_Init_MemoryHeap();
    return;
}

// @f4 0x1420415e0  Scaleform/gfx/GFx_Loader.cpp:85
namespace ns_Scaleform_GFx_URLBuilder_IsPathAbsolute {
namespace Scaleform {
namespace UTF8Util {
    unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
}
}

static inline unsigned long DecodeNextChar(const char** putf8Buffer)
{
    unsigned long c = Scaleform::UTF8Util::DecodeNextChar_Advance0(putf8Buffer);
    if (c == 0)
        (*putf8Buffer)--;
    return c;
}

namespace Scaleform {
namespace GFx {
class URLBuilder
{
public:
    static bool IsPathAbsolute(const char* putf8str);
};

// src: PC_PDB_2019 0x1420415e0
bool URLBuilder::IsPathAbsolute(const char* putf8str)
{
    if (!putf8str || !*putf8str)
        return true;
    unsigned long c = DecodeNextChar(&putf8str);
    if (c == '/' || c == 0x5c)
        return true;
    for (;;)
    {
        if (c == 0)
            return false;
        if (c == ':')
        {
            c = DecodeNextChar(&putf8str);
            if (c == '/' || c == 0x5c)
                return true;
        }
        else if (c == '/' || c == 0x5c)
            return false;
        c = DecodeNextChar(&putf8str);
    }
}
}
}
}   // namespace ns_Scaleform_GFx_URLBuilder_IsPathAbsolute

// @f4 0x142041670  Scaleform/gfx/GFx_Loader.cpp:161
namespace ns_Scaleform_GFx_URLBuilder_IsProtocol {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Loader.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142041670
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    enum MemReportType
    {
        MemReportBrief,
        MemReportFull,
        MemReportFileSummary,
        MemReportHeapDetailed
    };
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform {
inline int __cdecl SFstrcmp(const char* dest, const char* src)
{
    return strcmp(dest, src);
}
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    ~String()
    {
        GetData()->Release();
    }
    String  GetProtocol() const;
    bool        operator == (const char* str) const
    {
        return SFstrcmp(GetData()->Data, str) == 0;
    }
};
}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class URLBuilder : public State
{
public:
    static bool  __cdecl IsProtocol(const String& path);
};
}}
namespace Scaleform { namespace GFx {
bool URLBuilder::IsProtocol(const String& path)
{
    String protocol = path.GetProtocol();
    return (protocol == "http://" || protocol == "file://" || protocol == "https://");
}
}
}
}   // namespace ns_Scaleform_GFx_URLBuilder_IsProtocol

// @f4 0x142041720  Scaleform/kernel/SF_Log.h:194
namespace ns_Scaleform_Log_LogError {
struct Value
{
    uint32_t m_type;
    uint32_t m_pad;
    uint64_t m_data;
};

struct Log
{
    virtual void V0();
    virtual void LogMessageVarg(Value* v, void* a2, void* a3);
};

void Scaleform_Log_LogError(Log* self, void* fmt, ...)
{
    Value v;
    v.m_type = 0x31000;
    va_list ap;
    va_start(ap, fmt);
    self->LogMessageVarg(&v, fmt, ap);
    va_end(ap);
}
}   // namespace ns_Scaleform_Log_LogError

// @f4 0x142041760  Scaleform/gfx/GFx_Loader.cpp:260
extern "C" void* Scaleform_GFx_StateBag_GetLog(void* self, void* out);
extern "C" void* Scaleform_GFx_StateBag_OpenFileEx(void* self, void* arg, void* val);
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);

extern "C" void* Scaleform_GFx_StateBag_OpenFile(void* self, void* arg)
{
    void* local;
    void** result = static_cast<void**>(Scaleform_GFx_StateBag_GetLog(self, &local));
    void* ret = Scaleform_GFx_StateBag_OpenFileEx(self, arg, *result);
    if (local != nullptr) {
        Scaleform_RefCountImpl_Release(local);
    }
    return ret;
}

// @f4 0x1420417b0  Scaleform/gfx/GFx_Loader.cpp:243
namespace ns_Scaleform_GFx_StateBag_OpenFileEx {
namespace Scaleform {
class File;
class Log;
class RefCountVImpl;
namespace GFx {
class StateBag;
}
}
namespace Scaleform {
namespace GFx {
class StateBag {
public:
    Scaleform::File * OpenFileEx(char const * pfilename, Scaleform::Log * plog);
};
}
class RefCountVImpl {
public:
    void Release();
};
}

void Scaleform_Log_LogError(uint8_t *, char *, char *, ...);

// src: PC_PDB_2019 0x1420417b0
Scaleform::File * Scaleform::GFx::StateBag::OpenFileEx(char const * pfilename, Scaleform::Log * plog)
{
    uint8_t *self = (uint8_t *)this;
    char * a1 = (char *)pfilename;
    uint8_t * a2 = (uint8_t *)plog;
    struct { int64_t *v; } w_v1;
    uint8_t *v2;

    w_v1.v = (int64_t *)(*(uint64_t (**)(uint8_t *, uint64_t))(*(int64_t *)self + 0x18))(self,0xc);
    if (w_v1.v == (int64_t *)0x0) {
        if (a2 != (uint8_t *)0x0) {
            Scaleform_Log_LogError(a2,"Loader failed to open '%s', FileOpener not installed",a1);
        }
        return (Scaleform::File *)((uint8_t *)0x0);
    }
    v2 = (uint8_t *)(*(uint64_t (**)(int64_t *, char *, uint8_t *, uint64_t, uint32_t))(*w_v1.v + 0x18))(w_v1.v,a1,a2,0x21,0x1b6);
    ((Scaleform::RefCountVImpl *)(w_v1.v))->Release();
    return (Scaleform::File *)(v2);
}
}   // namespace ns_Scaleform_GFx_StateBag_OpenFileEx

// @f4 0x142041860  Scaleform/gfx/GFx_Loader.cpp:346
namespace ns_Scaleform_GFx_Loader_SetResourceLib {
namespace Scaleform {
class RefCountVImpl;
namespace GFx {
class Loader;
class ResourceLib;
}
}
namespace Scaleform {
namespace GFx {
class Loader {
public:
    void SetResourceLib(Scaleform::GFx::ResourceLib * plib);
};
}
class RefCountVImpl {
public:
    void AddRef();
    void Release();
};
}

// src: PC_PDB_2019 0x142041860
void Scaleform::GFx::Loader::SetResourceLib(Scaleform::GFx::ResourceLib * plib)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)plib;
    int64_t v1;
    struct { int64_t v; } w_v2;
    int64_t v3;

    if (*(int64_t *)(self + 8) != 0) {
        if (a1 != (uint8_t *)0x0) {
            ((Scaleform::RefCountVImpl *)(a1))->AddRef();
        }
        if (*(int64_t *)(self + 0x10) != 0) {
            ((Scaleform::RefCountVImpl *)(*(int64_t *)(self + 0x10)))->Release();
        }
        *(uint8_t **)(self + 0x10) = a1;
        v1 = *(int64_t *)(a1 + 0x10);
        w_v2.v = *(int64_t *)(self + 8);
        if (v1 != 0) {
            ((Scaleform::RefCountVImpl *)((uint8_t *)(v1)))->AddRef();
        }
        v3 = *(int64_t *)(w_v2.v + 0x28);
        if (v3 != 0) {
            ((Scaleform::RefCountVImpl *)(v3))->Release();
        }
        *(int64_t *)(w_v2.v + 0x28) = v1;
    }
    return;
}
}   // namespace ns_Scaleform_GFx_Loader_SetResourceLib

// @f4 0x1420418e0  Scaleform/gfx/GFx_Loader.h:1262
namespace ns_Scaleform_GFx_StateBag_SetState {
class Target
{
public:
    virtual void GetStateBagImpl();
    virtual void Slot1();
    virtual void SetState(uint32_t arg1, void* arg2);
};

class StateBag
{
public:
    virtual Target* GetTarget();

    void Scaleform_GFx_StateBag_SetState(uint32_t arg1, void* arg2);
};

void StateBag::Scaleform_GFx_StateBag_SetState(uint32_t state, void* pstate)
{
    Target* target = GetTarget();
    if (target)
        target->SetState(state, pstate);
}
}   // namespace ns_Scaleform_GFx_StateBag_SetState

// @f4 0x142041940  Scaleform/gfx/GFx_LoaderImpl.h:448
namespace ns_Scaleform_GFx_LoaderImpl_SetWeakResourceLib {
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);
extern "C" void Scaleform_RefCountImpl_Release(void* self);

struct LoaderImpl {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pStateBag;
    void* pWeakResourceLib;
};

extern "C" void Scaleform_GFx_LoaderImpl_SetWeakResourceLib(LoaderImpl* self, void* pweakLib)
{
    if (pweakLib != nullptr) {
        Scaleform_RefCountImpl_AddRef(pweakLib);
    }
    if (self->pWeakResourceLib != nullptr) {
        Scaleform_RefCountImpl_Release(self->pWeakResourceLib);
    }
    self->pWeakResourceLib = pweakLib;
}
}   // namespace ns_Scaleform_GFx_LoaderImpl_SetWeakResourceLib
