// Functions of Havok/behavior/utilities/classes/reflections/hkbAssetLoaderReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419b3470  Havok/behavior/utilities/classes/reflections/hkbAssetLoaderReflection.cpp:84
namespace ns_finishLoadedObjecthkbAssetBundle {
// Same code as 0x141a97c80 (matched). Original name unknown.

extern void* hkbAssetBundle_vftable;

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* ptr);

void finishLoadedObjecthkbAssetBundle(void* p)
{
    if (p != 0)
    {
        *(void**)p = &hkbAssetBundle_vftable;
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((char*)p + 0x20);
    }
}
}   // namespace ns_finishLoadedObjecthkbAssetBundle

// @f4 0x1419b34a0  Havok/behavior/utilities/classes/reflections/hkbAssetLoaderReflection.cpp:90
namespace ns_cleanupLoadedObjecthkbAssetBundle {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbAssetBundle;

struct hkbAssetBundle
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbAssetBundle(hkbAssetBundle* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbAssetBundle

// @f4 0x1419b34b0  Havok/behavior/utilities/classes/reflections/hkbAssetLoaderReflection.cpp:94
namespace ns_getVtablehkbAssetBundle {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct Target
{
    void* m_vtable;
    __int64 m_pad0;
    __int64 m_pad1;
    __int64 m_pad2;
    unsigned __int64 m_base[1];
};

extern "C" char hkbAssetBundle_vftable;
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*, hkFinishLoadedObjectFlag);

// src: PC_PDB_2019 0x1419b34b0
void* getVtablehkbAssetBundle()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    Target u;
    u.m_vtable = &hkbAssetBundle_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.m_base, flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkbAssetBundle

// @f4 0x1419b34e0  Havok/behavior/utilities/classes/reflections/hkbAssetLoaderReflection.cpp:152
namespace ns_finishLoadedObjecthkbAssetBundleStringData {
extern void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* p, int finishing);

// src: PC_PDB_2019 0x1419b34e0
void finishLoadedObjecthkbAssetBundleStringData(void* p, int finishing) {
    if (p) {
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(p, finishing);
    }
}
}   // namespace ns_finishLoadedObjecthkbAssetBundleStringData

// @f4 0x1419b3500  Havok/behavior/utilities/classes/reflections/hkbAssetLoaderReflection.cpp:158
namespace ns_cleanupLoadedObjecthkbAssetBundleStringData {
void hkbAssetBundleStringData_dtor();

void cleanupLoadedObjecthkbAssetBundleStringData(void)
{
    hkbAssetBundleStringData_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkbAssetBundleStringData

// @f4 0x1419b3510  Havok/common/base/container/array/hkarray.h:327
// src: PC_PDB_2019 0x1419b3510  hkEnum<hkbAssetBundle::BundleType,signed char>::hkEnum<hkbAssetBundle::BundleType,signed char>()
struct hkArray_hkRefVariant_hkContainerHeapAllocator_ctor
{
    hkArray_hkRefVariant_hkContainerHeapAllocator_ctor();
};

hkArray_hkRefVariant_hkContainerHeapAllocator_ctor::hkArray_hkRefVariant_hkContainerHeapAllocator_ctor()
{
}

// @f4 0x1419b3520  Havok/common/base/container/array/hkarray.h:291
// src: PC_PDB_2019 0x1419b3520  hkArrayBase<hkRefVariant>::hkArrayBase<hkRefVariant>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkRefVariant_ctor
{
    hkArrayBase_hkRefVariant_ctor();
};

hkArrayBase_hkRefVariant_ctor::hkArrayBase_hkRefVariant_ctor()
{
}

// @f4 0x1419b3530  Havok/common/base/types/hkBaseTypes.h:749
// src: PC_PDB_2019 0x1419b3530  hkEnum<hkbAssetBundle::BundleType,signed char>::hkEnum<hkbAssetBundle::BundleType,signed char>()
struct hkEnum_hkbAssetBundle_BundleType_signed_char_ctor
{
    hkEnum_hkbAssetBundle_BundleType_signed_char_ctor();
};

hkEnum_hkbAssetBundle_BundleType_signed_char_ctor::hkEnum_hkbAssetBundle_BundleType_signed_char_ctor()
{
}

// @f4 0x1419b3570  Havok/behavior/utilities/utils/hkbAssetLoader.h:40
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbAssetBundleStringData_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}

// @f4 0x1419b3680
// src: PC_PDB_2019 0x1419b3680

extern "C" void hkStringPtr_dtor(void* str);
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

// src: Havok SDK
struct StringPtr { void* data; };
struct Bundle {
    uint8_t pad[8];
    StringPtr* strings;
    int32_t count;
    uint32_t capacity;
    ~Bundle();
};

Bundle::~Bundle() {

    StringPtr* arr = strings;
    for (int32_t i = count - 1; i >= 0; --i) hkStringPtr_dtor(&arr[i]);
    uint32_t cap = capacity;
    count = 0;
    if ((int32_t)cap >= 0) {
        void* mgr = hkContainerHeapAllocator_s_alloc;
        void** fn = *(void***)mgr;
        uint32_t bytes = (cap & 0x3fffffff) * 8;
        ((void (*)(void*, void*, uint32_t))fn[4])(mgr, strings, bytes);
    }
    strings = nullptr;
    capacity = 0x80000000;
    hkStringPtr_dtor(this);
}

// @f4 0x1419b3730  Havok/behavior/utilities/utils/hkbAssetLoader.h:64
namespace ns_hkbAssetBundle_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbAssetBundle_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbAssetBundle_operator_delete

// @f4 0x1419b3780  Havok/behavior/utilities/utils/hkbAssetLoader.h:24
namespace ns_hkbAssetBundleStringData_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkbAssetBundleStringData_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkbAssetBundleStringData_operator_delete

// @f4 0x1419b37c0
namespace ns_hkbAssetBundle_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbAssetBundle_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbAssetBundle_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbAssetBundle_scalar_deleting_dtor

// @f4 0x1419b3820
namespace ns_hkbAssetBundleStringData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbAssetBundleStringData_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkbAssetBundleStringData_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkbAssetBundleStringData_scalar_deleting_dtor

// @f4 0x142ae4820  Havok/behavior/utilities/classes/reflections/hkbAssetLoaderReflection.cpp:74
namespace ns_init_hkbAssetBundleClass {
extern unsigned char hkbAssetBundleEnums[];
extern unsigned char hkbAssetBundleClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbAssetBundleClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbAssetBundleClass()
{
    hkClass_ctor(hkbAssetBundleClass, "hkbAssetBundle", hkReferencedObjectClass_2, 48, 0, 0, hkbAssetBundleEnums, 1, hkbAssetBundleClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbAssetBundleClass

// @f4 0x142ae4890  Havok/behavior/utilities/classes/reflections/hkbAssetLoaderReflection.cpp:57
extern uint64_t hkbAssetBundleBundleTypeEnum;
extern uint64_t hkbAssetBundleClass_Members_2_m_enum;

void init_hkbAssetBundleClass_Members()
{
    hkbAssetBundleClass_Members_2_m_enum = hkbAssetBundleBundleTypeEnum;
}

// @f4 0x142ae48a0  Havok/behavior/utilities/classes/reflections/hkbAssetLoaderReflection.cpp:142
namespace ns_init_hkbAssetBundleStringDataClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbAssetBundleStringDataClass;
extern hkClassMember const hkbAssetBundleStringDataClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbAssetBundleStringData"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbAssetBundleStringData()
{
    hkClass_ctor(&hkbAssetBundleStringDataClass, "hkbAssetBundleStringData", 0, 0x18, 0, 0, 0, 0, hkbAssetBundleStringDataClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbAssetBundleStringDataClass

// @f4 0x142ae4900  Havok/behavior/utilities/classes/reflections/hkbAssetLoaderReflection.cpp:116
namespace ns_init_hkbAssetBundleTypeInfo {
extern const char* hkbAssetBundleTypeInfo;
extern const char* hkbAssetBundleTypeInfo_m_scopedName;
extern void* hkbAssetBundleTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbAssetBundleTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbAssetBundleTypeInfo_m_vtable;
extern unsigned __int64 hkbAssetBundleTypeInfo_m_size;
void* getVtablehkbAssetBundle();
void finishLoadedObjecthkbAssetBundle(void* apObject);
void cleanupLoadedObjecthkbAssetBundle(void* apObject);

void init_hkbAssetBundleTypeInfo()
{
	void* pType = getVtablehkbAssetBundle();
	hkbAssetBundleTypeInfo = "hkbAssetBundle";
	hkbAssetBundleTypeInfo_m_scopedName = "!hkbAssetBundle";
	hkbAssetBundleTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbAssetBundle;
	hkbAssetBundleTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbAssetBundle;
	hkbAssetBundleTypeInfo_m_vtable = pType;
	hkbAssetBundleTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbAssetBundleTypeInfo
