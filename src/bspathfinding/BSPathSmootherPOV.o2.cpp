// Functions of bspathfinding/BSPathSmootherPOV in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include <stddef.h>
#include "NiPoint3.h"
#include <string.h>
#include <math.h>
#include <type_traits>
#include "types/ScrapHeap.h"

// @f4 0x1424cd7d0  bspathfinding/BSPathSmootherPOV.cpp:355
namespace ns_BSPathSmootherPOVSearch_AddPOVForVert {
class MemoryManager;

class NiPoint3 {
public:
  NiPoint3() {}
  NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
  NiPoint3 &operator=(const NiPoint3 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
  float x, y, z;
};

class BSScrapArrayAllocator {
public:
  ScrapHeap *pScrapHeap;
  void *pBuffer;
  uint32_t uiAllocSize;
};

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  const T &operator[](uint32_t i) const { return static_cast<const T *>(pBuffer)[i]; }
  void Add(const T &item) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, uiAllocSize, sizeof(T));
    if (index != 0xffffffff)
      new (static_cast<T *>(pBuffer) + index) T(item);
  }
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

class MemoryManager {
protected:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);

public:
  ScrapHeap *GetThreadScrapHeap();
  static MemoryManager *GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
  }
};

struct BSNavmesh {
  char pad00[0x10];
  NiPoint3 *Vertices_pBuffer;
};

struct BSFastNavmeshVertHandle {
  BSNavmesh *pNavmesh;
  unsigned short usVertex;
  const NiPoint3 &Location() const { return pNavmesh->Vertices_pBuffer[usVertex]; }
};

struct BSFastNavmeshTriangleHandle {
  BSNavmesh *pNavmesh;
  unsigned short usTriangle;
  BSFastNavmeshTriangleHandle() {}
  BSFastNavmeshTriangleHandle(const BSFastNavmeshTriangleHandle &rhs)
      : pNavmesh(rhs.pNavmesh), usTriangle(rhs.usTriangle) {}
  BSFastNavmeshTriangleHandle &operator=(const BSFastNavmeshTriangleHandle &rhs) {
    pNavmesh = rhs.pNavmesh;
    usTriangle = rhs.usTriangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  BSFastNavmeshTriangleHandle Triangle;
  int iEdge;
};

struct PathEdgeVert {
  BSFastNavmeshVertHandle Vert;
  BSFastNavmeshEdgeHandle Edge;
};

struct Sphere {
  Sphere(const NiPoint3 &c, float r) : Center(c), fRadius(r) {}
  NiPoint3 Center;
  float fRadius;
};

struct BSPathSmootherPOV {
  BSPathSmootherPOV() : eType(-1), Bound(NiPoint3_ZERO, 0.0f), fCost(1.0f), pParent(0) {}
  static void *operator new(size_t aSize) {
    return MemoryManager::GetSingleton()->GetThreadScrapHeap()->Allocate(aSize, 8);
  }
  int eType;
  Sphere Bound;
  char pad14[4];
  BSFastNavmeshEdgeHandle Edge;
  float fCost;
  BSPathSmootherPOV *pParent;
};

struct BSPathingRequest {
  char pad00[0xc0];
  float fRadius;
};

struct IPathSmootherTracker {
  virtual void Unk0();
  virtual void AddPoint(const NiPoint3 &arPoint);
};

class BSPathSmootherPOVSearch {
public:
  char base[432];
  BSPathingRequest &rRequest;
  char pad1b8[0x228 - 0x1b8];
  BSScrapArray<BSPathSmootherPOV *> LeftPOVs;
  BSScrapArray<BSPathSmootherPOV *> RightPOVs;
  char pad268[0x2f8 - 0x268];
  IPathSmootherTracker *pTracker;

private:
  void AddPOVForVert(const BSScrapArray<PathEdgeVert> &arVerts, unsigned int aiIndex, bool abMakeLeftPOV);
};

// src: PC_PDB_2019 0x1424cd7d0
void BSPathSmootherPOVSearch::AddPOVForVert(const BSScrapArray<PathEdgeVert> &arVerts, unsigned int aiIndex,
                                            bool abMakeLeftPOV) {
  const BSFastNavmeshVertHandle &rVert = arVerts[aiIndex].Vert;
  BSPathSmootherPOV *pPOV = new BSPathSmootherPOV;
  pPOV->eType = abMakeLeftPOV ? 0 : 1;
  pPOV->Edge = arVerts[aiIndex].Edge;
  pPOV->Bound.Center = rVert.Location();
  pPOV->Bound.fRadius = rRequest.fRadius;
  if (abMakeLeftPOV)
    LeftPOVs.Add(pPOV);
  else
    RightPOVs.Add(pPOV);
  if (pTracker)
    pTracker->AddPoint(pPOV->Bound.Center);
}
}   // namespace ns_BSPathSmootherPOVSearch_AddPOVForVert

