// Functions of shared/animation/AnimationSystemUtils in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include <math.h>
#include <float.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/ScrapHeap.h"
#include "types/AnimationClipDataSingleton.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "enums/SyncPointTypes.h"

// @f4 0x1407fff40  shared/animation/AnimationSystemUtils.cpp:424
namespace ns_AnimationSystemUtils_GetTimesForClipDataFromEvent {

class ClipGeneratorData {
public:
  char pad00[0xc];
  float fOffset;
  bool GetClipGeneratorEvent(const BSFixedString &arEventNameC, float aDurationC,
                             float &arOutTime) const;
};

class BoundAnimationData {
public:
  char pad00[0x30];
  float fDuration;
  bool GetBoundAnimationEvent(const BSFixedString &arEventNameC,
                              float &arOutTime) const;
};

template <class T> class BSScrapArray {
public:
  void *pHeap;
  T *pData;
  unsigned __int64 uiCapacity;
  unsigned int uiSize;
  const T &operator[](unsigned int auiIndex) const { return pData[auiIndex]; }
  unsigned int size() const { return uiSize; }
};

extern const float real_7f7fffff, real_34000000, real_b4000000;

namespace AnimationSystemUtils {
struct UtilsClipData {
  ClipGeneratorData *pClip;
  BoundAnimationData *pBound;
  float fSpeed;
  float fWeight;
  float fCurrentTime;
  float fPad1C;
};

bool GetTimesForClipDataFromEvent(const BSScrapArray<UtilsClipData> &arClipData,
                                  const BSFixedString &arEventName,
                                  float &arfTime, float &arfCurrentTime,
                                  bool abRelativeToCurrent);

// src: PC_PDB_2019 0x1407fff40
bool GetTimesForClipDataFromEvent(const BSScrapArray<UtilsClipData> &arClipData,
                                  const BSFixedString &arEventName,
                                  float &arfTime, float &arfCurrentTime,
                                  bool abRelativeToCurrent) {
  float fEventTime = real_7f7fffff;
  float fCurrentTime = 0.0f;
  for (unsigned int i = 0; i < arClipData.size(); ++i) {
    float timeOfClipGeneratorEvent;
    float timeOfBoundAnimationEvent;
    const BoundAnimationData *pBound;
    if (arClipData[i].pClip && (pBound = arClipData[i].pBound) != 0) {
      timeOfClipGeneratorEvent = FLT_MAX;
      timeOfBoundAnimationEvent = FLT_MAX;
      const UtilsClipData *pClipData = arClipData.pData;
      bool bClipEvent = pClipData[i].pClip->GetClipGeneratorEvent(
          arEventName, pBound->fDuration, timeOfClipGeneratorEvent);
      bool bBoundEvent = arClipData[i].pBound->GetBoundAnimationEvent(
          arEventName, timeOfBoundAnimationEvent);
      if (bClipEvent || bBoundEvent) {
        float fTime = timeOfClipGeneratorEvent < timeOfBoundAnimationEvent
                          ? timeOfClipGeneratorEvent
                          : timeOfBoundAnimationEvent;
        float fSpeed = arClipData[i].fSpeed;
        if (fSpeed > FLT_EPSILON) {
          fTime /= fSpeed;
        } else if (fSpeed < -FLT_EPSILON) {
          fTime = fTime / fSpeed + (arClipData[i].pBound->fDuration -
                                    arClipData[i].pClip->fOffset) /
                                       fabsf(fSpeed);
        }
        if (fTime < fEventTime) {
          fCurrentTime = arClipData[i].fCurrentTime;
          fEventTime = fTime;
        }
      }
    }
  }
  if (fEventTime == real_7f7fffff)
    return false;
  arfTime = fEventTime - (abRelativeToCurrent ? fCurrentTime : 0.0f);
  arfCurrentTime = fCurrentTime;
  return true;
}
} // namespace AnimationSystemUtils
}   // namespace ns_AnimationSystemUtils_GetTimesForClipDataFromEvent

// @f4 0x140800140  shared/animation/AnimationSystemUtils.cpp:457
namespace ns_AnimationSystemUtils_GetAnimationEndTime {
// Scrap-heap allocator block of a BSScrapArray.  src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

// src: PC_PDB_2019 (BSScrapArray<T> : BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray {
public:
    BSScrapArrayAllocator kAllocator;
    uint32_t uiSize;

