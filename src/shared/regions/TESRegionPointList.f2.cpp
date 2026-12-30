// Functions of shared/regions/TESRegionPointList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSSimpleList.h"
#include <math.h>
#include <float.h>
#include <new>
#include <intrin.h>
#include "types/TESRegionPoint.h"
#include "types/TESRegionPointList.h"
#include "types/MemoryManager.h"

// @f4 0x1402972e0  shared/regions/TESRegionPointList.cpp:203
namespace ns_TESRegionPointList_Add {
class TESRegionPoint {
public:
  float x;
  float y;
  float GetDistanceSquared(const TESRegionPoint *apOther) const;
  static bool LineSegmentsIntersect(const TESRegionPoint *apP1, const TESRegionPoint *apP2, const TESRegionPoint *apR1, const TESRegionPoint *apR2);
};
extern float TESRegionPoint_GetDistanceSquared(const TESRegionPoint *self, const TESRegionPoint *apOther);
extern bool TESRegionPoint_LineSegmentsIntersect(const TESRegionPoint *apP1, const TESRegionPoint *apP2, const TESRegionPoint *apR1, const TESRegionPoint *apR2);
extern void BSSimpleList_TESRegionPoint_RemoveAll(void *self, void *apDeallocateFn, void *apArg);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

typedef BSSimpleList<TESRegionPoint *> PointNode;

class TESRegionPointList : public BSSimpleList<TESRegionPoint *> {
public:
  void *pLastScaleResult;
  bool bOwnsPointMemory;
  struct Point2 { float x, y; };
  Point2 Minimums;
  Point2 Maximums;
  unsigned int iDistanceInsideAtMax;
  unsigned int iCount;
  bool Add(TESRegionPoint *apPoint, float afMaxDelta);
};

float TESRegionPoint::GetDistanceSquared(const TESRegionPoint *apOther) const { return TESRegionPoint_GetDistanceSquared(this, apOther); }
bool TESRegionPoint::LineSegmentsIntersect(const TESRegionPoint *a, const TESRegionPoint *b, const TESRegionPoint *c, const TESRegionPoint *d) { return TESRegionPoint_LineSegmentsIntersect(a, b, c, d); }

// src: PC_PDB_2019 0x1402972e0
bool TESRegionPointList::Add(TESRegionPoint *apPoint, float afMaxDelta) {
  if (!apPoint)
    return false;
  if (m_item && m_item->GetDistanceSquared(apPoint) < afMaxDelta * afMaxDelta)
    return false;
  if (m_item) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState((char *)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    PointNode *node = (PointNode *)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false);
    PointNode *n;
    if (node) {
      TESRegionPoint *item = m_item;
      node->m_pkNext = 0;
      node->m_item = item;
      n = node;
    } else
      n = 0;
    n->m_pkNext = m_pkNext;
    m_pkNext = n;
  }
  m_item = apPoint;
  if (iCount >= 4) {
    PointNode *prev = this;
    for (PointNode *cur = m_pkNext; cur; prev = cur, cur = cur->m_pkNext) {
      PointNode *a = cur->m_pkNext;
      if (!a)
        break;
      PointNode *b = a->m_pkNext;
      bool done = false;
      for (;;) {
        if (!b)
          done = true;
        if (prev && a && b && TESRegionPoint::LineSegmentsIntersect(prev->m_item, cur->m_item, a->m_item, b->m_item)) {
          PointNode *head = m_pkNext;
          if (head) {
            m_pkNext = head->m_pkNext;
            m_item = head->m_item;
            head->m_pkNext = 0;
            BSSimpleList_TESRegionPoint_RemoveAll(head, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
              MemoryManager_UpdateInitState((char *)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, head, false);
          } else
            m_item = 0;
          return false;
        }
        a = b;
        if (b)
          b = b->m_pkNext;
        if (done)
          break;
      }
    }
  }
  ++iCount;
  if (apPoint->x < Minimums.x) Minimums.x = apPoint->x;
  if (apPoint->y < Minimums.y) Minimums.y = apPoint->y;
  if (apPoint->x > Maximums.x) Maximums.x = apPoint->x;
  if (apPoint->y > Maximums.y) Maximums.y = apPoint->y;
  return true;
}
}   // namespace ns_TESRegionPointList_Add

