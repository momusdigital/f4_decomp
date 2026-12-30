// Functions of bspathfinding/MovementPlannerArbiter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>

// @f4 0x14253b780  bspathfinding/MovementPlannerArbiter.cpp:868
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& v) : x(v.x), y(v.y), z(v.z) {}
    NiPoint3 operator-(const NiPoint3& v) const { return NiPoint3(x-v.x, y-v.y, z-v.z); }
    NiPoint3 operator+(const NiPoint3& v) const { return NiPoint3(x+v.x, y+v.y, z+v.z); }
    float squaredLength() const { return y*y + x*x + z*z; }
    float dot(const NiPoint3& v) const { return x*v.x + y*v.y + z*v.z; }
};
struct MovingObstacle {
    NiPoint3 position;
    float radius;
    NiPoint3 velocity;
    void VelocityObstacle_ObstacleMovingSphere_dtor();
    bool VelocityObstacle_ObstacleMovingSphere_CheckVelocity(const NiPoint3&, const NiPoint3&, float&, float&) const;
};
struct ObstaclePage {
    MovingObstacle obstacles[32];
    ObstaclePage* next;
};
struct ObstacleIterator {
    const MovingObstacle* item;
    const ObstaclePage* page;
    ObstacleIterator(const MovingObstacle* p, const ObstaclePage* b) : item(p), page(b) {}
    void advance() {
        ++item;
        if (item >= page->obstacles + 32) {
            page = page->next;
            if (page) item = page->obstacles;
        }
    }
};
struct ObstacleList {
    void* allocator;
    ObstaclePage* firstPage;
    ObstaclePage** tailLink;
    ObstaclePage* lastPage;
    ObstaclePage* sparePages;
    MovingObstacle* finish;
    MovingObstacle* first;

    ObstacleIterator end() const {
        const MovingObstacle* p = finish;
        if (lastPage && p >= lastPage->obstacles + 32 && lastPage->next) p = lastPage->next->obstacles;
        return ObstacleIterator(p, 0);
    }
    ObstacleIterator begin() const {
        return first == finish ? end() : ObstacleIterator(firstPage ? first : 0, firstPage);
    }
};
extern float fMinMoveSpeedSqrS_MovementPlannerArbiter;
bool MovementPlannerArbiter_CheckVelocityAgainstMovingSpheres(const ObstacleList& obstacles, const NiPoint3& arLocation,
                   const NiPoint3& arVelocity, bool abMovingOnly, float& arfInOutMinTOI) {
    float earliest = FLT_MAX;
    bool clear = true;
    for (ObstacleIterator it = obstacles.begin(), end = obstacles.end(); it.item != end.item; it.advance()) {
        MovingObstacle robstacleMovingSphereIteratorC = *it.item;
        float entry = FLT_MAX, ftoe = FLT_MAX;
        if ((!abMovingOnly || robstacleMovingSphereIteratorC.velocity.squaredLength() >= fMinMoveSpeedSqrS_MovementPlannerArbiter) &&
            !robstacleMovingSphereIteratorC.VelocityObstacle_ObstacleMovingSphere_CheckVelocity(arLocation, arVelocity, entry, ftoe)) {
            if (entry <= 0.0f) {
                if ((robstacleMovingSphereIteratorC.velocity + arVelocity).dot(robstacleMovingSphereIteratorC.position - arLocation) > 0.0f) {
                    clear = false;
                    earliest = 0.0f;
                }
            } else if (entry < earliest) {
                clear = false;
                earliest = entry;
            }
        }
        if (earliest <= 0.0f) {
            robstacleMovingSphereIteratorC.VelocityObstacle_ObstacleMovingSphere_dtor();
            break;
        }
        robstacleMovingSphereIteratorC.VelocityObstacle_ObstacleMovingSphere_dtor();
    }
    if (!clear) arfInOutMinTOI = earliest;
    return clear;
}