    uint32_t size() const { return uiSize; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(kAllocator.pData)[i]; }
};

namespace AnimationSystemUtils {

// One clip being played.  src: PC_PDB_2019 (AnimationSystemUtils::UtilsClipData)
struct UtilsClipData {
    const float* pStartTime;
    const float* pEndTime;
    float fPlaybackSpeed;
    const void* pUserData;  // not read here; keeps the 32-byte stride
};

// src: PC_PDB_2019 0x140800140
float GetAnimationEndTime(const BSScrapArray<UtilsClipData>& arClipData) {
    float fEndTime = 0.0f;
    for (uint32_t i = 0; i < arClipData.size(); ++i) {
        if (arClipData[i].pEndTime && arClipData[i].pStartTime) {
            float fTime = arClipData[i].pEndTime[12] - arClipData[i].pStartTime[3];
            if (fabsf(arClipData[i].fPlaybackSpeed) > FLT_EPSILON) {
                fTime /= fabsf(arClipData[i].fPlaybackSpeed);
            }
            if (fEndTime <= fTime) {
                fEndTime = fTime;
            }
        }
    }
    return fEndTime;
}

}
}   // namespace ns_AnimationSystemUtils_GetAnimationEndTime

// @f4 0x1408002e0  shared/animation/AnimationSystemUtils.cpp:474
namespace ns_AnimationSystemUtils_GetAnimationMaxDuration {
struct QueueAllocator {
  void *heap;
  void BSTObjectArenaScrapAllocBase_ctor();
  QueueAllocator() { BSTObjectArenaScrapAllocBase_ctor(); }
};
template <class T> struct ChunkQueue {
  struct Chunk {
    T entries[32];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      if (++entry >= block->entries + 32) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  QueueAllocator allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  ChunkQueue()
      : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0),
        count(0) {}
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(head ? read : 0, head);
  }
};

struct WeightedClipData {
  unsigned __int64 subgraph;
  void *clipName;
  char blendData[8];
  float playbackSpeed;
  char otherData[20];
};
struct ClipArena : ChunkQueue<WeightedClipData> {
  void BSTObjectArena_dtor_AnimationGraphData();
};
class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  long references;
};
class GraphHolder {
public:
  struct Methods {
    void *other[4];
    bool (*get)(const GraphHolder *, BSAnimationGraphManager *&);
  } *methods;
};
class TESObjectREFR {
public:
  char formAndHandle[0x48];
  GraphHolder holder;
};
struct ClipGeneratorData {
  char data[12];
  float startTime;
};
struct AnimationData {
  char data[48];
  float duration;
};
struct AnimationClipData {
  ClipGeneratorData *clip;
  AnimationData *animation;
};
extern AnimationClipDataSingleton *BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
extern bool BSAnimationGraphManager_QueryAnimations(BSAnimationGraphManager const *, float, ClipArena &,
                          int);
extern bool AnimationClipDataSingleton_GetClipInformation(AnimationClipDataSingleton const *,
                          const unsigned __int64 &, void *const &,
                          AnimationClipData &);
namespace AnimationSystemUtils {
// src: PC_PDB_2019 0x1408002e0
float GetAnimationMaxDuration(const TESObjectREFR &arObjectToCheck) {
  float duration = 0;
  BSAnimationGraphManager *spgraphManager = 0;
  arObjectToCheck.holder.methods->get(&arObjectToCheck.holder, spgraphManager);
  if (spgraphManager) {
    ClipArena clipsA;
    if (BSAnimationGraphManager_QueryAnimations(spgraphManager, 0.f, clipsA, -1)) {
      for (const WeightedClipData &entry : clipsA) {
        AnimationClipData clipData;
        clipData.clip = 0;
        clipData.animation = 0;
        if (AnimationClipDataSingleton_GetClipInformation(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton, entry.subgraph, entry.clipName,
                          clipData) &&
            clipData.animation && clipData.clip) {
          float length =
              clipData.animation->duration - clipData.clip->startTime;
          float speed = fabsf(entry.playbackSpeed);
          if (speed > FLT_EPSILON)
            length /= speed;
          if (!(duration > length))
            duration = length;
        }
      }
    }
    clipsA.BSTObjectArena_dtor_AnimationGraphData();
  }
  BSAnimationGraphManager *held = spgraphManager;
  if (held && !_InterlockedDecrement(&held->references))
    delete held;
  return duration;
}
} // namespace AnimationSystemUtils
}   // namespace ns_AnimationSystemUtils_GetAnimationMaxDuration

