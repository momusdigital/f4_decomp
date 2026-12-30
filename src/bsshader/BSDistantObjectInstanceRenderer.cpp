// Functions of bsshader/BSDistantObjectInstanceRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "shared/HandleOwner.h"
#include "shared/BSTArrayIterator.h"
#include "NiMatrix3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "types/BSRenderPass.h"
#include "types/BSLightingShaderMaterial.h"
#include "types/BSTriShape.h"
#include "types/ScrapHeap.h"
#include "types/BSGeometry.h"
#include "types/BSDistantObjectInstanceRenderer.h"

// @f4 0x14282fb00  bsshader/BSDistantObjectInstanceRenderer.cpp:23
namespace ns_BSDistantObjectInstanceRenderer_ctor {
extern __declspec(thread) uint32_t etMemContextS;
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern const float NiPoint3_ZERO;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;
extern const __m128 NiMatrix3_IDENTITY;
extern const __m128 NiMatrix3_IDENTITY_m_pEntry_1_v_x;
extern const __m128 NiMatrix3_IDENTITY_m_pEntry_2_v_x;
extern const void* const BSLightingShaderMaterial_vftable[];

extern void BSTArrayHeapAllocator_ctor(void* allocator) throw();
extern void BSTArrayBase_ctor(void* arrayBase) throw();
extern void BSDistantObjectInstanceRenderer_CreateRenderPass(void* renderer) throw();
extern void BSLightingShaderMaterialBase_ctor(void* material) throw();
extern void MemoryManager_UpdateInitState(char* pool, uint32_t* initFlag) throw();
extern void* MemoryManager_Allocate(char* pool, uint64_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class BSDistantObjectInstanceRenderer {
public:
    BSDistantObjectInstanceRenderer();

    unsigned char ObjectTypes[0x18];
    uint32_t uiNextHandle;
    BSRenderPass* pPass;
    void* pMaterial;
    uint32_t uiGeomCount;
    float WorldOffset[3];
    __m128 WorldRotate[3];
    bool bEnabled;
};

// src: PC_PDB_2019 0x14282fb00
BSDistantObjectInstanceRenderer::BSDistantObjectInstanceRenderer()
{
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor((uint8_t*)this + 0x10);

    uiNextHandle = 0;
    uiGeomCount = 0;
    WorldOffset[0] = NiPoint3_ZERO;
    WorldOffset[1] = NiPoint3_ZERO_y;
    WorldOffset[2] = NiPoint3_ZERO_z;
    WorldRotate[0] = NiMatrix3_IDENTITY;
    WorldRotate[1] = NiMatrix3_IDENTITY_m_pEntry_1_v_x;
    WorldRotate[2] = NiMatrix3_IDENTITY_m_pEntry_2_v_x;
    bEnabled = true;

    ScopedMemoryContext context(0x54);

    BSDistantObjectInstanceRenderer_CreateRenderPass(this);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* material = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xc0, 0, false);
    if (material) {
        BSLightingShaderMaterialBase_ctor(material);
        *(const void***)material = (const void **)(BSLightingShaderMaterial_vftable);
    } else {
        material = nullptr;
    }

    pMaterial = material;
}
}   // namespace ns_BSDistantObjectInstanceRenderer_ctor

// @f4 0x14282fc30  bsshader/BSDistantObjectInstanceRenderer.cpp:30
namespace ns_BSDistantObjectInstanceRenderer_dtor {
struct Resource;

struct BSLightingShaderMaterial
{
    void** dispatch;
};

struct BSDistantObjectInstanceRenderer
{
    void* ObjectTypes_pBuffer;
    void* context;
    void* allocator;
    void* owner;
    Resource* pPass;
    BSLightingShaderMaterial* pMaterial;
};

void BSRenderPass_dtor(Resource* resource);
void BSRenderPass_operator_delete(Resource* resource, size_t size);
void BSTArray_dtor_InstancedGeom(BSDistantObjectInstanceRenderer* owner);

void BSDistantObjectInstanceRenderer_dtor(BSDistantObjectInstanceRenderer* owner)
{
    const size_t resourceAllocationSize = 0x58;
    Resource* resource = owner->pPass;
    if (resource)
    {
        BSRenderPass_dtor(resource);
        BSRenderPass_operator_delete(resource, resourceAllocationSize);
    }
    BSLightingShaderMaterial* listener = owner->pMaterial;
    if (listener)
    {
        typedef void (*Destroy)(BSLightingShaderMaterial*, uint32_t);
        reinterpret_cast<Destroy>(listener->dispatch[0])(listener, 1);
    }
    BSTArray_dtor_InstancedGeom(owner);
}
}   // namespace ns_BSDistantObjectInstanceRenderer_dtor

// @f4 0x14282fc90  bsshader/BSDistantObjectInstanceRenderer.cpp:36
namespace ns_BSDistantObjectInstanceRenderer_SetTextures {
class BSDistantObjectInstanceRenderer;
class NiTexture;
class BSDistantObjectInstanceRenderer {
public:
    void SetTextures(NiTexture * apDiffuse, NiTexture * apNormal, NiTexture * apSpecular);
};

extern uint8_t * BSGraphics_gState_pDefaultTextureBlack_m_pObject;
extern uint8_t * BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
extern uint8_t * BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;

inline uint32_t decref_17(int64_t v1, uint8_t * v2, uint8_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*v2);
    if (count == 0) {
        (*(void (**)(uint8_t *, int64_t))(*(int64_t *)v3 + 8))(v3,v1);
    }
    return count;
}

