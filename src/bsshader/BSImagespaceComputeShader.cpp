// Functions of bsshader/BSImagespaceComputeShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x1428d9170  bsshader/BSImagespaceComputeShader.cpp:7
namespace ns_BSImagespaceComputeShader_ctor {
struct BSImagespaceComputeShader
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x100];
	void** pVtable118;
	char pad120[0x98];
	unsigned char bIsComputeShader;
};
extern void* BSImagespaceComputeShader_vftable_NiRefObject[];
void BSImagespaceShader_ctor(BSImagespaceComputeShader* apThis);
extern void* BSImagespaceComputeShader_vftable_BSReloadShaderI[];
extern void* BSImagespaceComputeShader_vftable[];

BSImagespaceComputeShader* BSImagespaceComputeShader_ctor(BSImagespaceComputeShader* apThis)
{
	BSImagespaceShader_ctor(apThis);
	apThis->pVtable = BSImagespaceComputeShader_vftable_NiRefObject;
	apThis->bIsComputeShader = 1;
	apThis->pVtable10 = BSImagespaceComputeShader_vftable_BSReloadShaderI;
	apThis->pVtable118 = BSImagespaceComputeShader_vftable;
	return apThis;
}
}   // namespace ns_BSImagespaceComputeShader_ctor

// @f4 0x1428d91c0  bsshader/BSImagespaceComputeShader.cpp:13
namespace ns_BSImagespaceComputeShader_dtor {
struct BSImagespaceComputeShader
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x100];
	void** pVtable118;
};
extern void* BSImagespaceComputeShader_vftable_NiRefObject[];
extern void* BSImagespaceComputeShader_vftable_BSReloadShaderI[];
extern void* BSImagespaceComputeShader_vftable[];
void BSImagespaceShader_dtor(BSImagespaceComputeShader* apThis);

void BSImagespaceComputeShader_dtor(BSImagespaceComputeShader* apThis)
{
	apThis->pVtable = BSImagespaceComputeShader_vftable_NiRefObject;
	apThis->pVtable10 = BSImagespaceComputeShader_vftable_BSReloadShaderI;
	apThis->pVtable118 = BSImagespaceComputeShader_vftable;
	BSImagespaceShader_dtor(apThis);
}
}   // namespace ns_BSImagespaceComputeShader_dtor

// @f4 0x1428d9200
namespace ns_BSImagespaceComputeShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSImagespaceComputeShader (src: RTTI)
struct BSImagespaceComputeShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
    char unknown18[0x100];
    const void* const* vtableImageSpaceEffect;
};

// src: RTTI vtable ??_7BSImagespaceComputeShader@@6B@
extern const void* const BSImagespaceComputeShader_vftable_NiRefObject[];
// src: RTTI vtable ??_7BSImagespaceComputeShader@@6BBSReloadShaderI@@@
extern const void* const BSImagespaceComputeShader_vftable_BSReloadShaderI[];
// src: RTTI vtable ??_7BSImagespaceComputeShader@@6BImageSpaceEffect@@@
extern const void* const BSImagespaceComputeShader_vftable[];
void BSImagespaceShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSImagespaceComputeShader vtable)
BSImagespaceComputeShader* BSImagespaceComputeShader_ScalarDeletingDestructor(BSImagespaceComputeShader* object, uint32_t flags)
{
    object->vtable = BSImagespaceComputeShader_vftable_NiRefObject;
    object->vtableBSReloadShaderI = BSImagespaceComputeShader_vftable_BSReloadShaderI;
    object->vtableImageSpaceEffect = BSImagespaceComputeShader_vftable;
    BSImagespaceShader_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSImagespaceComputeShader_scalar_deleting_dtor