// @f4 0x140801450  shared/animation/AnimationSystemUtils.cpp:707
namespace ns_AnimationSystemUtils_GetAnimationTimeForDistance {
const NiPoint3& BSTInterpolatorData_NiPoint3_GetZeroItem(const void*); // BSTInterpolatorData<NiPoint3>::GetZeroItem
float BSUtilities_ConvertHalfToFloat(unsigned short); // BSUtilities::ConvertHalfToFloat

template <class T>
class BSTInterpolatorData
{
public:
    const NiPoint3& GetEnd() const
    {
        return uiSize > (unsigned int)!IsZeroBased()
            ? GetItemData()[uiSize - 1]
            : BSTInterpolatorData_NiPoint3_GetZeroItem(this);
    }
    const unsigned short* GetTimeData() const
    {
        return reinterpret_cast<const unsigned short*>(
            (reinterpret_cast<uintptr_t>(InterpolatorDataA) & ~uintptr_t(1)) + uiSize * sizeof(NiPoint3));
    }
    const NiPoint3* GetItemData() const
    {
        return reinterpret_cast<const NiPoint3*>(reinterpret_cast<uintptr_t>(InterpolatorDataA) & ~uintptr_t(1));
    }
    bool IsZeroBased() const { return ((uintptr_t)InterpolatorDataA & 1) != 0; }
    unsigned int QSize() const { return uiSize; }

    char* InterpolatorDataA;
    unsigned int uiSize;
};

struct ClipGeneratorData
{
    uint8_t unknown000[0xC];
    float fStartTime;
};

struct BoundAnimationData
{
    uint8_t unknown000[0x8];
    BSTInterpolatorData<NiPoint3> translations;
    uint8_t unknown018[0x18];
    float fDuration;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int index) const
    {
        return reinterpret_cast<const T*>(data)[index];
    }
};

static inline float SquaredLength(const NiPoint3& point)
{
    float result = point.x * point.x;
    result += point.y * point.y;
    result += point.z * point.z;
    return result;
}

namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        const ClipGeneratorData* pClipData;
        const BoundAnimationData* pAnimData;
        float fPlaybackSpeed;
        float fMotionWeight;
        float fCurrentTime;
        uint8_t unknown01C[4];

        float LocalTime(float time) const
        {
            if (fPlaybackSpeed > 0.0f)
                return (time - pClipData->fStartTime) / fPlaybackSpeed;
            return (time - pAnimData->fDuration + pClipData->fStartTime) / fPlaybackSpeed;
        }
    };

    bool GetAnimationTranslation(const BSScrapArray<UtilsClipData>& arClipData, NiPoint3& translation);
    void GetTranslationFromClipData(const BSScrapArray<UtilsClipData>& arClipData, float time, NiPoint3& translation);
    bool GetAnimationTimeForDistance(const BSScrapArray<UtilsClipData>& arClipData, float afDistance, float& arfTime);
}