// src: PC_PDB_2019 0x14282fc90
void BSDistantObjectInstanceRenderer::SetTextures(NiTexture * apDiffuse, NiTexture * apNormal, NiTexture * apSpecular)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apDiffuse;
    uint8_t * a2 = (uint8_t *)apNormal;
    uint8_t * a3 = (uint8_t *)apSpecular;
    int64_t v1;
    uint8_t *v2;
    uint8_t *v3;

    v2 = BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
    if (a1 != (uint8_t *)0x0) {
        v2 = a1;
    }
    v1 = *(int64_t *)(self + 0x28);
    v3 = *(uint8_t **)(v1 + 0x48);
    if (v3 != v2) {
        if (v2 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 8));
        }
        *(uint8_t **)(v1 + 0x48) = v2;
        if (v3 != (uint8_t *)0x0) {
            v2 = v3 + 8;
            decref_17(v1, v2, v3);
        }
    }
    v1 = *(int64_t *)(self + 0x28);
    v2 = *(uint8_t **)(v1 + 0x50);
    v3 = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
    if (a2 != (uint8_t *)0x0) {
        v3 = a2;
    }
    if (v2 != v3) {
        if (v3 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v3 + 8));
        }
        *(uint8_t **)(v1 + 0x50) = v3;
        if (v2 != (uint8_t *)0x0) {
            v3 = v2 + 8;
            if (_InterlockedDecrement((long *)&*v3) == 0) {
                (*(void (**)(uint8_t *, int64_t))(*(int64_t *)v2 + 8))(v2,v1);
            }
        }
    }
    v1 = *(int64_t *)(self + 0x28);
    v2 = *(uint8_t **)(v1 + 0x60);
    v3 = BSGraphics_gState_pDefaultTextureBlack_m_pObject;
    if (a3 != (uint8_t *)0x0) {
        v3 = a3;
    }
    if (v2 != v3) {
        if (v3 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v3 + 8));
        }
        *(uint8_t **)(v1 + 0x60) = v3;
        if (v2 != (uint8_t *)0x0) {
            v3 = v2 + 8;
            if (_InterlockedDecrement((long *)&*v3) == 0) {
                (*(void (**)(uint8_t *, int64_t))(*(int64_t *)v2 + 8))(v2,v1);
            }
        }
    }
    return;
}
}   // namespace ns_BSDistantObjectInstanceRenderer_SetTextures

