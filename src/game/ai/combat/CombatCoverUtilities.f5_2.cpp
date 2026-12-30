// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "AITimeStamp.h"
#include "BSTArray_inst.h"
#include "Setting.h"
#include "shared/CombatRange.h"
#include "shared/CombatCoverEdgeLocation.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"

// @f4 0x14100e430  game/ai/combat/CombatCoverUtilities.cpp:1352
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatCoverUtilities_CheckCoverEdge_CombatNavmeshCoverEdge {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
class BSNavmesh;
struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavmesh;
  unsigned short usTriangle;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
  int iEdge;
};
class CombatNavmeshCoverEdge {
public:
  NiPoint3 VertexArray[2];
  BSFastNavmeshEdgeHandle hEdge;
  unsigned uiCoverKey;
  unsigned short usCoverEdgeIndex;
};
class BSNavmeshInfo;
struct BSNavmeshTriangleHandle {
  const BSNavmeshInfo *pNavmeshInfo;
  unsigned short usTriangle;
};
struct BSNavmeshEdgeHandle : BSNavmeshTriangleHandle {
  int iEdge;
};
class CombatCoverEdge {
public:
  BSNavmeshEdgeHandle hEdge;
  NiPoint3 VertexArray[2], Normal, EdgeVector;
  float fLength;
  unsigned uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};
class CombatCoverEdgeSegment {
public:
  int eType;
  short sIndex, sFlags;
  float fStart, fEnd;
  float fOffsetArray[2];
};
class CombatCoverSearchData {
public:
  unsigned hActor;
  int Flags;
  CombatRange OptimalRange;
  CombatRange MaximumRange;
  float fActorRadius, fActorHighAttackOffset, fActorLowAttackOffset,
      fActorSpeed;
  unsigned char ucActorMinCoverHeight, ucActorVeryLowCoverHeight;
  unsigned char ucActorLowCoverHeight, ucActorLowNarrowCoverHeight;
  unsigned char ucActorMidCoverHeight, ucActorHighCoverHeight;
  unsigned char ucActorStandCoverHeight, ucActorCrouchCoverHeight;
  NiPoint3 ActorLocation;
  NiPoint3 ThreatLocation;
  NiPoint3 ThreatAimLocation;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> SecondaryThreatArray;
  class CombatAimController *spAimController;
};
class CombatObject {
public:
  virtual ~CombatObject();
  unsigned int uiRefCount;
};
class CombatCoverSearch : public CombatObject {
public:
  CombatCoverSearchData SearchData;
  BSTArray<CombatCoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;
  BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator> CoverEdgeSegmentArray;
  BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>
      CoverEdgeLocationArray;
  unsigned char CoverKeySet[48], CoverLocationKeySet[48];
  class CombatCoverSearchResult *pCoverSearchResult;
  const class CombatPathingRequest *pRequest;
  class CombatPathingSearchArea *spSearchArea;
  int eResult;
  NiPoint3 CoverLocation;
  NiPoint3 CurrentLocation;
  float fCurrentDistance, fCurrentCoverOffset;
};
extern SettingT<GameSettingCollection> fCombatCoverMidPointMaxRangeBuffer;
extern SettingT<GameSettingCollection> fCombatCoverObstacleMovedTime;
extern float AITimer_fTimer;
extern bool CombatCoverSearch_CheckCoverKey(const CombatCoverSearch *, unsigned);
extern void CombatCoverSearch_AddCoverKey(CombatCoverSearch *, unsigned);
extern bool CombatNavmeshCoverEdge_CheckThreatDirection(const CombatNavmeshCoverEdge *, const NiPoint3 &);
extern bool BSNavmesh_IsCoverEdgeDynamic(const BSNavmesh *, unsigned short);
// The caller passes the timestamp result buffer first and reads it through the
// returned pointer.
extern AITimeStamp *CombatCoverUtilities_GetDynamicCoverUpdateTimeStamp(AITimeStamp *, const BSNavmesh *,
                                  unsigned short);