// @f4 0x140297510  shared/regions/TESRegionPointList.cpp:241
namespace ns_TESRegionPointList_AddBetweenPoints {


class TESRegionPointList : public BSSimpleList<TESRegionPoint*> {
public:
    struct ScaleResult;

    ScaleResult* pLastScaleResult;
    bool bOwnsPointMemory;
    NiPoint2 Minimums;
    NiPoint2 Maximums;
    unsigned int iDistanceInsideAtMax;
    unsigned int iCount;

    TESRegionPoint* Find(TESRegionPoint* apPoint, float afDelta) const;
    bool AddBetweenPoints(TESRegionPoint* apPoint, float afDelta);
};

// src: symbol map
void* AllocateDefaultAlignedBytes(size_t size);

typedef BSSimpleList<TESRegionPoint*> PointNode;

static inline PointNode* NewPointNode()
{
    void* pMemory = AllocateDefaultAlignedBytes(sizeof(PointNode));
    PointNode* pNode;
    if (pMemory) {
        pNode = (PointNode*)pMemory;
        pNode->m_item = 0;
        pNode->m_pkNext = 0;
    } else {
        pNode = 0;
    }
    return pNode;
}

// src: PC_PDB_2019 0x140297510
bool TESRegionPointList::AddBetweenPoints(TESRegionPoint* apPoint, float afDelta)
{
    PointNode* pNode = this;
    if (!apPoint || afDelta < 0.0f)
        return false;
    if (Find(apPoint, afDelta))
        return false;

    for (; pNode && pNode->m_item; pNode = pNode->m_pkNext) {
        PointNode* pNext = pNode->m_pkNext;
        if (pNext && pNext->m_item) {
            if (TESRegionPoint::PointLiesOnLine(pNode->m_item, pNode->m_pkNext->m_item, apPoint, afDelta)) {
                PointNode* pNew = NewPointNode();
                pNew->m_item = apPoint;
                pNew->m_pkNext = pNode->m_pkNext;
                pNode->m_pkNext = pNew;
                ++iCount;
                if (apPoint->Point.x < Minimums.x)
                    Minimums.x = apPoint->Point.x;
                if (apPoint->Point.y < Minimums.y)
                    Minimums.y = apPoint->Point.y;
                if (apPoint->Point.x > Maximums.x)
                    Maximums.x = apPoint->Point.x;
                if (apPoint->Point.y > Maximums.y)
                    Maximums.y = apPoint->Point.y;
                return true;
            }
        } else if (TESRegionPoint::PointLiesOnLine(pNode->m_item, m_item, apPoint, afDelta)) {
            PointNode* pNew = NewPointNode();
            pNew->m_item = apPoint;
            pNew->m_pkNext = 0;
            pNode->m_pkNext = pNew;
            ++iCount;
            if (apPoint->Point.x < Minimums.x)
                Minimums.x = apPoint->Point.x;
            if (apPoint->Point.y < Minimums.y)
                Minimums.y = apPoint->Point.y;
            if (apPoint->Point.x > Maximums.x)
                Maximums.x = apPoint->Point.x;
            if (apPoint->Point.y > Maximums.y)
                Maximums.y = apPoint->Point.y;
            return true;
        }
    }
    return false;
}
}   // namespace ns_TESRegionPointList_AddBetweenPoints

// @f4 0x1402978f0  shared/regions/TESRegionPointList.cpp:365
namespace ns_TESRegionPointList_Move {
// src: PC_PDB_2019 0x1402978f0
// Shared/Regions/TESRegionPointList.cpp



class TESRegionPointList : public BSSimpleList<TESRegionPoint*>
{
public:
    struct ScaleResult;

    TESRegionPoint* Find(TESRegionPoint* apPoint, float afMaxDelta) const;
    bool Move(TESRegionPoint* apOldPointToFind, TESRegionPoint* apNewPoint,
              float afMaxDeltaFind, float afMaxDeltaSet);