// @f4 0x142830180  bsshader/BSDistantObjectInstanceRenderer.cpp:102
namespace ns_BSDistantObjectInstanceRenderer_RemoveBlock {
// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSGraphics
{
    class StructuredBuffer;

    // src: PC_PDB_2019 (class name)
    class Renderer
    {
    public:
        // src: PC_PDB_2019 0x141d0e940
        void DecRef(StructuredBuffer* buffer);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;


// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        if (count == size) {
            if (this->data) {
                for (uint32_t i = 0; i < size; ++i) {
                    (*this)[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                (*this)[index + i].~T();
            }
            MoveItems(this->data, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }
};

class BSTriShape;

// Draws many copies of distant object meshes with one instanced pass per mesh.  src: PC_PDB_2019 (class name)
class BSDistantObjectInstanceRenderer
{
public:
    // One block of instances of a mesh.  src: PC_PDB_2019 (class name)
    struct InstanceBlock
    {
        uint32_t handle;
        uint32_t unk04;
        uint64_t unk08;
        BSGraphics::StructuredBuffer* instanceBuffer;    // src: reasoned name
        BSGraphics::StructuredBuffer* visibilityBuffer;  // src: reasoned name
        void* visibilityData;                            // src: reasoned name
        uint64_t pMaterial;
    };

    // One mesh and its instance blocks.  src: PC_PDB_2019 (class name)
    struct InstancedGeom
    {
        BSTriShape* geometry;  // src: reasoned name
        uint64_t unk08;
        BSTArray<InstanceBlock, BSTArrayHeapAllocator> blocks;
    };

    void RemoveBlock(uint32_t auiHandle);

    BSTArray<InstancedGeom, BSTArrayHeapAllocator> geoms;
    uint32_t uiNextHandle;
    uint32_t unk1C;
    uint64_t pPass;
    uint64_t pMaterial;
    uint32_t blockCount;  // src: reasoned name
};

// Releases the block with the given handle and removes it from its mesh.
// src: PC_PDB_2019 0x142830180
void BSDistantObjectInstanceRenderer::RemoveBlock(uint32_t auiHandle)
{
    for (auto& geom : geoms) {
        int32_t index = -1;
        for (uint32_t i = 0; i < geom.blocks.size; ++i) {
            if (geom.blocks[i].handle == auiHandle) {
                index = i;
            }
        }
        if (index != -1) {
            BSGraphics_gRenderer.DecRef(geom.blocks[index].instanceBuffer);
            BSGraphics_gRenderer.DecRef(geom.blocks[index].visibilityBuffer);
            void* visibilityData = geom.blocks[index].visibilityData;
            MemoryManager::GetSingleton().Deallocate(visibilityData, false);
            geom.blocks.Remove(index, 1);
            --blockCount;
            return;
        }
    }
}
}   // namespace ns_BSDistantObjectInstanceRenderer_RemoveBlock

// @f4 0x1428302d0  bsshader/BSDistantObjectInstanceRenderer.cpp:168
namespace ns_BSDistantObjectInstanceRenderer_UpdateBlockVisibility {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  struct iterator {
    T *p;
    iterator(T *ap) : p(ap) {}
    T &operator*() const { return *p; }
    iterator &operator++() { ++p; return *this; }
    bool operator!=(const iterator &o) const { return p != o.p; }
  };
  bool empty() const { return size == 0; }
  iterator begin() const { return iterator(empty() ? 0 : static_cast<T *>(data)); }
  iterator end() const { return iterator(empty() ? 0 : static_cast<T *>(data) + size); }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
namespace BSGraphics {
class StructuredBuffer;
class Renderer;
} // namespace BSGraphics
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(MemoryManager *self);
extern void *ScrapHeap_Allocate(ScrapHeap *self, unsigned __int64 aSize,
                           unsigned __int64 aAlignment);
extern void ScrapHeap_Deallocate(ScrapHeap *self, void *apMem);
extern void BSGraphics_Renderer_WriteToStructuredBuffer(BSGraphics::Renderer *self,
                          BSGraphics::StructuredBuffer *apBuffer,
                          void *apSource, unsigned int auiElementSize,
                          unsigned int auiElementCount);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSGraphics::Renderer BSGraphics_gRenderer;

static inline MemoryManager *GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}

class BSDistantObjectInstanceRenderer {
public:
  struct InstanceBlock {
    unsigned uiHandle;
    unsigned uiInstanceCount;
    unsigned uiVisibleCount;
    BSGraphics::StructuredBuffer *pTransforms, *pVisibleIndices;
    unsigned *pInstanceIDs;
    unsigned eState;
  };
  struct InstancedGeom {
    unsigned uiID;
    BSTriShape *spGeom;
    BSTArray<InstanceBlock> Blocks;
  };
  BSTArray<InstancedGeom> ObjectTypes;
  unsigned uiNextHandle;
  BSRenderPass *pPass;
  BSLightingShaderMaterial *pMaterial;
  unsigned uiGeomCount;
  NiPoint3 WorldOffset;
  NiMatrix3 WorldRotate;
  bool bEnabled;
  InstanceBlock *GetBlock(unsigned auiHandle) {
    for (InstancedGeom &object : ObjectTypes) {
      for (unsigned i = 0; i < object.Blocks.size; ++i) {
        if (object.Blocks[i].uiHandle == auiHandle)
          return &object.Blocks[i];
      }
    }
    return 0;
  }
  void UpdateBlockVisibility(unsigned auiHandle, bool (*aCheckFunc)(unsigned));
};

// src: PC_PDB_2019 0x1428302d0
void BSDistantObjectInstanceRenderer::UpdateBlockVisibility(
    unsigned auiHandle, bool (*aCheckFunc)(unsigned)) {
  InstanceBlock *pBlock = GetBlock(auiHandle);
  if (pBlock && pBlock->eState != 2) {
    unsigned uiCount = pBlock->uiInstanceCount;
    pBlock->eState = 0;
    pBlock->uiVisibleCount = 0;
    unsigned *pVisible = static_cast<unsigned *>(ScrapHeap_Allocate(
        MemoryManager_GetThreadScrapHeap(GetMemoryManager()), uiCount * sizeof(unsigned), 8));
    for (unsigned i = 0; i < uiCount; ++i) {
      unsigned uiID = pBlock->pInstanceIDs[i];
      if (aCheckFunc(uiID)) {
        pVisible[pBlock->uiVisibleCount] = i;
        ++pBlock->uiVisibleCount;
      }
    }
    if (pBlock->uiVisibleCount)
      BSGraphics_Renderer_WriteToStructuredBuffer(&BSGraphics_gRenderer, pBlock->pVisibleIndices, pVisible,
                    sizeof(unsigned), pBlock->uiVisibleCount);
    ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(GetMemoryManager()), pVisible);
  }
}
}   // namespace ns_BSDistantObjectInstanceRenderer_UpdateBlockVisibility

// @f4 0x142830460  bsshader/BSDistantObjectInstanceRenderer.cpp:126
namespace ns_BSDistantObjectInstanceRenderer_ShowAllForBlock {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  struct iterator {
    T *p;
    iterator(T *ap) : p(ap) {}
    T &operator*() const { return *p; }
    iterator &operator++() { ++p; return *this; }
    bool operator!=(const iterator &o) const { return p != o.p; }
  };
  bool empty() const { return size == 0; }
  iterator begin() const { return iterator(empty() ? 0 : static_cast<T *>(data)); }
  iterator end() const { return iterator(empty() ? 0 : static_cast<T *>(data) + size); }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
class BSTriShape;
namespace BSGraphics {
class StructuredBuffer;
class Renderer;
} // namespace BSGraphics
extern void *ScrapHeap_Allocate(ScrapHeap *self, unsigned __int64 aSize,
                           unsigned __int64 aAlignment);
extern void ScrapHeap_Deallocate(ScrapHeap *self, void *apMem);
extern void BSGraphics_Renderer_WriteToStructuredBuffer(BSGraphics::Renderer *self,
                          BSGraphics::StructuredBuffer *apBuffer,
                          void *apSource, unsigned int auiElementSize,
                          unsigned int auiElementCount);
extern BSGraphics::Renderer BSGraphics_gRenderer;

class BSDistantObjectInstanceRenderer {
public:
  struct InstanceBlock {
    unsigned uiHandle;
    unsigned uiInstanceCount;
    unsigned uiVisibleCount;
    BSGraphics::StructuredBuffer *pTransforms, *pVisibleIndices;
    unsigned *pInstanceIDs;
    unsigned eState;
  };
  struct InstancedGeom {
    unsigned uiID;
    BSTriShape *spGeom;
    BSTArray<InstanceBlock> Blocks;
  };
  BSTArray<InstancedGeom> ObjectTypes;
  unsigned uiNextHandle;
  BSRenderPass *pPass;
  BSLightingShaderMaterial *pMaterial;
  unsigned uiGeomCount;
  NiPoint3 WorldOffset;
  NiMatrix3 WorldRotate;
  bool bEnabled;
  InstanceBlock *GetBlock(unsigned auiHandle) {
    for (InstancedGeom &object : ObjectTypes) {
      for (unsigned i = 0; i < object.Blocks.size; ++i) {
        if (object.Blocks[i].uiHandle == auiHandle)
          return &object.Blocks[i];
      }
    }
    return 0;
  }
  void ShowAllForBlock(unsigned auiHandle);
};

// src: PC_PDB_2019 0x142830460
void BSDistantObjectInstanceRenderer::ShowAllForBlock(unsigned auiHandle) {
  InstanceBlock *pBlock = GetBlock(auiHandle);
  if (pBlock) {
    unsigned uiCount = pBlock->uiInstanceCount;
    unsigned *pVisible = static_cast<unsigned *>(ScrapHeap_Allocate(
        MemoryManager::Instance().GetThreadScrapHeap(), uiCount * sizeof(unsigned), 8));
    for (unsigned i = 0; i < uiCount; ++i)
      pVisible[i] = i;
    BSGraphics_Renderer_WriteToStructuredBuffer(&BSGraphics_gRenderer, pBlock->pVisibleIndices, pVisible,
                  sizeof(unsigned), uiCount);
    ScrapHeap_Deallocate(MemoryManager::Instance().GetThreadScrapHeap(), pVisible);
    pBlock->uiVisibleCount = pBlock->uiInstanceCount;
    pBlock->eState = 1;
  }
}
}   // namespace ns_BSDistantObjectInstanceRenderer_ShowAllForBlock

// @f4 0x1428305c0  bsshader/BSDistantObjectInstanceRenderer.cpp:143
namespace ns_BSDistantObjectInstanceRenderer_UnCullBlock {
struct BlockInstance {
    unsigned int uiHandle;
    unsigned int pad04;
    unsigned int uiCount;
    unsigned int pad0c[7];
    unsigned int uiVisible;
    unsigned int pad2c;
};

struct InstancedGeom {
    void* pGeom;
    void* pad08;
    BlockInstance* pBlocks;
    unsigned int uiCapacity;
    unsigned int pad1c;
    unsigned int uiBlocks;
    unsigned int pad24;
};

struct GeomArray {
    InstancedGeom* data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
    struct iterator { InstancedGeom* p; iterator(InstancedGeom* a) : p(a) {} bool operator!=(const iterator& o) const { return p != o.p; } void operator++() { ++p; } InstancedGeom& operator*() const { return *p; } };
    iterator begin() { return !size ? 0 : data; }
    iterator end() { return !size ? 0 : data + size; }
};

class BSDistantObjectInstanceRenderer {
public:
    void UnCullBlock(unsigned int auiHandle);
    GeomArray ObjectTypes;
};

// src: PC_PDB_2019 0x1428305c0
void BSDistantObjectInstanceRenderer::UnCullBlock(unsigned int auiHandle)
{
    for (InstancedGeom& g : ObjectTypes) { InstancedGeom* it = &g;
        for (unsigned int i = 0; i < it->uiBlocks; ++i) {
            if (it->pBlocks[i].uiHandle == auiHandle) {
                BlockInstance* p = &it->pBlocks[i];
                if (p) {
                    p->uiVisible = 0;
                    p->uiCount = 0;
                }
                return;
            }
        }
    }
}
}   // namespace ns_BSDistantObjectInstanceRenderer_UnCullBlock

// @f4 0x142830640  bsshader/BSDistantObjectInstanceRenderer.cpp:155
namespace ns_BSDistantObjectInstanceRenderer_CullBlock {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        T& operator*() const { return *pCurrent; }
        T* operator->() const { return pCurrent; }

