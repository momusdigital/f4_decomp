// Functions of bspathfinding/PathFollowerStateShortcut in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <atomic>
#include <float.h>
#include "shared/Point3.h"
#include "types/bhkCollisionQueryRequest.h"
#include "types/hknpCollisionResult.h"

// @f4 0x1425693a0  bspathfinding/PathFollowerStateShortcut.cpp:47
namespace ns_PathFollowerStateShortcut_ctor {
extern "C" void IPathFollowerState_ctor(void* self);
extern "C" void* PathFollowerStateShortcut_vftable;

struct PathFollowerStateShortcut {
    void* vtable;
    uint64_t hCastResult_ullData;
    uint64_t spCastShape_m_pntr;
    uint64_t unk18;
    uint32_t uiCurrentTraceNodeIndex;
    uint8_t bCanShortcut;
};

extern "C" PathFollowerStateShortcut* PathFollowerStateShortcut_ctor(PathFollowerStateShortcut* self)
{
    IPathFollowerState_ctor(self);
    self->vtable = &PathFollowerStateShortcut_vftable;
    self->hCastResult_ullData = 0xFFFFFFFFFFFFFFFFULL;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->spCastShape_m_pntr = 0;
    self->unk18 = 0xFFFFFFFFFF7FFFFFULL;
    self->uiCurrentTraceNodeIndex = 0xFFFFFFFFU;
    self->bCanShortcut = 0;
    return self;
}
}   // namespace ns_PathFollowerStateShortcut_ctor

// @f4 0x142569840  bspathfinding/PathFollowerStateShortcut.cpp:301
class SaveDataStream
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void WriteUInt32(uint32_t value);
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void WriteBool(bool value);
};

struct SavedStateRecord {
    uint8_t unknown00[0x1c];
    uint32_t valueA;
    uint32_t valueB;
    bool flag;

    void Save(SaveDataStream* stream) const;
};

// src: reasoned name (writes two 32-bit fields and a flag to the save stream)
void SavedStateRecord::Save(SaveDataStream* stream) const
{
    stream->WriteUInt32(valueA);
    stream->WriteUInt32(valueB);
    stream->WriteBool(flag);
}