    ScaleResult* pLastScaleResult;     // 0x10
    bool bOwnsPointMemory;             // 0x18
    NiPoint2 Minimums;                 // 0x1C
    NiPoint2 Maximums;                 // 0x24
    unsigned int iDistanceInsideAtMax; // 0x2C
    unsigned int iCount;               // 0x30
};

bool TESRegionPointList::Move(TESRegionPoint* apOldPointToFind, TESRegionPoint* apNewPoint,
                              float afMaxDeltaFind, float afMaxDeltaSet)
{
    if (!apOldPointToFind || !apNewPoint)
        return false;

    if (Find(apNewPoint, afMaxDeltaSet))
        return false;


    TESRegionPoint* pPoint = Find(apOldPointToFind, afMaxDeltaFind);
    if (pPoint)
    {
        pPoint->Point.x = apNewPoint->Point.x;
        pPoint->Point.y = apNewPoint->Point.y;

        if (pPoint->Point.x < Minimums.x)
            Minimums.x = pPoint->Point.x;
        if (pPoint->Point.y < Minimums.y)
            Minimums.y = pPoint->Point.y;
        if (pPoint->Point.x > Maximums.x)
            Maximums.x = pPoint->Point.x;
        if (pPoint->Point.y > Maximums.y)
            Maximums.y = pPoint->Point.y;

        return true;
    }

    return false;
}
}   // namespace ns_TESRegionPointList_Move

// @f4 0x140297a40  shared/regions/TESRegionPointList.cpp:426
namespace ns_TESRegionPointList_Find {
struct TESRegionPoint {
    float Point_x;
    float Point_y;
};

struct TESRegionPointList {
    TESRegionPoint* m_item;
    TESRegionPointList* m_pkNext;
    uint64_t pLastScaleResult;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t iCount;
    TESRegionPoint* Find(TESRegionPoint* point, float tolerance);
};

TESRegionPoint* TESRegionPointList::Find(TESRegionPoint* apFind, float afMaxDelta)
{
    if (!apFind || iCount == 0)
        return 0;
    for (TESRegionPointList* node = this; node; node = node->m_pkNext) {
        if (node->m_item == apFind)
            return apFind;
    }
    if (!(afMaxDelta > 0.0f)) {
        for (TESRegionPointList* node = this; node; node = node->m_pkNext) {
            TESRegionPoint* p = node->m_item;
            if (p && apFind->Point_x == p->Point_x && apFind->Point_y == p->Point_y)
                return p;
        }
        return 0;
    }
    for (TESRegionPointList* node = this; node; node = node->m_pkNext) {
        TESRegionPoint* p = node->m_item;
        if (!(fabsf(apFind->Point_x - p->Point_x) > afMaxDelta) && !(fabsf(apFind->Point_y - p->Point_y) > afMaxDelta))
            return p;
    }
    return 0;
}
}   // namespace ns_TESRegionPointList_Find