// src: PC_PDB_2019 0x140801450
bool AnimationSystemUtils::GetAnimationTimeForDistance(
    const BSScrapArray<AnimationSystemUtils::UtilsClipData>& arClipData, float afDistance, float& arfTime)
{
    using namespace AnimationSystemUtils;
    bool found = false;
    float distance = afDistance; // Q14: the requested distance, adjusted in place below, kept for the bytes (the PDB lists no such local); the same size either way, but without it (using the parameter directly) twenty instruction rows differ
    if (arClipData.size == 1 && arClipData[0].pClipData && arClipData[0].pAnimData)
    {
        const UtilsClipData& clip = arClipData[0];
        const BSTInterpolatorData<NiPoint3>& keys = clip.pAnimData->translations;
        float nextSq = SquaredLength(keys.GetEnd()) * clip.fMotionWeight * clip.fMotionWeight;
        if (distance < 0.0f)
        {
            distance += sqrtf(nextSq);
            if (distance <= 0.0f)
                distance = 0.0f;
        }
        const float distanceSq = distance * distance;
        if (distanceSq <= nextSq)
        {
            int lower = keys.IsZeroBased() ? -1 : 0;
            for (int i = (int)keys.QSize() - 2; i >= lower && !found; --i)
            {
                float sq = i >= 0 ? SquaredLength(keys.GetItemData()[i]) * clip.fMotionWeight * clip.fMotionWeight : 0.0f;
                if (sq <= distanceSq)
                {
                    float time = i >= 0 ? BSUtilities_ConvertHalfToFloat(keys.GetTimeData()[i]) : 0.0f;
                    float previous = sqrtf(sq);
                    float nextTime = BSUtilities_ConvertHalfToFloat(keys.GetTimeData()[i + 1]);
                    float fraction = (distance - previous) / (sqrtf(nextSq) - previous);
                    arfTime = clip.LocalTime(time + (nextTime - time) * fraction);
                    found = true;
                }
                nextSq = sq;
            }
        }
    }
    else
    {
        NiPoint3 translation;
        if (GetAnimationTranslation(arClipData, translation))
        {
            float nextSq = SquaredLength(translation);
            if (distance < 0.0f)
            {
                distance += sqrtf(nextSq);
                if (distance <= 0.0f)
                    distance = 0.0f;
            }
            const float distanceSq = distance * distance;
            if (distanceSq <= nextSq)
            {
                unsigned int best = 0;
                float bestSq = 0.0f;
                float nextTime = 0.0f;
                for (unsigned int i = 0; i < arClipData.size; ++i)
                {
                    float end = arClipData[i].pAnimData ? arClipData[i].LocalTime(arClipData[i].pAnimData->fDuration) : 0.0f;
                    nextTime = nextTime > end ? nextTime : end;
                    float sq = arClipData[i].pAnimData ? SquaredLength(arClipData[i].pAnimData->translations.GetEnd()) * arClipData[i].fMotionWeight : 0.0f;
                    if (sq > bestSq)
                    {
                        bestSq = sq;
                        best = i;
                    }
                }
                const UtilsClipData& clip = arClipData[best];
                const BSTInterpolatorData<NiPoint3>& keys = clip.pAnimData->translations;
                int lower = keys.IsZeroBased() ? -1 : 0;
                for (int i = (int)keys.QSize() - 2; i >= lower && !found; --i)
                {
                    float time = i >= 0 ? clip.LocalTime(BSUtilities_ConvertHalfToFloat(keys.GetTimeData()[i])) : 0.0f;
                    GetTranslationFromClipData(arClipData, time, translation);
                    float sq = SquaredLength(translation);
                    if (sq <= distanceSq)
                    {
                        float previous = sqrtf(sq);
                        float fraction = (distance - previous) / (sqrtf(nextSq) - previous);
                        arfTime = time + (nextTime - time) * fraction;
                        found = true;
                    }
                    nextSq = sq;
                    nextTime = time;
                }
            }
        }
    }
    return found;
}
}   // namespace ns_AnimationSystemUtils_GetAnimationTimeForDistance

// @f4 0x140801d30  shared/animation/AnimationSystemUtils.cpp:811
// src: reasoned (a reference-counted object, deleting destructor in slot 0)
struct Object
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

// src: reasoned (the item looked at; its value at 0x48)
struct Item
{
    uint8_t unk00[0x48];
    float   value; // 0x48
};

void BSAnimationGraphManager_VisitActiveGraph_GetSyncInfoFunctor(Object* object, Item*** item); // updates the item through the object

// src: reasoned (a source with an object query in slot 4)
class Source
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool GetObject(Object** object); // slot 4

    bool AnimationSystemUtils_GetActiveSyncInfo(Item* item);
};

// Whether, after updating it through the source's object, the item's value is positive.
bool Source::AnimationSystemUtils_GetActiveSyncInfo(Item* item)
{
    Object* object = NULL;
    bool positive = false;
    if (GetObject(&object))
    {
        Item* current = item;
        Item** pointer = &current;
        BSAnimationGraphManager_VisitActiveGraph_GetSyncInfoFunctor(object, &pointer);
        positive = current->value > 0.0f;
    }
    Object* held = object;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
    {
        held->DeleteThis(1);
    }
    return positive;
}