// @f4 0x142569890  bspathfinding/PathFollowerStateShortcut.cpp:311
struct Target {
    uint8_t unk00[0x1c];
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void PathFollowerStateShortcut_LoadGame(Target* self, void* reader)
{
    void** vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<void(*)(void*, uint32_t*)>(vtable[4])(reader, &self->unk1c);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<void(*)(void*, uint32_t*)>(vtable[4])(reader, &self->unk20);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<void(*)(void*, uint32_t*)>(vtable[10])(reader, &self->unk24);
}

// @f4 0x1425698e0  bspathfinding/PathFollowerStateShortcut.cpp:161
struct __declspec(align(16)) AlignedPoint {
  float x, y, z;
  __m128 load() const { return _mm_load_ps(&x); }
};
struct Waypoint {
  Point3 position;
  char pathData[60];
};
struct Path {
  char header[0x90];
  Waypoint *points;
  void *allocator;
  unsigned count;
};
struct AgentParameters {
  char actor[0xba];
  unsigned short movementFlags;
  char options[4];
  bool canShortcut() const { return ((movementFlags >> 7) & 1) != 0; }
  float radius;
  char abilities[0x18];
  unsigned char shortcutFlags;
};
struct MovementActor;
struct MovementActorMethods {
  void *baseMethods[23];
  unsigned (*identifier)(MovementActor *);
};
struct MovementActor {
  MovementActorMethods *methods;
  unsigned identifier() { return methods->identifier(this); }
};
struct FollowState {
  AlignedPoint position;
  char heading[16];
  AgentParameters *parameters;
  Path *path;
  MovementActor *actor;
  char progress[0x10];
  float waypoint;
};
extern unsigned __int64 appTimer_uiLastTime;
struct ShortcutTest {
  char query[0x18];
  float nextCheck;
  unsigned start, target;
  bool valid;
  int PathFollowerStateShortcut_CheckTraceResults();
  void PathFollowerStateShortcut_SubmitTrace(const AlignedPoint &, const Point3 &, float, unsigned);
  bool PathFollowerStateShortcut_UpdateCanShortcut(FollowState &state);
};

bool ShortcutTest::PathFollowerStateShortcut_UpdateCanShortcut(FollowState &state) {
  if (state.parameters && state.parameters->canShortcut() &&
      (state.parameters->shortcutFlags & 8) && state.path &&
      state.path->count > 2) {
    unsigned index = static_cast<unsigned>(state.waypoint);
    unsigned current = 0;
    if (index != 0)
      current = index;
    unsigned last = state.path->count - 1;
    if (current + 1 > last) {
      valid = false;
      start = target = ~0u;
      nextCheck = FLT_MAX;
    } else {
      float now = static_cast<float>(appTimer_uiLastTime) * 0.001f;
      if (current != start) {
        nextCheck = now;
        start = current;
        target = last;
        valid = false;
      }
      if (target >= current + 1 && target <= last) {
        switch (PathFollowerStateShortcut_CheckTraceResults()) {
        case 0:
          goto finished;
        case 2:
          --target;
          nextCheck = now + 0.5f;
          valid = false;
          break;
        case 1:
          valid = true;
          nextCheck = now + 1.0f;
          // A successful query schedules the next test before checking its
          // deadline.
        case -1:
          if (now >= nextCheck) {
            Waypoint *point = &state.path->points[target];
            if (point) {
              Point3 to = {point->position.x, point->position.y,
                           point->position.z + 128};
              AlignedPoint lift = {0, 0, 128};
              __m128 raised = _mm_add_ps(state.position.load(), lift.load());
              AlignedPoint from = {raised.m128_f32[0], raised.m128_f32[1],
                                   raised.m128_f32[2]};
              float x = to.x - from.x, y = to.y - from.y, z = to.z - from.z;
              if (!(x * x + y * y + z * z > 4096.0f * 4096.0f)) {
                float radius = 32.0f;
                unsigned actor = state.actor->identifier();
                if (state.parameters)
                  radius = state.parameters->radius;
                PathFollowerStateShortcut_SubmitTrace(from, to, radius, actor);
              } else {
                --target;
                nextCheck = now + 0.5f;
                valid = false;
              }
            }
          }
        }
      }
    }
  }
finished:
  return valid;
}

// @f4 0x142569df0  bspathfinding/PathFollowerStateShortcut.cpp:99

// Names a collision query whose results are picked up later; all bits set when there is none.
struct bhkCollisionQueryResultHandle {
    uint64_t m_uiHandle;
};

// The results of a collision query.
struct bhkCollisionQueryResult {
    bhkCollisionQueryResult() : m_pHits(0), m_uiHitCount(0), m_uiFilter(7) {}

    bool HasHit() const;

    hknpCollisionResult* m_pHits;
    uint32_t m_uiHitCount;
    uint32_t m_uiFilter;
};

namespace bhkCollisionQuery {
enum ResultsState {
    kResultsPending,
    kResultsReady,
    kResultsWaiting,
    kResultsInvalid
};

ResultsState GetResults(const bhkCollisionQueryResultHandle& aHandle, bhkCollisionQueryResult& aResult, bhkCollisionQueryRequest* apRequest);
}

// The path-following state that tries a straight shortcut and checks it with a collision trace.
class PathFollowerStateShortcut {
public:
    virtual ~PathFollowerStateShortcut();

private:
    enum TraceResult {
        kTraceWaiting = -1,
        kTraceNone,
        kTraceClear,
        kTraceBlocked
    };

    TraceResult CheckTraceResults();