// @f4 0x140297c10  shared/regions/TESRegionPointList.cpp:566
namespace ns_TESRegionPointList_IntersectsRect {
class TESRegionPoint {
public:
  NiPoint2 Point;
  TESRegionPoint();
  void Set(float x, float y) {
    Point.x = x;
    Point.y = y;
  }
  static bool LineSegmentsIntersect(const TESRegionPoint *,
                                    const TESRegionPoint *,
                                    const TESRegionPoint *,
                                    const TESRegionPoint *);
};
typedef BSSimpleList<TESRegionPoint *> PointNode;
class TESRegionPointList : public PointNode {
public:
  struct ScaleResult;
  ScaleResult *pLastScaleResult;
  bool bOwnsPointMemory;
  NiPoint2 Minimums, Maximums;
  unsigned iDistanceInsideAtMax, iCount;
  bool Validate(bool) const;
  bool IsInsideRegion(const TESRegionPoint *) const;
  bool IntersectsRect(const NiPoint2 &aRectMin, const NiPoint2 &aRectMax) const;
  bool SegmentIntersects(const TESRegionPoint *a,
                         const TESRegionPoint *b) const {
    if (iCount >= 3) {
      const PointNode *node = this;
      do {
        const PointNode *next = node->m_pkNext;
        if (!next)
          next = this;
        if (TESRegionPoint::LineSegmentsIntersect(a, b, node->m_item,
                                                  next->m_item))
          return true;
        node = next;
      } while (node != this);
    }
    return false;
  }
  float GetMinX() const {
    const PointNode *node = this;
    float result = FLT_MAX;
    float cached = Minimums.x;
    if (cached < result)
      return cached;
    for (; node && node->m_item; node = node->m_pkNext) {
      float coord = node->m_item->Point.x;
      if (coord < result)
        result = coord;
    }
    return result;
  }
  float GetMinY() const {
    const PointNode *node = this;
    float result = FLT_MAX;
    float cached = Minimums.y;
    if (cached < result)
      return cached;
    for (; node && node->m_item; node = node->m_pkNext) {
      float coord = node->m_item->Point.y;
      if (coord < result)
        result = coord;
    }
    return result;
  }
  float GetMaxX() const {
    const PointNode *node = this;
    float result = -FLT_MAX;
    float cached = Maximums.x;
    if (cached > result)
      return cached;
    for (; node && node->m_item; node = node->m_pkNext) {
      float coord = node->m_item->Point.x;
      if (coord > result)
        result = coord;
    }
    return result;
  }
  float GetMaxY() const {
    const PointNode *node = this;
    float result = -FLT_MAX;
    float cached = Maximums.y;
    if (cached > result)
      return cached;
    for (; node && node->m_item; node = node->m_pkNext) {
      float coord = node->m_item->Point.y;
      if (coord > result)
        result = coord;
    }
    return result;
  }
};

// src: PC_PDB_2019 0x140297c10
bool TESRegionPointList::IntersectsRect(const NiPoint2 &aRectMin,
                                        const NiPoint2 &aRectMax) const {
  bool intersects = false;
  if (Validate(true)) {
    TESRegionPoint test1, test2;
    int xMin = int(GetMinX()), xMax = int(GetMaxX());
    int yMin = int(GetMinY()), yMax = int(GetMaxY());
    float left = aRectMin.x, bottom = aRectMin.y;
    float right = aRectMax.x, top = aRectMax.y;
    if (xMin >= left && xMax < right && yMin >= bottom && yMax < top) {
      intersects = true;
    } else {
      test1.Set((left + right) * 0.5f, (bottom + top) * 0.5f);
      if (IsInsideRegion(&test1)) {
        intersects = true;
      } else {

        test1.Set(left, bottom);
        test2.Set(right - 0.001f, bottom);
        if (SegmentIntersects(&test1, &test2)) {
          intersects = true;
        } else {

          test1.Set(left, bottom);
          test2.Set(left, top - 0.001f);
          if (SegmentIntersects(&test1, &test2)) {
            intersects = true;
          } else {
            test1.Set(right - 0.001f, bottom);
            test2.Set(right - 0.001f, top - 0.001f);
            if (SegmentIntersects(&test1, &test2)) {
              intersects = true;
            } else {
              test1.Set(left, top - 0.001f);
              test2.Set(right - 0.001f, top - 0.001f);
              if (SegmentIntersects(&test1, &test2))
                intersects = true;
            }
          }
        }
      }
    }
  }
  return intersects;
}
}   // namespace ns_TESRegionPointList_IntersectsRect

// @f4 0x1402982e0  shared/regions/TESRegionPointList.cpp:782



__forceinline float TESRegionPointList::GetMinX() const
{
    float fMinX = FLT_MAX;
    const BSSimpleList<TESRegionPoint*>* pNode = this;
    if (Minimums.x < fMinX)
        return Minimums.x;

    while (pNode)
    {
        const TESRegionPoint* pPoint = pNode->m_item;
        if (!pPoint)
            break;
        if (pPoint->Point.x < fMinX)
            fMinX = pPoint->Point.x;
        pNode = pNode->m_pkNext;
    }
    return fMinX;
}

__forceinline float TESRegionPointList::GetMaxX() const
{
    float fMaxX = -FLT_MAX;
    const BSSimpleList<TESRegionPoint*>* pNode = this;
    if (Maximums.x > fMaxX)
        return Maximums.x;

    while (pNode)
    {
        const TESRegionPoint* pPoint = pNode->m_item;
        if (!pPoint)
            break;
        if (pPoint->Point.x > fMaxX)
            fMaxX = pPoint->Point.x;
        pNode = pNode->m_pkNext;
    }
    return fMaxX;
}

