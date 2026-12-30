// Functions of Havok/common/geometryutilities/classes/reflections/hkMeshVertexBufferReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <math.h>
#include <string.h>

// @f4 0x141ac1b10  Havok/common/geometryutilities/classes/reflections/hkMeshVertexBufferReflection.cpp:203
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkVertexFormatElement() {
}

// @f4 0x141ac1b20  Havok/common/geometryutilities/classes/reflections/hkMeshVertexBufferReflection.cpp:250
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkVertexFormat() {
}

// @f4 0x141ac1b30  Havok/common/geometryutilities/classes/reflections/hkMeshVertexBufferReflection.cpp:256
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkVertexFormat() {
}

// @f4 0x141ac1b40  Havok/common/base/types/hkBaseTypes.h:749
// src: PC_PDB_2019 0x141ac1b40  hkFlags<hkVertexFormat::HintFlags,unsigned char>::hkFlags<hkVertexFormat::HintFlags,unsigned char>()
struct hkEnum_hkVertexFormat_ComponentType_unsigned_char_ctor
{
    hkEnum_hkVertexFormat_ComponentType_unsigned_char_ctor();
};

hkEnum_hkVertexFormat_ComponentType_unsigned_char_ctor::hkEnum_hkVertexFormat_ComponentType_unsigned_char_ctor()
{
}

// @f4 0x141ac1b50  Havok/common/base/types/hkBaseTypes.h:749
// src: PC_PDB_2019 0x141ac1b50  hkEnum<hkVertexFormat::ComponentUsage,unsigned char>::hkEnum<hkVertexFormat::ComponentUsage,unsigned char>()
struct hkEnum_hkVertexFormat_ComponentUsage_unsigned_char_ctor
{
    hkEnum_hkVertexFormat_ComponentUsage_unsigned_char_ctor();
};

hkEnum_hkVertexFormat_ComponentUsage_unsigned_char_ctor::hkEnum_hkVertexFormat_ComponentUsage_unsigned_char_ctor()
{
}

// @f4 0x141ac1b60  Havok/common/base/types/hkBaseTypes.h:792
// src: PC_PDB_2019 0x141ac1b60  hkVertexFormat::hkVertexFormat(hkFinishLoadedObjectFlag flag)
struct hkFlags_hkVertexFormat_HintFlags_unsigned_char_ctor
{
    hkFlags_hkVertexFormat_HintFlags_unsigned_char_ctor();
};

hkFlags_hkVertexFormat_HintFlags_unsigned_char_ctor::hkFlags_hkVertexFormat_HintFlags_unsigned_char_ctor()
{
}

// @f4 0x141ac1b70
// src: PC_PDB_2019 0x141ac1b70  hkVertexFormat::Element::Element()
struct hkVertexFormat_Element_ctor
{
    hkVertexFormat_Element_ctor();
};

hkVertexFormat_Element_ctor::hkVertexFormat_Element_ctor()
{
}

// @f4 0x141ac1b80  Havok/common/geometryutilities/mesh/hkMeshVertexBuffer.h:49
// src: PC_PDB_2019 0x141ac1b80
struct hkVertexFormat_ctor_hkFinishLoadedObjectFlag
{
    hkVertexFormat_ctor_hkFinishLoadedObjectFlag();
};

hkVertexFormat_ctor_hkFinishLoadedObjectFlag::hkVertexFormat_ctor_hkFinishLoadedObjectFlag()
{
}

// @f4 0x141ac1b90  Havok/common/geometryutilities/mesh/hkMeshVertexBuffer.h:150
// Empty stub: returns immediately without touching any state.
void hkVertexFormat_dtor() {
}

// @f4 0x141ac1ba0  Havok/common/geometryutilities/mesh/hkMeshVertexBuffer.h:47
// src: PC_PDB_2019 0x141ac1ba0  static void* hkVertexFormat::operator new(unsigned __int64, void* p)
void* hkVertexFormat_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x141ac1bb0  Havok/common/geometryutilities/mesh/hkMeshVertexBuffer.h:47
namespace ns_hkVertexFormat_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct TaskContext
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* task, uint32_t size);
    void* unk08Data;
    void* field10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* taskQueue;
};

void hkVertexFormat_operator_delete(void* p)
{
    if (p)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        TaskContext* context = *(TaskContext**)((uint8_t*)tls + 0x58);
        context->blockFree(p, 0x104);
    }
}
}   // namespace ns_hkVertexFormat_operator_delete

// @f4 0x141ac1bf0
namespace ns_hkVertexFormat_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

int64_t hkVertexFormat_scalar_deleting_dtor(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x104));
  }
  return argument1;
}
}   // namespace ns_hkVertexFormat_scalar_deleting_dtor

// @f4 0x142aeb120  Havok/common/geometryutilities/classes/reflections/hkMeshVertexBufferReflection.cpp:88
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkMeshVertexBufferClass;
extern const hkClass hkReferencedObjectClass_2;
extern hkClassEnum const hkMeshVertexBufferEnums[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkMeshVertexBuffer"); named like the bound hkClassInit_ siblings
void hkClassInit_hkMeshVertexBuffer()
{
    hkClass_ctor(&hkMeshVertexBufferClass, "hkMeshVertexBuffer", &hkReferencedObjectClass_2, 0x10, 0, 0,
                  hkMeshVertexBufferEnums, 2, 0, 0, 0, 0, 0, 0);
}

// @f4 0x142aeb180  Havok/common/geometryutilities/classes/reflections/hkMeshVertexBufferReflection.cpp:240
extern unsigned char hkVertexFormatEnums[];
extern unsigned char hkVertexFormatClass_Members[];
extern unsigned char hkVertexFormatClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkVertexFormatClass()
{
    hkClass_ctor(hkVertexFormatClass, "hkVertexFormat", 0, 260, 0, 0, hkVertexFormatEnums, 4, hkVertexFormatClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142aeb1f0  Havok/common/geometryutilities/classes/reflections/hkMeshVertexBufferReflection.cpp:193
extern unsigned char hkVertexFormat_ElementClass_Members[];
extern unsigned char hkVertexFormatElementClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkVertexFormatElementClass()
{
    hkClass_ctor(hkVertexFormatElementClass, "hkVertexFormatElement", 0, 8, 0, 0, 0, 0, hkVertexFormat_ElementClass_Members, 6, 0, 0, 0, 0);
}

// @f4 0x142aeb250  Havok/common/geometryutilities/classes/reflections/hkMeshVertexBufferReflection.cpp:172
extern void* hkVertexFormatComponentTypeEnum;
extern void* hkVertexFormatComponentUsageEnum;
extern void* hkVertexFormatHintFlagsEnum;
extern void* hkVertexFormat_ElementClass_Members_0_m_enum;
extern void* hkVertexFormat_ElementClass_Members_2_m_enum;
extern void* hkVertexFormat_ElementClass_Members_4_m_enum;

void init_hkVertexFormat_ElementClass_Members()
{
    hkVertexFormat_ElementClass_Members_0_m_enum = hkVertexFormatComponentTypeEnum;
    hkVertexFormat_ElementClass_Members_2_m_enum = hkVertexFormatComponentUsageEnum;
    hkVertexFormat_ElementClass_Members_4_m_enum = hkVertexFormatHintFlagsEnum;
}
