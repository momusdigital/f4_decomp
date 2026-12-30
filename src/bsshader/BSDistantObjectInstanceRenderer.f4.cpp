// Functions of bsshader/BSDistantObjectInstanceRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "NiPointer.h"
#include "MemoryManager.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "types/BSTriShape.h"
#include "types/BSDistantObjectInstanceDataBlock.h"
#include "types/BSRenderPass.h"
#include "types/BSLightingShaderMaterial.h"

// @f4 0x14282fd80  bsshader/BSDistantObjectInstanceRenderer.cpp:46
namespace ns_BSDistantObjectInstanceRenderer_AddBlock {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);

extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);




extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
  }
  BSTArray(const BSTArray &);
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    T *current;
    Iterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    Iterator &operator++() {
      ++current;
      return *this;
    }
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
  };
  Iterator begin() {
    return Iterator(!size ? 0 : static_cast<T *>(this->data));
  }
  Iterator end() {
    return Iterator(!size ? 0 : static_cast<T *>(this->data) + size);
  }
  void Add(const T &value) {
    struct Functor {
      const void *const *vtable;
      Allocator *owner;
    };
    Functor alloc = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned i = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(alloc),
                                  this->capacity, sizeof(T));
    if (i != -1)
      new (static_cast<T *>(this->data) + i) T(value);
  }
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }

  void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
namespace BSGraphics {
class StructuredBuffer;
class Renderer {
public:
  StructuredBuffer *CreateStructuredBuffer(unsigned, unsigned, bool, bool,
                                           const void *, bool, bool);
};
extern Renderer BSGraphics_gRenderer;
} // namespace BSGraphics
class BSDistantObjectInstanceRenderer {
public:
  struct ID {
    unsigned value;
    static void *operator new[](size_t n) {
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), n,
                           0, false);
    }
  };
  struct InstanceBlock {
    unsigned uiHandle, uiInstanceCount, uiActiveInstanceCount;
    BSGraphics::StructuredBuffer *pTransforms, *pVisibility;
    ID *pIDs;
    unsigned State;
  };
  struct InstancedGeom {
    unsigned uiID;
    NiPointer<BSTriShape> spGeom;
    BSTArray<InstanceBlock, BSTArrayHeapAllocator> Blocks;
  };
  BSTArray<InstancedGeom, BSTArrayHeapAllocator> ObjectTypes;
  unsigned uiNextHandle;
  BSRenderPass* pPass;
  BSLightingShaderMaterial* pMaterial;
  unsigned uiGeomCount;
  unsigned AddBlock(BSTriShape *, BSDistantObjectInstanceDataBlock *);

private:
  BSGraphics::StructuredBuffer *
  CreateVisibilityBuffer(BSDistantObjectInstanceDataBlock *);
};
// src: PC_PDB_2019 0x14282fd80
unsigned BSDistantObjectInstanceRenderer::AddBlock(
    BSTriShape *apGeometry, BSDistantObjectInstanceDataBlock *apInstanceData) {
  ++uiGeomCount;
  for (InstancedGeom &ig : ObjectTypes) {
    if (ig.uiID == apInstanceData->uiObject) {
      InstanceBlock block;
      block.uiHandle = uiNextHandle++;
      block.pTransforms = BSGraphics::BSGraphics_gRenderer.CreateStructuredBuffer(
          32, apInstanceData->uiInstanceCount, true, false,
          apInstanceData->pData, false, false);
      block.pVisibility = CreateVisibilityBuffer(apInstanceData);
      block.uiInstanceCount = apInstanceData->uiInstanceCount;
      block.uiActiveInstanceCount = block.uiInstanceCount;
      block.pIDs = new ID[block.uiInstanceCount];
      memcpy_s(block.pIDs, sizeof(ID) * block.uiInstanceCount,
               apInstanceData->pIDs, sizeof(ID) * block.uiInstanceCount);
      block.State = 1;
      ig.Blocks.Add(block);
      return block.uiHandle;
    }
  }
  InstancedGeom ig;
  ig.uiID = apInstanceData->uiObject;
  ig.spGeom = apGeometry;
  InstanceBlock block;
  block.uiHandle = uiNextHandle++;
  block.pTransforms = BSGraphics::BSGraphics_gRenderer.CreateStructuredBuffer(
      32, apInstanceData->uiInstanceCount, true, false, apInstanceData->pData,
      false, false);
  block.pVisibility = CreateVisibilityBuffer(apInstanceData);
  block.uiInstanceCount = apInstanceData->uiInstanceCount;
  block.uiActiveInstanceCount = block.uiInstanceCount;
  block.pIDs = new ID[block.uiInstanceCount];
  memcpy_s(block.pIDs, sizeof(ID) * block.uiInstanceCount, apInstanceData->pIDs,
           sizeof(ID) * block.uiInstanceCount);
  block.State = 1;
  ig.Blocks.Add(block);
  struct Functor {
    const void *const *vtable;
    BSTArrayHeapAllocator *allocator;
  } alloc = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, &ObjectTypes};
  unsigned idx = ObjectTypes.AddUninitialized(
      reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(alloc),
      ObjectTypes.capacity, sizeof(ig));
  alloc.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
  if (idx != -1)
    new (static_cast<InstancedGeom *>(ObjectTypes.data) + idx)
        InstancedGeom(ig);
  return block.uiHandle;
}
}   // namespace ns_BSDistantObjectInstanceRenderer_AddBlock

