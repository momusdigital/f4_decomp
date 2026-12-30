// Functions of Havok/animation/animation/classes/reflections/hkaSkeletonMapperReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418ba8a0  Havok/animation/animation/classes/reflections/hkaSkeletonMapperReflection.cpp:83
namespace ns_finishLoadedObjecthkaSkeletonMapper {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkaSkeletonMapperData_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hkaSkeletonMapper_vftable[];

void finishLoadedObjecthkaSkeletonMapper(uint64_t p)
{
    if (!(p == 0)) {
        *reinterpret_cast<uint64_t*>((p + 16) - 0x10) = reinterpret_cast<uintptr_t>(hkaSkeletonMapper_vftable);
        hkaSkeletonMapperData_ctor_hkFinishLoadedObjectFlag((p + 16));
    }
}
}   // namespace ns_finishLoadedObjecthkaSkeletonMapper

// @f4 0x1418ba8d0  Havok/animation/animation/classes/reflections/hkaSkeletonMapperReflection.cpp:89
namespace ns_cleanupLoadedObjecthkaSkeletonMapper {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkaSkeletonMapper;

struct hkaSkeletonMapper
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaSkeletonMapper(hkaSkeletonMapper* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaSkeletonMapper

// @f4 0x1418ba8e0  Havok/animation/animation/classes/reflections/hkaSkeletonMapperReflection.cpp:93
namespace ns_getVtablehkaSkeletonMapper {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkaSkeletonMapper
{
    void* m_vtable;
    __int64 m_pad;
    unsigned __int64 m_base[21];
};

extern "C" char hkaSkeletonMapper_vftable;
extern "C" void hkaSkeletonMapperData_ctor_hkFinishLoadedObjectFlag(void*, hkFinishLoadedObjectFlag);

// src: PC_PDB_2019 0x1418ba8e0
void* getVtablehkaSkeletonMapper()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkaSkeletonMapper u;
    u.m_vtable = &hkaSkeletonMapper_vftable;
    hkaSkeletonMapperData_ctor_hkFinishLoadedObjectFlag(u.m_base, flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkaSkeletonMapper

// @f4 0x142ae2410  Havok/animation/animation/classes/reflections/hkaSkeletonMapperReflection.cpp:73
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass hkaSkeletonMapperClass;
extern const HkClass hkReferencedObjectClass_2;
extern const HkClassEnum hkaSkeletonMapperEnums;
extern const HkClassMember hkaSkeletonMapperClass_Members;

HkClass* hkClass_ctor(HkClass* descriptor, const char* name, const HkClass* parent,
                      int32_t objectSize, const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hkaSkeletonMapperClass()
{
    hkClass_ctor(&hkaSkeletonMapperClass, "hkaSkeletonMapper", &hkReferencedObjectClass_2, 0xc0,
                  0, 0, &hkaSkeletonMapperEnums, 1, &hkaSkeletonMapperClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142ae2480  Havok/animation/animation/classes/reflections/hkaSkeletonMapperReflection.cpp:115
namespace ns_init_hkaSkeletonMapperTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkaSkeletonMapper();

extern unsigned char finishLoadedObjecthkaSkeletonMapper[];
extern unsigned char cleanupLoadedObjecthkaSkeletonMapper[];
extern const char* hkaSkeletonMapperTypeInfo;
extern const char* hkaSkeletonMapperTypeInfo_m_scopedName;
extern void* hkaSkeletonMapperTypeInfo_m_finishLoadedObjectFunction;
extern void* hkaSkeletonMapperTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkaSkeletonMapperTypeInfo_m_vtable;
extern uint64_t hkaSkeletonMapperTypeInfo_m_size;

void init_hkaSkeletonMapperTypeInfo()
{
    void* parent = getVtablehkaSkeletonMapper();
    hkaSkeletonMapperTypeInfo_m_size = 0xc0;
    hkaSkeletonMapperTypeInfo = "hkaSkeletonMapper";
    hkaSkeletonMapperTypeInfo_m_scopedName = "!hkaSkeletonMapper";
    hkaSkeletonMapperTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaSkeletonMapper;
    hkaSkeletonMapperTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaSkeletonMapper;
    hkaSkeletonMapperTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkaSkeletonMapperTypeInfo
