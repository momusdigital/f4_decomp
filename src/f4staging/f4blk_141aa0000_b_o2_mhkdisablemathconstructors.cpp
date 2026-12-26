// src/f4staging/f4blk_141aa0000_b_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aab360
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141aab360 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141aab360, hkDisplayBox::buildGeometry); layout via Geiger-1 hklayout

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkDisplayBox;
class hkDisplayGeometry;
struct hkGeometry;
enum hkDisplayGeometryType {};   // enumerators are not in the PDB facts
// Havok/common/visualize/shape/hkdisplaygeometry.h:19  (size 0x70)
class hkDisplayGeometry : public hkReferencedObject
{
public:
    // virtual list not emitted: slot 4 (+0x20) holds _purecall, not a hkDisplayGeometry member (folded code or pure virtual)
    hkGeometry* m_geometry;   // 0x10
    hkTransformf m_transform;   // 0x20
    hkDisplayGeometryType m_type;   // 0x60
};
// Havok/common/visualize/shape/hkdisplaybox.h:14  (size 0x80)
class hkDisplayBox : public hkDisplayGeometry
{
public:
    // virtual list not emitted: base hkDisplayGeometry: slot 4 (+0x20) holds _purecall, not a hkDisplayGeometry member (folded code or pure virtual)
    virtual void buildGeometry();   // the target
    hkVector4f m_halfExtents;   // 0x70
};
// Havok/common/base/types/geometry/hkgeometry.h:19  (size 0x30)
struct hkGeometry : public hkReferencedObject
{
    struct Triangle;
    // Havok/common/base/types/geometry/hkgeometry.h:35  (size 0x10)
    struct Triangle
    {
        int m_a;   // 0x0
        int m_b;   // 0x4
        int m_c;   // 0x8
        int m_material;   // 0xc
        void set(int a, int b, int c, int material = -1) { m_a = a; m_b = b; m_c = c; m_material = material; }   // src: Havok 2014 SDK hkGeometry.h Triangle::set (as in 1419284e0)
    };
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkGeometry();   // slot 0 (+0x0)
    hkArray<hkVector4f,hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle,hkContainerHeapAllocator> m_triangles;   // 0x20
};


void hkDisplayBox::buildGeometry()
{
    m_geometry = new hkGeometry;
    hkVector4f* v = m_geometry->m_vertices.expandBy(8);

    v[0].set(-m_halfExtents(0), m_halfExtents(1), m_halfExtents(2));
    v[1].set(m_halfExtents(0), m_halfExtents(1), m_halfExtents(2));
    v[2].set(m_halfExtents(0), -m_halfExtents(1), m_halfExtents(2));
    v[3].set(-m_halfExtents(0), -m_halfExtents(1), m_halfExtents(2));
    v[4].set(-m_halfExtents(0), m_halfExtents(1), -m_halfExtents(2));
    v[5].set(m_halfExtents(0), m_halfExtents(1), -m_halfExtents(2));
    v[6].set(m_halfExtents(0), -m_halfExtents(1), -m_halfExtents(2));
    v[7].set(-m_halfExtents(0), -m_halfExtents(1), -m_halfExtents(2));

    m_geometry->m_triangles.expandBy(1)->set(3, 2, 1);
    m_geometry->m_triangles.expandBy(1)->set(3, 1, 0);
    m_geometry->m_triangles.expandBy(1)->set(6, 7, 4);
    m_geometry->m_triangles.expandBy(1)->set(6, 4, 5);
    m_geometry->m_triangles.expandBy(1)->set(4, 7, 3);
    m_geometry->m_triangles.expandBy(1)->set(4, 3, 0);
    m_geometry->m_triangles.expandBy(1)->set(2, 6, 5);
    m_geometry->m_triangles.expandBy(1)->set(2, 5, 1);
    m_geometry->m_triangles.expandBy(1)->set(7, 6, 2);
    m_geometry->m_triangles.expandBy(1)->set(7, 2, 3);
    m_geometry->m_triangles.expandBy(1)->set(1, 5, 4);
    m_geometry->m_triangles.expandBy(1)->set(1, 4, 0);
}
}   // namespace f4m_141aab360
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141aaba40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141aaba40 {
// src: rebuilt from the listing and PDB layouts; declarations per Havok 2014 SDK headers (no body in SDK)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkDisplayBox;
class hkDisplayGeometry;
struct hkGeometry;
enum hkDisplayGeometryType {};   // enumerators are not in the PDB facts
class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkGeometry* m_geometry;   // 0x10
    hkTransformf m_transform;   // 0x20
    hkDisplayGeometryType m_type;   // 0x60
};
class hkDisplayBox : public hkDisplayGeometry
{
public:
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> & lines, hkMemoryAllocator & a);   // the target
    hkVector4f m_halfExtents;   // 0x70
};
struct hkGeometry : public hkReferencedObject
{
    struct Triangle;
    struct Triangle
    {
        int m_a;   // 0x0
        int m_b;   // 0x4
        int m_c;   // 0x8
        int m_material;   // 0xc
    };
    hkArray<hkVector4f,hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle,hkContainerHeapAllocator> m_triangles;   // 0x20
};

void hkDisplayBox::getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a)
{
    lines._setSize(a, 24);

    hkVector4f points[8];

    {
        for (int i = 0; i < 8; i++)
        {
            hkVector4f v = m_halfExtents;
            if (i & 1) v(0) *= -1.0f;
            if (i & 2) v(1) *= -1.0f;
            if (i & 4) v(2) *= -1.0f;
            points[i] = v;
        }
    }

    {
        int k = 0;
        for (int i = 0; i < 8; i++)
        {
            for (int bit = 1; bit < 8; bit <<= 1)
            {
                int j = i ^ bit;

                if (i < j)
                {
                    lines[k++] = points[i];
                    lines[k++] = points[j];
                }
            }
        }
    }
}
}   // namespace f4m_141aaba40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
