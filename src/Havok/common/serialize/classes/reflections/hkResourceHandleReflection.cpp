// Functions of Havok/common/serialize/classes/reflections/hkResourceHandleReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141de8fa0  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:268
namespace ns_hkResourceBase_staticClass {
extern unsigned char hkResourceBaseClass[];

void* hkResourceBase_staticClass()
{
    return hkResourceBaseClass;
}
}   // namespace ns_hkResourceBase_staticClass

// @f4 0x141de8fb0  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:320
namespace ns_hkResourceHandle_staticClass {
extern unsigned char hkResourceHandleClass[];

void* hkResourceHandle_staticClass()
{
    return hkResourceHandleClass;
}
}   // namespace ns_hkResourceHandle_staticClass

// @f4 0x141de8fc0  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:294
namespace ns_hkResourceContainer_staticClass {
extern unsigned char hkResourceContainerClass[];

void* hkResourceContainer_staticClass()
{
    return hkResourceContainerClass;
}
}   // namespace ns_hkResourceContainer_staticClass

// @f4 0x141de8fd0  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:191
extern unsigned char hkMemoryResourceHandleClass[];

void* hkMemoryResourceHandle_staticClass()
{
    return hkMemoryResourceHandleClass;
}

// @f4 0x141de8fe0  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:136
namespace ns_hkMemoryResourceHandle_ExternalLink_staticClass {
extern unsigned char hkMemoryResourceHandleExternalLinkClass[];

void* hkMemoryResourceHandle_ExternalLink_staticClass()
{
    return hkMemoryResourceHandleExternalLinkClass;
}
}   // namespace ns_hkMemoryResourceHandle_ExternalLink_staticClass

// @f4 0x141de8ff0  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:69
namespace ns_hkMemoryResourceContainer_staticClass {
extern unsigned char hkMemoryResourceContainerClass[];

void* hkMemoryResourceContainer_staticClass()
{
    return hkMemoryResourceContainerClass;
}
}   // namespace ns_hkMemoryResourceContainer_staticClass

// @f4 0x141de9000  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:76
namespace ns_finishLoadedObjecthkMemoryResourceContainer {
// The finishing flag passed to Havok's finishLoadedObject hooks.
typedef int hkFinishLoadedObjectFlag;

// Constructor of the memory-resource container, rebuilt in place by the hook.
void hkMemoryResourceContainer_ctor_hkFinishLoadedObjectFlag(void* p, hkFinishLoadedObjectFlag finishing);

// src: PC_PDB_2019 0x141de9000
void finishLoadedObjecthkMemoryResourceContainer(void* p, hkFinishLoadedObjectFlag finishing)
{
    if (!p)
        return;
    hkMemoryResourceContainer_ctor_hkFinishLoadedObjectFlag(p, finishing);
}
}   // namespace ns_finishLoadedObjecthkMemoryResourceContainer