        T* pCurrent;
    };

    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (BSDistantObjectInstanceRenderer, 128 bytes: ObjectTypes at 0x0, the rest unused here)
class BSDistantObjectInstanceRenderer
{
public:
    // One placed instance (48 bytes; field names assumed).
    struct InstanceData
    {
        unsigned int uiHandle;      // 0x00
        unsigned int uiPad04;
        unsigned int uiCount;       // 0x08
        char cData0C[0x28 - 0x0c];
        unsigned int eState;        // 0x28
        unsigned int uiPad2C;
    };

    // One instanced object type and its instances (40 bytes; field names after 0x10 assumed).
    struct InstancedGeom
    {
        void* pData00;
        void* pData08;
        BSTArray<InstanceData> Instances;   // 0x10

        // Finds the index of the instance with a handle.
        bool FindInstanceIndex(unsigned int auiHandle, unsigned int& aruiIndex) const
        {
            const BSTArray<InstanceData>& rInstances = Instances;
            for (unsigned int i = 0; i < rInstances.GetSize(); ++i)
            {
                if (rInstances[i].uiHandle == auiHandle)
                {
                    aruiIndex = i;
                    return true;
                }
            }
            return false;
        }
    };

    void CullBlock(unsigned int auiHandle);

    BSTArray<InstancedGeom> ObjectTypes;   // 0x00
};

// Marks the instance with a handle culled and empties it.
// src: PC_PDB_2019 0x142830640
void BSDistantObjectInstanceRenderer::CullBlock(unsigned int auiHandle)
{
    for (BSTArray<InstancedGeom>::iterator it = ObjectTypes.begin(), itEnd = ObjectTypes.end(); it != itEnd; ++it)
    {
        unsigned int uiIndex;
        if (it->FindInstanceIndex(auiHandle, uiIndex))
        {
            InstanceData* pInstance = &it->Instances[uiIndex];
            if (pInstance)
            {
                pInstance->eState = 2;
                pInstance->uiCount = 0;
            }
            return;
        }
    }
}
}   // namespace ns_BSDistantObjectInstanceRenderer_CullBlock