__forceinline float TESRegionPointList::GetMinY() const
{
    float fMinY = FLT_MAX;
    const BSSimpleList<TESRegionPoint*>* pNode = this;
    if (Minimums.y < fMinY)
        return Minimums.y;

    while (pNode)
    {
        const TESRegionPoint* pPoint = pNode->m_item;
        if (!pPoint)
            break;
        if (pPoint->Point.y < fMinY)
            fMinY = pPoint->Point.y;
        pNode = pNode->m_pkNext;
    }
    return fMinY;
}

__forceinline float TESRegionPointList::GetMaxY() const
{
    float fMaxY = -FLT_MAX;
    const BSSimpleList<TESRegionPoint*>* pNode = this;
    if (Maximums.y > fMaxY)
        return Maximums.y;

    while (pNode)
    {
        const TESRegionPoint* pPoint = pNode->m_item;
        if (!pPoint)
            break;
        if (pPoint->Point.y > fMaxY)
            fMaxY = pPoint->Point.y;
        pNode = pNode->m_pkNext;
    }
    return fMaxY;
}

// src: PC_PDB_2019 0x1402982e0
bool TESRegionPointList::IsInsideRegion(const TESRegionPoint* apTest) const
{
    int iCrossings = 0;

    if (!apTest || iCount < 3)
        return false;

    const float fTestX = apTest->Point.x;
    const float fTestY = apTest->Point.y;

    if (fTestX < GetMinX() || fTestX > GetMaxX() ||
        fTestY < GetMinY() || fTestY > GetMaxY())
        return false;

    const BSSimpleList<TESRegionPoint*>* pNode = this;
    const BSSimpleList<TESRegionPoint*>* pNext;
    do
    {
        pNext = pNode->m_pkNext;
        if (!pNext)
            pNext = this;
        const TESRegionPoint* pVertex1 = pNode->m_item;
        const TESRegionPoint* pVertex2 = pNext->m_item;

        const float fX1 = pVertex1->Point.x;
        const float fX2 = pVertex2->Point.x;

        if ((fX1 > fTestX && fX2 > fTestX) ||
            ((fX1 > fTestX || fX2 > fTestX) &&
             TESRegionPoint::XIntercept(pVertex1, pVertex2, fTestY) > fTestX))
        {
            const float fY1 = pVertex1->Point.y;
            const float fY2 = pVertex2->Point.y;

            if ((fY1 > fTestY && fTestY >= fY2) ||
                (fY1 <= fTestY && fTestY < fY2))
                ++iCrossings;
        }

        pNode = pNext;
    } while (pNode != this);

    return iCrossings % 2 ? true : false;
}

// @f4 0x1402984f0  shared/regions/TESRegionPointList.cpp:846
namespace ns_TESRegionPointList_GetScaleBasedOnLocation {
class TESRegionPoint {
public:
  NiPoint2 Point;
  TESRegionPoint() throw();
  bool operator==(const TESRegionPoint &) const;
  float GetDistanceSquared(const TESRegionPoint *) const;
  float GetDistance(const TESRegionPoint *) const;
  TESRegionPoint *Copy(TESRegionPoint *) const;
};
class TESRegionPointList : public BSSimpleList<TESRegionPoint *> {
public:
  struct ScaleResult : TESRegionPoint {
    float distance, scale;
  };
  ScaleResult *pLastScaleResult;
  bool IsInsideRegion(const TESRegionPoint *) const;
  float GetScaleBasedOnLocation(const TESRegionPoint *, float);
};
extern void operator_delete_BGSAIWorldLocation(void *);
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);
inline bool closeDistance(float a, float b) {
  if (a > b)
    return a - b < 0.001f;
  return b - a < 0.001f;
}
// src: PC_PDB_2019 0x1402984f0
float TESRegionPointList::GetScaleBasedOnLocation(const TESRegionPoint *apTest,
                                                  float afDistInsideAtMax) {
  bool wrapped = false;
  if (pLastScaleResult && apTest) {
    float prev = pLastScaleResult->distance;
    if (closeDistance(afDistInsideAtMax, prev) && *apTest == *pLastScaleResult)
      return pLastScaleResult->scale;
  }
  bool inside = IsInsideRegion(apTest);
  if (!apTest || !inside)
    return 0.0f;
  float scale = 1.0f;
  if (afDistInsideAtMax < 1.0f)
    return scale;
  float nearest = FLT_MAX;
  BSSimpleList<TESRegionPoint *> *current = this;
  do {
    BSSimpleList<TESRegionPoint *> *next = current->m_pkNext;
    if (!next) {
      next = this;
      wrapped = true;
    }
    float first = apTest->GetDistanceSquared(current->m_item);
    float second = apTest->GetDistanceSquared(next->m_item);
    float length = current->m_item->GetDistance(next->m_item);
    float square = current->m_item->GetDistanceSquared(next->m_item);
    float along = (square - second + first) / (2.0f * length);
    float distance;
    if (along >= length)
      distance = second;
    else if (along <= 0)
      distance = first;
    else
      distance = first - along * along;
    if (distance < nearest)
      nearest = distance;
    current = next;
  } while (!wrapped);
  float distance = sqrtf(nearest);
  if (distance < afDistInsideAtMax)
    scale = distance / afDistInsideAtMax;
  if (pLastScaleResult)
    operator_delete_BGSAIWorldLocation(pLastScaleResult);
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  ScaleResult *result = static_cast<ScaleResult *>(
      MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ScaleResult), 0, false));
  result = new (result) ScaleResult;
  pLastScaleResult = result;
  apTest->Copy(result);
  pLastScaleResult->distance = afDistInsideAtMax;
  pLastScaleResult->scale = scale;
  return scale;
}
}   // namespace ns_TESRegionPointList_GetScaleBasedOnLocation