// @f4 0x142831030
namespace ns_BSDistantObjectInstanceRenderer_InstancedGeom_dtor {
// src: PC_PDB_2019 0x142831030
// BSDistantObjectInstanceRenderer::InstancedGeom::~InstancedGeom() (BSShader/BSDistantObjectInstanceRenderer.cpp):
// frees the instance blocks, then lets go of the geometry.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};




// src: PC_PDB_2019 (BSDistantObjectInstanceRenderer)
class BSDistantObjectInstanceRenderer
{
public:
    // src: PC_PDB_2019 (BSDistantObjectInstanceRenderer::InstanceBlock, reduced)
    struct InstanceBlock
    {
        char data[0x10];
    };

    // src: PC_PDB_2019 (BSDistantObjectInstanceRenderer::InstancedGeom)
    struct InstancedGeom
    {
        ~InstancedGeom();

        unsigned int uiID;                                   // 00
        NiPointer<BSTriShape> spGeom;                        // 08
        BSTArray<InstanceBlock, BSTArrayHeapAllocator> Blocks;   // 10
    };
};

BSDistantObjectInstanceRenderer::InstancedGeom::~InstancedGeom()
{
}
}   // namespace ns_BSDistantObjectInstanceRenderer_InstancedGeom_dtor

// @f4 0x142831250  bscore/BSTArray.inl:584
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};



// The engine's dynamic array.  src: PC_PDB_2019 BSTArray (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(const BSTArray& aSource);
};

class BSDistantObjectInstanceRenderer {
public:
    struct InstanceBlock;

    // src: PC_PDB_2019 BSDistantObjectInstanceRenderer::InstancedGeom
    struct InstancedGeom {
        uint32_t uiID;
        NiPointer<BSTriShape> spGeom;
        BSTArray<InstanceBlock, BSTArrayHeapAllocator> Blocks;
    };
};

// BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout)
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::Add.  src: PC_PDB_2019 0x142831250
    uint32_t BSTArray_Add_BSDistantObjectInstanceRenderer(const BSDistantObjectInstanceRenderer::InstancedGeom& aValue);
};

uint32_t Unknown_Array::BSTArray_Add_BSDistantObjectInstanceRenderer(const BSDistantObjectInstanceRenderer::InstancedGeom& aValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSDistantObjectInstanceRenderer::InstancedGeom));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<BSDistantObjectInstanceRenderer::InstancedGeom*>(data) + index) BSDistantObjectInstanceRenderer::InstancedGeom(aValue);
    }
    return index;
}

// @f4 0x142831450  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSDistantObjectInstanceRenderer {
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);




template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

class BSDistantObjectInstanceRenderer {
public:
    struct InstanceBlock;
    struct InstancedGeom {
        unsigned uiID;
        NiPointer<BSTriShape> spGeom;
        BSTArray<InstanceBlock, BSTArrayHeapAllocator> Blocks;

    };
};

template<>
// src: PC_PDB_2019 0x142831450
void BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    typedef BSDistantObjectInstanceRenderer::InstancedGeom InstancedGeom;
    InstancedGeom* next = static_cast<InstancedGeom*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~InstancedGeom();
}
}   // namespace ns_BSTArray_DestructItems_BSDistantObjectInstanceRenderer
