// Functions of bsshader/BSPackedCombinedGeomDataExtra in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <type_traits>
#include "MemoryManager.h"
#include "NiExtraData.h"

// @f4 0x142843260  bsshader/BSPackedCombinedGeomDataExtra.cpp:40
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self) throw();

static __forceinline void MemoryFree(void *apMem) throw() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), apMem, false);
}

namespace BSStaticTriShapeDB {
struct CpuBuffer;
void DecRef(CpuBuffer *apShape) throw();
}
namespace BSGraphics {
class TriShape;
}

class BSTAlignedHeapArrayAllocatorBase {
public:
  void Deallocate() throw();
  void *data;
  unsigned int capacity;
};
extern void BSTAlignedHeapArrayAllocatorBase_dtor(BSTAlignedHeapArrayAllocatorBase *self) throw();

struct CombinedElementArray {
  BSTAlignedHeapArrayAllocatorBase allocator;
  BSTArrayBase base;
  ~CombinedElementArray() throw() {
    if (allocator.data) {
      allocator.Deallocate();
      base.size = 0;
    }
    BSTArrayBase_dtor(&base);
    BSTAlignedHeapArrayAllocatorBase_dtor(&allocator);
  }
  static void operator delete(void *apMem) throw() { MemoryFree(apMem); }
};

template <class Key> struct ScatterTable {
  struct Entry {
    Key key;
    unsigned int value;
    Entry *next;
  };
  unsigned int pad00;
  unsigned int capacity;
  unsigned int free;
  unsigned int good;
  Entry *sentinel;
  void *allocatorPad;
  Entry *entries;

  template <class F> __forceinline void Clear(F aFunctor) throw() {
    Entry *pEntry = entries;
    if (pEntry) {
      for (unsigned int n = capacity; n;) {
        --n;
        if (pEntry->next) {
          aFunctor(*pEntry);
          pEntry->next = 0;
        }
        ++pEntry;
      }
      MemoryFree(entries);
      capacity = 0;
      entries = 0;
    } else {
      capacity = 0;
    }
    free = 0;
    good = 0;
  }
};

extern void BSTScatterTableBase_dtor_BSStaticTriShapeDB(ScatterTable<BSStaticTriShapeDB::CpuBuffer *> *self) throw();
extern void BSTScatterTableBase_dtor_TriShape(ScatterTable<BSGraphics::TriShape *> *self) throw();

struct CpuBufferMap {
  void *hashPolicy;
  ScatterTable<BSStaticTriShapeDB::CpuBuffer *> table;
  ~CpuBufferMap() throw() { BSTScatterTableBase_dtor_BSStaticTriShapeDB(&table); }
};
struct TriShapeMap {
  void *hashPolicy;
  ScatterTable<BSGraphics::TriShape *> table;
  ~TriShapeMap() throw() { BSTScatterTableBase_dtor_TriShape(&table); }
};

class TriShapeOwner {
public:
  virtual void Unk00();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual void ReleaseTriShape(BSGraphics::TriShape *apShape) throw();
};
extern TriShapeOwner *IRendererResourceManager_pInstance;


class BSPackedCombinedGeomDataExtra : public NiExtraData {
public:
  struct ShapeData {
    CombinedElementArray *pElements;
    unsigned int data[8];
  };
  struct ShapeDataArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    ShapeData &operator[](unsigned int i) const throw() {
      return static_cast<ShapeData *>(allocator.data)[i];
    }
    ~ShapeDataArray() throw() {
      if (allocator.data) {
        allocator.Deallocate();
        base.size = 0;
      }
      BSTArrayBase_dtor(&base);
      BSTArrayHeapAllocator_dtor(&allocator);
    }
  };

  virtual ~BSPackedCombinedGeomDataExtra();

  CpuBufferMap DataMap;
  TriShapeMap SrcDataMap;
  ShapeDataArray ShapeDataA;
  unsigned __int64 uiVertexDesc;
  unsigned int uiTotalVerts;
  unsigned int uiTotalPrims;
  float fExtraLeafAnimDatas[2];
  bool bOwnShapeData;
};

// src: PC_PDB_2019 0x142843260
BSPackedCombinedGeomDataExtra::~BSPackedCombinedGeomDataExtra() {
  DataMap.table.Clear(
      [this](ScatterTable<BSStaticTriShapeDB::CpuBuffer *>::Entry &arEntry) {
        unsigned int uiIndex = arEntry.value;
        if (bOwnShapeData)
          BSStaticTriShapeDB::DecRef(arEntry.key);
        delete ShapeDataA[uiIndex].pElements;
      });
  SrcDataMap.table.Clear(
      [this](ScatterTable<BSGraphics::TriShape *>::Entry &arEntry) {
        if (bOwnShapeData)
          IRendererResourceManager_pInstance->ReleaseTriShape(arEntry.key);
      });
}

// @f4 0x14284a1d0  bsshader/BSFadeNode.h:335
namespace ns_BSFadeNode_SetMergedGeomBoundArrayAllocSize {
// Heap block of a BSTArray with aligned storage.  src: RTTI (class key)
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    // Lets BSTArrayBase grow or free the block.  src: RTTI (vtable)
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount,
                        uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;
    uint32_t capacity;  // 0x08
};

// BSTArray of 16-byte aligned elements.
// The element count with the shared resize code.
struct ResizableArrayBase : BSTArrayBase
{
    void BSTArrayBase_SetAllocSize(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);
};

struct AlignedArray : BSTAlignedHeapArrayAllocator<16>, ResizableArrayBase
{
    void SetSize(uint32_t newSize)
    {
        AllocatorFunctor allocator(this);
        BSTArrayBase_SetAllocSize(allocator, capacity, newSize, 0x10);
    }
};

// Owner of a 16-byte element array at 0x180.
struct BSFadeNode
{
    uint8_t pad000[0x180];
    AlignedArray items;  // 0x180

    void BSFadeNode_SetMergedGeomBoundArrayAllocSize(uint32_t newSize);
};

// Resizes the element array.
void BSFadeNode::BSFadeNode_SetMergedGeomBoundArrayAllocSize(uint32_t aSize)
{
    items.SetSize(aSize);
}
}   // namespace ns_BSFadeNode_SetMergedGeomBoundArrayAllocSize
