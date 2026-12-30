// Functions of game/ai/combat/CombatPathingPolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x1411ec8d0  game/ai/combat/CombatPathingPolicy.cpp:100
struct PathPoint
{
    float x, y, z;
    PathPoint()
    {
    }
    PathPoint(float x, float y, float z) : x(x), y(y), z(z)
    {
    }
    PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z)
    {
    }
    PathPoint operator+(const PathPoint &p) const
    {
        return PathPoint(x + p.x, y + p.y, z + p.z);
    }
    PathPoint operator-(const PathPoint &p) const
    {
        return PathPoint(x - p.x, y - p.y, z - p.z);
    }
    PathPoint operator*(float s) const
    {
        return PathPoint(x * s, y * s, z * s);
    }
    float dot(const PathPoint &p) const
    {
        return x * p.x + y * p.y + z * p.z;
    }
};
struct PathInterval
{
    float start, end;
};
struct PathTriangle
{
    const struct NavMeshInfo *navigation;
    unsigned short triangle;
};
struct PathNodeLocation
{
    PathTriangle surface;
    PathPoint position;
    unsigned char traversalData[11];
    signed char traversalFlags;
    bool hasTraversalFlag() const
    {
        return ((static_cast<unsigned>(traversalFlags) >> 2) & 1) != 0;
    }
};
struct AvoidanceArea
{
    PathPoint center, referencePoint;
    float radius, weight;
    unsigned type;
};
struct AvoidanceAreas : BSTArrayHeapAllocator, BSTArrayBase
{
    const AvoidanceArea &operator[](unsigned index) const
    {
        return static_cast<const AvoidanceArea *>(data)[index];
    }
};
struct CombatPathingState
{
    unsigned char unknown[0x98];
    const AvoidanceAreas *avoidanceAreas;
};
struct CombatPathSettings
{
    unsigned char unknown[0x144];
    unsigned flags;
};
struct CombatSearchRequest
{
    unsigned char unknown[0x170];
    const CombatPathSettings *settings;
};
struct CombatCostPolicy
{
    const CombatSearchRequest *request;
    const CombatPathingState *state;
    bool reverse;
    const AvoidanceAreas *areas() const
    {
        return state->avoidanceAreas;
    }
    bool blocksSpecialAreas() const
    {
        return ((request->settings->flags >> 18) & 1) != 0;
    }
};
struct PathSegment
{
    PathPoint origin, delta;
    float lengthSquared;
    PathSegment(const PathPoint &a, const PathPoint &b)
        : origin(a), delta(b - a), lengthSquared(delta.dot(delta))
    {
    }
    PathPoint at(float t) const
    {
        return origin + delta * t;
    }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct PathSphere
{
    unsigned short flags;
    unsigned char group, mode;
    PathPoint center;
    float radius;
    PathSphere(const PathPoint &p, float r) : flags(0), group(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), mode(0), center(p), radius(r)
    {
    }
};
extern bool CombatMathUtilities_CheckIntersection_LineSegment_Sphere(const PathSegment &, const PathSphere &);
extern bool CombatMathUtilities_CalculateIntersection_Line_Sphere(const PathSegment &, const PathSphere &, float &, float &);
extern const float real_7f7fffff; // Maximum path cost for an impassable segment.
extern float fCombatPathingPreferredAreaExitCost_uValue_str, fCombatPathingPreferredAreaCostMult_uValue_str;

float CombatPathingSearchPolicyStandard_CalculateCost(const CombatCostPolicy &policy, const PathNodeLocation &arStartLocation, const PathNodeLocation &arEndLocation,
                    const PathTriangle &, float afDistance)
{
    float cost = afDistance;
    const AvoidanceAreas *areas = policy.areas();
    if (areas)
    {
        PathSegment movementSegment(arStartLocation.position, arEndLocation.position);
        for (unsigned i = 0; i < areas->size; ++i)
        {
            const AvoidanceArea &area = (*areas)[i];
            PathSphere avoidNodeSphere(area.center, area.radius);
            if (area.radius <= 0.0f || !CombatMathUtilities_CheckIntersection_LineSegment_Sphere(movementSegment, avoidNodeSphere))
                continue;
            PathInterval fintersectionMults;
            CombatMathUtilities_CalculateIntersection_Line_Sphere(movementSegment, avoidNodeSphere, fintersectionMults.start, fintersectionMults.end);
            const PathPoint direction(movementSegment.delta);
            float weight = area.weight;
            bool blocked = false;
            if (weight < real_7f7fffff && area.type == 2)
            {
                if (policy.blocksSpecialAreas())
                    blocked = true;
                else
                    weight = 1.0f;
            }
            else if (weight == real_7f7fffff)
                blocked = true;
            if (blocked)
            {
                const PathPoint offset = arStartLocation.position - avoidNodeSphere.center;
                if (policy.reverse && fintersectionMults.end >= 1.0f)
                {
                    if ((direction.x * offset.x + direction.y * offset.y) < 0.0f)
                    {
                        blocked = false;
                        weight = 1.0f;
                    }
                }
                else if (!policy.reverse && fintersectionMults.start <= 0.0f)
                {
                    if ((direction.x * offset.x + direction.y * offset.y) > 0.0f)
                    {
                        blocked = false;
                        weight = 1.0f;
                    }
                }
                if (blocked)
                {
                    cost = real_7f7fffff;
                    break;
                }
            }

            // Compute the extra length of the spherical arc over the part inside the segment.
            const PathPoint first = movementSegment.at(fintersectionMults.start) - avoidNodeSphere.center;
            const PathPoint last = movementSegment.at(fintersectionMults.end) - avoidNodeSphere.center;
            float angle = first.dot(last) / (avoidNodeSphere.radius * avoidNodeSphere.radius);
            angle = angle > -1.0f ? (angle < 1.0f ? acosf(angle) : 0.0f) : 3.14159265358979323846f;
            const float arc = avoidNodeSphere.radius * angle;
            const float clipped =
                (fintersectionMults.end < 1.0f ? fintersectionMults.end : 1.0f) - (fintersectionMults.start > 0.0f ? fintersectionMults.start : 0.0f);
            const float detour = clipped / (fintersectionMults.end - fintersectionMults.start) * arc - clipped * afDistance;
            cost += (detour > 0.0f ? detour : 0.0f) * weight;
        }
    }
    if (cost < real_7f7fffff)
    {
        if (arStartLocation.hasTraversalFlag() && !arEndLocation.hasTraversalFlag())
            cost += fCombatPathingPreferredAreaExitCost_uValue_str;
        else if (arEndLocation.hasTraversalFlag())
            cost *= fCombatPathingPreferredAreaCostMult_uValue_str;
    }
    return cost;
}
