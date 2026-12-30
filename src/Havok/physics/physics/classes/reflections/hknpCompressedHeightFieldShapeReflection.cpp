// Functions of Havok/physics/physics/classes/reflections/hknpCompressedHeightFieldShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stddef.h>

// @f4 0x141e05020  Havok/physics/physics/classes/reflections/hknpCompressedHeightFieldShapeReflection.cpp:71
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpCompressedHeightFieldShape_ctor(void* apThis);

void finishLoadedObjecthknpCompressedHeightFieldShape(void* apThis)
{
	if (apThis)
		hknpCompressedHeightFieldShape_ctor(apThis);
}

// @f4 0x141e05040  Havok/physics/physics/classes/reflections/hknpCompressedHeightFieldShapeReflection.cpp:77
namespace ns_cleanupLoadedObjecthknpCompressedHeightFieldShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpCompressedHeightFieldShape;

struct hknpCompressedHeightFieldShape
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpCompressedHeightFieldShape(hknpCompressedHeightFieldShape* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpCompressedHeightFieldShape

// @f4 0x141e05050  Havok/physics/physics/classes/reflections/hknpCompressedHeightFieldShapeReflection.cpp:81
namespace ns_getVtablehknpCompressedHeightFieldShape {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x118];
};

void hknpCompressedHeightFieldShape_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpCompressedHeightFieldShape()
{
    Result u;
    hknpCompressedHeightFieldShape_ctor(&u, 0);
    return u.value;
}
}   // namespace ns_getVtablehknpCompressedHeightFieldShape

// @f4 0x142b10040  Havok/physics/physics/classes/reflections/hknpCompressedHeightFieldShapeReflection.cpp:61
extern unsigned char hknpCompressedHeightFieldShapeClass_Members[];
extern unsigned char hknpHeightFieldShapeClass[];
extern unsigned char hknpCompressedHeightFieldShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpCompressedHeightFieldShapeClass()
{
    hkClass_ctor(hknpCompressedHeightFieldShapeClass, "hknpCompressedHeightFieldShape", hknpHeightFieldShapeClass, 288, 0, 0, 0, 0, hknpCompressedHeightFieldShapeClass_Members, 5, 0, 0, 0, 0);
}

// @f4 0x142b100b0  Havok/physics/physics/classes/reflections/hknpCompressedHeightFieldShapeReflection.cpp:103
extern const void* hknpCompressedHeightFieldShapeTypeInfo;
extern const void* hknpCompressedHeightFieldShapeTypeInfo_m_scopedName;
extern void (*hknpCompressedHeightFieldShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpCompressedHeightFieldShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpCompressedHeightFieldShapeTypeInfo_m_vtable;
extern unsigned __int64 hknpCompressedHeightFieldShapeTypeInfo_m_size;
extern char str_hknpCompressedHeightFieldShape[];
extern char str_hknpCompressedHeightFieldShape_2[];
void* getVtablehknpCompressedHeightFieldShape();
void finishLoadedObjecthknpCompressedHeightFieldShape();
void cleanupLoadedObjecthknpCompressedHeightFieldShape();

void init_hknpCompressedHeightFieldShapeTypeInfo()
{
	void* pResult = getVtablehknpCompressedHeightFieldShape();
	hknpCompressedHeightFieldShapeTypeInfo = str_hknpCompressedHeightFieldShape;
	hknpCompressedHeightFieldShapeTypeInfo_m_scopedName = str_hknpCompressedHeightFieldShape_2;
	hknpCompressedHeightFieldShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpCompressedHeightFieldShape;
	hknpCompressedHeightFieldShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpCompressedHeightFieldShape;
	hknpCompressedHeightFieldShapeTypeInfo_m_vtable = pResult;
	hknpCompressedHeightFieldShapeTypeInfo_m_size = 0x120;
}
