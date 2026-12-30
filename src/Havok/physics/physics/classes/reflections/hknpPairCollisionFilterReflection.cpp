// Functions of Havok/physics/physics/classes/reflections/hknpPairCollisionFilterReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e06dd0  Havok/physics/physics/classes/reflections/hknpPairCollisionFilterReflection.cpp:71
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpPairCollisionFilterMapPairFilterKeyOverrideType() {
}

// @f4 0x141e06de0  Havok/physics/physics/classes/reflections/hknpPairCollisionFilterReflection.cpp:121
void hknpPairCollisionFilter_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthknpPairCollisionFilter(void* object)
{
    if (object != 0)
        hknpPairCollisionFilter_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141e06e00  Havok/physics/physics/classes/reflections/hknpPairCollisionFilterReflection.cpp:127
namespace ns_cleanupLoadedObjecthknpPairCollisionFilter {
struct hknpPairCollisionFilter;

struct hknpPairCollisionFilter
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpPairCollisionFilter(hknpPairCollisionFilter* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpPairCollisionFilter

// @f4 0x141e06e10  Havok/physics/physics/classes/reflections/hknpPairCollisionFilterReflection.cpp:131
namespace ns_getVtablehknpPairCollisionFilter {
// src: PC_PDB_2019 0x141e06e10


// The pair collision filter. Only its constructor call and its vtable pointer are used here.
class hknpPairCollisionFilter
{
public:
    hknpPairCollisionFilter(hkFinishLoadedObjectFlag flag);

    void* m_vtable;
    uint8_t m_body[0x20];
};

// src: PC_PDB_2019 0x141e06e10
const void* getVtablehknpPairCollisionFilter()
{
    hknpPairCollisionFilter u((hkFinishLoadedObjectFlag()));
    return u.m_vtable;
}
}   // namespace ns_getVtablehknpPairCollisionFilter

// @f4 0x142b11640  Havok/physics/physics/classes/reflections/hknpPairCollisionFilterReflection.cpp:111
extern unsigned char hknpPairCollisionFilterClass_Members[];
extern unsigned char hknpCollisionFilterClass[];
extern unsigned char hknpPairCollisionFilterClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpPairCollisionFilterClass()
{
    hkClass_ctor(hknpPairCollisionFilterClass, "hknpPairCollisionFilter", hknpCollisionFilterClass, 48, 0, 0, 0, 0, hknpPairCollisionFilterClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b116b0  Havok/physics/physics/classes/reflections/hknpPairCollisionFilterReflection.cpp:61
extern uint8_t hknpPairCollisionFilterMapPairFilterKeyOverrideTypeClass[];   // descriptor of the registered type
extern uint8_t hknpPairCollisionFilter_MapPairFilterKeyOverrideTypeClass_Members[];   // its member layout table

// Fills a type descriptor from the parts of its definition.  src: reasoned name
void hkClass_ctor(void* descriptor, const char* name, void* base, uint32_t typeSize, void* reserved,
                   uint32_t field14, void* field18, uint32_t field20, void* layout, uint32_t field30,
                   void* field38, void* field40, uint32_t field48, uint32_t field4C);

// Registers the pair-filter key override type with the descriptor table.
// src: STRING "hknpPairCollisionFilterMapPairFilterKeyOverrideType"
void initPairFilterKeyOverrideType()
{
    hkClass_ctor(hknpPairCollisionFilterMapPairFilterKeyOverrideTypeClass, "hknpPairCollisionFilterMapPairFilterKeyOverrideType", 0, 0x10, 0, 0, 0, 0,
                  hknpPairCollisionFilter_MapPairFilterKeyOverrideTypeClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b11710  Havok/physics/physics/classes/reflections/hknpPairCollisionFilterReflection.cpp:153
extern const char* hknpPairCollisionFilterTypeInfo;
extern const char* hknpPairCollisionFilterTypeInfo_m_scopedName;
extern void* hknpPairCollisionFilterTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpPairCollisionFilterTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpPairCollisionFilterTypeInfo_m_vtable;
extern unsigned __int64 hknpPairCollisionFilterTypeInfo_m_size;
void* getVtablehknpPairCollisionFilter();
void finishLoadedObjecthknpPairCollisionFilter(void* apObject);
void cleanupLoadedObjecthknpPairCollisionFilter(void* apObject);

void init_hknpPairCollisionFilterTypeInfo()
{
	void* pType = getVtablehknpPairCollisionFilter();
	hknpPairCollisionFilterTypeInfo = "hknpPairCollisionFilter";
	hknpPairCollisionFilterTypeInfo_m_scopedName = "!hknpPairCollisionFilter";
	hknpPairCollisionFilterTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpPairCollisionFilter;
	hknpPairCollisionFilterTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpPairCollisionFilter;
	hknpPairCollisionFilterTypeInfo_m_vtable = pType;
	hknpPairCollisionFilterTypeInfo_m_size = 0x30;
}
