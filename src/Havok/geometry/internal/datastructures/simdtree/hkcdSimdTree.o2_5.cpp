// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/_RTL_CRITICAL_SECTION.h"

// @f4 0x14183a330  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:1431
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(_RTL_CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(_RTL_CRITICAL_SECTION *);

struct hkcdFourAabb {
  hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;

  __forceinline bool equal(const hkcdFourAabb &other) const {
    hkVector4fComparison samex;
    samex.setAnd(m_hx.equal(other.m_hx), m_lx.equal(other.m_lx));
    hkVector4fComparison samey;
    samey.setAnd(m_hy.equal(other.m_hy), m_ly.equal(other.m_ly));
    hkVector4fComparison samez;
    samez.setAnd(m_hz.equal(other.m_hz), m_lz.equal(other.m_lz));
    hkVector4fComparison same;
    same.setAnd(samey, samex);
    same.setAnd(same, samez);
    return same.allAreSet();
  }
};
struct hkcdSimdTree : public hkBaseObject {
  struct Node : hkcdFourAabb {
    hkUint32 m_data[4];
    __forceinline void clearChild(int child) {
      m_lx(child) = 3.40282e38f;
      m_hx(child) = -3.40282e38f;
      m_ly(child) = 3.40282e38f;
      m_hy(child) = -3.40282e38f;
      m_lz(child) = 3.40282e38f;
      m_hz(child) = -3.40282e38f;
      m_data[child] = 0;
    }
  };
  hkArray<Node> m_nodes;
};
struct hkcdDynamicSimdTree : public hkcdSimdTree {
  struct ThreadContext : public hkInplaceArray<int, 64> {};
  struct Location {
    unsigned m_node : 30, m_child : 2;
    void clear() {
      m_node = 0;
      m_child = 0;
    }
  };
  hkInplaceArray<int, 64> m_freeLeaves, m_freeNodes;
  hkArray<Location> m_nodesParents, m_leavesLocations;
  _RTL_CRITICAL_SECTION m_allocationLock;

  __forceinline int refitBranch(int nodeIndex) {
    Location parentLocation = m_nodesParents[nodeIndex];
    if (parentLocation.m_node) {
      Node *parentNode = &m_nodes[parentLocation.m_node];
      do {
        Node &current = *parentNode;
        const Node &child = m_nodes[current.m_data[parentLocation.m_child] >> 1];
        Node updatedParent = current;
        hkVector4fComparison childMask;
        childMask.set(static_cast<hkVector4ComparisonMask::Mask>(
            1 << parentLocation.m_child));
        Node childCompoundT;
        childCompoundT.m_lx.setAll(child.m_lx.horizontalMin<4>());
        childCompoundT.m_hx.setAll(child.m_hx.horizontalMax<4>());
        childCompoundT.m_ly.setAll(child.m_ly.horizontalMin<4>());
        childCompoundT.m_hy.setAll(child.m_hy.horizontalMax<4>());
        childCompoundT.m_lz.setAll(child.m_lz.horizontalMin<4>());
        childCompoundT.m_hz.setAll(child.m_hz.horizontalMax<4>());
        updatedParent.m_lx.setSelect(childMask, childCompoundT.m_lx, updatedParent.m_lx);
        updatedParent.m_hx.setSelect(childMask, childCompoundT.m_hx, updatedParent.m_hx);
        updatedParent.m_ly.setSelect(childMask, childCompoundT.m_ly, updatedParent.m_ly);
        updatedParent.m_hy.setSelect(childMask, childCompoundT.m_hy, updatedParent.m_hy);
        updatedParent.m_lz.setSelect(childMask, childCompoundT.m_lz, updatedParent.m_lz);
        updatedParent.m_hz.setSelect(childMask, childCompoundT.m_hz, updatedParent.m_hz);
        if (updatedParent.equal(current))
          return parentLocation.m_node;
        parentLocation = m_nodesParents[parentLocation.m_node];
        static_cast<hkcdFourAabb &>(current) = updatedParent;
        parentNode = &m_nodes[parentLocation.m_node];
      } while (parentLocation.m_node);
    }
    return nodeIndex;
  }
  int removeLeaf(int leaf, ThreadContext *threadContext);
};

// src: PC_PDB_2019 0x14183a330
int hkcdDynamicSimdTree::removeLeaf(int leaf, ThreadContext *threadContext) {
  Location &location = m_leavesLocations[leaf];
  int nodeIndex = location.m_node;
  if (!nodeIndex || nodeIndex == 0x0fffffff) {
    location.clear();
    return 1;
  }
  m_nodes[nodeIndex].clearChild(location.m_child);
  location.clear();
  Node *nodes = m_nodes.begin();
  Node *currentNode = &m_nodes[nodeIndex];
  Location parentLocation = m_nodesParents[nodeIndex];
  while (parentLocation.m_node) {
    Node &node = *currentNode;
    const hkIntVector data =
        *reinterpret_cast<const hkIntVector *>(node.m_data);
    int loneChildIndex = -1;
    const __m128i empty = _mm_cmpeq_epi32(_mm_setzero_si128(), data.m_quad);
    switch (_mm_movemask_ps(_mm_castsi128_ps(empty))) {
    case 7:
      loneChildIndex = 3;
      break;
    case 11:
      loneChildIndex = 2;
      break;
    case 13:
      loneChildIndex = 1;
      break;
    case 14:
      loneChildIndex = 0;
      break;
    case 15:
      break;
    default:
      // Multiple children end the collapse and share the refit exit.
      goto refit;
    }
    Node &parent = nodes[static_cast<int>(parentLocation.m_node)];
    if (loneChildIndex >= 0) {
      const int childIndex = loneChildIndex;
      hkUint32 child = node.m_data[childIndex];
      if (child & 1)
        m_leavesLocations[child >> 1] = parentLocation;
      else
        m_nodesParents[child >> 1] = parentLocation;
      parent.m_lx(parentLocation.m_child) = node.m_lx(childIndex);
      parent.m_hx(parentLocation.m_child) = node.m_hx(childIndex);
      parent.m_ly(parentLocation.m_child) = node.m_ly(childIndex);
      parent.m_hy(parentLocation.m_child) = node.m_hy(childIndex);
      parent.m_lz(parentLocation.m_child) = node.m_lz(childIndex);
      parent.m_hz(parentLocation.m_child) = node.m_hz(childIndex);
      parent.m_data[parentLocation.m_child] = node.m_data[childIndex];
      node.clearChild(childIndex);
    }
    int nodeToFree = nodeIndex;
    nodeIndex = parentLocation.m_node;
    m_nodesParents[nodeToFree].clear();
    if (threadContext)
      threadContext->pushBack(nodeToFree);
    else {
      EnterCriticalSection(&m_allocationLock);
      m_freeNodes.pushBack(nodeToFree);
      LeaveCriticalSection(&m_allocationLock);
    }
    nodes = m_nodes.begin();
    parentLocation = m_nodesParents[nodeIndex];
    currentNode = &nodes[nodeIndex];
  }
refit:
  return refitBranch(nodeIndex);
}
#pragma pop_macro("HK_MASKTOCMP_F")
