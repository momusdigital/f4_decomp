// Functions of shared/regions/TESRegionPoint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <math.h>
#include "types/TESRegionPoint.h"

// @f4 0x140296b30  shared/regions/TESRegionPoint.cpp:199
extern "C" float real_bf800000;

// Computes the Euclidean distance between two 2D points, or returns a default if the second point is null.
// src: reasoned name
float Distance2D(float* p1, float* apOther)
{
    if (apOther == 0)
    {
        return real_bf800000;
    }

    float dx = p1[0] - apOther[0];
    float dy = p1[1] - apOther[1];
    return sqrtf(dx * dx + dy * dy);
}

// @f4 0x140296bb0  shared/regions/TESRegionPoint.cpp:230
struct Point2
{
    float x;
    float y;

    bool TESRegionPoint_Collide(const Point2* other, uint32_t radius) const;
};

// True when other lies strictly inside the given radius of this point, or equals it when the radius is zero.
bool Point2::TESRegionPoint_Collide(const Point2* apOther, uint32_t aiRadius) const
{
    bool inside = false;
    if (apOther)
    {
        if (aiRadius)
        {
            float dx = x - apOther->x;
            float dy = y - apOther->y;
            if (dx * dx + dy * dy < static_cast<float>(aiRadius * aiRadius))
                inside = true;
        }
        else if (x == apOther->x && y == apOther->y)
            inside = true;
    }
    return inside;
}

// @f4 0x140296c50  shared/regions/TESRegionPoint.cpp:284

// Returns whether segment p1-p2 intersects segment p3-p4 (collinear segments count as intersecting).
bool TESRegionPoint_LineSegmentsIntersect(const NiPoint2* apP1, const NiPoint2* apP2, const NiPoint2* apR1, const NiPoint2* apR2)
{
    if (!apP1 || !apP2 || !apR1 || !apR2) {
        return false;
    }

    float low;
    float high;

    float ax = apP2->x - apP1->x;
    float bx = apR1->x - apR2->x;
    if (ax < 0) {
        low = apP2->x;
        high = apP1->x;
    } else {
        high = apP2->x;
        low = apP1->x;
    }
    if (bx > 0) {
        if (high < apR2->x || apR1->x < low) {
            return false;
        }
    } else {
        if (high < apR1->x || apR2->x < low) {
            return false;
        }
    }

    float ay = apP2->y - apP1->y;
    float by = apR1->y - apR2->y;
    if (ay < 0) {
        low = apP2->y;
        high = apP1->y;
    } else {
        high = apP2->y;
        low = apP1->y;
    }
    if (by > 0) {
        if (high < apR2->y || apR1->y < low) {
            return false;
        }
    } else {
        if (high < apR1->y || apR2->y < low) {
            return false;
        }
    }

    float cx = apP1->x - apR1->x;
    float cy = apP1->y - apR1->y;
    float f = ay * bx - ax * by;
    float e = ax * cy - ay * cx;
    float d = by * cx - bx * cy;
    if (f == 0) {
        return true;
    }
    if (f > 0) {
        if (d < 0 || d > f) {
            return false;
        }
        if (e < 0 || e > f) {
            return false;
        }
    } else {
        if (d > 0 || d < f) {
            return false;
        }
        if (e > 0 || e < f) {
            return false;
        }
    }
    return true;
}

// @f4 0x140296e20  shared/regions/TESRegionPoint.cpp:382


// src: PC_PDB_2019 0x140296e20
bool TESRegionPoint::PointLiesOnLine(const TESRegionPoint* apVertex1, const TESRegionPoint* apVertex2, const TESRegionPoint* apTest, float afDelta)
{
    const float fDeltaSq = afDelta * afDelta;
    if (!apVertex1 || !apVertex2 || !apTest || afDelta < 0.0f)
        return false;

    const float fLineX = apVertex1->Point.x - apVertex2->Point.x;
    const float fLineY = apVertex1->Point.y - apVertex2->Point.y;
    const float fLineSq = fLineX * fLineX + fLineY * fLineY;
    const float fDist1X = apTest->Point.x - apVertex1->Point.x;
    const float fDist1Y = apTest->Point.y - apVertex1->Point.y;
    const float fDist1Sq = fDist1X * fDist1X + fDist1Y * fDist1Y;
    const float fDist2X = apTest->Point.x - apVertex2->Point.x;
    const float fDist2Y = apTest->Point.y - apVertex2->Point.y;
    const float fDist2Sq = fDist2X * fDist2X + fDist2Y * fDist2Y;
    if (fDist1Sq + fLineSq == fDist2Sq)
    {
        if (fDist1Sq <= fDeltaSq)
            return true;
    }
    else if (fDist2Sq + fLineSq == fDist1Sq)
    {
        if (fDist2Sq <= fDeltaSq)
            return true;
    }
    else if (fDist1Sq + fLineSq > fDist2Sq)
    {
        const float fAlong = (fDist1Sq + fLineSq - fDist2Sq) / (sqrtf(fLineSq) * 2.0f);
        if (fDist1Sq - fAlong * fAlong <= fDeltaSq)
            return true;
    }
    return false;
}