// @f4 0x1424d16b0  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_AngleSinCosArc {
// src: PC_PDB_2019 0x1424d16b0

struct AngleSinCos
{
public:
    AngleSinCos(const AngleSinCos& aSrc) : fCos(aSrc.fCos), fSin(aSrc.fSin) {}

    float fCos;    // 0x00
    float fSin;    // 0x04
};

enum ANGLE_DIRECTION : int;

struct AngleSinCosArc
{
    AngleSinCosArc(AngleSinCos aStart, AngleSinCos aEnd, ANGLE_DIRECTION aDirection)
        : start(aStart), end(aEnd), direction(aDirection) {}

    AngleSinCos start;          // 0x00
    AngleSinCos end;            // 0x08
    ANGLE_DIRECTION direction;  // 0x10
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class P0, class P1, class P2>
    void ConstructItem(unsigned int uiIndex, P0 aP0, P1 aP1, P2 aP2)
    {
        T* pEntry = static_cast<T*>(data) + uiIndex;
        if (pEntry)
            new (pEntry) T(aP0, aP1, aP2);
    }

    template <class P0, class P1, class P2>
    unsigned int Add(P0 aP0, P1 aP1, P2 aP2)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItem(uiIndex, aP0, aP1, aP2);
        return uiIndex;
    }
};

typedef BSTArray<AngleSinCosArc, BSScrapArrayAllocator> AngleSinCosArcArray;

template unsigned int AngleSinCosArcArray::Add<AngleSinCos, AngleSinCos, ANGLE_DIRECTION>(
    AngleSinCos aP0, AngleSinCos aP1, ANGLE_DIRECTION aP2);
}   // namespace ns_BSTArray_Add_AngleSinCosArc

// @f4 0x1424d1760  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_PathEdgeVert {
// src: PC_PDB_2019 0x1424d1760

class BSNavmesh;

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aSrc)
        : pNavMesh(aSrc.pNavMesh), usTriangle(aSrc.usTriangle) {}

    BSNavmesh* pNavMesh;        // 0x00
    unsigned short usTriangle;  // 0x08
};

struct BSFastNavmeshVertHandle
{
    BSFastNavmeshVertHandle(const BSFastNavmeshVertHandle& aSrc)
        : pNavMesh(aSrc.pNavMesh), usVertex(aSrc.usVertex) {}

    BSNavmesh* pNavMesh;    // 0x00
    unsigned short usVertex; // 0x08
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& aSrc)
        : BSFastNavmeshTriHandle(aSrc), iEdgeIndex(aSrc.iEdgeIndex) {}

    int iEdgeIndex;  // 0x10
};

struct PathEdgeVert
{
    PathEdgeVert(BSFastNavmeshVertHandle aVert, BSFastNavmeshEdgeHandle aEdge)
        : vert(aVert), edge(aEdge) {}

    BSFastNavmeshVertHandle vert;   // 0x00
    BSFastNavmeshEdgeHandle edge;   // 0x10
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class P0, class P1>
    void ConstructItem(unsigned int uiIndex, P0 aP0, P1 aP1)
    {
        T* pEntry = static_cast<T*>(data) + uiIndex;
        if (pEntry)
            new (pEntry) T(aP0, aP1);
    }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItem(uiIndex, aP0, aP1);
        return uiIndex;
    }
};

typedef BSTArray<PathEdgeVert, BSScrapArrayAllocator> PathEdgeVertArray;

