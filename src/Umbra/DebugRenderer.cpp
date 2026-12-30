// Functions of Umbra/DebugRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1428aa2c0
struct LinePoint {
    float x, y, z;
    LinePoint(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct LineStyle;
struct LineRenderer {
    virtual ~LineRenderer();
    virtual void drawLine(const LinePoint& start, const LinePoint& end, const LineStyle& style);
};

void Umbra_DebugRenderer_addAABBLines(LineRenderer* renderer, const LinePoint& low, const LinePoint& high, const LineStyle& style) {
    {
        const LinePoint start(low.x, low.y, low.z);
        const LinePoint end(high.x, low.y, low.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(low.x, high.y, low.z);
        const LinePoint end(high.x, high.y, low.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(low.x, low.y, high.z);
        const LinePoint end(high.x, low.y, high.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(low.x, high.y, high.z);
        const LinePoint end(high.x, high.y, high.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(low.x, low.y, low.z);
        const LinePoint end(low.x, high.y, low.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(low.x, low.y, high.z);
        const LinePoint end(low.x, high.y, high.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(high.x, low.y, low.z);
        const LinePoint end(high.x, high.y, low.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(high.x, low.y, high.z);
        const LinePoint end(high.x, high.y, high.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(low.x, low.y, low.z);
        const LinePoint end(low.x, low.y, high.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(low.x, high.y, low.z);
        const LinePoint end(low.x, high.y, high.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(high.x, low.y, low.z);
        const LinePoint end(high.x, low.y, high.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(high.x, high.y, low.z);
        const LinePoint end(high.x, high.y, high.z);
        renderer->drawLine(start, end, style);
    }
}
