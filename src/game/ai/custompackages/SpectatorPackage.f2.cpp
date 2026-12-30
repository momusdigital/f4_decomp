// Functions of game/ai/custompackages/SpectatorPackage in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include <math.h>
#include "NiPoint3.h"
#include "TESForm.h"
#include "types/TESPackage.h"
#include "NiAVObject.h"
#include "types/SpectatorPackage.h"

// @f4 0x140f5a890  game/ai/custompackages/SpectatorPackage.cpp:339
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


class SpectatorThreatInfo {
public:
    int source;
    int target;
    int threatLevel;
    int64_t lastPerceivedTime;
    float radius;
    NiPoint3 lastKnownPosSource;
    NiPoint3 lastKnownPosTarget;
    bool hasSource;
    bool hasTarget;
    NiAVObject* debugGeometry;
};


// src: PC_PDB_2019 0x140f5a890
void SpectatorPackage::ComputeCenterPoint()
{
    unsigned n = ThreatInfoList.size;
    if (n == 0)
        return;

    NiPoint3 high = NiPoint3::ZERO;
    NiPoint3 low = high;
    int count = 0;
    int firstThreat = 0;
    for (int64_t k = 0; k < n; firstThreat++, k++) {
        SpectatorThreatInfo& t = static_cast<SpectatorThreatInfo*>(ThreatInfoList.data)[k];
        if (t.hasSource && t.hasTarget) {
            const NiPoint3& a = t.lastKnownPosSource;
            const NiPoint3& b = t.lastKnownPosTarget;
            high.x = a.x;
            if (high.x <= b.x) high.x = b.x;
            high.y = a.y;
            if (high.y <= b.y) high.y = b.y;
            high.z = a.z;
            if (high.z <= b.z) high.z = b.z;
            low.x = a.x;
            if (low.x >= b.x) low.x = b.x;
            low.y = a.y;
            if (low.y >= b.y) low.y = b.y;
            low.z = a.z;
            if (low.z >= b.z) low.z = b.z;
            count = 2;
            break;
        } else if (t.hasSource) {
            const NiPoint3& a = t.lastKnownPosSource;
            low = high = a;
            count = 1;
            break;
        } else if (t.hasTarget) {
            const NiPoint3& b = t.lastKnownPosTarget;
            low = high = b;
            count = 1;
            break;
        }
    }

    for (int64_t j = firstThreat + 1; j < n; j++) {
        SpectatorThreatInfo& t = static_cast<SpectatorThreatInfo*>(ThreatInfoList.data)[j];
        if (t.hasSource) {
            if (high.x <= t.radius + t.lastKnownPosSource.x) high.x = t.radius + t.lastKnownPosSource.x;
            if (high.y <= t.radius + t.lastKnownPosSource.y) high.y = t.radius + t.lastKnownPosSource.y;
            if (high.z <= t.radius + t.lastKnownPosSource.z) high.z = t.radius + t.lastKnownPosSource.z;
            if (low.x >= t.lastKnownPosSource.x - t.radius) low.x = t.lastKnownPosSource.x - t.radius;
            if (low.y >= t.lastKnownPosSource.y - t.radius) low.y = t.lastKnownPosSource.y - t.radius;
            if (low.z >= t.lastKnownPosSource.z - t.radius) low.z = t.lastKnownPosSource.z - t.radius;
            count++;
        }
        if (t.hasTarget) {
            if (high.x <= t.radius + t.lastKnownPosTarget.x) high.x = t.radius + t.lastKnownPosTarget.x;
            if (high.y <= t.radius + t.lastKnownPosTarget.y) high.y = t.radius + t.lastKnownPosTarget.y;
            if (high.z <= t.radius + t.lastKnownPosTarget.z) high.z = t.radius + t.lastKnownPosTarget.z;
            if (low.x >= t.lastKnownPosTarget.x - t.radius) low.x = t.lastKnownPosTarget.x - t.radius;
            if (low.y >= t.lastKnownPosTarget.y - t.radius) low.y = t.lastKnownPosTarget.y - t.radius;
            if (low.z >= t.lastKnownPosTarget.z - t.radius) low.z = t.lastKnownPosTarget.z - t.radius;
            count++;
        }
    }

    if (count == 0) {
        bFlagCompleted = true;
        return;
    }

    // Reuse the lower corner for the midpoint of the completed bounds.
    low += high;
    low *= 0.5f;
    float bestSq = 0.0f;
    float bestRadius = 0.0f;
    for (int64_t k = 0; k < n; k++) {
        SpectatorThreatInfo& t = static_cast<SpectatorThreatInfo*>(ThreatInfoList.data)[k];
        if (t.hasSource || t.hasTarget) {
            if (t.hasSource) {
                NiPoint3 p = t.lastKnownPosSource;
                NiPoint3 delta = low - p;
                float d = delta.Dot(delta);
                if (d >= bestSq) {
                    bestRadius = t.radius;
                    bestSq = d;
                }
            }
            if (t.hasTarget) {
                NiPoint3 p = t.lastKnownPosTarget;
                NiPoint3 delta = low - p;
                float d = delta.Dot(delta);
                if (d >= bestSq) {
                    bestRadius = t.radius;
                    bestSq = d;
                }
            }
        }
    }
    EventCenter = low;
    fEventRadius = sqrtf(bestSq) + bestRadius;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