template unsigned int PathEdgeVertArray::Add<BSFastNavmeshVertHandle, BSFastNavmeshEdgeHandle>(
    BSFastNavmeshVertHandle aP0, BSFastNavmeshEdgeHandle aP1);
}   // namespace ns_BSTArray_Add_PathEdgeVert

// @f4 0x1424d18e0  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSPathSmootherPOVLink_BSScrapArrayAllocator {
struct Array : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Makes room for `extra` more 0x60-byte items in a scrap-heap array (BSTArrayBase_SetAllocSize) when its capacity is too small.
void AllocateSufficient_BSPathSmootherPOVLink_BSScrapArrayAllocator(Array* arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray->size + auiNumToAdd;
    uint32_t capacity = arArray->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(arArray);
        BSTArrayBase_SetAllocSize(arArray, functor, capacity, needed, 0x60);
    }
}
}   // namespace ns_AllocateSufficient_BSPathSmootherPOVLink_BSScrapArrayAllocator

// @f4 0x1424d1920  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSPathSmootherPOVNode_BSScrapArrayAllocator {
struct Array : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Makes room for `extra` more 16-byte items in a scrap-heap array (BSTArrayBase_SetAllocSize) when its capacity is too small.
void AllocateSufficient_BSPathSmootherPOVNode_BSScrapArrayAllocator(Array* arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray->size + auiNumToAdd;
    uint32_t capacity = arArray->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(arArray);
        BSTArrayBase_SetAllocSize(arArray, functor, capacity, needed, 0x10);
    }
}
}   // namespace ns_AllocateSufficient_BSPathSmootherPOVNode_BSScrapArrayAllocator

// @f4 0x1424d3150  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSNavmesh_ctor {
class BSNavmesh;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSNavmesh*>: a BSTArray<BSNavmesh*, BSScrapArrayAllocator>.
class BSNavmeshPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSNavmeshPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSNavmeshPtrScrapArray* BSNavmeshPtrScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(BSNavmesh*));
    return this;
}
}   // namespace ns_BSScrapArray_BSNavmesh_ctor

// @f4 0x1424d31c0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_AngleSinCosArc_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<AngleSinCosArc>: a BSTArray<AngleSinCosArc, BSScrapArrayAllocator>.
class AngleSinCosArcScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    AngleSinCosArcScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
AngleSinCosArcScrapArray* AngleSinCosArcScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 20  /* sizeof(AngleSinCosArc) */);
    return this;
}
}   // namespace ns_BSScrapArray_AngleSinCosArc_ctor

// @f4 0x1424d32d0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSPathSmootherPOVNode_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSPathSmootherPOVNode>: a BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>.
class BSPathSmootherPOVNodeScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSPathSmootherPOVNodeScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSPathSmootherPOVNodeScrapArray* BSPathSmootherPOVNodeScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 16  /* sizeof(BSPathSmootherPOVNode) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSPathSmootherPOVNode_ctor

// @f4 0x1424d3340  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_PathEdgeVert_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<PathEdgeVert>: a BSTArray<PathEdgeVert, BSScrapArrayAllocator>.
class PathEdgeVertScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    PathEdgeVertScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
PathEdgeVertScrapArray* PathEdgeVertScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 40  /* sizeof(PathEdgeVert) */);
    return this;
}
}   // namespace ns_BSScrapArray_PathEdgeVert_ctor

// @f4 0x1424d33b0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_StaticAvoidNode_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<StaticAvoidNode>: a BSTArray<StaticAvoidNode, BSScrapArrayAllocator>.
class StaticAvoidNodeScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    StaticAvoidNodeScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
StaticAvoidNodeScrapArray* StaticAvoidNodeScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 20  /* sizeof(StaticAvoidNode) */);
    return this;
}
}   // namespace ns_BSScrapArray_StaticAvoidNode_ctor

// @f4 0x1424d3480  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSNavmesh_BSScrapArrayAllocator_ctor {
class BSNavmesh;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSNavmesh*, BSScrapArrayAllocator>
class BSNavmeshPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSNavmeshPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSNavmeshPtrScrapBSTArray* BSNavmeshPtrScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(BSNavmesh*));
    return this;
}
}   // namespace ns_BSTArray_BSNavmesh_BSScrapArrayAllocator_ctor

