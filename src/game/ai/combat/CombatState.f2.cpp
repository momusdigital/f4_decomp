// Functions of game/ai/combat/CombatState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/BGSWorldLocation.h"

// @f4 0x14108e0e0  game/ai/combat/CombatState.cpp:386
struct Cell;

struct TimedPoint
{
    BGSWorldLocation position;
    float time;
};

struct PointHistory
{
    TimedPoint* points;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    void RemoveUnordered(uint32_t index);
};

struct CombatState
{
    PointHistory& History()
    {
        const size_t historyOffset = 0x98;
        return *reinterpret_cast<PointHistory*>(reinterpret_cast<char*>(this) + historyOffset);
    }
    bool IsLocationUnreachable(const BGSWorldLocation& position, float radius);
};

extern float AITimer_fTimer;
float BGSWorldLocation_GetDistanceSquared(const BGSWorldLocation* left, const BGSWorldLocation* right);
void BSTArrayBase_MoveItems(uint32_t* count, TimedPoint* points, uint32_t destination,
                   uint32_t source, uint32_t moveCount, uint32_t elementSize);

inline void PointHistory::RemoveUnordered(uint32_t index)
{
    const uint32_t following = count - index - 1;
    const uint32_t moveCount = following < 1 ? following : 1;
    BSTArrayBase_MoveItems(&count, points, index, count - moveCount, moveCount, sizeof(TimedPoint));
    --count;
}

bool CombatState::IsLocationUnreachable(const BGSWorldLocation& arWorldLocation, float afRadius)
{
    if (afRadius == -1.0f)
        afRadius = 16384.0f;
    else
        afRadius *= afRadius;

    for (uint32_t index = 0; index < History().count; ++index)
    {
        TimedPoint& point = History().points[index];
        if (AITimer_fTimer - point.time > 10.0f)
        {
            History().RemoveUnordered(index);
            --index;
        }
        else if (!(BGSWorldLocation_GetDistanceSquared(&point.position, &arWorldLocation) >= afRadius))
            return true;
    }
    return false;
}
