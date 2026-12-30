// Functions of Scaleform/render/Render_ShapeDataFloatMP in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <new>
#include "shared/Matrix3x4.h"

// @f4 0x1423ffac0
namespace ns_Scaleform_Render_ShapeDataFloatMP_dtor {
struct ShapeDataFloatMP;

struct ShapeDataFloatMP
{
	char pad00[0x88];
	unsigned __int64 pData;
};

void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_Render_ShapeMeshProvider_dtor(ShapeDataFloatMP*);

void Scaleform_Render_ShapeDataFloatMP_dtor(ShapeDataFloatMP* apThis)
{
	unsigned __int64 u882 = apThis->pData;
	if (u882)
	{
	Scaleform_RefCountImpl_Release(u882);
	}
	Scaleform_Render_ShapeMeshProvider_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatMP_dtor

// @f4 0x1423ffaf0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeDataFloat_operator_assign {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_ShapeDataFloat_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_ShapeDataFloat_operator_assign(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeDataFloat_operator_assign

// @f4 0x1423ffb40
struct Target;

extern "C" {
void Scaleform_RefCountImpl_Release(void* obj);
void Scaleform_Render_ShapeMeshProvider_dtor(Target* obj);
struct DispatchTable;
struct GlobalObject;
extern GlobalObject* Scaleform_Memory_pGlobalHeap;
}

// The object whose lifetime this routine manages.
struct Target {
    char reserved[0x88];
    void* child;
};

// First word of the singleton is a dispatch table; slot 12 releases a target.
struct DispatchTable {
    void* reserved[12];
    void (*release)(void* self, Target* target);
};

struct GlobalObject {
    DispatchTable* table;
};

Target* Scaleform_Render_ShapeDataFloatMP_scalar_deleting_dtor(Target* self, int flags) {
    void* child = self->child;
    if (child)
        Scaleform_RefCountImpl_Release(child);
    Scaleform_Render_ShapeMeshProvider_dtor(self);
    if (flags & 1) {
        GlobalObject* manager = Scaleform_Memory_pGlobalHeap;
        manager->table->release(manager, self);
    }
    return self;
}

// @f4 0x1423ffb90  Scaleform/render/Render_ShapeDataFloatMP.cpp:28
namespace ns_Scaleform_Render_ShapeDataFloatMP_CountLayers {
struct ShapeDataFloatMP;

struct ShapeDataFloatMP
{
	char pad00[0x88];
	unsigned __int64 pData;
    void CountLayers();
};

void Scaleform_Render_ShapeDataFloatTempl_EndShape_Array(unsigned __int64);
void Scaleform_Render_ShapeMeshProvider_AttachShape(ShapeDataFloatMP*, unsigned __int64, unsigned int);

void ShapeDataFloatMP::CountLayers()
{
	Scaleform_Render_ShapeDataFloatTempl_EndShape_Array(pData);
	Scaleform_Render_ShapeMeshProvider_AttachShape(this, pData, 0);
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatMP_CountLayers

// @f4 0x142b365f0  Scaleform/kernel/sf_array.h:100
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