// @f4 0x1424d3590  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>
class BSPathSmootherPOVLinkScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSPathSmootherPOVLinkScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSPathSmootherPOVLinkScrapBSTArray* BSPathSmootherPOVLinkScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 96  /* sizeof(BSPathSmootherPOVLink) */);
    return this;
}
}   // namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_ctor

// @f4 0x1424d3600  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>
class BSPathSmootherPOVNodeScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSPathSmootherPOVNodeScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSPathSmootherPOVNodeScrapBSTArray* BSPathSmootherPOVNodeScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 16  /* sizeof(BSPathSmootherPOVNode) */);
    return this;
}
}   // namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_ctor

// @f4 0x1424d3670  bscore/BSTArray.inl:56
namespace ns_BSTArray_PathEdgeVert_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<PathEdgeVert, BSScrapArrayAllocator>
class PathEdgeVertScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    PathEdgeVertScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
PathEdgeVertScrapBSTArray* PathEdgeVertScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 40  /* sizeof(PathEdgeVert) */);
    return this;
}
}   // namespace ns_BSTArray_PathEdgeVert_BSScrapArrayAllocator_ctor

// @f4 0x1424d36e0  bscore/BSTArray.inl:56
namespace ns_BSTArray_StaticAvoidNode_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<StaticAvoidNode, BSScrapArrayAllocator>
class StaticAvoidNodeScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    StaticAvoidNodeScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
StaticAvoidNodeScrapBSTArray* StaticAvoidNodeScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 20  /* sizeof(StaticAvoidNode) */);
    return this;
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSScrapArrayAllocator_ctor

// @f4 0x1424d4530  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_Add

// @f4 0x1424d4590  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSPathSmootherPOVNode {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<96> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 12 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x68
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BSPathSmootherPOVNode(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSPathSmootherPOVNode

// @f4 0x1424d4610  bscore/BSTArray.inl:584
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_BSNavmesh_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}

// @f4 0x1424d4670  bscore/BSTArray.inl:584
class BSScrapArrayAllocator;
uint64_t BSTArray_ConstructItems_BSPathSmootherPOVLink(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_Add(uint64_t self, uint64_t aValue)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocatorFunctor1(reinterpret_cast<BSScrapArrayAllocator*>(self));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((self + 0x18))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0x60));
    if (!(callResult571 == 0xffffffffu)) {
        BSTArray_ConstructItems_BSPathSmootherPOVLink(self, callResult571, 1, aValue);
    }
    return callResult571;
}

// @f4 0x1424d46e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_Add {
// BSPathSmootherPOVNode
struct BSPathSmootherPOVNode {
    BSPathSmootherPOVNode(const BSPathSmootherPOVNode& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>
struct BSPathSmootherPOVNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSPathSmootherPOVNode& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPathSmootherPOVNodeArrayScrap::Add(const BSPathSmootherPOVNode& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathSmootherPOVNode));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPathSmootherPOVNode*>(data)[index]) BSPathSmootherPOVNode(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_Add

// @f4 0x1424d4910  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_AddUninitialized {
struct BSPathSmootherPOV;  // BSPathSmootherPOV
class ScrapHeap;

// BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator>
struct BSPathSmootherPOVPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathSmootherPOVPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathSmootherPOV*));
}
}   // namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1424d4950  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSPathSmootherPOVNode {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
};

struct Array : public BSTSmallArrayHeapAllocator<0x60>, public BSTArrayBase {
};

// Adds one uninitialised 8-byte item to an array with a 0x60-byte inline buffer; returns its index.
uint32_t BSTArray_AddUninitialized_BSPathSmootherPOVNode(Array* array)
{
    uint32_t capacity = array->GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60> > functor(array);
    return array->AddUninitialized(functor, capacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_BSPathSmootherPOVNode

// @f4 0x1424d4990  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSNavmesh_BSScrapArrayAllocator_AddUninitialized {
struct BSNavmesh;  // BSNavmesh
class ScrapHeap;

// BSTArray<BSNavmesh*, BSScrapArrayAllocator>
struct BSNavmeshPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmesh*));
}
}   // namespace ns_BSTArray_BSNavmesh_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1424d49d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_AddUninitialized {
struct AngleSinCosArc;  // AngleSinCosArc
class ScrapHeap;