// @f4 0x1428306c0  bsshader/BSDistantObjectInstanceRenderer.cpp:197
namespace ns_BSDistantObjectInstanceRenderer_Render {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *begin() const { return !size ? 0 : static_cast<T *>(data); }
  T *end() const { return !size ? 0 : static_cast<T *>(data) + size; }
};
struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &v) {
    Set(v.x, v.y, v.z, v.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 m_pEntry[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
class BSShaderProperty;
namespace BSGraphics {
class TriShape;
class StructuredBuffer;
class Renderer;
} // namespace BSGraphics
class BSGeometry {
public:
  char objectAndLocalTransform[0x70];
  NiTransform m_kWorld;
  char boundAndSceneData[0x80];
  BSShaderProperty *spProperties[2];
  void *spSkinInstance;
  BSGraphics::TriShape *pRendererData;
  unsigned __int64 uiVertexDesc;
  char geometryState[8];
  unsigned __int64 GetVertexDesc() const;
};
class BSTriShape : public BSGeometry {
public:
  unsigned TriangleCount, VertexCount;
};
class BSRenderPass {
public:
  void *pCommandBuffer, *pShader;
  BSShaderProperty *pShaderProperty;
  BSGeometry *pGeometry;
  char passState[0x28];
  unsigned uiPassEnum;
};
class BSShader {
public:
  virtual ~BSShader();
  virtual void DeleteThis();
  virtual bool SetupTechnique(unsigned);
  virtual void RestoreTechnique(unsigned);
  virtual void SetupMaterial(BSLightingShaderMaterial *);
  virtual void RestoreMaterial(BSLightingShaderMaterial *);
  virtual void SetupMaterialSecondary(BSLightingShaderMaterial *);
  virtual void SetupGeometry(BSRenderPass *);
};
extern BSShader *BSShaderManager_GetShader(int);
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void BSGraphics_Renderer_VSSetStructuredBufferSR(void *, unsigned, void *);
extern void BSGraphics_Renderer_DrawInstancedTriShape(void *, void *, unsigned, unsigned, unsigned,
                          unsigned __int64, void *);
class BSDistantObjectInstanceRenderer {
public:
  struct InstanceBlock {
    unsigned __int64 handle;
    unsigned instanceCount;
    BSGraphics::StructuredBuffer *transforms, *parameters;
    void *data;
    unsigned state;
  };
  struct InstancedGeom {
    unsigned uiID;
    BSTriShape *spGeom;
    BSTArray<InstanceBlock> Blocks;
  };
  BSTArray<InstancedGeom> ObjectTypes;
  unsigned uiNextHandle;
  BSRenderPass *pPass;
  BSLightingShaderMaterial *pMaterial;
  unsigned uiGeomCount;
  NiPoint3 WorldOffset;
  NiMatrix3 WorldRotate;
  bool bEnabled;
  void Render();
};
// src: PC_PDB_2019 0x1428306c0
void BSDistantObjectInstanceRenderer::Render() {
  if (!bEnabled)
    return;
  BSShader *shader = BSShaderManager_GetShader(4);
  if (!shader->SetupTechnique(pPass->uiPassEnum))
    return;
  shader->SetupMaterial(pMaterial);
  for (InstancedGeom &object : ObjectTypes) {
    BSTriShape *geom = object.spGeom;
    geom->m_kWorld.translate = WorldOffset;
    geom->m_kWorld.rotate = WorldRotate;
    pPass->pGeometry = geom;
    pPass->pShaderProperty = object.spGeom->spProperties[1];
    shader->SetupGeometry(pPass);
    for (InstanceBlock &block : object.Blocks) {
      if (block.instanceCount > 0 && block.state != 2) {
        BSGraphics_Renderer_VSSetStructuredBufferSR(&BSGraphics_gRenderer, 6, block.transforms);
        BSGraphics_Renderer_VSSetStructuredBufferSR(&BSGraphics_gRenderer, 7, block.parameters);
        unsigned triangles = object.spGeom->TriangleCount;
        BSGraphics::TriShape *data = object.spGeom->pRendererData;
        BSGraphics_Renderer_DrawInstancedTriShape(&BSGraphics_gRenderer, data, 0, triangles, block.instanceCount,
                      object.spGeom->GetVertexDesc(), 0);
      }
    }
  }
}
}   // namespace ns_BSDistantObjectInstanceRenderer_Render

// @f4 0x142830940  bsshader/BSDistantObjectInstanceRenderer.cpp:232
namespace ns_BSDistantObjectInstanceRenderer_CreateTransformBuffer {
extern char BSGraphics_gRenderer[];
struct BSDistantObjectInstanceDataBlock {
    char pad00[0x10];
    void* pData;     // 10
    char pad18[8];
    uint32_t uiInstanceCount;  // 20
};
void BSGraphics_Renderer_CreateStructuredBuffer(void* table, uint32_t kind, uint32_t size, bool a, bool b, void* data, bool c, bool d);

// Registers the item's data (kind 0x20) with the table at 0x1461e0900.
void BSDistantObjectInstanceRenderer_CreateTransformBuffer(BSDistantObjectInstanceRenderer* self, BSDistantObjectInstanceDataBlock* apInstanceData)
{
    BSGraphics_Renderer_CreateStructuredBuffer(BSGraphics_gRenderer, 0x20, apInstanceData->uiInstanceCount, true, false, apInstanceData->pData, false, false);
}
}   // namespace ns_BSDistantObjectInstanceRenderer_CreateTransformBuffer

// @f4 0x142830980  bsshader/BSDistantObjectInstanceRenderer.cpp:239
namespace ns_BSDistantObjectInstanceRenderer_CreateVisibilityBuffer {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;


class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* storage, unsigned* state);
};

namespace BSGraphics {
class StructuredBuffer;
class Renderer {
public:
    StructuredBuffer* CreateStructuredBuffer(unsigned stride, unsigned count,
                                              bool unorderedAccess, bool readBack,
                                              const void* data, bool cpuWrite, bool reserved);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;

class BSDistantObjectInstanceDataBlock {
public:
    unsigned char objectData[0x20];
    unsigned instanceCount;
};

class BSDistantObjectInstanceRenderer {
    BSGraphics::StructuredBuffer* CreateVisibilityBuffer(BSDistantObjectInstanceDataBlock* block);
};

// src: PC_PDB_2019 0x142830980
BSGraphics::StructuredBuffer* BSDistantObjectInstanceRenderer::CreateVisibilityBuffer(
    BSDistantObjectInstanceDataBlock* apInstanceData) {
    const unsigned count = apInstanceData->instanceCount;
    MemoryManager* memory = MemoryManager::GetSingleton();
    const size_t bytes = static_cast<size_t>(count) * sizeof(unsigned);
    unsigned* indices = static_cast<unsigned*>(memory->GetThreadScrapHeap()->Allocate(bytes, 8));
    for (unsigned index = 0; index < apInstanceData->instanceCount; ++index)
        indices[index] = index;

    BSGraphics::StructuredBuffer* buffer = BSGraphics_gRenderer.CreateStructuredBuffer(
        sizeof(unsigned), apInstanceData->instanceCount, true, true, indices, false, false);
    MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(indices);
    return buffer;
}
}   // namespace ns_BSDistantObjectInstanceRenderer_CreateVisibilityBuffer

// @f4 0x142830a60  bsshader/BSDistantObjectInstanceRenderer.cpp:249
namespace ns_BSDistantObjectInstanceRenderer_CreateRenderPass {
extern "C" void* BSRenderPass_operator_new(uint32_t size);
extern "C" void* BSRenderPass_ctor(void* ptr);
extern "C" void* BSShaderManager_St_spClipVolumeGeom_m_pObject;
extern "C" void* BSDFPrePassShader_pInstance;

struct BSDistantObjectInstanceRenderer {
    uint8_t unk00[0x20];
    void* pPass;
};

extern "C" void BSDistantObjectInstanceRenderer_CreateRenderPass(BSDistantObjectInstanceRenderer* self)
{
    uint32_t edi = 0x91a;
    if (BSShaderManager_St_spClipVolumeGeom_m_pObject != nullptr) {
        edi = 0x2000091a;
    }
    void* rax = BSRenderPass_operator_new(0x58);
    void* rcx;
    if (rax != nullptr) {
        rcx = BSRenderPass_ctor(rax);
    } else {
        rcx = nullptr;
    }
    self->pPass = rcx;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 8) = BSDFPrePassShader_pInstance;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self->pPass) + 0x48) = edi;
    *(reinterpret_cast<uint8_t*>(self->pPass) + 0x4c) = 0;
}
}   // namespace ns_BSDistantObjectInstanceRenderer_CreateRenderPass

