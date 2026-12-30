#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "BSPathingLocation.h"
#include <float.h>
#include <intrin.h>

extern const NiPoint3 NiPoint3_INFINITY_POINT3;

typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> CellPtr;

extern const CellPtr& BSPathingLocation_GetCell(const BSPathingLocation*);
// The location constructors return the initialized object for the following assignment.
extern BSPathingLocation* BSPathingLocation_ctor(BSPathingLocation*);
extern BSPathingLocation* BSPathingLocation_ctor_BSTSmartPointer(BSPathingLocation*, const NiPoint3&, const CellPtr&);
extern BSPathingLocation& BSPathingLocation_operator_assign(BSPathingLocation*, const BSPathingLocation&);
extern void BSPathingLocation_dtor(BSPathingLocation*);

class BSPathingCell {
public:
  virtual ~BSPathingCell();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void unresolved_vfunc_8();
  virtual void unresolved_vfunc_9();
  virtual void unresolved_vfunc_10();
  virtual bool IsSameCell(const CellPtr &) const;
  bool Matches(const BSPathingLocation &loc) const;
  long refCount;
};

inline bool BSPathingCell::Matches(const BSPathingLocation &loc) const {
  return IsSameCell(BSPathingLocation_GetCell(&loc));
}

class BSPathing {
public:
  virtual ~BSPathing();
  virtual bool FindCell(const NiPoint3 &, const CellPtr &, CellPtr &);
};

extern BSPathing *BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;

class BSNavmeshMath {
public:
  static void ProjectPointOntoSegment(const NiPoint3 &, const NiPoint3 &,
                                      const NiPoint3 &, float &,
                                      NiPoint3 &);
};

class MovementMessage;
class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
  MovementMessage* spActionAtNode;
  const BSPathingLocation& GetLocation() const { return Location; }
};

template <class Node, int N> class BSTSmallArray;

template <> class BSTSmallArray<BSVirtualPathingNode, 2> {
  typedef BSVirtualPathingNode Node;
public:
  unsigned capacity;
  union {
    Node *heap;
    unsigned char local[sizeof(Node) * 2];
  } storage;
  unsigned size;

  bool local() const { return (capacity >> 31) != 0; }
  Node* localBuffer() {
    return reinterpret_cast<Node*>(storage.local);
  }
  bool empty() const { return size == 0; }
  unsigned GetSize() const { return size; }
  Node &operator[](unsigned i) { return GetAt(i); }
  Node &GetAt(unsigned i) {
    Node* nodes = data();
    return nodes[i];
  }
  Node* data() {
    return local() ? localBuffer() : storage.heap;
  }
};

class BSPathingSolution {
public:
  unsigned refCount;
  BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
  const BSPathingLocation& GetVirtualLocation(unsigned i) {
    return GetVirtualNode(i)->GetLocation();
  }
  unsigned GetVirtualNodeCount() const { return VirtualPathingNodes.GetSize(); }
  BSVirtualPathingNode* GetVirtualNode(unsigned i) { return &VirtualPathingNodes[i]; }
  const NiPoint3& GetVirtualPoint(unsigned i) {
    return GetVirtualLocation(i).Location;
  }
  bool InCell(unsigned i, const BSPathingLocation& location) {
    const BSPathingLocation& node = GetVirtualLocation(i);
    return BSPathingLocation_GetCell(&node).pPtr->Matches(location);
  }

  bool FindClosestPointOnVirtualPath(BSPathingLocation &, BSPathingLocation &,
                                     float &);
};

static inline float DistanceSquared(const NiPoint3& a, const NiPoint3& b) {
  const NiPoint3 delta = a - b;
  return delta.Dot(delta);
}

struct ScopedCell : CellPtr {
  ScopedCell() { pPtr = 0; }
  ~ScopedCell() {
    BSPathingCell* cell = pPtr;
    if (cell && !_InterlockedDecrement(&cell->refCount))
      delete cell;
  }
};

struct ScopedLocation : BSPathingLocation {
  ScopedLocation() { BSPathingLocation_ctor(this); }
  ~ScopedLocation() { BSPathingLocation_dtor(this); }
};

// src: PC_PDB_2019 0x14249e3b0
bool BSPathingSolution::FindClosestPointOnVirtualPath(
    BSPathingLocation &arLocation, BSPathingLocation &arRetClosestPoint,
    float &arfRetParameter) {
  if (VirtualPathingNodes.empty() || !BSPathingLocation_GetCell(&arLocation).pPtr)
    return false;
  float bestDistance = FLT_MAX, bestParameter = FLT_MAX;
  ScopedLocation closestPointLocation;
  unsigned next = 0;
  while (next < GetVirtualNodeCount()) {
    unsigned first = ~0u;
    for (; next < GetVirtualNodeCount() && first == ~0u; ++next) {
      if (InCell(next, arLocation))
        first = next;
    }
    if (first == ~0u) {
      next = GetVirtualNodeCount();
      continue;
    }
    unsigned last = ~0u;
    for (next = first + 1; next < GetVirtualNodeCount() && last == ~0u;
         ++next) {
      if (!InCell(next, arLocation))
        last = next - 1;
    }
    if (last == ~0u)
      last = GetVirtualNodeCount() - 1;
    if (first < last) {
      for (unsigned i = first; i < last; ++i) {
        const NiPoint3 &start = GetVirtualPoint(i);
        const NiPoint3 &end = GetVirtualPoint(i + 1);
        NiPoint3 retPoint = NiPoint3_INFINITY_POINT3;
        float fsegmentPercent = FLT_MAX;
        BSNavmeshMath::ProjectPointOntoSegment(arLocation.Location,
                                               start, end,
                                               fsegmentPercent, retPoint);
        float distance = DistanceSquared(retPoint, arLocation.Location);
        ScopedCell spcell;
        if (distance < bestDistance) {
          BSPathing *pathing = BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;
          if (pathing->FindCell(retPoint,
                                BSPathingLocation_GetCell(&GetVirtualLocation(i)),
                                spcell)) {
            bestDistance = distance;
            bestParameter = i + fsegmentPercent;
            BSPathingLocation projected;
            BSPathingLocation_operator_assign(&closestPointLocation, *BSPathingLocation_ctor_BSTSmartPointer(&projected, retPoint, spcell));
            BSPathingLocation_dtor(&projected);
          }
        }
      }
    } else {
      const NiPoint3 &nodePos = GetVirtualPoint(first);
      float distance = DistanceSquared(nodePos, arLocation.Location);
      if (distance < bestDistance) {
        bestDistance = distance;
        BSPathingLocation_operator_assign(&closestPointLocation, GetVirtualLocation(first));
        bestParameter = float(first);
      }
    }
    next = last + 1;
  }
  bool found;
  if (bestDistance != FLT_MAX) {
    found = true;
    BSPathingLocation_operator_assign(&arRetClosestPoint, closestPointLocation);
    arfRetParameter = bestParameter;
  } else {
    found = false;
  }
  return found;
}
