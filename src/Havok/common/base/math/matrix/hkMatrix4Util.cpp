// Functions of Havok/common/base/math/matrix/hkMatrix4Util in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <windows.h>
#include <new>

// @f4 0x1419ed410  Havok/common/base/math/matrix/hkMatrix4Util.cpp:126
namespace ns_hkMatrix4UtilAlgo_invert_hkMatrix4f {





namespace __hkMatrix4UtilAlgo {

hkResult setInverse(const hkMatrix4f& in, hkMatrix4f& out, const hkSimdFloat32& epsilon);

// src: PC_PDB_2019 0x1419ed410
hkResult invert(hkMatrix4f& m, const hkSimdFloat32& epsilon)
{
    hkMatrix4f out;
    hkResult result = setInverse(m, out, epsilon);
    if (result.m_enum == HK_SUCCESS) {
        m = out;
    }
    return result;
}

} // namespace __hkMatrix4UtilAlgo
}   // namespace ns_hkMatrix4UtilAlgo_invert_hkMatrix4f

// @f4 0x1419ed470  Havok/common/base/math/matrix/hkMatrix4Util.cpp:137
namespace ns_hkMatrix4UtilAlgo_invert_hkMatrix4d {





namespace __hkMatrix4UtilAlgo
{
hkResult setInverse(const hkMatrix4d& m, hkMatrix4d& out, const hkSimdDouble64& epsilon);

// src: PC_PDB_2019 0x1419ed470
hkResult invert(hkMatrix4d& m, const hkSimdDouble64& epsilon)
{
    hkMatrix4d out;
    hkResult res = setInverse(m, out, epsilon);
    if (res.m_enum == HK_SUCCESS)
        m = out;
    return res;
}
}
}   // namespace ns_hkMatrix4UtilAlgo_invert_hkMatrix4d