// @f4 0x140298780  shared/regions/TESRegionPointList.cpp:916
namespace ns_TESRegionPointList_GetNearestPoint {
struct Point;

// Singly linked list node (BSSimpleList<Point*>): the item, then the next node.
struct TESRegionPointList
{
    Point* m_item;
    TESRegionPointList* m_pkNext;  // 0x08
};

extern const float real_7f7fffff;

float TESRegionPoint_GetDistanceSquared(Point* from, Point* to);

// Returns the listed point closest to target (other than target itself), or null.
Point* TESRegionPointList_GetNearestPoint(const TESRegionPointList* node, Point* apTest)
{
    Point* closest = 0;
    float closestDistance = real_7f7fffff;
    if (!apTest)
        return 0;
    for (; node && node->m_item; node = node->m_pkNext)
    {
        if (node->m_item != apTest)
        {
            float distance = TESRegionPoint_GetDistanceSquared(node->m_item, apTest);
            if (distance < closestDistance)
            {
                closest = node->m_item;
                closestDistance = distance;
            }
        }
    }
    return closest;
}
}   // namespace ns_TESRegionPointList_GetNearestPoint

// @f4 0x140298890  shared/regions/TESRegionPointList.cpp:981
namespace ns_TESRegionPointList_CalcDistanceToPoint {
extern float real_7f7fffff;
extern float real_40000000;

float TESRegionPoint_GetDistanceSquared(void* first, void* second);
float TESRegionPoint_GetDistance(void* first, void* second);

    struct TESRegionPointList { void* unk00; TESRegionPointList* unk08;
    float CalcDistanceToPoint(void* observer);
};

float TESRegionPointList::CalcDistanceToPoint(void* apTest)
{
    float best = real_7f7fffff;
    float two = real_40000000;
    bool wrapped = false;
    TESRegionPointList* current = this;
    do
    {
        TESRegionPointList* next = current->unk08;
        if (next == 0) { next = this; wrapped = true; }
        float da = TESRegionPoint_GetDistanceSquared(apTest, current->unk00);
        float db = TESRegionPoint_GetDistanceSquared(apTest, next->unk00);
        float len = TESRegionPoint_GetDistance(current->unk00, next->unk00);
        float lensq = TESRegionPoint_GetDistanceSquared(current->unk00, next->unk00);
        float proj = (lensq - db + da) / (len * two);
        float mn = da;
        if (!(proj < len)) mn = db;
        else if (!(proj > 0.0f)) mn = da;
        else mn = da - proj * proj;
        if (mn < best) best = mn;
        current = next;
    } while (!wrapped);
    return sqrtf(best);
}
}   // namespace ns_TESRegionPointList_CalcDistanceToPoint
