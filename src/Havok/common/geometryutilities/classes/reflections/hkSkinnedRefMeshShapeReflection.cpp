// Functions of Havok/common/geometryutilities/classes/reflections/hkSkinnedRefMeshShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0ef0  Havok/common/geometryutilities/classes/reflections/hkSkinnedRefMeshShapeReflection.cpp:74
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkSkinnedRefMeshShape_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkSkinnedRefMeshShape(void* apThis)
{
	if (apThis)
		hkSkinnedRefMeshShape_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df0f10  Havok/common/geometryutilities/classes/reflections/hkSkinnedRefMeshShapeReflection.cpp:80
namespace ns_cleanupLoadedObjecthkSkinnedRefMeshShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkSkinnedRefMeshShape;

struct hkSkinnedRefMeshShape
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkSkinnedRefMeshShape(hkSkinnedRefMeshShape* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkSkinnedRefMeshShape

// @f4 0x141df0f20  Havok/common/geometryutilities/classes/reflections/hkSkinnedRefMeshShapeReflection.cpp:84
namespace ns_getVtablehkSkinnedRefMeshShape {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void hkSkinnedRefMeshShape_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehkSkinnedRefMeshShape()
{
    Result u;
    hkSkinnedRefMeshShape_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtablehkSkinnedRefMeshShape

// @f4 0x142b068f0  Havok/common/geometryutilities/classes/reflections/hkSkinnedRefMeshShapeReflection.cpp:64
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkSkinnedRefMeshShape_Members[];
extern unsigned char hkMeshShapeClass[];
extern unsigned char hkSkinnedRefMeshShapeClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkSkinnedRefMeshShapeClass()
{
    hkClass_ctor(hkSkinnedRefMeshShapeClass, "hkSkinnedRefMeshShape", hkMeshShapeClass, 64,
                  0, 0, 0, 0, hkSkinnedRefMeshShape_Members, 4, 0, 0, 0, 1);
}

// @f4 0x142b06960  Havok/common/geometryutilities/classes/reflections/hkSkinnedRefMeshShapeReflection.cpp:106
extern const char* hkSkinnedRefMeshShapeTypeInfo;
extern const char* hkSkinnedRefMeshShapeTypeInfo_m_scopedName;
extern void* hkSkinnedRefMeshShapeTypeInfo_m_finishLoadedObjectFunction;
extern void* hkSkinnedRefMeshShapeTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkSkinnedRefMeshShapeTypeInfo_m_vtable;
extern unsigned __int64 hkSkinnedRefMeshShapeTypeInfo_m_size;
void* getVtablehkSkinnedRefMeshShape();
void finishLoadedObjecthkSkinnedRefMeshShape(void* apObject);
void cleanupLoadedObjecthkSkinnedRefMeshShape(void* apObject);

void init_hkSkinnedRefMeshShapeTypeInfo()
{
	void* pType = getVtablehkSkinnedRefMeshShape();
	hkSkinnedRefMeshShapeTypeInfo = "hkSkinnedRefMeshShape";
	hkSkinnedRefMeshShapeTypeInfo_m_scopedName = "!hkSkinnedRefMeshShape";
	hkSkinnedRefMeshShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkSkinnedRefMeshShape;
	hkSkinnedRefMeshShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkSkinnedRefMeshShape;
	hkSkinnedRefMeshShapeTypeInfo_m_vtable = pType;
	hkSkinnedRefMeshShapeTypeInfo_m_size = 0x40;
}