// @f4 0x142830b50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDistantObjectInstanceRenderer_lambda_e44a435a_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSDistantObjectInstanceRenderer_lambda_e44a435a_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSDistantObjectInstanceRenderer_lambda_e44a435a_operator_call

// @f4 0x142830be0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSDistantObjectInstanceRenderer_lambda_f9b34460_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x142830c00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDistantObjectInstanceRenderer_lambda_f9b34460_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSDistantObjectInstanceRenderer_lambda_f9b34460_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSDistantObjectInstanceRenderer_lambda_f9b34460_helper_func_cdecl

// @f4 0x142830c90  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSDistantObjectInstanceRenderer {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(const BSTArray& other);
    template<class P0> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0);
};



class BSDistantObjectInstanceRenderer {
public:
    struct InstanceData;
    struct InstancedGeom {
        unsigned id;
        NiPointer<BSGeometry> geometry;
        BSTArray<InstanceData, BSTArrayHeapAllocator> instances;
    };
};

typedef BSTArray<BSDistantObjectInstanceRenderer::InstanceData, BSTArrayHeapAllocator> InstanceArray;
extern void BSTArray_ctor_BSDistantObjectInstanceRenderer_InstanceBlock_BSDistantObjectInstanceRenderer(InstanceArray*, const InstanceArray&) throw();
template<> inline InstanceArray::BSTArray(const InstanceArray& other) { BSTArray_ctor_BSDistantObjectInstanceRenderer_InstanceBlock_BSDistantObjectInstanceRenderer(this, other); }

typedef BSDistantObjectInstanceRenderer::InstancedGeom Element;

