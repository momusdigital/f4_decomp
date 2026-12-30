// Functions of Havok/cloth/cloth/classes/reflections/hclCollidableReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141dfa2d0  Havok/cloth/cloth/classes/reflections/hclCollidableReflection.cpp:77
namespace ns_finishLoadedObjecthclCollidable {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hclCollidable_vftable[];

void finishLoadedObjecthclCollidable(uint64_t p)
{
    if (!(p == 0)) {
        *reinterpret_cast<uint64_t*>((p + 16) - 0x10) = reinterpret_cast<uintptr_t>(hclCollidable_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((p + 16));
    }
}
}   // namespace ns_finishLoadedObjecthclCollidable

// @f4 0x141dfa300  Havok/cloth/cloth/classes/reflections/hclCollidableReflection.cpp:83
namespace ns_cleanupLoadedObjecthclCollidable {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclCollidable;

struct hclCollidable
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclCollidable(hclCollidable* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclCollidable

// @f4 0x141dfa310  Havok/cloth/cloth/classes/reflections/hclCollidableReflection.cpp:87
namespace ns_getVtablehclCollidable {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object, int flags);

class hclCollidable
{
public:
    virtual void unknown000() {}
    uint8_t unknown008[8];
    uint8_t unknown010[0x80];

    hclCollidable()
    {
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(unknown010, 0);
    }
};

uint64_t getVtablehclCollidable()
{
    hclCollidable u;
    return *(uint64_t*)&u;
}
}   // namespace ns_getVtablehclCollidable

// @f4 0x141dfa340  Havok/cloth/cloth/collide/hclCollidable.h:103
extern void* hclCollidable_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

void** hclCollidable_ctor_hkFinishLoadedObjectFlag(void** apThis)
{
	*apThis = hclCollidable_vftable;
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(apThis + 2);
	return apThis;
}

// @f4 0x142b0bf60  Havok/cloth/cloth/classes/reflections/hclCollidableReflection.cpp:67
extern unsigned char hclCollidableClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hclCollidableClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclCollidableClass()
{
    hkClass_ctor(hclCollidableClass, "hclCollidable", hkReferencedObjectClass_2, 144, 0, 0, 0, 0, hclCollidableClass_Members, 8, 0, 0, 0, 3);
}

// @f4 0x142b0bfd0  Havok/cloth/cloth/classes/reflections/hclCollidableReflection.cpp:109
extern const void* hclCollidableTypeInfo;
extern const void* hclCollidableTypeInfo_m_scopedName;
extern void (*hclCollidableTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclCollidableTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclCollidableTypeInfo_m_vtable;
extern unsigned __int64 hclCollidableTypeInfo_m_size;
extern char str_hclCollidable[];
extern char str_hclCollidable_2[];
void* getVtablehclCollidable();
void finishLoadedObjecthclCollidable();
void cleanupLoadedObjecthclCollidable();

void init_hclCollidableTypeInfo()
{
	void* pResult = getVtablehclCollidable();
	hclCollidableTypeInfo = str_hclCollidable;
	hclCollidableTypeInfo_m_scopedName = str_hclCollidable_2;
	hclCollidableTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclCollidable;
	hclCollidableTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclCollidable;
	hclCollidableTypeInfo_m_vtable = pResult;
	hclCollidableTypeInfo_m_size = 0x90;
}