// @f4 0x140801dc0  shared/animation/AnimationSystemUtils.cpp:832
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_AnimationSystemUtils_CalculateSpeedAdjustToSyncAnimationCycles {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// The index check rejects out-of-range values with an unsigned comparison.
enum SyncPointTypes : unsigned;


template <class T, class A, unsigned N> class BSTObjectArena : public A {
  public:
    struct Page {
        T Data[N];
        Page *pNext;
    };
    struct Iterator {
        T *pEntry;
        Page *pPage;
        Iterator(T *apEntry, Page *apPage) : pEntry(apEntry), pPage(apPage) {}
        T &operator*() const { return *pEntry; }
        bool operator!=(const Iterator &arOther) const { return pEntry != arOther.pEntry; }
        Iterator &operator++() {
            ++pEntry;
            if (pEntry >= pPage->Data + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pEntry = pPage->Data;
            }
            return *this;
        }
    };
    Page *pHead;
    Page **ppTail;
    Page *pCurr;
    Page *pAvail;
    T *pCurrAddPos;
    T *pCurrHeadPos;
    unsigned int Size;

    Iterator end() const {
        T *value = pCurrAddPos;
        Page *page = pCurr;
        if (page && value >= page->Data + N) {
            page = page->pNext;
            if (page)
                value = page->Data;
        }
        return Iterator(value, 0);
    }
    Iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
};

namespace AnimationSystemUtils {
struct SyncPoint {
    BSFixedString name;
    float time;
    unsigned eventData;
};
typedef BSTObjectArena<SyncPoint, BSTObjectArenaScrapAlloc, 32> SyncPointArena;
struct ActiveSyncInfo {
    SyncPointArena SyncPointA;
    float fCurrentTime, fTimeMultiplier, fDuration;
};
extern const float real_34000000; // Speed threshold (float epsilon).
extern const float real_7f7fffff; // Largest finite float indicates no matching event.
extern bool bApplyFootSyncVelocityChangeS_uValue_str;
extern float fMaxVelocityChangePercentS_uValue_str;
struct EventNames {
    unsigned capacity;
    union {
        BSFixedString *heap;
        unsigned char local[4 * sizeof(BSFixedString)];
    } names;
    const BSFixedString &operator[](unsigned i) const {
        return (capacity >> 31 ? reinterpret_cast<const BSFixedString *>(names.local) : names.heap)[i];
    }
};
extern EventNames SyncPointEventNames;
// src: PC_PDB_2019 0x140801dc0
bool CalculateSpeedAdjustToSyncAnimationCycles(float afRequestedSpeedC, float afCurrentDistToAnimC,
                                               const ActiveSyncInfo &arCurrentSyncInfoC,
                                               float afTimeBeforeTargetFootfallC,
                                               const SyncPointTypes &arClosestSyncC,
                                               float &arfReturnedSpeedDelta) {
    arfReturnedSpeedDelta = 0.0f;
    bool success = false;
    if (afRequestedSpeedC > real_34000000 && arClosestSyncC < SyncPointCount && bApplyFootSyncVelocityChangeS_uValue_str) {
        float travel = afCurrentDistToAnimC / afRequestedSpeedC;
        float phase = fmodf(travel / arCurrentSyncInfoC.fTimeMultiplier + arCurrentSyncInfoC.fCurrentTime,
                            arCurrentSyncInfoC.fDuration);
        const BSFixedString eventToCheckForC(SyncPointEventNames[arClosestSyncC]);
        float closest = real_7f7fffff;
        for (SyncPointArena::Iterator it = arCurrentSyncInfoC.SyncPointA.begin();
             it != arCurrentSyncInfoC.SyncPointA.end(); ++it) {
            if ((*it).name.pData == eventToCheckForC.pData) {
                float delta = (*it).time - afTimeBeforeTargetFootfallC;
                if (delta < 0.0f)
                    delta += arCurrentSyncInfoC.fDuration;
                delta -= phase;
                if (fabsf(delta) > arCurrentSyncInfoC.fDuration * 0.5f)
                    delta -= delta / fabsf(delta) * arCurrentSyncInfoC.fDuration;
                if (fabsf(delta) < fabsf(closest))
                    closest = delta;
            }
        }
        if (closest != real_7f7fffff) {
            arfReturnedSpeedDelta = afCurrentDistToAnimC / (travel + closest) - afRequestedSpeedC;
            float required = arfReturnedSpeedDelta;
            float limit = fMaxVelocityChangePercentS_uValue_str * afRequestedSpeedC;
            float low = -fMaxVelocityChangePercentS_uValue_str * afRequestedSpeedC;
            if (required > limit)
                arfReturnedSpeedDelta = limit;
            else if (required < low)
                arfReturnedSpeedDelta = low;
            success = required == arfReturnedSpeedDelta;
        }
    }
    return success;
}
}
}   // namespace ns_AnimationSystemUtils_CalculateSpeedAdjustToSyncAnimationCycles
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140803da0  shared/animation/AnimationSystemUtils.cpp:333
namespace ns_GetAnimationDataAtTime {
class NiQuaternion {
public:
  NiQuaternion() {}
  NiQuaternion(const NiQuaternion &q)
      : m_fW(q.m_fW), m_fX(q.m_fX), m_fY(q.m_fY), m_fZ(q.m_fZ) {}
  float m_fW, m_fX, m_fY, m_fZ;
  void FastNormalize();
  static NiQuaternion UnitInverse(const NiQuaternion &);
  NiQuaternion &operator*=(const NiQuaternion &);
  void ToRotation(class NiMatrix3 &) const;
  void FromEulerAnglesXYZ(float, float, float);
};
template <class T> struct BSTInterpolatorData {
  uintptr_t taggedData;
  unsigned count;
  const T &GetZeroItem() const;
  const T &last() const {
    if (count > static_cast<unsigned char>(
                    (~static_cast<unsigned char>(taggedData)) & 1))
      return reinterpret_cast<const T *>(taggedData & ~uintptr_t(1))[count - 1];
    return GetZeroItem();
  }
};
extern const NiPoint3 &BSTInterpolatorData_NiPoint3_GetZeroItem(const void *);
template <>
inline const NiPoint3 &BSTInterpolatorData<NiPoint3>::GetZeroItem() const {
  return BSTInterpolatorData_NiPoint3_GetZeroItem(this);
}
extern const NiQuaternion &BSTInterpolatorData_NiQuaternion_GetZeroItem(const void *);
template <>
inline const NiQuaternion &
BSTInterpolatorData<NiQuaternion>::GetZeroItem() const {
  return BSTInterpolatorData_NiQuaternion_GetZeroItem(this);
}
class BoundAnimationData {
public:
  unsigned refCount;
  BSTInterpolatorData<NiPoint3> Translation;
  BSTInterpolatorData<NiQuaternion> Rotation;
  const char *AnimationFilepath;
  float Duration;
  void GetTranslationAtTime(float, NiPoint3 &) const;
  void GetRotationAtTime(float, NiQuaternion &) const;
};
namespace AnimationSystemUtils {
struct ClipControl {
  float timing[3], startTime;
  bool looping, mirrored;
};
struct UtilsClipData {
  ClipControl *clip;
  BoundAnimationData *data;
  float speed, weight;
  void *binding;
  float TimeAt(float t) const {
    return speed > 0 ? speed * t + clip->startTime
                     : speed * t + data->Duration - clip->startTime;
  }
};
} // namespace AnimationSystemUtils
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  const T &operator[](unsigned index) const {
    return static_cast<const T *>(data)[index];
  }
};
extern const NiPoint3 NiPoint3_ZERO;
extern const NiQuaternion NiQuaternion_IDENTITY;
// src: PC_PDB_2019 0x140803da0
bool GetAnimationDataAtTime(
    const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData,
    float afTime, NiPoint3 &arTranslate, NiQuaternion &arRotation) {
  bool translated = false;
  arTranslate.x = NiPoint3_ZERO.x;
  arTranslate.y = NiPoint3_ZERO.y;
  arTranslate.z = NiPoint3_ZERO.z;
  arRotation = NiQuaternion_IDENTITY;
  bool rotated = false;
  for (unsigned i = 0; i < arClipData.size; ++i) {
    if (!(arClipData[i].weight > 0) || !arClipData[i].data ||
        !arClipData[i].clip)
      continue;
    float time = arClipData[i].TimeAt(afTime);
    NiPoint3 niptemp;
    arClipData[i].data->GetTranslationAtTime(time, niptemp);
    if (arClipData[i].speed < 0) {
      const NiPoint3 &end = arClipData[i].data->Translation.last();
      niptemp.x -= end.x;
      niptemp.y -= end.y;
      niptemp.z -= end.z;
    }
    float weight = arClipData[i].weight;
    niptemp.x *= weight;
    niptemp.y *= weight;
    niptemp.z *= weight;
    if (arClipData[i].clip->mirrored)
      niptemp.x = -niptemp.x;
    arTranslate.x += niptemp.x;
    arTranslate.y += niptemp.y;
    arTranslate.z += niptemp.z;
    translated = true;
    NiQuaternion niqtemp;
    arClipData[i].data->GetRotationAtTime(time, niqtemp);
    if (arClipData[i].speed < 0) {
      NiQuaternion endq;
      endq = arClipData[i].data->Rotation.last();
      endq.FastNormalize();
      niqtemp *= NiQuaternion::UnitInverse(endq);
    }
    NiMatrix3 tempMatrix;
    NiPoint3 rotation;
    niqtemp.ToRotation(tempMatrix);
    tempMatrix.ToEulerAnglesZXY(rotation.z, rotation.x, rotation.y);
    if (arClipData[i].clip->mirrored) {
      rotation.z = -rotation.z;
      rotation.y = -rotation.y;
    }
    weight = arClipData[i].weight;
    rotation.x *= weight;
    rotation.y *= weight;
    rotation.z *= weight;
    NiQuaternion qweightedRotation;
    qweightedRotation.FromEulerAnglesXYZ(rotation.x, rotation.y, rotation.z);
    arRotation *= qweightedRotation;
    rotated = true;
  }
  return translated && rotated;
}
}   // namespace ns_GetAnimationDataAtTime