struct SegmentArray;
// The fourth argument references the small array with space for sixteen edge
// segments.
extern bool CombatCoverUtilities_FindCoverEdgeSegments(const CombatCoverSearchData &,
                          const CombatNavmeshCoverEdge &, CombatCoverEdge &,
                          SegmentArray &);
extern bool CombatCoverUtilities_CheckCoverEdgeSegment(const CombatCoverEdge &,
                          const CombatCoverEdgeSegment &, CombatCoverSearch *);
struct SegmentStorage;
// Deallocation receives the allocator at the start of the segment storage.
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SegmentStorage *);
// The base constructor and destructor receive the size subobject after the
// inline buffer.
extern void BSTArrayBase_ctor(BSTArrayBase *), BSTArrayBase_dtor(BSTArrayBase *);
struct SegmentStorage {
  unsigned capacity : 31, local : 1;
  union {
    CombatCoverEdgeSegment *heap;
    CombatCoverEdgeSegment small[16];
  };
  SegmentStorage() {
    capacity = 0;
    local = 1;
  }
  CombatCoverEdgeSegment *data() { return local ? small : heap; }
};
struct SegmentArray : SegmentStorage, BSTArrayBase {
  SegmentArray() { BSTArrayBase_ctor(this); }
  ~SegmentArray() {
    if (local || heap) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  struct Iterator {
    CombatCoverEdgeSegment *p;
    Iterator(CombatCoverEdgeSegment *e) : p(e) {}
    void operator++() { ++p; }
    bool operator!=(const Iterator &other) const { return p != other.p; }
    CombatCoverEdgeSegment &operator*() const { return *p; }
  };
  Iterator begin() { return !size ? 0 : data(); }
  Iterator end() { return !size ? 0 : data() + size; }
};
class CombatCoverUtilities {
protected:
  static bool CheckCoverEdge(const CombatNavmeshCoverEdge &,
                             CombatCoverSearch *);
};
// src: PC_PDB_2019 0x14100e430
bool CombatCoverUtilities::CheckCoverEdge(
    const CombatNavmeshCoverEdge &arNavmeshEdge,
    CombatCoverSearch *apCoverSearch) {
  AITimeStamp update;
  enum Result {
    NoCover = 0,
    NoSegments = 3,
    OutOfRange = 4,
    WrongDirection = 5,
    ObstacleMoved = 6,
    FoundCover = 21
  };
  Result result = NoCover;
  if (!CombatCoverSearch_CheckCoverKey(apCoverSearch, arNavmeshEdge.uiCoverKey)) {
    CombatCoverSearch_AddCoverKey(apCoverSearch, arNavmeshEdge.uiCoverKey);
    const CombatCoverSearchData &data = apCoverSearch->SearchData;
    const NiPoint3 &threat = data.ThreatLocation;
    const NiPoint3 midpoint =
        (arNavmeshEdge.VertexArray[0] + arNavmeshEdge.VertexArray[1]) * 0.5f;
    const NiPoint3 delta = midpoint - threat;
    const float squared = delta.Dot(delta);
    const CombatRange &range = data.MaximumRange;
    const float maximum =
        range.fMaxRange + fCombatCoverMidPointMaxRangeBuffer.Float();
    if (squared < range.fMinRange * range.fMinRange ||
        squared > maximum * maximum)
      result = OutOfRange;
    else if (!CombatNavmeshCoverEdge_CheckThreatDirection(&arNavmeshEdge, threat))
      result = WrongDirection;
    else if (BSNavmesh_IsCoverEdgeDynamic(arNavmeshEdge.hEdge.pNavmesh,
                           arNavmeshEdge.usCoverEdgeIndex) &&
             AITimer_fTimer - CombatCoverUtilities_GetDynamicCoverUpdateTimeStamp(&update,
                                           arNavmeshEdge.hEdge.pNavmesh,
                                           arNavmeshEdge.hEdge.usTriangle)
                                 ->fTimeStamp <
                 fCombatCoverObstacleMovedTime.uValue.f)
      result = ObstacleMoved;
    else {
      CombatCoverEdge coverEdge;
      SegmentArray coverEdgeSegmentArray;
      if (!CombatCoverUtilities_FindCoverEdgeSegments(data, arNavmeshEdge, coverEdge, coverEdgeSegmentArray))
        result = NoSegments;
      else {
        const float offset = coverEdge.EdgeVector.Dot(
            apCoverSearch->CurrentLocation - coverEdge.VertexArray[0]);
        apCoverSearch->fCurrentCoverOffset = offset > coverEdge.fLength
                                                 ? coverEdge.fLength
                                             : offset < 0.0f ? 0.0f
                                                             : offset;
        for (auto &segment : coverEdgeSegmentArray)
          if (CombatCoverUtilities_CheckCoverEdgeSegment(coverEdge, segment, apCoverSearch))
            result = FoundCover;
      }
    }
  }
  return result == FoundCover;
}
}   // namespace ns_CombatCoverUtilities_CheckCoverEdge_CombatNavmeshCoverEdge
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14100e8e0  game/ai/combat/CombatCoverUtilities.cpp:1901
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatCoverUtilities_FindConnectedCoverLocations_CombatNavmeshCoverEdge {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
class BSNavmesh;
struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavmesh;
  unsigned short usTriangle;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
  int iEdge;
};
class CombatNavmeshCoverEdge {
public:
  NiPoint3 VertexArray[2];
  BSFastNavmeshEdgeHandle hEdge;
  unsigned uiCoverKey;
  unsigned short usCoverEdgeIndex;
};
class BSNavmeshInfo;
struct BSNavmeshTriangleHandle {
  const BSNavmeshInfo *pNavmeshInfo;
  unsigned short usTriangle;
};
struct BSNavmeshEdgeHandle : BSNavmeshTriangleHandle {
  int iEdge;
};
class CombatCoverEdge {
public:
  BSNavmeshEdgeHandle hEdge;
  NiPoint3 VertexArray[2], Normal, EdgeVector;
  float fLength;
  unsigned uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};
