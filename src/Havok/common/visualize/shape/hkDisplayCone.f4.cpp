// Functions of Havok/common/visualize/shape/hkDisplayCone in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa9b10  Havok/common/visualize/shape/hkDisplayCone.cpp:104
class hkDisplayCone {
public:
    char pad_00[0x70];
    hkVector4f m_position;
    char pad_80[0x10];
    int m_numSegments;

protected:
    void generateConeVertices(hkArray<hkVector4f, hkContainerHeapAllocator>& verts);

public:
    void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a);
};

void hkDisplayCone::getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a) {
    hkArray<hkVector4f, hkContainerHeapAllocator> conePoints;
    conePoints.reserve(256);
    generateConeVertices(conePoints);

    lines._setSize(a, m_numSegments * 4);
    for (int i = 0; i < m_numSegments; ++i) {
        lines[i * 4 + 0] = m_position;
        lines[i * 4 + 1] = conePoints[i];
        lines[i * 4 + 2] = conePoints[i];
        lines[i * 4 + 3] = conePoints[(i + 1) % m_numSegments];
    }
}
