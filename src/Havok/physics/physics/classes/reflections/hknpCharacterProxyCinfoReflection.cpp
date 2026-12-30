// Functions of Havok/physics/physics/classes/reflections/hknpCharacterProxyCinfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x1419c8170  Havok/physics/physics/classes/reflections/hknpCharacterProxyCinfoReflection.cpp:349
namespace ns_finishLoadedObjecthknpCharacterProxyCinfo {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hknpCharacterProxyCinfo_vftable;

void finishLoadedObjecthknpCharacterProxyCinfo(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpCharacterProxyCinfo_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpCharacterProxyCinfo

// @f4 0x1419c8190  Havok/physics/physics/classes/reflections/hknpCharacterProxyCinfoReflection.cpp:355
namespace ns_cleanupLoadedObjecthknpCharacterProxyCinfo {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpCharacterProxyCinfo;

struct hknpCharacterProxyCinfo
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpCharacterProxyCinfo(hknpCharacterProxyCinfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpCharacterProxyCinfo

// @f4 0x1419c81a0  Havok/physics/physics/classes/reflections/hknpCharacterProxyCinfoReflection.cpp:359
extern unsigned char hknpCharacterProxyCinfo_vftable[];

void* getVtablehknpCharacterProxyCinfo()
{
    return hknpCharacterProxyCinfo_vftable;
}

// @f4 0x1419c81b0  Havok/common/base/reflection/attributes/hkattributes.h:62
// src: PC_PDB_2019 0x1419c81b0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkRangeInt32Attribute
{
public:
    hkRangeInt32Attribute(int, int, int, int);

    int m_absmin;   // 00
    int m_absmax;   // 04
    int m_softmin;   // 08
    int m_softmax;   // 0C
};

hkRangeInt32Attribute::hkRangeInt32Attribute(int absmin, int absmax, int softmin, int softmax)
    : m_absmin((int)absmin), m_absmax((int)absmax), m_softmin((int)softmin), m_softmax((int)softmax)
{
}

// @f4 0x1419c81d0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxyCinfo.h:196
namespace ns_hknpCharacterProxyCinfo_ctor_hkFinishLoadedObjectFlag {
struct hknpCharacterProxyCinfo;

struct hknpCharacterProxyCinfo
{
    void* m0; // +0x0
};

extern unsigned char hknpCharacterProxyCinfo_vftable[];

hknpCharacterProxyCinfo* hknpCharacterProxyCinfo_ctor_hkFinishLoadedObjectFlag(hknpCharacterProxyCinfo* apArg1)
{
    apArg1->m0 = hknpCharacterProxyCinfo_vftable;
    return apArg1;
}
}   // namespace ns_hknpCharacterProxyCinfo_ctor_hkFinishLoadedObjectFlag

// @f4 0x1419c81e0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxyCinfo.h:26
// src: PC_PDB_2019 0x1419c81e0  static void* hknpCharacterProxyCinfo::operator new(unsigned __int64, void* p)
void* hknpCharacterProxyCinfo_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x142ae5da0  Havok/physics/physics/classes/reflections/hknpCharacterProxyCinfoReflection.cpp:339
extern unsigned char hknpCharacterProxyCinfoClass_Members[];
extern unsigned char hknpCharacterProxyCinfo_Default[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpCharacterProxyCinfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hknpCharacterProxyCinfoClass()
{
    hkClass_ctor(hknpCharacterProxyCinfoClass, "hknpCharacterProxyCinfo", hkReferencedObjectClass_2, 176, 0, 0, 0, 0, hknpCharacterProxyCinfoClass_Members, 22, hknpCharacterProxyCinfo_Default, 0, 0, 1);
}

// @f4 0x142ae5e10  Havok/physics/physics/classes/reflections/hknpCharacterProxyCinfoReflection.cpp:381
namespace ns_init_hknpCharacterProxyCinfoTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehknpCharacterProxyCinfo();
extern unsigned char finishLoadedObjecthknpCharacterProxyCinfo[];
extern unsigned char cleanupLoadedObjecthknpCharacterProxyCinfo[];

extern const char* hknpCharacterProxyCinfoTypeInfo;
extern const char* hknpCharacterProxyCinfoTypeInfo_m_scopedName;
extern void* hknpCharacterProxyCinfoTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpCharacterProxyCinfoTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpCharacterProxyCinfoTypeInfo_m_vtable;
extern uint64_t hknpCharacterProxyCinfoTypeInfo_m_size;

void init_hknpCharacterProxyCinfoTypeInfo()
{
    void* parent = getVtablehknpCharacterProxyCinfo();
    hknpCharacterProxyCinfoTypeInfo_m_size = 0xb0;
    hknpCharacterProxyCinfoTypeInfo = "hknpCharacterProxyCinfo";
    hknpCharacterProxyCinfoTypeInfo_m_scopedName = "!hknpCharacterProxyCinfo";
    hknpCharacterProxyCinfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpCharacterProxyCinfo;
    hknpCharacterProxyCinfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpCharacterProxyCinfo;
    hknpCharacterProxyCinfoTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hknpCharacterProxyCinfoTypeInfo
