// Functions of Havok/common/scenedata/classes/reflections/hkxVertexDescriptionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ab4a00  Havok/common/scenedata/classes/reflections/hkxVertexDescriptionReflection.cpp:154
extern unsigned char hkxVertexDescriptionClass[];

void* hkxVertexDescription_staticClass()
{
    return hkxVertexDescriptionClass;
}

// @f4 0x141ab4a10  Havok/common/scenedata/classes/reflections/hkxVertexDescriptionReflection.cpp:102
extern unsigned char hkxVertexDescriptionElementDeclClass[];

void* hkxVertexDescription_ElementDecl_staticClass()
{
    return hkxVertexDescriptionElementDeclClass;
}

// @f4 0x141ab4a20  Havok/common/scenedata/classes/reflections/hkxVertexDescriptionReflection.cpp:109
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* ptr);

void finishLoadedObjecthkxVertexDescriptionElementDecl(void* object)
{
    if (object != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((uint8_t*)object + 0x10);
}

// @f4 0x141ab4a40  Havok/common/scenedata/classes/reflections/hkxVertexDescriptionReflection.cpp:115
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkxVertexDescriptionElementDecl(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m10);
}

// @f4 0x141ab4a50  Havok/common/scenedata/classes/reflections/hkxVertexDescriptionReflection.cpp:161
void hkxVertexDescription_ctor(void* object);

void finishLoadedObjecthkxVertexDescription(void* object)
{
    if (object != 0)
        hkxVertexDescription_ctor(object);
}

// @f4 0x141ab4a70  Havok/common/scenedata/classes/reflections/hkxVertexDescriptionReflection.cpp:167
void hkxVertexDescription_dtor();

void cleanupLoadedObjecthkxVertexDescription(void)
{
    hkxVertexDescription_dtor();
    return;
}

// @f4 0x141ab4a80  Havok/common/base/types/hkBaseTypes.h:749
// src: PC_PDB_2019 0x141ab4a80  hkEnum<hkxVertexDescription::DataUsage,unsigned short>::hkEnum<hkxVertexDescription::DataUsage,unsigned short>()
struct hkEnum_hkxVertexDescription_DataType_unsigned_short_ctor
{
    hkEnum_hkxVertexDescription_DataType_unsigned_short_ctor();
};

hkEnum_hkxVertexDescription_DataType_unsigned_short_ctor::hkEnum_hkxVertexDescription_DataType_unsigned_short_ctor()
{
}

// @f4 0x141ab4a90  Havok/common/base/types/hkBaseTypes.h:749
// src: PC_PDB_2019 0x141ab4a90  hkEnum<hkxVertexDescription::DataUsage,unsigned short>::hkEnum<hkxVertexDescription::DataUsage,unsigned short>()
struct hkEnum_hkxVertexDescription_DataUsage_unsigned_short_ctor
{
    hkEnum_hkxVertexDescription_DataUsage_unsigned_short_ctor();
};

hkEnum_hkxVertexDescription_DataUsage_unsigned_short_ctor::hkEnum_hkxVertexDescription_DataUsage_unsigned_short_ctor()
{
}

// @f4 0x141ab4aa0  Havok/common/scenedata/mesh/hkxVertexDescription.h:80
namespace ns_hkxVertexDescription_ElementDecl_ctor_hkFinishLoadedObjectFlag {
struct ElementDecl;

struct ElementDecl
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkxVertexDescription_ElementDecl_ctor_hkFinishLoadedObjectFlag(ElementDecl* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m10);
    return apArg1;
}
}   // namespace ns_hkxVertexDescription_ElementDecl_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ab4ae0  Havok/common/scenedata/mesh/hkxVertexDescription.h:23
namespace ns_hkxVertexDescription_operator_delete {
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

void hkxVertexDescription_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkxVertexDescription_operator_delete

// @f4 0x141ab4b20
namespace ns_hkxVertexDescription_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkxVertexDescription_dtor(void* self);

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
    hkxVertexDescription_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkxVertexDescription_scalar_deleting_dtor

// @f4 0x142aea580  Havok/common/scenedata/classes/reflections/hkxVertexDescriptionReflection.cpp:151
extern unsigned char hkxVertexDescriptionClass_Members[];
extern unsigned char hkxVertexDescriptionEnums[];
extern unsigned char hkxVertexDescriptionClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxVertexDescriptionClass()
{
    hkClass_ctor(hkxVertexDescriptionClass, "hkxVertexDescription", 0, 16, 0, 0, hkxVertexDescriptionEnums, 2, hkxVertexDescriptionClass_Members, 1, 0, 0, 0, 1);
}

// @f4 0x142aea5f0  Havok/common/scenedata/classes/reflections/hkxVertexDescriptionReflection.cpp:99
extern unsigned char hkxVertexDescription_ElementDeclClass_Members[];
extern unsigned char hkxVertexDescriptionElementDeclClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxVertexDescriptionElementDeclClass()
{
    hkClass_ctor(hkxVertexDescriptionElementDeclClass, "hkxVertexDescriptionElementDecl", 0, 24, 0, 0, 0, 0, hkxVertexDescription_ElementDeclClass_Members, 6, 0, 0, 0, 4);
}

// @f4 0x142aea660  Havok/common/scenedata/classes/reflections/hkxVertexDescriptionReflection.cpp:79
extern uint64_t hkxVertexDescriptionDataTypeEnum;
extern uint64_t hkxVertexDescription_ElementDeclClass_Members_1_m_enum;
extern uint64_t hkxVertexDescriptionDataUsageEnum;
extern uint64_t hkxVertexDescription_ElementDeclClass_Members_2_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkxVertexDescription_ElementDeclClass_Members() {
    hkxVertexDescription_ElementDeclClass_Members_1_m_enum = hkxVertexDescriptionDataTypeEnum;
    hkxVertexDescription_ElementDeclClass_Members_2_m_enum = hkxVertexDescriptionDataUsageEnum;
}
