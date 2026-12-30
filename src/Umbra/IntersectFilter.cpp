// Functions of Umbra/IntersectFilter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x142911b00
// Umbra float vector and axis-aligned box.
struct UmbraVec3
{
    float x, y, z;
};

struct UmbraAABB
{
    UmbraVec3 mn, mx;
};

// A shape to test: data points at a box (type 0), four points (type 1) or one point (type 2).
struct UmbraShape
{
    const float* data;
    int type;
};

static inline bool PointInBox(const UmbraAABB& box, const UmbraVec3& p)
{
    return box.mn.x <= p.x && p.x <= box.mx.x && box.mn.y <= p.y && p.y <= box.mx.y &&
           box.mn.z <= p.z && p.z <= box.mx.z;
}

static inline int BoxInBoxI(const UmbraAABB& box, const UmbraAABB& inner)
{
    if (box.mn.x <= inner.mn.x && inner.mx.x <= box.mx.x && box.mn.y <= inner.mn.y &&
        inner.mx.y <= box.mx.y && box.mn.z <= inner.mn.z && inner.mx.z <= box.mx.z)
        return 1;
    return 0;
}

static inline int PointInBoxI(const UmbraAABB& box, const UmbraVec3& p)
{
    if (box.mn.x <= p.x && p.x <= box.mx.x && box.mn.y <= p.y && p.y <= box.mx.y &&
        box.mn.z <= p.z && p.z <= box.mx.z)
        return 1;
    return 0;
}

static inline bool QuadInBox(const UmbraAABB& box, const UmbraVec3* points)
{
    for (int i = 0; i < 4; i++)
        if (!PointInBox(box, points[i]))
            return false;
    return true;
}

// src: reasoned name (Umbra visibility library): is the shape entirely inside the box.
unsigned char UmbraShapeInsideAABB(const UmbraShape* shape, const UmbraAABB* box)
{
    switch (shape->type)
    {
    case 0:
        return BoxInBoxI(*box, *(const UmbraAABB*)shape->data);
    case 1:
        return QuadInBox(*box, (const UmbraVec3*)shape->data);
    case 2:
        return PointInBoxI(*box, *(const UmbraVec3*)shape->data);
    }
    return true;
}
