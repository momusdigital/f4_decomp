// Functions of Umbra/ParamObjectCopy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <immintrin.h>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x1428ac480
namespace Umbra {

class ImpCameraTransform
{
public:
    ImpCameraTransform& operator=(const ImpCameraTransform& other);
};

// The 4-byte aligned address of the implementation inside its storage.
inline ImpCameraTransform* GetImplementation(const void* storage)
{
    return !storage ? NULL : reinterpret_cast<ImpCameraTransform*>((reinterpret_cast<uintptr_t>(storage) + 3) & ~static_cast<uintptr_t>(3));
}

// Copies the camera transform kept in one storage block to another.
void Umbra_ParamObjectCopy_Umbra_CameraTransform_1_copy(void* destination, const void* source)
{
    ImpCameraTransform* target = GetImplementation(destination);
    const ImpCameraTransform* origin = GetImplementation(source);
    *target = *origin;
}

}