class CombatCoverEdgeSegment {
public:
  int eType;
  unsigned char ucHeight, ucMaxHeight;
  short sFlags;
  float fStart, fEnd;
  float fOffsetArray[2];
};
class CombatCoverSearchData {
public:
  unsigned hActor;
  int Flags;
  CombatRange OptimalRange;
  CombatRange MaximumRange;
  float fActorRadius, fActorHighAttackOffset, fActorLowAttackOffset,
      fActorSpeed;
  unsigned char ucActorMinCoverHeight, ucActorVeryLowCoverHeight;
  unsigned char ucActorLowCoverHeight, ucActorLowNarrowCoverHeight;
  unsigned char ucActorMidCoverHeight, ucActorHighCoverHeight;
  unsigned char ucActorStandCoverHeight, ucActorCrouchCoverHeight;
  NiPoint3 ActorLocation;
  NiPoint3 ThreatLocation;
  NiPoint3 ThreatAimLocation;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> SecondaryThreatArray;
  class CombatAimController *spAimController;
};
class CombatObject {
public:
  virtual ~CombatObject();
  unsigned int uiRefCount;
};
class CombatCoverSearch : public CombatObject {
public:
  CombatCoverSearchData SearchData;
  BSTArray<CombatCoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;
  BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator> CoverEdgeSegmentArray;
  BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>
      CoverEdgeLocationArray;
  unsigned char CoverKeySet[48], CoverLocationKeySet[48];
  class CombatCoverSearchResult *pCoverSearchResult;
  const class CombatPathingRequest *pRequest;
  class CombatPathingSearchArea *spSearchArea;
  int eResult;
  NiPoint3 CoverLocation;
  NiPoint3 CurrentLocation;
  float fCurrentDistance, fCurrentCoverOffset;
};
extern SettingT<GameSettingCollection> fCombatCoverMidPointMaxRangeBuffer;
class CombatCoverMap;
class BSNavmeshCoverEdge;
template <class T, int N> class BSTSmallArray;
class CombatCoverLocation;
class CombatCoverSegment {
public:
  static float ClipStart(float original, float limit) {
    const float result = original > limit ? original : limit;
    return result;
  }
  static float ClipEnd(float original, float limit) {
    const float result = original < limit ? original : limit;
    return result;
  }
  CombatCoverLocation *pCoverLocation;
  float fStart, fEnd;
};
extern bool CombatNavmeshCoverEdge_CheckThreatDirection(CombatNavmeshCoverEdge const *self,
                          NiPoint3 const &arThreatLocation);
