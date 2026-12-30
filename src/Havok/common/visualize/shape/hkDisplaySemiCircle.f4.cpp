// Functions of Havok/common/visualize/shape/hkDisplaySemiCircle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aaa230  Havok/common/visualize/shape/hkDisplaySemiCircle.cpp:93
class hkDisplayGeometry
{
public:
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a);
    virtual void getSolidGeometry(hkArrayBase<hkVector4f>& tris, hkMemoryAllocator& a);
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a, int a2);
    virtual void getSolidGeometry(hkArrayBase<hkVector4f>& tris, hkMemoryAllocator& a, int a2);
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a, int a2, int a3);
    virtual ~hkDisplayGeometry();
    virtual void transform(const void* transform);

    uint8_t m_pad[0x70 - 8];
};

class hkDisplaySemiCircle : public hkDisplayGeometry
{
public:
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a);
    virtual void getSolidGeometry(hkArrayBase<hkVector4f>& tris, hkMemoryAllocator& a);
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a, int a2);
    virtual void getSolidGeometry(hkArrayBase<hkVector4f>& tris, hkMemoryAllocator& a, int a2);
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a, int a2, int a3);
    virtual ~hkDisplaySemiCircle();

protected:
    void generatePoints(hkArray<hkVector4f>& points);

    hkVector4f m_normal;
    hkVector4f m_perp;
    hkVector4f m_center;
    hkFloat32 m_thetaMin;
    hkFloat32 m_thetaMax;
    hkFloat32 m_radius;
    int m_numSegments;
};

// src: PC_PDB_2019 0x141aaa230
void hkDisplaySemiCircle::getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a)
{
    hkArray<hkVector4f> points;
    generatePoints(points);

    lines._setSize(a, m_numSegments * 2);

    int di = 0;
    int si = 0;
    for (int i = 0; i < m_numSegments; ++i) {
        lines[di] = points[si];
        ++di;
        lines[di] = points[si + 1];
        ++di;
        ++si;
    }

    points.clearAndDeallocate();
}
