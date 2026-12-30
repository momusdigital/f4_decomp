#include "f4_common.h"

class PathFollowerStateShortcut;
struct PathFollowerStateUpdateData;
class PathFollowerStateShortcut {
public:
    void Init(::PathFollowerStateUpdateData const & arData);
};

extern int64_t appTimer_uiLastTime;

// src: PC_PDB_2019 0x1425694f0
void PathFollowerStateShortcut::Init(::PathFollowerStateUpdateData const & arData)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arData;
    struct { int v; } w_v1;
    float v2;

    w_v1.v = 0;
    if ((int)(int64_t)*(float *)(a1 + 0x48) != 0) {
        w_v1.v = (int)(int64_t)*(float *)(a1 + 0x48);
    }
    *(int *)(self + 0x1c) = w_v1.v;
    *(int *)(self + 0x20) = *(int *)(*(int64_t *)(a1 + 0x28) + 0xa0) + -1;
    v2 = (float)appTimer_uiLastTime;
    if (appTimer_uiLastTime < 0) {
        v2 = v2 + 1.8446744e+19f;
    }
    self[0x24] = (uint8_t)0x0;
    *(float *)(self + 0x18) = v2 * 0.001f;
    return;
}