extern bool CombatCoverUtilities_FindCoverEdgeSegments(
    class CombatCoverSearchData const &arSearchData,
    class CombatNavmeshCoverEdge const &arNavmeshEdge,
    class CombatCoverEdge &arCoverEdge,
    BSTSmallArray<CombatCoverEdgeSegment, 16> &arCoverEdgeSegmentArray);
extern void CombatCoverMap_FindUnreservedSegment(CombatCoverMap const *self,
                          class CombatCoverEdge const &arCoverEdge,
                          float afOffset, class CombatCoverSegment &arSegment);
extern void CombatCoverUtilities_ClipCoverSegment(class CombatCoverEdge const &arCoverEdge,
                          float afOffset, unsigned char aucMinHeight,
                          class CombatCoverSegment &arSegment);
extern class BSNavmeshCoverEdge const &
BSNavmesh_QCoverEdge(BSNavmesh const *self, unsigned short ausCoverEdgeIndex);
extern float BSNavmeshCoverUtilities_GetVertexPosition(class BSNavmeshCoverEdge const &arCoverEdge,
                           unsigned int auiDirection);
extern bool CombatCoverSegment_CheckOverlap(CombatCoverSegment const *self,
                          class CombatCoverSegment const &arSegment);
extern bool
CombatCoverMap_FindCoverReservations(CombatCoverMap const *self,
              class CombatCoverEdge const &arCoverEdge,
              class CombatCoverEdgeSegment const &arCoverEdgeSegment,
              class CombatCoverSearch const *apCoverSearch,
              BSTSmallArray<float, 32> &arOffsetArray);
extern bool CombatCoverSegment_CheckOffset(CombatCoverSegment const *self, float afOffset);
extern class CombatCoverEdgeLocation const &
CombatCoverSearch_AddCoverEdgeLocation(CombatCoverSearch *self, class CombatCoverEdge const &arCoverEdge,
              class CombatCoverEdgeSegment const &arCoverEdgeSegment,
              float afCoverOffset);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *self);
// The array base follows each embedded buffer. Its constructor runs after the
// capacity bits are set.
extern void BSTArrayBase_ctor(BSTArrayBase *), BSTArrayBase_dtor(BSTArrayBase *);
extern CombatCoverMap *BSTSingletonSDMBase_pinstanceS_CombatCoverMap;
extern unsigned uioffset_CombatCoverUtilities_3, S29_CombatCoverUtilities, uioffset_CombatCoverUtilities, S27_CombatCoverUtilities;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];

