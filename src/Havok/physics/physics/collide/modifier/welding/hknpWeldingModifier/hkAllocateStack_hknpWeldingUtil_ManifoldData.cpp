#include "f4_common.h"
#include "hkPlanarPrelude.h"

struct hknpManifold;
namespace hknpWeldingUtil
{
    struct ManifoldData
    {
        hkVector4f m_triangleNormal;
        hkVector4f m_normal;
        hkVector4f m_gskPosition;
        union { float value; } m_distance;
        unsigned char m_dimB;
        hkBool m_isTriangleOrQuad;
        hknpManifold* m_manifold;
        unsigned short m_weldedBy;
    };
}

extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: PC_PDB_2019 0x141781f30
template <>
hknpWeldingUtil::ManifoldData* hkAllocateStack<hknpWeldingUtil::ManifoldData>(int n, const char* what)
{
    typedef hknpWeldingUtil::ManifoldData ManifoldData;
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int bytes = (n * static_cast<int>(sizeof(ManifoldData)) + 127) & ~127;
    return static_cast<ManifoldData*>(router->stack().fastBlockAlloc(bytes));
}
