// Functions of bsshader/BSFadeNodeCuller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "types/NiCamera.h"

// @f4 0x1428844e0  bsshader/BSFadeNodeCuller.cpp:33
struct BSFadeNodeCuller {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_pkVisibleSet;
    void* m_pkCamera;
};

void BSFadeNodeCuller_Process(BSFadeNodeCuller* self, void* apCamera) {
    self->m_pkCamera = apCamera;
}

// @f4 0x142b4e210  bsshader/BSFadeNodeCuller.cpp:26
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSFadeNodeCuller_ms_RTTI;
extern TypeInfo NiCullingProcess_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFadeNodeCuller type by name.  src: STRING "BSFadeNodeCuller"
void init_BSFadeNodeCuller_ms_RTTI()
{
    NiRTTI_ctor(&BSFadeNodeCuller_ms_RTTI, "BSFadeNodeCuller", &NiCullingProcess_ms_RTTI);
}