// @f4 0x141de9020  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:82
namespace ns_cleanupLoadedObjecthkMemoryResourceContainer {
struct hkMemoryResourceContainer;

struct hkMemoryResourceContainer
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkMemoryResourceContainer(hkMemoryResourceContainer* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkMemoryResourceContainer

// @f4 0x141de9030  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:86
namespace ns_getVtablehkMemoryResourceContainer {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct LocalHkMemoryResourceContainer
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void hkMemoryResourceContainer_ctor_hkFinishLoadedObjectFlag(LocalHkMemoryResourceContainer* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehkMemoryResourceContainer()
{
    hkFinishLoadedObjectFlag flag = {0};
    LocalHkMemoryResourceContainer u;
    hkMemoryResourceContainer_ctor_hkFinishLoadedObjectFlag(&u, flag);
    return u.vtable;
}
}   // namespace ns_getVtablehkMemoryResourceContainer

// @f4 0x141de9050  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:143
// src: PC_PDB_2019 0x141de9050

// The finish-loaded constructor of hkStringPtr. It receives the address to initialise and
// the finishing flag; an empty string pointer needs no other state.
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* self, int finishing);

struct Link {
    void* a;
    void* b;
};

// The reflection finisher for hkMemoryResourceHandleExternalLink: both string pointers in
// the object are finish-constructed, with the null object skipped.
void finishLoadedObjecthkMemoryResourceHandleExternalLink(Link* p, int finishing)
{
    if (!p) return;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(p, finishing);
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&p->b, finishing);
}

// @f4 0x141de9090  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:149
namespace ns_cleanupLoadedObjecthkMemoryResourceHandleExternalLink {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkMemoryResourceHandleExternalLink(Object* p)
{
    hkStringPtr_dtor(&p->m8);
    hkStringPtr_dtor(p);
}
}   // namespace ns_cleanupLoadedObjecthkMemoryResourceHandleExternalLink

// @f4 0x141de90c0  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:198
namespace ns_finishLoadedObjecthkMemoryResourceHandle {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkMemoryResourceHandle_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkMemoryResourceHandle(void* p)
{
	if (p)
		hkMemoryResourceHandle_ctor_hkFinishLoadedObjectFlag(p);
}
}   // namespace ns_finishLoadedObjecthkMemoryResourceHandle

// @f4 0x141de90e0  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:204
namespace ns_cleanupLoadedObjecthkMemoryResourceHandle {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkMemoryResourceHandle;

struct hkMemoryResourceHandle
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkMemoryResourceHandle(hkMemoryResourceHandle* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkMemoryResourceHandle

// @f4 0x141de90f0  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:208
namespace ns_getVtablehkMemoryResourceHandle {
// addr: 0x141de90f0
// src: reasoned from disassembly of hkMemoryResourceHandle construction

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct LocalHkMemoryResourceHandle
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
};

extern "C" {
void hkMemoryResourceHandle_ctor_hkFinishLoadedObjectFlag(LocalHkMemoryResourceHandle* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehkMemoryResourceHandle()
{
    hkFinishLoadedObjectFlag flag = {0};
    LocalHkMemoryResourceHandle u;
    hkMemoryResourceHandle_ctor_hkFinishLoadedObjectFlag(&u, flag);
    return u.vtable;
}
}   // namespace ns_getVtablehkMemoryResourceHandle

// @f4 0x141de9140
namespace ns_hkMemoryResourceHandle_ExternalLink_dtor {
struct ExternalLink;

struct ExternalLink
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void hkMemoryResourceHandle_ExternalLink_dtor(ExternalLink* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
    hkStringPtr_dtor(apArg1);
}
}   // namespace ns_hkMemoryResourceHandle_ExternalLink_dtor

// @f4 0x141de9190  Havok/common/serialize/resourcedatabase/hkResourceHandle.h:259
namespace ns_hkMemoryResourceHandle_ExternalLink_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMemoryResourceHandle_ExternalLink_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMemoryResourceHandle_ExternalLink_operator_delete

// @f4 0x141de91d0
namespace ns_hkMemoryResourceHandle_ExternalLink_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor(void* object);

struct ThreadContext
{
    uint64_t m_data;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* allocator;
};

struct AllocatorDispatch
{
    virtual void unk00();
    virtual void unk08();
    virtual void release(void* object, uint32_t flags);
};

void* hkMemoryResourceHandle_ExternalLink_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkStringPtr_dtor((char*)object + 8);
    hkStringPtr_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadContext* context = (ThreadContext*)tls;
        AllocatorDispatch* dispatch = (AllocatorDispatch*)context->allocator;
        reinterpret_cast<hkMemoryAllocator*>(dispatch)->blockFree(object, 0x10);
    }

    return object;
}
}   // namespace ns_hkMemoryResourceHandle_ExternalLink_scalar_deleting_dtor

// @f4 0x142b00f30  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:66
namespace ns_init_hkMemoryResourceContainerClass {
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

// Havok reflection class description.  src: STRING "hkMemoryResourceContainer" (Havok SDK naming)
class hkClass
{
};

extern hkClass             hkMemoryResourceContainerClass; // hkMemoryResourceContainerClass
extern hkClass             hkResourceContainerClass; // its parent class
extern const hkClassMember hkMemoryResourceContainer_Members; // its member table

// hkClass constructor.
void hkClass_ctor(hkClass* self, const char* className, const hkClass* parentClass, int32_t objectSize,
                   const hkClass** implementedInterfaces, int32_t numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int32_t numDeclaredEnums, const hkClassMember* declaredMembers,
                   int32_t numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

// Start-up initialiser of the reflection data for hkMemoryResourceContainer.
void init_hkMemoryResourceContainerClass()
{
    hkClass_ctor(&hkMemoryResourceContainerClass, "hkMemoryResourceContainer", &hkResourceContainerClass, 0x40, NULL, 0, NULL, 0, &hkMemoryResourceContainer_Members,
                  4, NULL, NULL, 0, 1);
}
}   // namespace ns_init_hkMemoryResourceContainerClass

// @f4 0x142b00fa0  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:108
extern const char* hkMemoryResourceContainerTypeInfo;
extern const char* hkMemoryResourceContainerTypeInfo_m_scopedName;
extern void* hkMemoryResourceContainerTypeInfo_m_finishLoadedObjectFunction;
extern void* hkMemoryResourceContainerTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkMemoryResourceContainerTypeInfo_m_vtable;
extern unsigned __int64 hkMemoryResourceContainerTypeInfo_m_size;
void* getVtablehkMemoryResourceContainer();
void finishLoadedObjecthkMemoryResourceContainer(void* apObject);
void cleanupLoadedObjecthkMemoryResourceContainer(void* apObject);

void init_hkMemoryResourceContainerTypeInfo()
{
	void* pType = getVtablehkMemoryResourceContainer();
	hkMemoryResourceContainerTypeInfo = "hkMemoryResourceContainer";
	hkMemoryResourceContainerTypeInfo_m_scopedName = "!hkMemoryResourceContainer";
	hkMemoryResourceContainerTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkMemoryResourceContainer;
	hkMemoryResourceContainerTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkMemoryResourceContainer;
	hkMemoryResourceContainerTypeInfo_m_vtable = pType;
	hkMemoryResourceContainerTypeInfo_m_size = 0x40;
}

// @f4 0x142b01000  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:188
namespace ns_init_hkMemoryResourceHandleClass {
extern unsigned char hkMemoryResourceHandle_Members[];
extern unsigned char hkMemoryResourceHandleClass[];
extern unsigned char hkResourceHandleClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMemoryResourceHandleClass()
{
    hkClass_ctor(hkMemoryResourceHandleClass, "hkMemoryResourceHandle", hkResourceHandleClass, 48, 0, 0, 0, 0, hkMemoryResourceHandle_Members, 3, 0, 0, 0, 3);
}
}   // namespace ns_init_hkMemoryResourceHandleClass

// @f4 0x142b01070  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:133
namespace ns_init_hkMemoryResourceHandleExternalLinkClass {
// Registers a Havok memory-resource handle descriptor with the global link table.
extern char hkMemoryResourceHandleExternalLinkClass[];
extern char hkMemoryResourceHandle_ExternalLinkClass_Members[];

extern void* hkClass_ctor(void* dest, const char* name, void* flags, uint32_t tag,
                           void* slot0, uint32_t field14, void* field18, uint32_t field20,
                           void* record, uint32_t kind, void* field38, void* field40,
                           uint32_t field48, uint32_t field4c);

void init_hkMemoryResourceHandleExternalLinkClass()
{
    hkClass_ctor(&hkMemoryResourceHandleExternalLinkClass, "hkMemoryResourceHandleExternalLink", nullptr, 16,
                  nullptr, 0, nullptr, 0, &hkMemoryResourceHandle_ExternalLinkClass_Members, 2, nullptr, nullptr, 0, 1);
}
}   // namespace ns_init_hkMemoryResourceHandleExternalLinkClass

// @f4 0x142b010e0  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:230
namespace ns_init_hkMemoryResourceHandleTypeInfo {
extern const char* hkMemoryResourceHandleTypeInfo;
extern const char* hkMemoryResourceHandleTypeInfo_m_scopedName;
extern void* hkMemoryResourceHandleTypeInfo_m_finishLoadedObjectFunction;
extern void* hkMemoryResourceHandleTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkMemoryResourceHandleTypeInfo_m_vtable;
extern unsigned __int64 hkMemoryResourceHandleTypeInfo_m_size;
void* getVtablehkMemoryResourceHandle();
void finishLoadedObjecthkMemoryResourceHandle(void* apObject);
void cleanupLoadedObjecthkMemoryResourceHandle(void* apObject);

void init_hkMemoryResourceHandleTypeInfo()
{
	void* pType = getVtablehkMemoryResourceHandle();
	hkMemoryResourceHandleTypeInfo = "hkMemoryResourceHandle";
	hkMemoryResourceHandleTypeInfo_m_scopedName = "!hkMemoryResourceHandle";
	hkMemoryResourceHandleTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkMemoryResourceHandle;
	hkMemoryResourceHandleTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkMemoryResourceHandle;
	hkMemoryResourceHandleTypeInfo_m_vtable = pType;
	hkMemoryResourceHandleTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkMemoryResourceHandleTypeInfo

// @f4 0x142b01140  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:265
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkResourceBaseClass;
extern const hkClass hkReferencedObjectClass_2;
extern hkClassEnum const hkResourceBaseEnums[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkResourceBase"); named like the bound hkClassInit_ siblings
void hkClassInit_hkResourceBase()
{
    hkClass_ctor(&hkResourceBaseClass, "hkResourceBase", &hkReferencedObjectClass_2, 0x10, 0, 0, hkResourceBaseEnums, 1, 0, 0, 0, 0, 0, 0);
}

// @f4 0x142b011a0  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:291
namespace ns_init_hkResourceContainerClass {
extern unsigned char hkResourceBaseClass[];
extern unsigned char hkResourceContainerClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkResourceContainerClass()
{
    hkClass_ctor(hkResourceContainerClass, "hkResourceContainer", hkResourceBaseClass, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkResourceContainerClass

// @f4 0x142b01200  Havok/common/serialize/classes/reflections/hkResourceHandleReflection.cpp:317
namespace ns_init_hkResourceHandleClass {
extern unsigned char hkResourceBaseClass[];
extern unsigned char hkResourceHandleClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkResourceHandleClass()
{
    hkClass_ctor(hkResourceHandleClass, "hkResourceHandle", hkResourceBaseClass, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkResourceHandleClass
