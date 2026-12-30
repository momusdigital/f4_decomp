// Functions of Scaleform/gfx/GFx_ImageResource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include "shared/RefCounted.h"

// @f4 0x1423a1a40  Scaleform/gfx/GFx_ImageResource.cpp:43
namespace ns_Scaleform_GFx_ImageFileInfoKeyData_ctor {
struct ImageFileInfo
{
    uint8_t reserved0[0x8];
    int refCount;
};

struct ImageFileInfoKeyData
{
    void* volatile vtable;
    volatile int refCount;
    void* pFileOpener;
    void* pImageCreator;
    void* pImageHeap;
    ImageFileInfo* pFileInfo;
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_GFx_ImageFileInfoKeyData_vftable[];
void* Scaleform_RefCountNTSImpl_Release(void*);
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_RefCountImpl_Release(void*);

ImageFileInfoKeyData* Scaleform_GFx_ImageFileInfoKeyData_ctor(ImageFileInfoKeyData* thisObj, ImageFileInfo* pfileInfo, void* pfileOpener, void* pimageCreator, void* pimageHeap)
{
    thisObj->vtable = Scaleform_RefCountImplCore_vftable;
    (&thisObj->refCount)[0] = 1;
    thisObj->vtable = Scaleform_GFx_ImageFileInfoKeyData_vftable;
    thisObj->pFileOpener = 0;
    thisObj->pImageCreator = 0;
    (&thisObj->pFileInfo)[0] = 0;
    if (pfileInfo != 0)
    {
        ++pfileInfo->refCount;
    }
    ImageFileInfo* oldFileInfo = thisObj->pFileInfo;
    if (oldFileInfo != 0)
    {
        Scaleform_RefCountNTSImpl_Release(oldFileInfo);
    }
    thisObj->pFileInfo = pfileInfo;
    if (pfileOpener != 0)
    {
        Scaleform_RefCountImpl_AddRef(pfileOpener);
    }
    void* oldFileOpener = thisObj->pFileOpener;
    if (oldFileOpener != 0)
    {
        Scaleform_RefCountImpl_Release(oldFileOpener);
    }
    thisObj->pFileOpener = pfileOpener;
    if (pimageCreator != 0)
    {
        Scaleform_RefCountImpl_AddRef(pimageCreator);
    }
    void* oldImageCreator = thisObj->pImageCreator;
    if (oldImageCreator != 0)
    {
        Scaleform_RefCountImpl_Release(oldImageCreator);
    }
    (&thisObj->pImageCreator)[0] = pimageCreator;
    thisObj->pImageHeap = pimageHeap;
    return thisObj;
}
}   // namespace ns_Scaleform_GFx_ImageFileInfoKeyData_ctor

// @f4 0x1423a1b40
namespace ns_Scaleform_GFx_ImageFileInfoKeyData_dtor {
struct ImageFileInfoKeyData;

struct ImageFileInfoKeyData
{
	char pad00[0x10];
	unsigned __int64 pFileOpener;
	unsigned __int64 pImageCreator;
	char pad20[0x8];
	unsigned __int64 pFileInfo;
};

void Scaleform_RefCountNTSImpl_Release(unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_RefCountImplCore_dtor(ImageFileInfoKeyData*);

void Scaleform_GFx_ImageFileInfoKeyData_dtor(ImageFileInfoKeyData* apThis)
{
	unsigned __int64 u282 = apThis->pFileInfo;
	if (u282)
	{
	Scaleform_RefCountNTSImpl_Release(u282);
	}
	unsigned __int64 u182 = apThis->pImageCreator;
	if (u182)
	{
	Scaleform_RefCountImpl_Release(u182);
	}
	unsigned __int64 u102 = apThis->pFileOpener;
	if (u102)
	{
	Scaleform_RefCountImpl_Release(u102);
	}
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_GFx_ImageFileInfoKeyData_dtor

// @f4 0x1423a1b90  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageFileInfo_operator_assign {

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_GFx_ImageFileInfo_operator_assign(Holder* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageFileInfo_operator_assign

// @f4 0x1423a1c40
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ImageFileInfoKeyData {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_ImageFileInfoKeyData(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ImageFileInfoKeyData

// @f4 0x1423a1c80
namespace ns_Scaleform_GFx_ImageFileInfoKeyData_scalar_deleting_dtor {
struct ImageFileInfoKeyData;
class MemoryHeap;

struct ImageFileInfoKeyData
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
	unsigned __int64 u28;
};

class MemoryHeap
{

public:
	virtual void V0();
	virtual void CreateArena();
	virtual void DestroyArena();
	virtual void ArenaIsEmpty();
	virtual void CreateHeap();
	virtual void SetLimitHandler();
	virtual void SetLimit();
	virtual void AddRef();
	virtual void Release();
	virtual void V9();
	virtual void V10();
	virtual void Realloc();
	virtual void Free(ImageFileInfoKeyData*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImpl_Release(unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_RefCountImplCore_dtor(ImageFileInfoKeyData*);

ImageFileInfoKeyData* Scaleform_GFx_ImageFileInfoKeyData_scalar_deleting_dtor(ImageFileInfoKeyData* apThis, unsigned int auiArg1)
{
	unsigned __int64 u282 = apThis->u28;
	if (u282)
	{
	Scaleform_RefCountNTSImpl_Release(u282);
	}
	unsigned __int64 u182 = apThis->u18;
	if (u182)
	{
	Scaleform_RefCountImpl_Release(u182);
	}
	unsigned __int64 u102 = apThis->u10;
	if (u102)
	{
	Scaleform_RefCountImpl_Release(u102);
	}
	Scaleform_RefCountImplCore_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->Free(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_GFx_ImageFileInfoKeyData_scalar_deleting_dtor

// @f4 0x1423a1cf0
namespace ns_Scaleform_GFx_ImageFileKeyInterface_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_GFx_ResourceKey_KeyInterface_vftable;

struct ImageFileKeyInterface {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
ImageFileKeyInterface *Scaleform_GFx_ImageFileKeyInterface_scalar_deleting_dtor(ImageFileKeyInterface *object, unsigned char flags)
{
    object->vftable = &Scaleform_GFx_ResourceKey_KeyInterface_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_ImageFileKeyInterface_scalar_deleting_dtor

// @f4 0x1423a1d20  Scaleform/gfx/GFx_ImageResource.cpp:96
extern void Scaleform_RefCountImpl_AddRef(void* value);

void Scaleform_GFx_ImageFileKeyInterface_AddRef(void*, void* value)
{
    Scaleform_RefCountImpl_AddRef(value);
}

// @f4 0x1423a1d30  Scaleform/gfx/GFx_ImageResource.cpp:158
namespace ns_Scaleform_GFx_ImageResource_CreateImageFileKey {
class MemoryHeap {
public:
    virtual void v00();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void ContainsBlockImpl();
    virtual void AllocateAlignImpl();
    virtual void DeallocateAlignImpl();
    virtual void TryAllocateImpl();
    virtual void GetName();
    virtual void Allocate();
    virtual void Deallocate();
    virtual void* Alloc(uint64_t size, uint64_t flags);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const uint8_t ImageFileKeyInterface_Instance[];

struct MovieDef;
struct LoadContext;
struct LoadOptions;

struct MovieImpl {
    MovieImpl* Scaleform_GFx_ImageFileInfoKeyData_ctor(MovieDef* def, LoadContext* context, LoadOptions* options, MemoryHeap* heap);
    void Scaleform_RefCountImpl_Release();
};

struct MoviePtr {
    MoviePtr(const MoviePtr& other);
    MoviePtr* Scaleform_GFx_ResourceKey_ctor_KeyInterface(const void* type, MovieImpl* movie);

    __forceinline MoviePtr() {}

    void* object;
};

// Creates a movie instance on the given heap (or the global one).
MoviePtr Scaleform_GFx_ImageResource_CreateImageFileKey(MovieDef* pfileInfo, LoadContext* pfileOpener, LoadOptions* pimageCreator, MemoryHeap* pimageHeap) {
    MemoryHeap* target = pimageHeap ? pimageHeap : Scaleform_Memory_pGlobalHeap;
    void* memory = target->Alloc(0x30, 0);
    MovieImpl* movie = memory ? static_cast<MovieImpl*>(memory)->Scaleform_GFx_ImageFileInfoKeyData_ctor(pfileInfo, pfileOpener, pimageCreator, pimageHeap) : 0;
    MoviePtr result;
    result.Scaleform_GFx_ResourceKey_ctor_KeyInterface(ImageFileKeyInterface_Instance, movie);
    if (movie) {
        movie->Scaleform_RefCountImpl_Release();
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_ImageResource_CreateImageFileKey

// @f4 0x1423a1de0  Scaleform/gfx/GFx_ImageResource.cpp:145
namespace ns_Scaleform_GFx_ImageFileKeyInterface_GetFileURL {
struct Arg1;
struct Type1_28;

struct Arg1
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x20];
	unsigned __int64 u20;
};

unsigned __int64 Scaleform_GFx_ImageFileKeyInterface_GetFileURL(void*, Arg1* hdata)
{

	return (hdata->p28->u20 & 0xfffffffffffffffc) + 0xc;
}
}   // namespace ns_Scaleform_GFx_ImageFileKeyInterface_GetFileURL

// @f4 0x1423a1e00  Scaleform/gfx/GFx_ImageResource.cpp:67
namespace ns_Scaleform_GFx_ImageFileInfoKeyData_GetHashCode {
uint64_t Scaleform_GFx_ResourceFileInfo_GetHashCode(void* value); // hashes the value

// src: reasoned
struct ImageFileInfoKeyData
{
    uint64_t Scaleform_GFx_ImageFileInfoKeyData_GetHashCode() const;

    uint8_t  unk00[0x10];
    uint64_t a;     // 0x10
    uint64_t b;     // 0x18
    uint64_t c;     // 0x20
    void*    value; // 0x28
};

// The key's hash: the value's hash mixed with the three words.
uint64_t ImageFileInfoKeyData::Scaleform_GFx_ImageFileInfoKeyData_GetHashCode() const
{
    uint64_t x = a;
    uint64_t y = b;
    uint64_t z = c;
    uint64_t h = Scaleform_GFx_ResourceFileInfo_GetHashCode(value);
    return h ^ ((z ^ y ^ x) >> 7) ^ z ^ y ^ x;
}
}   // namespace ns_Scaleform_GFx_ImageFileInfoKeyData_GetHashCode

// @f4 0x1423a1e50  Scaleform/gfx/GFx_ImageResource.cpp:117
namespace ns_Scaleform_GFx_ImageFileKeyInterface_GetHashCode {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
};

unsigned __int64 Scaleform_GFx_ResourceFileInfo_GetHashCode(unsigned __int64);

unsigned __int64 Scaleform_GFx_ImageFileKeyInterface_GetHashCode(void*, Arg1* hdata)
{
	unsigned __int64 u102 = hdata->u10;
	unsigned __int64 u182 = hdata->u18;
	unsigned __int64 u202 = hdata->u20;
	unsigned __int64 u282 = Scaleform_GFx_ResourceFileInfo_GetHashCode(hdata->u28);
	return (((u282 ^ (((u202 ^ u182) ^ u102) >> 7)) ^ u202) ^ u182) ^ u102;
}
}   // namespace ns_Scaleform_GFx_ImageFileKeyInterface_GetHashCode

// @f4 0x1423a1ea0  Scaleform/gfx/GFx_ImageResource.cpp:111
// Returns the fixed type code 2.
int Scaleform_GFx_ImageFileKeyInterface_GetKeyType()
{
    return 2;
}

// @f4 0x1423a1eb0  Scaleform/kernel/SF_RefCount.h:530
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_Ptr_Scaleform_GFx_ImageFileInfoKeyData_GetPtr(const Object* object)
{
    return object->value;
}

// @f4 0x1423a1ec0  Scaleform/gfx/GFx_ImageResource.cpp:123
// src: PC_PDB_2019 0x1423a1ec0

namespace Scaleform {

class MemoryHeap;

class String {
public:
    struct DataDesc {
        uintptr_t Size;
        int32_t RefCount;
        char Data[1];
    };

    union {
        DataDesc* pData;
        uintptr_t HeapTypeBits;
    };

    inline DataDesc* GetData() const {
        return (DataDesc*)(HeapTypeBits & ~(uintptr_t)3);
    }

    inline bool operator==(const String& str) const {
        return strcmp(GetData()->Data, str.GetData()->Data) == 0;
    }
};

template <class T>
class Ptr {
public:
    T* pObject;

    inline bool operator==(const Ptr<T>& other) const {
        return pObject == other.pObject;
    }

    inline T* operator->() const {
        return pObject;
    }
};

namespace GFx {

class ResourceKey;
class FileOpener;
class ImageCreator;

class ResourceFileInfo {
public:
    virtual ~ResourceFileInfo();
    uint32_t RefCount;
    char pad10[0x14];
    String FileName; // offset 0x20
};

class ImageFileInfo : public ResourceFileInfo {
};

class ImageFileInfoKeyData {
public:
    virtual ~ImageFileInfoKeyData();
    uint32_t RefCount;
    uint32_t pad0c;
    Ptr<FileOpener> pFileOpener;       // 0x10
    Ptr<ImageCreator> pImageCreator;   // 0x18
    MemoryHeap* pHeap;                 // 0x20
    Ptr<ImageFileInfo> pFileInfo;      // 0x28
};

class ResourceKey {
public:
    class KeyInterface {
    public:
        virtual ~KeyInterface();
    };

    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class ImageFileKeyInterface : public ResourceKey::KeyInterface {
public:
    virtual bool KeyEquals(void* hdata, const ResourceKey& other);
};

bool ImageFileKeyInterface::KeyEquals(void* hdata, const ResourceKey& other) {
    if (this != other.pKeyInterface)
        return false;

    ImageFileInfoKeyData* pthis = (ImageFileInfoKeyData*)hdata;
    ImageFileInfoKeyData* pother = (ImageFileInfoKeyData*)other.hKeyData;

    return pthis->pFileOpener == pother->pFileOpener &&
           pthis->pImageCreator == pother->pImageCreator &&
           pthis->pHeap == pother->pHeap &&
           pthis->pFileInfo->FileName == pother->pFileInfo->FileName;
}

} // namespace GFx
} // namespace Scaleform

// @f4 0x1423a1f30  Scaleform/gfx/GFx_ImageResource.cpp:103
extern void Scaleform_RefCountImpl_Release(void* value);

void Scaleform_GFx_ImageFileKeyInterface_Release(void*, void* value)
{
    Scaleform_RefCountImpl_Release(value);
}

// @f4 0x142b31ac0  Scaleform/gfx/GFx_ImageResource.cpp:91
void atexit_Scaleform_GFx_ImageFileKeyInterface_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_GFx_ImageFileKeyInterface_Instance()
{
    atexit_atonexit(atexit_Scaleform_GFx_ImageFileKeyInterface_Instance);
}

// @f4 0x142c01b80
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_GFx_ResourceKey_KeyInterface_vftable;
extern void* ImageFileKeyInterface_Instance;

void atexit_Scaleform_GFx_ImageFileKeyInterface_Instance()
{
    ImageFileKeyInterface_Instance = &Scaleform_GFx_ResourceKey_KeyInterface_vftable;
}