    bhkCollisionQueryResultHandle m_hTrace;
};

// src: PC_PDB_2019 0x142569df0
PathFollowerStateShortcut::TraceResult PathFollowerStateShortcut::CheckTraceResults()
{
    TraceResult eResult = kTraceWaiting;
    if (m_hTrace.m_uiHandle != 0xFFFFFFFFFFFFFFFF) {
        bhkCollisionQueryResult result;
        switch (bhkCollisionQuery::GetResults(m_hTrace, result, 0)) {
        case bhkCollisionQuery::kResultsReady:
            eResult = result.HasHit() ? kTraceBlocked : kTraceClear;
            m_hTrace.m_uiHandle = 0xFFFFFFFFFFFFFFFF;
            break;
        case bhkCollisionQuery::kResultsWaiting:
            eResult = kTraceNone;
            break;
        case bhkCollisionQuery::kResultsInvalid:
            m_hTrace.m_uiHandle = 0xFFFFFFFFFFFFFFFF;
            eResult = kTraceNone;
            break;
        }
    }
    return eResult;
}

// @f4 0x142569ed0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void PathFollowerStateShortcut_dtor(void*, int);

void* PathFollowerStateShortcut_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PathFollowerStateShortcut_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x142b40980  bscore/bscoremath.h:47
extern float DEG_1_PathFollowerStateShortcut;
extern float DEG_15_PathFollowerStateShortcut;

// Derives one global setting from another at startup.
void init_DEG_15_PathFollowerStateShortcut()
{
    DEG_15_PathFollowerStateShortcut = DEG_1_PathFollowerStateShortcut * 15.0f;
}

// @f4 0x142b409a0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_PathFollowerStateShortcut;
extern float DEG_1_PathFollowerStateShortcut;

void init_DEG_1_PathFollowerStateShortcut()
{
    DEG_1_PathFollowerStateShortcut = DEG_TO_RAD_PathFollowerStateShortcut;
}

// @f4 0x142b409c0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_PathFollowerStateShortcut;
extern float fBS2HkScaleSC_PathFollowerStateShortcut;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PathFollowerStateShortcut()
{
    fBS2HkScaleSC_PathFollowerStateShortcut = 1.0f / fHk2BSScaleSC_PathFollowerStateShortcut;
}

// @f4 0x142b409e0  bspathfinding/MovementDefines.h:247
extern float DEG_15_PathFollowerStateShortcut;
extern float fMaxAngleToConsiderForwardC_PathFollowerStateShortcut;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateShortcut()
{
    fMaxAngleToConsiderForwardC_PathFollowerStateShortcut = DEG_15_PathFollowerStateShortcut;
}

// @f4 0x142b40a00  bspathfinding/MovementDefines.h:205
extern float DEG_1_PathFollowerStateShortcut;
extern float fSmallAngleS_PathFollowerStateShortcut;

void init_Movement_Constants_fSmallAngleS_PathFollowerStateShortcut()
{
    fSmallAngleS_PathFollowerStateShortcut = DEG_1_PathFollowerStateShortcut;
}

// @f4 0x142b40a20  bspathfinding/MovementDefines.h:208
extern float DEG_1_PathFollowerStateShortcut;
extern float fSmallAngleSpeedS_PathFollowerStateShortcut;

void init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateShortcut()
{
    fSmallAngleSpeedS_PathFollowerStateShortcut = DEG_1_PathFollowerStateShortcut;
}

// @f4 0x142b40a40  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_PathFollowerStateShortcut;
extern float vBS2HkScaleSC_PathFollowerStateShortcut;
extern float vBS2HkScaleSC_m128_f32_1_PathFollowerStateShortcut;
extern float vBS2HkScaleSC_m128_f32_2_PathFollowerStateShortcut;

void init_bhkConvert_vBS2HkScaleSC_PathFollowerStateShortcut()
{
	vBS2HkScaleSC_PathFollowerStateShortcut = fBS2HkScaleSC_PathFollowerStateShortcut;
	vBS2HkScaleSC_m128_f32_1_PathFollowerStateShortcut = fBS2HkScaleSC_PathFollowerStateShortcut;
	vBS2HkScaleSC_m128_f32_2_PathFollowerStateShortcut = fBS2HkScaleSC_PathFollowerStateShortcut;
}

// @f4 0x142b40a70  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_PathFollowerStateShortcut;
extern float vHk2BSScaleSC_PathFollowerStateShortcut;
extern float vHk2BSScaleSC_m128_f32_1_PathFollowerStateShortcut;
extern float vHk2BSScaleSC_m128_f32_2_PathFollowerStateShortcut;

void init_bhkConvert_vHk2BSScaleSC_PathFollowerStateShortcut()
{
	vHk2BSScaleSC_PathFollowerStateShortcut = fHk2BSScaleSC_PathFollowerStateShortcut;
	vHk2BSScaleSC_m128_f32_1_PathFollowerStateShortcut = fHk2BSScaleSC_PathFollowerStateShortcut;
	vHk2BSScaleSC_m128_f32_2_PathFollowerStateShortcut = fHk2BSScaleSC_PathFollowerStateShortcut;
}