// @f4 0x1408067e0  gamebryo/corelibs/nimain/NiQuaternion.inl:264
extern "C" float ISQRT_FACTOR_AnimationSystemUtils;
extern "C" float ISQRT_ADDITIVE_CONSTANT_AnimationSystemUtils;

inline float ISqrt_approx_in_neighborhood(float s)
{
    const float NEIGHBORHOOD = 0.959066f;
    return ISQRT_ADDITIVE_CONSTANT_AnimationSystemUtils + (s - NEIGHBORHOOD) * ISQRT_FACTOR_AnimationSystemUtils;
}

class NiQuaternion {
public:
    void FastNormalize();
    float m_fW, m_fX, m_fY, m_fZ;
};

// src: PC_PDB_2019 0x1408067e0
void NiQuaternion::FastNormalize()
{
    float s = m_fX * m_fX + m_fY * m_fY + m_fZ * m_fZ + m_fW * m_fW;
    float k = ISqrt_approx_in_neighborhood(s);
    if (s <= 0.91521198f) {
        k *= ISqrt_approx_in_neighborhood(k * k * s);
        if (s <= 0.65211970f) {
            k *= ISqrt_approx_in_neighborhood(k * k * s);
        }
    }
    m_fX *= k;
    m_fY *= k;
    m_fZ *= k;
    m_fW *= k;
}

// @f4 0x142a6be50  gamebryo/corelibs/nimain/NiQuaternion.inl:220
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_ADDITIVE_CONSTANT_AnimationSystemUtils;

void init_ISQRT_ADDITIVE_CONSTANT_AnimationSystemUtils()
{
    ISQRT_ADDITIVE_CONSTANT_AnimationSystemUtils = real_3f800a31 / sqrtf(real_3f758559);
}

// @f4 0x142a6be70  gamebryo/corelibs/nimain/NiQuaternion.inl:222
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern float real_bf000000;
extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_FACTOR_AnimationSystemUtils;

void init_ISQRT_FACTOR_AnimationSystemUtils()
{
    float base = real_3f758559;
    float numerator = real_bf000000;
    float divisor = sqrtf(base) * base;
    ISQRT_FACTOR_AnimationSystemUtils = numerator / divisor * real_3f800a31;
}