// BSTArray<AngleSinCosArc, BSScrapArrayAllocator>
struct AngleSinCosArcArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t AngleSinCosArcArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(AngleSinCosArc) */);
}
}   // namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1424d4a10  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_AddUninitialized {
struct BSPathSmootherPOVLink;  // BSPathSmootherPOVLink
class ScrapHeap;

// BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>
struct BSPathSmootherPOVLinkArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathSmootherPOVLinkArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 96  /* sizeof(BSPathSmootherPOVLink) */);
}
}   // namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1424d4a50  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_AddUninitialized {
struct BSPathSmootherPOVNode;  // BSPathSmootherPOVNode
class ScrapHeap;

// BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>
struct BSPathSmootherPOVNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathSmootherPOVNodeArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSPathSmootherPOVNode) */);
}
}   // namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1424d4a90  bscore/BSTArray.inl:731
namespace ns_BSTArray_PathEdgeVert_BSScrapArrayAllocator_AddUninitialized {
struct PathEdgeVert;  // PathEdgeVert
class ScrapHeap;

// BSTArray<PathEdgeVert, BSScrapArrayAllocator>
struct PathEdgeVertArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PathEdgeVertArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(PathEdgeVert) */);
}
}   // namespace ns_BSTArray_PathEdgeVert_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1424d56e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSNavmesh_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_BSNavmesh_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_BSNavmesh_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_BSNavmesh_BSScrapArrayAllocator_InitialReserve

// @f4 0x1424d5720  bscore/BSTArray.inl:1486
namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_InitialReserve {
// BSTArray_AngleSinCosArc_BSScrapArrayAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 20-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_AngleSinCosArc_BSScrapArrayAllocator_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_AngleSinCosArc_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 20);
}
}   // namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_InitialReserve

// @f4 0x1424d5760  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_InitialReserve {
// BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 96-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 96);
}
}   // namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_InitialReserve

// @f4 0x1424d57a0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_InitialReserve {
// BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_InitialReserve

// @f4 0x1424d57e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_PathEdgeVert_BSScrapArrayAllocator_InitialReserve {
// BSTArray_PathEdgeVert_BSScrapArrayAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 40-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_PathEdgeVert_BSScrapArrayAllocator_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_PathEdgeVert_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 40);
}
}   // namespace ns_BSTArray_PathEdgeVert_BSScrapArrayAllocator_InitialReserve

// @f4 0x1424d5820  bscore/BSTArray.inl:1486
namespace ns_BSTArray_StaticAvoidNode_BSScrapArrayAllocator_InitialReserve {
// BSTArray_StaticAvoidNode_BSScrapArrayAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 20-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_StaticAvoidNode_BSScrapArrayAllocator_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_StaticAvoidNode_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 20);
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSScrapArrayAllocator_InitialReserve

// @f4 0x1424d5d80  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_SetAllocSize {
struct BSPathSmootherPOV;  // BSPathSmootherPOV
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator>
struct BSPathSmootherPOVPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPathSmootherPOVPtrArrayScrap::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, sizeof(BSPathSmootherPOV*));
}
}   // namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_SetAllocSize

// @f4 0x1424d5dc0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_SetAllocSize {
struct BSPathSmootherPOVLink;  // BSPathSmootherPOVLink
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>
struct BSPathSmootherPOVLinkArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPathSmootherPOVLinkArrayScrap::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 96  /* sizeof(BSPathSmootherPOVLink) */);
}
}   // namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_SetAllocSize

// @f4 0x1424d5e00  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_SetAllocSize {
struct BSPathSmootherPOVNode;  // BSPathSmootherPOVNode
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>
struct BSPathSmootherPOVNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPathSmootherPOVNodeArrayScrap::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 16  /* sizeof(BSPathSmootherPOVNode) */);
}
}   // namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_SetAllocSize