template<> template<>
// src: PC_PDB_2019 0x142830c90
void BSTArray<Element, BSTArrayHeapAllocator>::ConstructItems<const Element&>(
    unsigned aiStartIndex, unsigned aiCount, const Element& aP0)
{
    Element* next = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Element(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSDistantObjectInstanceRenderer

// @f4 0x142830d00  bscore/BSTArray.inl:102
namespace ns_BSTArray_ctor_BSDistantObjectInstanceRenderer_InstanceBlock_BSDistantObjectInstanceRenderer {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase,
// BSTArrayBase::InitialReserve)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

class Unknown_Buffer;

// The state of an instance block.  src: PC_PDB_2019 0x142830d00 (layout)
enum Unknown_BlockState {
    kUnknown_BlockState0 = 0
};

// A block of distant object instances.  src: PC_PDB_2019 0x142830d00 (layout of BSDistantObjectInstanceRenderer::InstanceBlock)
struct Unknown_InstanceBlock {
    uint32_t uiHandle;
    uint32_t uiInstanceCount;
    uint32_t uiActiveInstanceCount;
    Unknown_Buffer* pTransforms;
    Unknown_Buffer* pVisibility;
    uint32_t* pIDs;
    Unknown_BlockState State;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const Unknown_InstanceBlock* item) : item(item) {}
    const Unknown_InstanceBlock& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const Unknown_InstanceBlock* item;
};

// A BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x142830d00
class Unknown_Array {
public:
    Unknown_Iterator begin() const
    {
        const Unknown_InstanceBlock* first = nullptr;
        if (base.size) {
            first = static_cast<const Unknown_InstanceBlock*>(allocator.data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const Unknown_InstanceBlock* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown_InstanceBlock*>(allocator.data) + base.size;
        }
        return Unknown_Iterator(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(Unknown_InstanceBlock));
    }

    void Add(const Unknown_InstanceBlock& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_InstanceBlock));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_InstanceBlock*>(allocator.data) + index) Unknown_InstanceBlock(item);
        }
    }

    // The copy constructor.
    Unknown_Array* BSTArray_ctor_BSDistantObjectInstanceRenderer_InstanceBlock_BSDistantObjectInstanceRenderer(const Unknown_Array& aCopy);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown_Array* Unknown_Array::BSTArray_ctor_BSDistantObjectInstanceRenderer_InstanceBlock_BSDistantObjectInstanceRenderer(const Unknown_Array& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace ns_BSTArray_ctor_BSDistantObjectInstanceRenderer_InstanceBlock_BSDistantObjectInstanceRenderer

// @f4 0x142830e10  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSDistantObjectInstanceRenderer_InstanceBlock_BSDistantObjectInstanceRenderer_2 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_BSDistantObjectInstanceRenderer_InstanceBlock_BSDistantObjectInstanceRenderer_2(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSDistantObjectInstanceRenderer_InstanceBlock_BSDistantObjectInstanceRenderer_2

// @f4 0x142830e30  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_InstancedGeom {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_InstancedGeom: construct the array allocator and base, then return it.
void* BSTArray_ctor_InstancedGeom(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_InstancedGeom

// @f4 0x142830e90
namespace ns_BSDistantObjectInstanceRenderer_InstancedGeom_ctor {
struct BSTriShape {
    char pad00[8];
    volatile long refCount;  // 08
};
struct InstancedGeom {
    uint32_t id;          // 00
    char pad04[4];
    BSTriShape* ref;   // 08
    char member[8];       // 10
};
void BSTArray_ctor_BSDistantObjectInstanceRenderer_InstanceBlock_BSDistantObjectInstanceRenderer(void* member, const void* source);

// Copies the object: its id, a new reference to its object, then the member at +0x10 (BSTArray_ctor_BSDistantObjectInstanceRenderer_InstanceBlock_BSDistantObjectInstanceRenderer).
InstancedGeom* BSDistantObjectInstanceRenderer_InstancedGeom_ctor(InstancedGeom* object, const InstancedGeom* source)
{
    object->id = source->id;
    object->ref = source->ref;
    BSTriShape* ref = source->ref;
    if (ref) {
        _InterlockedIncrement(&ref->refCount);
    }
    object->ref = ref;
    BSTArray_ctor_BSDistantObjectInstanceRenderer_InstanceBlock_BSDistantObjectInstanceRenderer(object->member, source->member);
    return object;
}
}   // namespace ns_BSDistantObjectInstanceRenderer_InstancedGeom_ctor

// @f4 0x142830ed0
namespace ns_BSDistantObjectInstanceRenderer_InstancedGeom_ctor_2 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BSDistantObjectInstanceRenderer {
// One geometry drawn many times far away.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class InstancedGeom {
public:
    InstancedGeom();

    uint64_t unknown00;
    void* geometry;
    BSTArray instances;
};

// src: modding community (Buffout 4 PDB)
InstancedGeom::InstancedGeom() : geometry(0)
{
}
}
}   // namespace ns_BSDistantObjectInstanceRenderer_InstancedGeom_ctor_2

// @f4 0x142830f10  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_InstanceBlock {
struct BSDistantObjectInstanceRenderer_InstanceBlock;  // BSDistantObjectInstanceRenderer::InstanceBlock
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>
struct BSDistantObjectInstanceRenderer_InstanceBlockArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_InstanceBlock();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSDistantObjectInstanceRenderer_InstanceBlockArray::BSTArray_dtor_InstanceBlock()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_InstanceBlock

// @f4 0x142830f50  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_InstancedGeom {
// src: PC_PDB_2019 0x142830f50 (declaration types; members are read and written at byte offsets)

void BSTArrayBase_dtor(uint8_t*);
void BSTArrayHeapAllocator_Deallocate(uint8_t*);
void BSTArrayHeapAllocator_dtor(uint8_t*);

void BSTArray_dtor_InstancedGeom(uint8_t* self)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t t0;
    uint64_t t1;
    int32_t interlockedDecrement;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint32_t*)(self + 0x10) != 0)) {
            v0 = (t0 + (uint64_t)0x10);
            v1 = (uint64_t)*(uint32_t*)(self + 0x10);
            do {
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)v0) != (uint64_t)0)) {
                    BSTArrayHeapAllocator_Deallocate((uint8_t*)v0);
                    *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x10) = 0;
                }
                BSTArrayBase_dtor((uint8_t*)(v0 + (uint64_t)0x10));
                BSTArrayHeapAllocator_dtor((uint8_t*)v0);
                t1 = *(uint64_t*)((uint8_t*)(uint8_t*)v0 - 0x8);
                if ((t1 != (uint64_t)0)) {
                    interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
                    if ((interlockedDecrement == 0)) {
                        ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
                    }
                }
                v0 = (v0 + (uint64_t)0x28);
                v1 = (v1 - (uint64_t)1);
            } while ((v1 != (uint64_t)0));
            v2 = v0;
        } else {
            v2 = t0;
        }
        BSTArrayHeapAllocator_Deallocate(self);
        *(uint32_t*)(self + 0x10) = 0;
        v3 = v2;
    } else {
        v3 = (uint64_t)0;
    }
    BSTArrayBase_dtor((self + 0x10));
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_dtor_InstancedGeom