template <class T, unsigned N> struct SmallStorage {
  unsigned capacity : 31, local : 1;
  union {
    T *heap;
    unsigned char small[sizeof(T) * N];
  };
  SmallStorage() {
    capacity = 0;
    local = 1;
  }
  T *data() { return local ? reinterpret_cast<T *>(small) : heap; }
};
template <class T, int N>
class BSTSmallArray : public BSTArray<T, SmallStorage<T, N>> {
public:
  BSTSmallArray() { BSTArrayBase_ctor(this); }
  ~BSTSmallArray() {
    if (local || heap) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(reinterpret_cast<BSTSmallArrayHeapAllocatorCore *>(this));
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  struct Iterator {
    T *ptr;
    Iterator(T *p) : ptr(p) {}
    T &operator*() const { return *ptr; }
    void operator++() { ++ptr; }
    bool operator!=(const Iterator &r) const { return ptr != r.ptr; }
  };
  Iterator begin() { return !size ? 0 : data(); }
  Iterator end() { return !size ? 0 : data() + size; }
  __forceinline void Add(CombatCoverEdgeLocation key, float distance,
                         float travelled, unsigned char direction) {
    // The allocator temporarily borrows the array and resets its table after
    // growth.
    struct Functor {
      const void **vtable;
      SmallStorage<T, N> *alloc;
    };
    Functor functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_vftable, this};
    unsigned i = AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (i != ~0u) {
      T *dest = data() + i;
      if (dest) {
        dest->key = key;
        dest->fDistance = travelled + distance;
        dest->direction = direction;
      }
    }
  }
};

class CombatConnectedCoverLocation {
public:
  CombatCoverEdgeLocation key;
  float fDistance;
  unsigned char direction;
};
// The low two bits of a reservation offset carry its direction.
union CoverOffset {
  float value;
  unsigned char bytes[4];
  bool HasDirection() const {
    if (!(S29_CombatCoverUtilities & 1)) {
      S29_CombatCoverUtilities |= 1;
      uioffset_CombatCoverUtilities_3 = 0;
    }
    return (bytes[uioffset_CombatCoverUtilities_3] & 2) != 0;
  }
  void SetDirection(unsigned char direction) {
    if (!(S27_CombatCoverUtilities & 1)) {
      S27_CombatCoverUtilities |= 1;
      uioffset_CombatCoverUtilities = 0;
    }
    bytes[uioffset_CombatCoverUtilities] &= ~3;
    bytes[uioffset_CombatCoverUtilities] |= direction;
  }
};

static inline float VertexOffset(const BSNavmesh *mesh, unsigned short index,
                                 unsigned direction, float length) {
  return BSNavmeshCoverUtilities_GetVertexPosition(BSNavmesh_QCoverEdge(mesh, index), direction) * length;
}

static inline float OffsetDistance(float current, float offset,
                                   unsigned direction) {
  const float distance = !direction ? current - offset : offset - current;
  return distance;
}
class CombatCoverUtilities {
protected:
  static unsigned FindConnectedCoverLocations(
      const CombatNavmeshCoverEdge &, CombatCoverSearch *, unsigned short,
      unsigned short, unsigned char,
      BSTSmallArray<CombatConnectedCoverLocation, 16> &);
};

