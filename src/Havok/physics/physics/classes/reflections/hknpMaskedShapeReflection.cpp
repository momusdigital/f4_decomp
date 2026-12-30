// Functions of Havok/physics/physics/classes/reflections/hknpMaskedShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "shared/hkTypeInfo.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e06590  Havok/physics/physics/classes/reflections/hknpMaskedShapeReflection.cpp:71
namespace ns_finishLoadedObjecthknpMaskedShapeMaskWrapper {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpMaskedShape_MaskWrapper_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpMaskedShapeMaskWrapper(void* p)
{
	if (p)
		hknpMaskedShape_MaskWrapper_ctor_hkFinishLoadedObjectFlag(p);
}
}   // namespace ns_finishLoadedObjecthknpMaskedShapeMaskWrapper

// @f4 0x141e065b0  Havok/physics/physics/classes/reflections/hknpMaskedShapeReflection.cpp:77
namespace ns_cleanupLoadedObjecthknpMaskedShapeMaskWrapper {
// Same code as 0x14174c600 (matched). Original name unknown.

struct MaskWrapper;

struct MaskWrapper
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpMaskedShapeMaskWrapper(MaskWrapper* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpMaskedShapeMaskWrapper

// @f4 0x141e065c0  Havok/physics/physics/classes/reflections/hknpMaskedShapeReflection.cpp:81
namespace ns_getVtablehknpMaskedShapeMaskWrapper {
// src: PC_PDB_2019 0x141e065c0
// getVtablehknpMaskedShapeMaskWrapper
// Returns the vtable pointer a freshly constructed masked shape wrapper carries in
// its first word.


class hknpMaskedShape
{
public:
    class MaskWrapper
    {
    public:
        void* m_vtable;              // 0x00, set by the constructor
        unsigned char m_data[0x8];   // 0x08
    };
};

void hknpMaskedShape_MaskWrapper_ctor_hkFinishLoadedObjectFlag(hknpMaskedShape::MaskWrapper* wrapper, hkFinishLoadedObjectFlag flag);

void* getVtablehknpMaskedShapeMaskWrapper()
{
    hknpMaskedShape::MaskWrapper u;
    hknpMaskedShape_MaskWrapper_ctor_hkFinishLoadedObjectFlag(&u, hkFinishLoadedObjectFlag());
    return u.m_vtable;
}
}   // namespace ns_getVtablehknpMaskedShapeMaskWrapper

// @f4 0x141e065e0  Havok/physics/physics/classes/reflections/hknpMaskedShapeReflection.cpp:149
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpMaskedShape_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpMaskedShape(void* apThis)
{
	if (apThis)
		hknpMaskedShape_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141e06600  Havok/physics/physics/classes/reflections/hknpMaskedShapeReflection.cpp:155
namespace ns_cleanupLoadedObjecthknpMaskedShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpMaskedShape;

struct hknpMaskedShape
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpMaskedShape(hknpMaskedShape* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpMaskedShape

// @f4 0x141e06610  Havok/physics/physics/classes/reflections/hknpMaskedShapeReflection.cpp:159
namespace ns_getVtablehknpMaskedShape {
// src: REASONED 0x141e06610
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hknpMaskedShape
{
public:
	hknpMaskedShape(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x68];
};

void* getVtablehknpMaskedShape()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hknpMaskedShape u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtablehknpMaskedShape

// @f4 0x142b11230  Havok/physics/physics/classes/reflections/hknpMaskedShapeReflection.cpp:139
namespace ns_init_hknpMaskedShapeClass {
extern unsigned char hknpMaskedShape_Attributes[];
extern unsigned char hknpMaskedShape_Members[];
extern unsigned char hknpDecoratorShapeClass[];
extern unsigned char hknpMaskedShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, void*, int, int);

void init_hknpMaskedShapeClass()
{
    hkClass_ctor(hknpMaskedShapeClass, "hknpMaskedShape", hknpDecoratorShapeClass, 112, 0, 0, 0, 0, hknpMaskedShape_Members, 4, 0, hknpMaskedShape_Attributes, 0, 0);
}
}   // namespace ns_init_hknpMaskedShapeClass

// @f4 0x142b112a0  Havok/physics/physics/classes/reflections/hknpMaskedShapeReflection.cpp:61
extern unsigned char hknpMaskedShape_MaskWrapperClass_Members[];
extern unsigned char hknpMaskedShapeMaskWrapperClass[];
extern unsigned char hknpShapeKeyMaskClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpMaskedShapeMaskWrapperClass()
{
    hkClass_ctor(hknpMaskedShapeMaskWrapperClass, "hknpMaskedShapeMaskWrapper", hknpShapeKeyMaskClass, 16, 0, 0, 0, 0, hknpMaskedShape_MaskWrapperClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b11310  Havok/physics/physics/classes/reflections/hknpMaskedShapeReflection.cpp:103
namespace ns_init_hknpMaskedShapeMaskWrapperTypeInfo {
extern const void* hknpMaskedShapeMaskWrapperTypeInfo;
extern const void* hknpMaskedShapeMaskWrapperTypeInfo_m_scopedName;
extern void (*hknpMaskedShapeMaskWrapperTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpMaskedShapeMaskWrapperTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpMaskedShapeMaskWrapperTypeInfo_m_vtable;
extern unsigned __int64 hknpMaskedShapeMaskWrapperTypeInfo_m_size;
extern char str_hknpMaskedShapeMaskWrapper[];
extern char str_hknpMaskedShape_MaskWrapper[];
void* getVtablehknpMaskedShapeMaskWrapper();
void finishLoadedObjecthknpMaskedShapeMaskWrapper();
void cleanupLoadedObjecthknpMaskedShapeMaskWrapper();

void init_hknpMaskedShapeMaskWrapperTypeInfo()
{
	void* pResult = getVtablehknpMaskedShapeMaskWrapper();
	hknpMaskedShapeMaskWrapperTypeInfo = str_hknpMaskedShapeMaskWrapper;
	hknpMaskedShapeMaskWrapperTypeInfo_m_scopedName = str_hknpMaskedShape_MaskWrapper;
	hknpMaskedShapeMaskWrapperTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpMaskedShapeMaskWrapper;
	hknpMaskedShapeMaskWrapperTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpMaskedShapeMaskWrapper;
	hknpMaskedShapeMaskWrapperTypeInfo_m_vtable = pResult;
	hknpMaskedShapeMaskWrapperTypeInfo_m_size = 0x10;
}
}   // namespace ns_init_hknpMaskedShapeMaskWrapperTypeInfo

// @f4 0x142b11370  Havok/physics/physics/classes/reflections/hknpMaskedShapeReflection.cpp:181
extern hkTypeInfo hknpMaskedShapeTypeInfo;
const void* getVtablehknpMaskedShape();
void finishLoadedObjecthknpMaskedShape(void* object, int finishing);
void cleanupLoadedObjecthknpMaskedShape(void* object);

// src: string ("hknpMaskedShape" type info registration)
void InitTypeInfo_hknpMaskedShape()
{
    const void* vtable = getVtablehknpMaskedShape();
    hknpMaskedShapeTypeInfo.typeName = "hknpMaskedShape";
    hknpMaskedShapeTypeInfo.scopedName = "!hknpMaskedShape";
    hknpMaskedShapeTypeInfo.finishLoadedObject = finishLoadedObjecthknpMaskedShape;
    hknpMaskedShapeTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthknpMaskedShape;
    hknpMaskedShapeTypeInfo.vtable = vtable;
    hknpMaskedShapeTypeInfo.size = 0x70;
}