// @f4 0x142831120
namespace ns_BSDistantObjectInstanceRenderer_InstancedGeom_scalar_deleting_dtor {
struct InstancedGeom;
struct BSTriShape;

struct InstancedGeom
{
    uint8_t pad0[0x8];
    BSTriShape* m8; // +0x8
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
};

struct BSTriShape
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, InstancedGeom*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

InstancedGeom* BSDistantObjectInstanceRenderer_InstancedGeom_scalar_deleting_dtor(InstancedGeom* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m10, apArg2);
        apArg1->m20 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m20);
    BSTArrayHeapAllocator_dtor(&apArg1->m10);
    if (apArg1->m8 != 0)
    {
        BSTriShape* value4 = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value4->vf1();
        }
    }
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
}   // namespace ns_BSDistantObjectInstanceRenderer_InstancedGeom_scalar_deleting_dtor

// @f4 0x1428311c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_InstanceBlock {
// BSDistantObjectInstanceRenderer::InstanceBlock
struct InstanceBlock {
    uint64_t value0;
    uint64_t value1;
    uint64_t pTransforms;
    uint64_t pVisibility;
    uint64_t pIDs;
    uint64_t value5;
};

// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>
struct BSDistantObjectInstanceRenderer_InstanceBlockArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const InstanceBlock& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSDistantObjectInstanceRenderer_InstanceBlockArray::Add(const InstanceBlock& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(InstanceBlock));
    if (index != (uint32_t)-1) {
        new (&static_cast<InstanceBlock*>(data)[index]) InstanceBlock(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_InstanceBlock

// @f4 0x1428312f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_InstanceBlock {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSDistantObjectInstanceRenderer();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSDistantObjectInstanceRenderer()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 48);
}
}   // namespace ns_BSTArray_AddUninitialized_InstanceBlock

// @f4 0x142831330  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_InstancedGeom {
struct BSDistantObjectInstanceRenderer_InstancedGeom;  // BSDistantObjectInstanceRenderer::InstancedGeom

// BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>
struct BSDistantObjectInstanceRenderer_InstancedGeomArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSDistantObjectInstanceRenderer_InstancedGeomArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSDistantObjectInstanceRenderer::InstancedGeom) */);
}
}   // namespace ns_BSTArray_AddUninitialized_InstancedGeom

// @f4 0x142831370  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_InstanceBlock {
struct BSDistantObjectInstanceRenderer_InstanceBlock;  // BSDistantObjectInstanceRenderer::InstanceBlock

// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>
struct BSDistantObjectInstanceRenderer_InstanceBlockArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSDistantObjectInstanceRenderer_InstanceBlockArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_InstanceBlock

// @f4 0x1428313a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_InstancedGeom {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;     // 0x08
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer
{
public:
    ~NiPointer() throw()
    {
        NiRefObject* p = m_pObject;
        if (p && AtomicDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
    T* m_pObject;
};

class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T, class A>
class BSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~BSTArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
    void Clear(bool abFreeMemory);
};

namespace BSDistantObjectInstanceRenderer
{
    struct InstancedGeom
    {
        void* pad00;                    // 0x00
        NiPointer<NiRefObject> spRef;   // 0x08
        BSTArray<void*, BSTArrayHeapAllocator> kList;   // 0x10
    };
}

// src: PC_PDB_2019 0x1428313a0
template <>
void BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
    typedef BSDistantObjectInstanceRenderer::InstancedGeom Elem;
    if (data)
    {
        uint32_t n = size;
        if (n != 0)
        {
            Elem* e = (Elem*)data;
            uint64_t i = n;
            do
            {
                e->~Elem();
                ++e;
                --i;
            } while (i != 0);
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_InstancedGeom

// @f4 0x1428314e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSDistantObjectInstanceRenderer {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BSDistantObjectInstanceRenderer(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSDistantObjectInstanceRenderer(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 48);
}
}   // namespace ns_BSTArray_InitialReserve_BSDistantObjectInstanceRenderer

// @f4 0x142831520  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSDistantObjectInstanceRenderer {
struct BSDistantObjectInstanceRenderer_InstanceBlock;  // BSDistantObjectInstanceRenderer::InstanceBlock

// BSTArray<BSDistantObjectInstanceRenderer::InstanceBlock, BSTArrayHeapAllocator>
struct BSDistantObjectInstanceRenderer_InstanceBlockArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSDistantObjectInstanceRenderer_InstanceBlockArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 48  /* sizeof(BSDistantObjectInstanceRenderer::InstanceBlock) */);
}
}   // namespace ns_BSTArray_MoveItems_BSDistantObjectInstanceRenderer

// @f4 0x142831590  bscore/BSTArray.inl:1040
void BSTArray_Remove_BSDistantObjectInstanceRenderer(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x0) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x0), index, index + count, base->size - index - count, 0x30);
        base->size -= count;
    }
}

// @f4 0x142b4bbd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDistantObjectInstanceRenderer {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDistantObjectInstanceRenderer();

void init_BSResource_StreamerTraits_MaxKeyValue_BSDistantObjectInstanceRenderer()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSDistantObjectInstanceRenderer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDistantObjectInstanceRenderer

// @f4 0x142c093a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDistantObjectInstanceRenderer()
{
}