// src: PC_PDB_2019 0x14100e8e0
unsigned CombatCoverUtilities::FindConnectedCoverLocations(
    const CombatNavmeshCoverEdge &arNavmeshEdge,
    CombatCoverSearch *apCoverSearch, unsigned short ausCoverIndexStart,
    unsigned short ausCoverIndexEnd, unsigned char aucMinHeight,
    BSTSmallArray<CombatConnectedCoverLocation, 16>
        &arConnectedCoverLocationArray) {
  const CombatCoverSearchData &data = apCoverSearch->SearchData;
  const NiPoint3 &threat = data.ThreatLocation;
  const NiPoint3 midpoint =
      (arNavmeshEdge.VertexArray[0] + arNavmeshEdge.VertexArray[1]) * 0.5f;
  const NiPoint3 delta = midpoint - threat;
  const float squared = delta.Dot(delta);
  const float maximum =
      data.MaximumRange.fMaxRange + fCombatCoverMidPointMaxRangeBuffer.Float();
  unsigned result = 0;
  if (!(squared < data.MaximumRange.fMinRange * data.MaximumRange.fMinRange ||
        squared > maximum * maximum) &&
      CombatNavmeshCoverEdge_CheckThreatDirection(&arNavmeshEdge, threat)) {
    CombatCoverEdge coverEdge;
    BSTSmallArray<CombatCoverEdgeSegment, 16> coverEdgeSegmentArray;
    if (CombatCoverUtilities_FindCoverEdgeSegments(data, arNavmeshEdge, coverEdge, coverEdgeSegmentArray)) {
      unsigned char height = 255;
      for (auto &segment : coverEdgeSegmentArray) {
        const unsigned char candidate = segment.ucHeight;
        height = height < candidate ? height : candidate;
      }
      CombatCoverSegment validSegment;
      CombatCoverMap_FindUnreservedSegment(BSTSingletonSDMBase_pinstanceS_CombatCoverMap, coverEdge,
                    apCoverSearch->fCurrentCoverOffset, validSegment);
      if (height < aucMinHeight)
        CombatCoverUtilities_ClipCoverSegment(coverEdge, apCoverSearch->fCurrentCoverOffset,
                      aucMinHeight, validSegment);

      float start = ausCoverIndexStart > coverEdge.usCoverEdgeIndexArray[0]
                        ? VertexOffset(arNavmeshEdge.hEdge.pNavmesh,
                                       ausCoverIndexStart, 0, coverEdge.fLength)
                        : 0.0f;
      validSegment.fStart =
          CombatCoverSegment::ClipStart(validSegment.fStart, start);
      float end = ausCoverIndexEnd < coverEdge.usCoverEdgeIndexArray[1]
                      ? VertexOffset(arNavmeshEdge.hEdge.pNavmesh,
                                     ausCoverIndexEnd, 1, coverEdge.fLength)
                      : 3.402823466e38F;
      validSegment.fEnd = CombatCoverSegment::ClipEnd(validSegment.fEnd, end);
      float current = 0.0f;
      if (apCoverSearch->fCurrentCoverOffset > coverEdge.fLength)
        current = coverEdge.fLength;
      else if (apCoverSearch->fCurrentCoverOffset >= 0.0f)
        current = apCoverSearch->fCurrentCoverOffset;
      for (auto &segment : coverEdgeSegmentArray) {
        CombatCoverSegment bounds = {0, segment.fStart, segment.fEnd};
        if (CombatCoverSegment_CheckOverlap(&validSegment, bounds)) {
          BSTSmallArray<float, 32> offsetArray;
          CombatCoverMap_FindCoverReservations(BSTSingletonSDMBase_pinstanceS_CombatCoverMap, coverEdge, segment, apCoverSearch,
                        offsetArray);
          for (float offset : offsetArray) {
            CoverOffset fcoverOffset = {offset};
            if (CombatCoverSegment_CheckOffset(&validSegment, fcoverOffset.value)) {
              unsigned direction = current > fcoverOffset.value ? 0 : 1;
              CoverOffset tagged = {fcoverOffset.value};
              if (!tagged.HasDirection())
                fcoverOffset.SetDirection(
                    static_cast<unsigned char>(direction));
              const CombatCoverEdgeLocation &location = CombatCoverSearch_AddCoverEdgeLocation(
                  apCoverSearch, coverEdge, segment, fcoverOffset.value);
              float distance =
                  OffsetDistance(current, fcoverOffset.value, direction);
              arConnectedCoverLocationArray.Add(
                  location, distance, apCoverSearch->fCurrentDistance,
                  static_cast<unsigned char>(direction));
            }
          }
        }
      }
      result = (validSegment.fEnd >= coverEdge.fLength - 0.0001f ? 2 : 0) |
               (validSegment.fStart <= 0.0001f ? 1 : 0);
    }
  }
  return result;
}
}   // namespace ns_CombatCoverUtilities_FindConnectedCoverLocations_CombatNavmeshCoverEdge
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
