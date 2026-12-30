// Functions of Umbra/KDTree/Node in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1428e2570
namespace box_geometry {
struct Point {
    float x;
    float y;
    float z;

    Point(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct Extent {
    float x;
    float y;
    float z;
    float w;
};

struct Bounds {
    Extent low;
    Extent high;
};
}

// src: emits both endpoints of all twelve bounds edges, grouped by axis.
void WriteBoxEdgeVertices(const box_geometry::Bounds* bounds, box_geometry::Point* vertices) {
    using box_geometry::Point;
    const box_geometry::Extent& lo = bounds->low;
    const box_geometry::Extent& hi = bounds->high;

    // Edges parallel to X.
    vertices[0] = Point(lo.x, lo.y, lo.z);
    vertices[1] = Point(hi.x, lo.y, lo.z);
    vertices[2] = Point(lo.x, hi.y, lo.z);
    vertices[3] = Point(hi.x, hi.y, lo.z);
    vertices[4] = Point(lo.x, lo.y, hi.z);
    vertices[5] = Point(hi.x, lo.y, hi.z);
    vertices[6] = Point(lo.x, hi.y, hi.z);
    vertices[7] = Point(hi.x, hi.y, hi.z);

    // Edges parallel to Y.
    vertices[8] = Point(lo.x, lo.y, lo.z);
    vertices[9] = Point(lo.x, hi.y, lo.z);
    vertices[10] = Point(lo.x, lo.y, hi.z);
    vertices[11] = Point(lo.x, hi.y, hi.z);
    vertices[12] = Point(hi.x, lo.y, lo.z);
    vertices[13] = Point(hi.x, hi.y, lo.z);
    vertices[14] = Point(hi.x, lo.y, hi.z);
    vertices[15] = Point(hi.x, hi.y, hi.z);

    // Edges parallel to Z.
    vertices[16] = Point(lo.x, lo.y, lo.z);
    vertices[17] = Point(lo.x, lo.y, hi.z);
    vertices[18] = Point(lo.x, hi.y, lo.z);
    vertices[19] = Point(lo.x, hi.y, hi.z);
    vertices[20] = Point(hi.x, lo.y, lo.z);
    vertices[21] = Point(hi.x, lo.y, hi.z);
    vertices[22] = Point(hi.x, hi.y, lo.z);
    vertices[23] = Point(hi.x, hi.y, hi.z);
}
