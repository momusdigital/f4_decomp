// Functions of bsshader/BSBatchRenderer in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray_inst.h"
#include <stdint.h>
#include <stdlib.h>
#include "NiPoint3.h"
#include "shared/HandleOwner.h"
#include "NiBound.h"
#include "shared/BSTSmallIndexScatterTableUtil.h"
#include "types/BSRenderPass.h"
#include "NiExtraData.h"
#include "types/BSShaderProperty.h"
#include "types/BSShaderMaterial.h"
#include "types/PersistentPassList.h"
#include "shared/BSShader.h"
#include "enums/BATCHRENDERER_CREATION_MODE.h"

// @f4 0x14287daf0  bsshader/BSBatchRenderer.cpp:115
namespace ns_BSBatchRenderer_ctor {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager*, unsigned*) throw();
void* MemoryManager_Allocate(HeapManager*, size_t, unsigned, bool) throw();
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern __declspec(thread) unsigned etMemContextS;
extern __declspec(thread) unsigned BSBatchRenderer_iGroupingAlphas;
extern unsigned BSGraphics_gState_uiFrameCount;

// Geometry and render-pass allocations share a thread-local heap category.
struct RenderHeapScope {
    unsigned previous;
    RenderHeapScope() : previous(etMemContextS) { etMemContextS = 30; }
    ~RenderHeapScope() { etMemContextS = previous; }
};

struct BSRenderPass;
struct PassEntry {
    BSRenderPass* head;
    BSRenderPass* tail;
    PassEntry() : head(0), tail(0) {}
};

struct PassIterator {
    PassEntry* position;
    PassIterator(PassEntry* value) : position(value) {}
    PassEntry& operator*() const { return *position; }
    PassIterator& operator++() {
        ++position;
        return *this;
    }
    bool operator!=(const PassIterator& rhs) const { return position != rhs.position; }
};

struct PassArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
    PassArray() {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&count);
    }
    bool empty() const { return count.size == 0; }
    PassIterator begin() const { return empty() ? 0 : static_cast<PassEntry*>(storage.data); }
    PassIterator end() const { return empty() ? 0 : static_cast<PassEntry*>(storage.data) + count.size; }
};

struct PassIndexEntry;
extern PassIndexEntry BSTSmallIndexScatterTableUtil_uiInvalidTableA;
struct PassIndex {
    void* allocator;
    PassIndexEntry* entries;
    unsigned capacity;
    unsigned mask;
    unsigned freeCount;
    unsigned freeIndex;
    PassIndex() : entries(&BSTSmallIndexScatterTableUtil_uiInvalidTableA), capacity(2), mask(1), freeCount(0), freeIndex(0) {}
};

class BSBatchRenderer;
struct GeometryGroup {
    BSBatchRenderer* renderer;
    PassEntry passList;
    float depth;
    unsigned passCount;
    unsigned char flags;
    unsigned char group;
    GeometryGroup(unsigned char index = 255) throw() : passList(), flags(0), group(index) {
        renderer = 0;
        depth = 0.0f;
        passCount = 0;
    }

    static void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
};

// The allocation stores its element count immediately before the first group.
struct AlphaGeometryPool {
    unsigned count;
    GeometryGroup groups[512];
    AlphaGeometryPool() : count(512) {}
    static void* operator new(size_t size) throw() { return GeometryGroup::operator new(size); }
};

struct PassIndexRange {
    unsigned first, last;
};

// src: RTTI
class BSBatchRenderer {
  public:
    BSBatchRenderer(unsigned mode);
    virtual ~BSBatchRenderer();
    PassArray passes[13];
    PassIndex indices[13];
    PassIndexRange ranges[13];
    BSRenderPass* activePass;
    bool enabled;
    GeometryGroup* groups[24];
    unsigned alphaCount;
    GeometryGroup* alphaGroups;
    PassArray pending;
    PassIndex pendingIndex;
    BSRenderPass* current;
    BSRenderPass* head;
    BSRenderPass** tail;
    unsigned passLimit;
};

BSBatchRenderer::BSBatchRenderer(unsigned aeBatchRendererCreationType)
    : enabled(true), pendingIndex(), current(0), head(0), tail(&head), passLimit(BSGraphics_gState_uiFrameCount) {
    RenderHeapScope heap;
    activePass = 0;
    BSBatchRenderer_iGroupingAlphas = 0;
    alphaGroups = 0;
    {
        RenderHeapScope clearHeap;
        for (unsigned index = 0; index < 13; ++index) {
            for (auto& entry : passes[index])
                entry.head = 0;
            ranges[index].last = 0xffff;
            ranges[index].first = 0xffff;
        }
    }
    switch (aeBatchRendererCreationType) {
    case BRCM_NORMAL:
        groups[0] = new GeometryGroup(0);
        groups[0]->flags |= 1;
        groups[1] = new GeometryGroup(1);
        groups[2] = new GeometryGroup(2);
        groups[3] = new GeometryGroup(3);
        groups[4] = new GeometryGroup(4);
        groups[5] = new GeometryGroup(5);
        groups[6] = new GeometryGroup(6);
        groups[7] = new GeometryGroup(7);
        groups[8] = new GeometryGroup(8);
        groups[9] = new GeometryGroup(9);
        groups[10] = new GeometryGroup(10);
        groups[11] = new GeometryGroup(11);
        groups[12] = new GeometryGroup(12);
        groups[13] = new GeometryGroup(13);
        groups[14] = new GeometryGroup(14);
        groups[14]->flags |= 1;
        groups[15] = new GeometryGroup(15);
        groups[16] = new GeometryGroup(16);
        groups[17] = new GeometryGroup(17);
        groups[18] = new GeometryGroup(18);
        groups[19] = new GeometryGroup(19);
        groups[20] = new GeometryGroup(20);
        groups[21] = new GeometryGroup(21);
        groups[22] = new GeometryGroup(22);
        groups[23] = new GeometryGroup(255);
        groups[23]->flags |= 1;
        {
            AlphaGeometryPool* pool = new AlphaGeometryPool;
            alphaGroups = pool ? pool->groups : 0;
        }
        break;
    case BRCM_NO_GROUPS:
        groups[0] = 0;
        groups[1] = 0;
        groups[2] = 0;
        groups[3] = 0;
        groups[4] = 0;
        groups[5] = 0;
        groups[6] = 0;
        groups[7] = 0;
        groups[8] = 0;
        groups[9] = 0;
        groups[10] = 0;
        groups[11] = 0;
        groups[12] = 0;
        groups[13] = 0;
        groups[14] = 0;
        groups[15] = 0;
        groups[16] = 0;
        groups[17] = 0;
        groups[18] = 0;
        groups[19] = 0;
        groups[20] = 0;
        groups[21] = 0;
        groups[22] = 0;
        groups[23] = 0;
        break;
    case BRCM_ALPHA_GROUP:
        groups[0] = 0;
        groups[1] = 0;
        groups[2] = 0;
        groups[3] = 0;
        groups[4] = 0;
        groups[5] = 0;
        groups[6] = 0;
        groups[7] = new GeometryGroup(7);
        groups[8] = new GeometryGroup(8);
        groups[9] = 0;
        groups[10] = 0;
        groups[11] = 0;
        groups[12] = new GeometryGroup(12);
        groups[13] = 0;
        groups[14] = 0;
        groups[15] = 0;
        groups[16] = 0;
        groups[17] = 0;
        groups[18] = 0;
        groups[19] = 0;
        groups[20] = 0;
        groups[21] = 0;
        groups[22] = 0;
        groups[23] = new GeometryGroup(255);
        groups[23]->flags |= 1;
        break;
    }
    alphaCount = 0;
}
}   // namespace ns_BSBatchRenderer_ctor

// @f4 0x14287eb60  bsshader/BSBatchRenderer.cpp:275
namespace ns_BSBatchRenderer_ClearRenderPasses {
extern __declspec(thread) unsigned etMemContextS;

struct RenderHeapScope {
    unsigned previous;
    RenderHeapScope() : previous(etMemContextS) { etMemContextS = 30; }
    ~RenderHeapScope() { etMemContextS = previous; }
};
class BSRenderPass {
public:
  ~BSRenderPass() throw();
  static void operator delete(void *apPtr, unsigned __int64) throw();
  char passData[0x40];
  BSRenderPass *pNext;
  char passTail[0x10];
};
struct PassGroup {
  BSRenderPass *passHead;
  unsigned passEnum;
  unsigned short nextPassGroup, commandBufferPasses;
};
template<class T> struct PassIterator {
  T *ptr;
  PassIterator(T *p) : ptr(p) {}
  T &operator*() const { return *ptr; }
  PassIterator &operator++() { ++ptr; return *this; }
  bool operator!=(const PassIterator &other) const { return ptr != other.ptr; }
};
template<class T> struct PassArray {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  bool empty() const { return count.size == 0; }
  PassIterator<T> begin() const { return empty() ? 0 : static_cast<T*>(storage.data); }
  PassIterator<T> end() const { return empty() ? 0 : static_cast<T*>(storage.data) + count.size; }
};
struct PassRange { unsigned first, last; };
class BSBatchRenderer {
public:
  virtual ~BSBatchRenderer() throw();
  PassArray<PassGroup> RenderPassA[13];
  char RenderPassMap[416];
  PassRange kActivePassIndexListA[13];
  void ClearRenderPasses(int aiShader, bool abReportUnrendered, bool abFreePasses);
  __forceinline void ClearPassGroup(int aiIndex, bool abFreePasses) {
    for (PassGroup &group : RenderPassA[aiIndex]) {
      if (abFreePasses) {
        BSRenderPass *ppass = group.passHead;
        while (ppass) {
          BSRenderPass *pnext = ppass->pNext;
          delete ppass;
          ppass = pnext;
        }
      }
      group.passHead = 0;
    }
    ResetActivePassIndexList(aiIndex);
  }
  __forceinline void ResetActivePassIndexList(unsigned int auiIndex) {
    kActivePassIndexListA[auiIndex].last = 0xffff;
    kActivePassIndexListA[auiIndex].first = 0xffff;
  }
};

// src: PC_PDB_2019 0x14287eb60
void BSBatchRenderer::ClearRenderPasses(int aiShader, bool abReportUnrendered, bool abFreePasses) {
  RenderHeapScope heap;
  if (aiShader == 13) {
    for (int i = 0; i < 13; ++i)
      ClearPassGroup(i, abFreePasses);
  } else {
    ClearPassGroup(aiShader, abFreePasses);
  }
}
}   // namespace ns_BSBatchRenderer_ClearRenderPasses

// @f4 0x14287ed20  bsshader/BSBatchRenderer.cpp:306
namespace ns_BSBatchRenderer_ClearPassGroups {
extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread
extern uint32_t BSTSmallIndexScatterTableUtil_uiInvalidTableA;                    // shared empty-table sentinel


// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct PassGroupArray
{
    void* pData;
    uint32_t uiCapacity;
    uint32_t uiAllocatorPadding;
    uint32_t uiSize;

    void clear()
    {
        if (pData)
        {
            uiSize = 0;
        }
    }
};

struct PassGroupMap
{
    void* pArray;
    uint32_t* pTable;
    uint32_t uiTableSize;
    uint32_t uiReserved;
    uint32_t uiFree;
    uint32_t uiLast;

    void Clear()
    {
        if (pTable != &BSTSmallIndexScatterTableUtil_uiInvalidTableA)
        {
            BSTSmallIndexScatterTableUtil::InitializeToUnoccupied(pTable, uiTableSize);
            uiFree = uiTableSize;
            uiLast = uiTableSize - 1;
        }
    }
};

class BSBatchRenderer
{
public:
    virtual ~BSBatchRenderer();

    void ClearPassGroups();

    PassGroupArray RenderPassA[13];
    PassGroupMap RenderPassMap[13];
};

// src: PC_PDB_2019 0x14287ed20
void BSBatchRenderer::ClearPassGroups()
{
    AllocationContextScope kContext;
    kContext.Enter(30);
    for (uint32_t i = 0; i < 13; ++i)
    {
        RenderPassMap[i].Clear();
        RenderPassA[i].clear();
    }
    kContext.Leave();
}
}   // namespace ns_BSBatchRenderer_ClearPassGroups

// @f4 0x14287ede0  bsshader/BSBatchRenderer.cpp:620
namespace ns_BSBatchRenderer_Draw {
struct RendererData;
struct VertexBuffer;
struct SkinInstance;
struct DrawGroup;
struct DrawGroupList;

template <class Field, class Object>
static inline Field& GeometryField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct DynamicTriShapeDrawData {
    void* pBuffer;
    uint32_t Offset;
};

struct GeometryCountSource {
    const void* methods;

    uint16_t GetCount()
    {
        typedef uint16_t (*Method)(GeometryCountSource*);
        return static_cast<const Method*>(methods)[41](this);
    }
};

struct DrawItem {
    uint8_t GetVisible() { return GeometryField<uint8_t>(this, 0x50); }
    uint32_t GetStart() { return GeometryField<uint32_t>(this, 0x4c); }
    void* GetData() { return GeometryField<void*>(this, 0x40); }
};

struct RenderGeometry {
    const void* methods;

    SkinInstance* GetSkin()
    {
        typedef SkinInstance* (*Method)(RenderGeometry*);
        return static_cast<const Method*>(methods)[63](this);
    }

    VertexBuffer* GetBuffer() { return GeometryField<VertexBuffer*>(this, 0x148); }
    uint8_t GetType() { return GeometryField<uint8_t>(this, 0x158); }
    GeometryCountSource* GetCountSource() { return GeometryField<GeometryCountSource*>(this, 0x160); }
    uint32_t GetCount() { return GeometryField<uint32_t>(this, 0x160); }
    uint16_t GetShortCount() { return GeometryField<uint16_t>(this, 0x160); }
    uint16_t GetIndexCount() { return GeometryField<uint16_t>(this, 0x164); }
    uint32_t GetDataSize() { return GeometryField<uint32_t>(this, 0x170); }
    void* GetData() { return GeometryField<void*>(this, 0x170); }
    DrawItem** GetItems() { return GeometryField<DrawItem**>(this, 0x170); }
    uint32_t& GetFrame() { return GeometryField<uint32_t>(this, 0x174); }
    uint32_t GetDataCount() { return GeometryField<uint32_t>(this, 0x178); }
    uint32_t GetItemCount() { return GeometryField<uint32_t>(this, 0x180); }
    DynamicTriShapeDrawData* GetRange() { return &GeometryField<DynamicTriShapeDrawData>(this, 0x1a0); }
    void* GetSecondTexture() { return GeometryField<void*>(this, 0x1e0); }
    void* GetFirstTexture() { return GeometryField<void*>(this, 0x1e8); }
};

struct PassShader {
    uint32_t GetKind() { return GeometryField<uint32_t>(this, 0x18); }
};

struct BSRenderPass {
    void BSBatchRenderer_Draw();

    PassShader* GetShader() { return GeometryField<PassShader*>(this, 0x8); }
    RenderGeometry* GetGeometry() { return GeometryField<RenderGeometry*>(this, 0x18); }
    DrawGroup* GetGroup() { return GeometryField<DrawGroup*>(this, 0x20); }
    DrawGroupList* GetGroupList() { return GeometryField<DrawGroupList*>(this, 0x28); }
    uint8_t GetMode() { return GeometryField<uint8_t>(this, 0x4c); }
    uint8_t GetLevel() { return GeometryField<uint8_t>(this, 0x4e); }
};

extern RendererData BSGraphics_gRenderer;
extern uint32_t BSGraphics_gState_uiFrameCount;

void NVFlex_DebrisInstanceGroupPass_Render(DrawGroupList* list);
void BSInstanceGroupPass_Render(DrawGroup* group);
VertexBuffer* BSGraphics_Renderer_GetParticlesDynamicTriShape(RendererData* renderer);
void* BSGraphics_Renderer_MapDynamicTriShapeDynamicData(RendererData* renderer, RenderGeometry* geometry, VertexBuffer* buffer, DynamicTriShapeDrawData* range, uint32_t size);
void BSGraphics_Utility_PackDynamicParticleData(uint32_t count, RenderGeometry* geometry, void* target);
void BSGraphics_Renderer_UnmapDynamicTriShapeDynamicData(RendererData* renderer, VertexBuffer* buffer, DynamicTriShapeDrawData* range);
void BSGraphics_Renderer_DrawDynamicTriShape(RendererData* renderer, VertexBuffer* buffer, DynamicTriShapeDrawData* range, uint32_t start, uint32_t count, void* extra);
void BSCombinedTriShape_SetupCombinedData(RenderGeometry* geometry);
void BSGraphics_Renderer_VSSetStructuredBufferSR(RendererData* renderer, uint32_t slot, void* texture);
void BSGraphics_Renderer_PSSetStructuredBufferSR(RendererData* renderer, uint32_t slot, void* texture);
void BSGraphics_Renderer_DrawTriShapeLargeIndices(RendererData* renderer, VertexBuffer* buffer, uint32_t start, uint32_t count);
void BSGraphics_Renderer_DrawTriShape_BSGraphicsRenderer(RendererData* renderer, VertexBuffer* buffer, uint32_t start, uint32_t count);
void BSGraphics_Renderer_DrawLineShape(RendererData* renderer, VertexBuffer* buffer, uint32_t count);
void* BSDynamicTriShape_LockDynamicDataForRead(RenderGeometry* geometry);
void BSDynamicTriShape_UnlockDynamicData(RenderGeometry* geometry);
void DrawSegmentedShape(RenderGeometry* geometry, BSRenderPass* pass, DynamicTriShapeDrawData* range);
void* BSGraphics_Renderer_MapDynamicLineShapeDynamicData(RendererData* renderer, VertexBuffer* buffer, uint32_t flags);
void* BSDynamicLines_LockDynamicData(RenderGeometry* geometry);
void BSGraphics_Renderer_UnmapDynamicLineShapeDynamicData(RendererData* renderer, VertexBuffer* buffer);
void BSGraphics_Renderer_DrawDynamicLineShape(RendererData* renderer, VertexBuffer* buffer, uint32_t start, uint32_t count);
void BSDynamicLines_UnlockDynamicData(RenderGeometry* geometry);
void BSGraphics_Renderer_DrawParticleShaderTriShape(RendererData* renderer, void* indices, uint32_t count);
uint32_t BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode(SkinInstance* skin, uint8_t level);
uint32_t BSMergeInstancedTriShape_GetStartIndex(SkinInstance* skin, uint8_t level);
uint32_t BSMeshLODTriShape_GetNumPrimitivesAtLodMode(RenderGeometry* geometry, uint8_t level);
uint32_t BSMeshLODTriShape_GetStartIndex(RenderGeometry* geometry, uint8_t level);
uint32_t BSLODMultiIndexTriShape_GetNumPrimitivesAtLodMode(RenderGeometry* geometry, uint8_t level, uint32_t all);
uint32_t BSLODMultiIndexTriShape_GetStartIndex(RenderGeometry* geometry, uint8_t level, uint32_t all);
void BSGraphics_Renderer_DrawTriShape_IndexBuffer(RendererData* renderer, VertexBuffer* buffer, uint32_t start, uint32_t count, void* data);
void* BSGeometry_GetVertexDesc(RenderGeometry* geometry);
void BSGraphics_Renderer_DrawInstancedTriShape(RendererData* renderer, VertexBuffer* buffer, uint32_t base, uint32_t count, uint32_t start, void* bones, void* data);

void BSRenderPass::BSBatchRenderer_Draw()
{
    RenderGeometry* geometry = GetGeometry();
    if (GetGroupList()) {
        NVFlex_DebrisInstanceGroupPass_Render(GetGroupList());
        return;
    }
    if (GetGroup()) {
        BSInstanceGroupPass_Render(GetGroup());
        return;
    }

    switch (geometry->GetType()) {
    case 1: {
        uint32_t count = geometry->GetCountSource()->GetCount();
        if (count) {
            VertexBuffer* buffer = BSGraphics_Renderer_GetParticlesDynamicTriShape(&BSGraphics_gRenderer);
            DynamicTriShapeDrawData dynamicDrawData;
            dynamicDrawData.pBuffer = 0;
            dynamicDrawData.Offset = 0;
            void* target = BSGraphics_Renderer_MapDynamicTriShapeDynamicData(&BSGraphics_gRenderer, 0, buffer, &dynamicDrawData, count << 6);
            if (target) {
                BSGraphics_Utility_PackDynamicParticleData(count, geometry, target);
                BSGraphics_Renderer_UnmapDynamicTriShapeDynamicData(&BSGraphics_gRenderer, buffer, &dynamicDrawData);
            }
            BSGraphics_Renderer_DrawDynamicTriShape(&BSGraphics_gRenderer, buffer, &dynamicDrawData, 0, count * 2, 0);
        }
        break;
    }
    case 15: {
        int32_t kind = GetShader()->GetKind();
        uint32_t first = 0;
        uint32_t second = 0;
        switch (kind) {
        case 1:
            first = 5;
            second = 6;
            break;
        case 4:
            first = 4;
            second = 6;
            break;
        case 6:
            first = 10;
            second = 11;
            break;
        }
        if (GetShader()->GetKind() == 4)
            BSCombinedTriShape_SetupCombinedData(geometry);
        BSGraphics_Renderer_VSSetStructuredBufferSR(&BSGraphics_gRenderer, first, geometry->GetFirstTexture());
        BSGraphics_Renderer_VSSetStructuredBufferSR(&BSGraphics_gRenderer, second, geometry->GetSecondTexture());
        BSGraphics_Renderer_PSSetStructuredBufferSR(&BSGraphics_gRenderer, first, geometry->GetFirstTexture());
        BSGraphics_Renderer_PSSetStructuredBufferSR(&BSGraphics_gRenderer, second, geometry->GetSecondTexture());
        BSGraphics_Renderer_DrawTriShapeLargeIndices(&BSGraphics_gRenderer, geometry->GetBuffer(), 0, geometry->GetCount());
        BSGraphics_Renderer_VSSetStructuredBufferSR(&BSGraphics_gRenderer, first, 0);
        BSGraphics_Renderer_VSSetStructuredBufferSR(&BSGraphics_gRenderer, second, 0);
        BSGraphics_Renderer_PSSetStructuredBufferSR(&BSGraphics_gRenderer, first, 0);
        break;
    }
    case 3:
        BSGraphics_Renderer_DrawTriShape_BSGraphicsRenderer(&BSGraphics_gRenderer, geometry->GetBuffer(), 0, geometry->GetCount());
        break;
    case 12:
        BSGraphics_Renderer_DrawLineShape(&BSGraphics_gRenderer, geometry->GetBuffer(), geometry->GetShortCount());
        break;
    case 4: {
        uint32_t frame = BSGraphics_gState_uiFrameCount;
        VertexBuffer* buffer = geometry->GetBuffer();
        if (geometry->GetFrame() != frame) {
            geometry->GetFrame() = frame;
            void* target = BSGraphics_Renderer_MapDynamicTriShapeDynamicData(&BSGraphics_gRenderer, geometry, buffer, geometry->GetRange(), 0);
            uint32_t size = geometry->GetDataSize();
            memcpy_s(target, size, BSDynamicTriShape_LockDynamicDataForRead(geometry), size);
            BSDynamicTriShape_UnlockDynamicData(geometry);
            BSGraphics_Renderer_UnmapDynamicTriShapeDynamicData(&BSGraphics_gRenderer, buffer, geometry->GetRange());
        }
        DrawSegmentedShape(geometry, this, geometry->GetRange());
        break;
    }
    case 13: {
        VertexBuffer* buffer = geometry->GetBuffer();
        void* target = BSGraphics_Renderer_MapDynamicLineShapeDynamicData(&BSGraphics_gRenderer, buffer, 0);
        uint32_t size = geometry->GetDataSize();
        memcpy_s(target, size, BSDynamicLines_LockDynamicData(geometry), size);
        BSGraphics_Renderer_UnmapDynamicLineShapeDynamicData(&BSGraphics_gRenderer, buffer);
        BSGraphics_Renderer_DrawDynamicLineShape(&BSGraphics_gRenderer, buffer, 0, geometry->GetShortCount());
        BSDynamicLines_UnlockDynamicData(geometry);
        break;
    }
    case 11: {
        uint32_t count = geometry->GetIndexCount();
        BSGraphics_Renderer_DrawParticleShaderTriShape(&BSGraphics_gRenderer, BSDynamicTriShape_LockDynamicDataForRead(geometry), count);
        BSDynamicTriShape_UnlockDynamicData(geometry);
        break;
    }
    case 5: {
        SkinInstance* skin = geometry->GetSkin();
        uint32_t count;
        uint32_t start;
        if (skin) {
            count = BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode(skin, GetLevel());
            start = BSMergeInstancedTriShape_GetStartIndex(skin, GetLevel());
        } else {
            count = BSMeshLODTriShape_GetNumPrimitivesAtLodMode(geometry, GetLevel());
            start = BSMeshLODTriShape_GetStartIndex(geometry, GetLevel());
        }
        if (count)
            BSGraphics_Renderer_DrawTriShape_BSGraphicsRenderer(&BSGraphics_gRenderer, geometry->GetBuffer(), start, count);
        break;
    }
    case 6:
        if (GetMode() == 0xc) {
            void* data = geometry->GetData();
            VertexBuffer* buffer = geometry->GetBuffer();
            uint32_t count = BSLODMultiIndexTriShape_GetNumPrimitivesAtLodMode(geometry, GetLevel(), 1);
            uint32_t start = BSLODMultiIndexTriShape_GetStartIndex(geometry, GetLevel(), 1);
            BSGraphics_Renderer_DrawTriShape_IndexBuffer(&BSGraphics_gRenderer, buffer, start, count, data);
        } else {
            VertexBuffer* buffer = geometry->GetBuffer();
            uint32_t count = BSLODMultiIndexTriShape_GetNumPrimitivesAtLodMode(geometry, GetLevel(), 0);
            uint32_t start = BSLODMultiIndexTriShape_GetStartIndex(geometry, GetLevel(), 0);
            BSGraphics_Renderer_DrawTriShape_BSGraphicsRenderer(&BSGraphics_gRenderer, buffer, start, count);
        }
        break;
    case 7:
        if (GetMode() == 0xc)
            BSGraphics_Renderer_DrawTriShape_IndexBuffer(&BSGraphics_gRenderer, geometry->GetBuffer(), 0, geometry->GetDataCount(), geometry->GetData());
        else
            BSGraphics_Renderer_DrawTriShape_BSGraphicsRenderer(&BSGraphics_gRenderer, geometry->GetBuffer(), 0, geometry->GetCount());
        break;
    case 8:
        DrawSegmentedShape(geometry, this, 0);
        break;
    case 10: {
        uint32_t itemCount = geometry->GetItemCount();
        uint32_t count = geometry->GetCount();
        for (uint32_t i = 0; i < itemCount; ++i) {
            DrawItem* item = geometry->GetItems()[i];
            if (item && item->GetVisible()) {
                VertexBuffer* buffer = geometry->GetBuffer();
                void* bones = BSGeometry_GetVertexDesc(geometry);
                BSGraphics_Renderer_DrawInstancedTriShape(&BSGraphics_gRenderer, buffer, 0, count, item->GetStart(), bones, item->GetData());
            }
        }
        break;
    }
    }
}
}   // namespace ns_BSBatchRenderer_Draw

// @f4 0x14287f380  bsshader/BSBatchRenderer.cpp:475
namespace ns_BSBatchRenderer_RenderBatches {

extern unsigned int BSGraphics_gState_uiFrameCount;

class BSBatchRenderer
{
public:
    class PassGroup
    {
    public:
        BSRenderPass* pPassHead;
        unsigned int uiPassEnum;
        unsigned short usNextPassGroup;
        unsigned short usCommandBufferPasses;
    };

    struct CommandBufferPassesData
    {
        char* pBuffer[8192];
        char** pCurrentBuffer;
        CommandBufferPassesData* pNext;
        unsigned int uiFrame;
        unsigned int OwnerIndex;
    };

    virtual ~BSBatchRenderer();

    void RenderBatches(int aiShader, bool abAlphaPass, unsigned int auiGroup);
    void RenderPassImpl(BSRenderPass* apPass, unsigned int auiPass, bool abAlphaPass);
    void RenderCommandBufferPassesImpl(int aiShader, CommandBufferPassesData* apCommandBufferPassesData,
                                       unsigned int auiGroupIndex, bool abAlphaPass);

private:
    CommandBufferPassesData* GetCommandBufferPasses(unsigned int auiGroup, unsigned int auiPassEnum,
                                                    PassGroup* apPassGroup);

public:
    BSTArray<PassGroup, BSTArrayHeapAllocator> RenderPassA[13];
    uint64_t RenderPassMap[52];
    unsigned int kActivePassIndexListA[13][2];
    unsigned int uiCurrentFirstPass;
    unsigned int uiCurrentLastPass;
    bool bAutoClearPasses;
};

// src: PC_PDB_2019 0x14287f380
void BSBatchRenderer::RenderBatches(int aiShader, bool abAlphaPass, unsigned int auiGroup)
{
    BSTArray<PassGroup, BSTArrayHeapAllocator>& kPasses = RenderPassA[aiShader];
    bool bAutoClear = bAutoClearPasses;

    for (unsigned int uiPass = kActivePassIndexListA[aiShader][0]; uiPass != 0xffff;
         uiPass = static_cast<PassGroup*>(kPasses.data)[uiPass].usNextPassGroup)
    {
        PassGroup& kGroup = static_cast<PassGroup*>(kPasses.data)[uiPass];
        unsigned int uiTechnique = kGroup.uiPassEnum;
        CommandBufferPassesData* pData = GetCommandBufferPasses(auiGroup, uiTechnique, &kGroup);
        if (pData && pData->uiFrame == BSGraphics_gState_uiFrameCount)
        {
            RenderCommandBufferPassesImpl(aiShader, pData, uiPass, abAlphaPass);
            // Q14: per-branch auto-clear is tail-merged while preserving the prologue lea/add and register order.
            if (bAutoClear)
                static_cast<PassGroup*>(kPasses.data)[uiPass].pPassHead = 0;
        }
        else
        {
            if (kGroup.pPassHead)
                RenderPassImpl(kGroup.pPassHead, uiTechnique, abAlphaPass);
            if (bAutoClear)
                static_cast<PassGroup*>(kPasses.data)[uiPass].pPassHead = 0;
        }
    }

    if (bAutoClear)
    {
        // Q14: unsigned shader index matches the zero-extended epilogue store.
        kActivePassIndexListA[static_cast<unsigned int>(aiShader)][1] = 0xffff;
        kActivePassIndexListA[static_cast<unsigned int>(aiShader)][0] = 0xffff;
    }
}
}   // namespace ns_BSBatchRenderer_RenderBatches

// @f4 0x14287f770  bsshader/BSBatchRenderer.cpp:1008
namespace ns_BSBatchRenderer_RenderPassImmediately {

class BSAutoReadLock
{
public:
    BSReadWriteLock* pLock;

    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock)
    {
        pLock->LockForRead();
    }

    ~BSAutoReadLock()
    {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
};

class NiExtraData
{
public:
    unsigned char pad00[0x18];
    void* pData;
};

struct NiExtraDataContainer
{
    unsigned char pad00[0x10];
    unsigned int ExtraA_iSize;
    unsigned int pad14;
    BSReadWriteLock kLock;

    unsigned int QSize()
    {
        BSAutoReadLock lock(kLock);
        return ExtraA_iSize;
    }
};

class NiObjectNET
{
public:
    unsigned char pad00[0x20];
    NiExtraDataContainer* pExtraData;

    unsigned short GetExtraDataSize() const
    {
        return pExtraData ? static_cast<unsigned short>(pExtraData->QSize()) : 0;
    }

    NiExtraData* GetExtraDataAt(unsigned short ausIndex) const;
};


class BSShaderProperty : public NiObjectNET
{
public:
    unsigned char pad28[0x30];
    BSShaderMaterial* pMaterial;
};

class BSGeometry
{
public:
    unsigned char pad00[0x108];
    unsigned __int64 uiVertexDesc;
    unsigned char pad110[0x30];
    void* pSkinInstance;
};

class BSShader
{
public:
    virtual ~BSShader();
    virtual void DeleteThis();
    virtual void SetupTechnique();
    virtual void RestoreTechnique();
    virtual void SetupMaterial(const BSShaderMaterial* apMaterial);
    virtual void RestoreMaterial();
    virtual void SetupExtraData(const void* apData);
};

class BSRenderPass
{
public:
    unsigned char pad00[0x08];
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
};

extern "C" BSShader* BSBatchRenderer_pLastShader;
extern "C" unsigned int BSBatchRenderer_uiLastPass;
extern "C" BSShaderMaterial* BSBatchRenderer_pLastMaterial;

class BSBatchRenderer
{
public:
    static bool BeginPass(unsigned int auiTechnique, BSShader* apShader);
    static bool RenderPassImmediately(BSRenderPass* apPass, unsigned int auiTechnique, bool abAlphaTest);

protected:
    static void RenderPassImmediately_Skinned(BSRenderPass* apPass, bool abAlphaTest);
    static void RenderPassImmediately_Custom(BSRenderPass* apPass);
    static void RenderPassImmediately_Standard(BSRenderPass* apPass, bool abAlphaTest);
};

// src: PC_PDB_2019 0x14287f770
bool BSBatchRenderer::RenderPassImmediately(BSRenderPass* apRenderpass, unsigned int uicurrentPass, bool abAlphaPass)
{
    BSShader* pShader = apRenderpass->pShader;
    BSGeometry* pGeometry = apRenderpass->pGeometry;
    bool bStarted = true;

    if (BSBatchRenderer_uiLastPass != uicurrentPass || pShader != BSBatchRenderer_pLastShader) {
        bStarted = BeginPass(uicurrentPass, pShader);
    }

    if (bStarted) {
        BSShaderProperty* pProp = apRenderpass->pShaderProperty;
        BSShaderMaterial* pMat = pProp ? pProp->pMaterial : 0;
        if (pMat != BSBatchRenderer_pLastMaterial) {
            if (pMat) {
                pShader->SetupMaterial(pMat);
            }
            BSBatchRenderer_pLastMaterial = pMat;
        }

        if (pProp) {
            if (pProp->GetExtraDataSize()) {
                NiExtraData* pData = pProp->GetExtraDataAt(0);
                if (pData && pData->pData) {
                    pShader->SetupExtraData(pData->pData);
                }
            }
        }

        if (pGeometry) {
            if (pGeometry->pSkinInstance) {
                RenderPassImmediately_Skinned(apRenderpass, abAlphaPass);
            } else if ((static_cast<unsigned char>(pGeometry->uiVertexDesc >> 34) & 1) != 0) {
                RenderPassImmediately_Custom(apRenderpass);
            } else {
                RenderPassImmediately_Standard(apRenderpass, abAlphaPass);
            }
        }
    }

    return bStarted;
}
}   // namespace ns_BSBatchRenderer_RenderPassImmediately

// @f4 0x14287f8d0  bsshader/BSBatchRenderer.cpp:1075
namespace ns_BSBatchRenderer_RenderPassImmediatelySameTechnique {

// Views of engine types. Types whose spelling appears in a mangled symbol keep
// their real class/struct form; the rest are anonymous typedef structs.

typedef struct {
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void SetTechnique(void*);
    virtual void Method5();
    virtual void SetExtra(void*);
} BSShader;

typedef struct {
    NiExtraData* GetExtraDataAt(unsigned short) const;
    char m_pad[8];
} NiObjectNET;

typedef struct {
    void LockForRead();
    void UnlockRead();
} BSReadWriteLock;

typedef struct {
    char m_pad[0x18];
    void* m_pValue;
} ExtraData;

typedef struct {
    char m_pad0[0x10];
    unsigned int m_count;
    char m_pad1[4];
    BSReadWriteLock m_lock;
} LockHolder;

typedef struct { LockHolder* p; } HolderRef;

typedef struct {
    char m_pad0[0x20];
    LockHolder* m_pHolder;
    char m_pad1[0x30];
    void* m_pTechnique;
} ShaderProperty;

typedef struct {
    char m_pad0[0x108];
    unsigned long long m_flags;
    char m_pad1[0x30];
    void* m_pSkinned;
} Geometry;

// pShaderProperty is a BSShaderProperty*, which the target's own symbol spells
// as a class, so this keeps the class form.
class BSRenderPass {
public:
    char* m_pCommandBuffer;
    BSShader* m_pShader;
    ShaderProperty* m_pProperty;
    Geometry* m_pGeometry;
    char m_pad[0x40];
};

// The three dispatch helpers are protected statics (the KA in their symbols)
// and the entry point is a public static (SA), so this keeps both the class
// form and its access specifiers.
class BSBatchRenderer {
public:
    static void RenderPassImmediatelySameTechnique(BSRenderPass* apRenderpass, bool abAlphaPass);
protected:
    static void RenderPassImmediately_Skinned(BSRenderPass*, bool);
    static void RenderPassImmediately_Custom(BSRenderPass*);
    static void RenderPassImmediately_Standard(BSRenderPass*, bool);
};

extern "C" void* BSBatchRenderer_pLastMaterial;

// Read scope: takes the read lock on construction and releases it on exit.
class ReadGuard {
public:
    BSReadWriteLock* p;
    ReadGuard(BSReadWriteLock* q) : p(q) { p->LockForRead(); }
    ~ReadGuard() { if (p) p->UnlockRead(); }
};

typedef struct { void* p; } TechRef;

// src: PC_PDB_2019 0x14287f8d0
void BSBatchRenderer::RenderPassImmediatelySameTechnique(BSRenderPass* apRenderpass, bool abAlphaPass)
{
    Geometry* geometry = apRenderpass->m_pGeometry;
    ShaderProperty* property = apRenderpass->m_pProperty;
    BSShader* shader = apRenderpass->m_pShader;
    bool alphaPass = abAlphaPass;

    TechRef technique = { property ? property->m_pTechnique : 0 };
    if (technique.p != BSBatchRenderer_pLastMaterial) {
        if (technique.p) shader->SetTechnique(technique.p);
        BSBatchRenderer_pLastMaterial = technique.p;
    }

    if (property) {
        LockHolder* holder = property->m_pHolder;
        if (holder) {
            unsigned int count;
            {
                ReadGuard guard(&holder->m_lock);
                count = holder->m_count;
            }
            if ((unsigned short)count) {
                NiExtraData* extra = ((NiObjectNET*)property)->GetExtraDataAt(0);
                if (extra) {
                    void* value = ((ExtraData*)extra)->m_pValue;
                    if (value) shader->SetExtra(value);
                }
            }
        }
    }

    if (geometry->m_pSkinned) {
        RenderPassImmediately_Skinned(apRenderpass, alphaPass);
        return;
    }
    unsigned int bit = (unsigned int)(geometry->m_flags >> 34);
    if ((bit & 1) != 0) {
        RenderPassImmediately_Custom(apRenderpass);
        return;
    }
    RenderPassImmediately_Standard(apRenderpass, alphaPass);
}
}   // namespace ns_BSBatchRenderer_RenderPassImmediatelySameTechnique

// @f4 0x14287f9f0  bsshader/BSBatchRenderer.cpp:1118
namespace ns_BSBatchRenderer_RenderPassInstanceGroup {
struct BSRenderPass;

// The interface held by the object at +0x08.  src: reasoned name
struct BSShader
{
    virtual void slot00();
    virtual void DeleteThis();
    virtual void SetupTechnique();
    virtual void RestoreTechnique();
    virtual void SetupMaterial(void* value);   // +0x20
    virtual void RestoreMaterial();
    virtual void SetupMaterialSecondary();
    virtual void SetupGeometry(BSRenderPass* object);   // +0x38
    virtual void RestoreGeometry(BSRenderPass* object);   // +0x40
};

// One linked node reached through +0x10.  src: reasoned name
struct BSShaderProperty
{
    uint8_t pad000[0x58];
    BSShaderProperty*   pMaterial;   // +0x58
};

// The state reached through +0x18.  src: reasoned name
struct Context
{
    uint8_t pad000[0x148];
    void*   field148;   // +0x148
    void*   field150;   // +0x150
    uint8_t pad158[8];
    uint32_t field160;  // +0x160
};

// The object reset here.  src: reasoned name
struct BSRenderPass
{
    uint8_t  pad000[8];
    BSShader*    pShader;      // +0x08
    BSShaderProperty*    pShaderProperty;      // +0x10
    Context* pGeometry;   // +0x18
    uint8_t  pad020[0x28];
    uint32_t uiPassEnum;   // +0x48
};

// The identity globals this reset validates against.  src: reasoned name
extern "C" uint32_t BSBatchRenderer_uiLastPass;
extern "C" BSShader*    BSBatchRenderer_pLastShader;
extern "C" BSShaderProperty*    BSBatchRenderer_pLastMaterial;

// The log/format sink and its tag.  src: reasoned name
extern "C" char BSGraphics_gRenderer[];

extern "C" bool BSBatchRenderer_BeginPass(uint32_t id, void* object);
extern "C" void* BSGeometry_GetVertexDesc(Context* context);
extern "C" void BSGraphics_Renderer_DrawInstancedTriShape(void* sink, void* data, uint32_t a3, uint32_t a4,
                              uint32_t a5, void* a6, uint64_t a7);

// Rebinds the object to the current identity and reinitialises it.
// src: reasoned name
void BSBatchRenderer_RenderPassInstanceGroup(BSRenderPass* apRenderpass, uint32_t auiInstanceCount)
{
    BSShader* impl = apRenderpass->pShader;

    if (BSBatchRenderer_uiLastPass != apRenderpass->uiPassEnum || impl != BSBatchRenderer_pLastShader)
    {
        if (!BSBatchRenderer_BeginPass(apRenderpass->uiPassEnum, impl))
            return;
    }

    BSShaderProperty* node = apRenderpass->pShaderProperty;
    if (node != NULL)
        node = node->pMaterial;

    if (node != BSBatchRenderer_pLastMaterial)
    {
        if (node != NULL)
            impl->SetupMaterial(node);
        BSBatchRenderer_pLastMaterial = node;
    }

    impl->SetupGeometry(apRenderpass);

    Context* context = apRenderpass->pGeometry;
    uint32_t count = context->field160;
    void* data = context->field148;
    void* extra = BSGeometry_GetVertexDesc(context);
    BSGraphics_Renderer_DrawInstancedTriShape(BSGraphics_gRenderer, data, 0, count, auiInstanceCount, extra, 0);

    impl->RestoreGeometry(apRenderpass);
}
}   // namespace ns_BSBatchRenderer_RenderPassInstanceGroup

// @f4 0x14287fae0  bsshader/BSBatchRenderer.cpp:102
namespace ns_BSBatchRenderer_InitSDM {
extern int BSBatchRenderer_uiLastPass;
extern void* BSBatchRenderer_pLastShader;
extern void* BSBatchRenderer_pLastMaterial;

int BSBatchRenderer_InitSDM()
{
    BSBatchRenderer_pLastShader = 0;
    BSBatchRenderer_uiLastPass = 0;
    BSBatchRenderer_pLastMaterial = 0;
    return 0;
}
}   // namespace ns_BSBatchRenderer_InitSDM

// @f4 0x14287fb00  bsshader/BSBatchRenderer.cpp:925
namespace ns_BSBatchRenderer_BeginPass {
struct BSShader {
    virtual void v0();
    virtual void DeleteThis();
    virtual bool Accept(uint32_t id);
    virtual void Release(uint32_t id);
};

extern BSShader* BSBatchRenderer_pLastShader;
extern uint32_t BSBatchRenderer_uiLastPass;
extern char BSBatchRenderer_bPIXEventStarted;
extern void* BSBatchRenderer_pLastMaterial;
extern char BSGraphics_gRenderer[];
void BSGraphics_Renderer_PopDebugMarker(void* p) throw();

void BSBatchRenderer_BeginPass(uint32_t auiPass, BSShader* apShader) {
    if (BSBatchRenderer_pLastShader)
        BSBatchRenderer_pLastShader->Release(BSBatchRenderer_uiLastPass);
    if (BSBatchRenderer_bPIXEventStarted)
        BSGraphics_Renderer_PopDebugMarker(BSGraphics_gRenderer);
    BSBatchRenderer_pLastShader = 0;
    BSBatchRenderer_uiLastPass = 0;
    BSBatchRenderer_pLastMaterial = 0;
    if (apShader->Accept(auiPass)) {
        BSBatchRenderer_pLastShader = apShader;
        BSBatchRenderer_uiLastPass = auiPass;
    } else {
        BSBatchRenderer_pLastShader = 0;
        BSBatchRenderer_uiLastPass = 0;
    }
}
}   // namespace ns_BSBatchRenderer_BeginPass

// @f4 0x14287fbb0  bsshader/BSBatchRenderer.cpp:957
namespace ns_BSBatchRenderer_EndPass {
uint64_t BSGraphics_Renderer_PopDebugMarker(uint64_t);
class BSShader {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t RestoreTechnique(uint32_t) = 0;
};

extern uint64_t BSBatchRenderer_pLastShader;
extern uint8_t BSBatchRenderer_bPIXEventStarted;
extern uint32_t BSBatchRenderer_uiLastPass;
extern uint64_t BSBatchRenderer_pLastMaterial;
extern unsigned char BSGraphics_gRenderer[];

uint32_t BSBatchRenderer_EndPass()
{
    const uint64_t value41 = BSBatchRenderer_pLastShader;
    if (!(value41 == 0)) {
        const uint64_t value161 = *reinterpret_cast<const uint64_t*>(value41);
        const uint32_t value191 = BSBatchRenderer_uiLastPass;
        reinterpret_cast<BSShader*>(value41)->RestoreTechnique(value191);
    }
    const uint8_t value281 = BSBatchRenderer_bPIXEventStarted;
    if (!(value281 == 0)) {
        BSGraphics_Renderer_PopDebugMarker(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer));
    }
    BSBatchRenderer_pLastShader = static_cast<uint64_t>(0);
    BSBatchRenderer_uiLastPass = 0;
    BSBatchRenderer_pLastMaterial = static_cast<uint64_t>(0);
    return 0;
}
}   // namespace ns_BSBatchRenderer_EndPass

// @f4 0x14287fc10  bsshader/BSBatchRenderer.cpp:985
namespace ns_BSBatchRenderer_QPassesWithinRange {
struct Entry
{
    uint64_t pad;
    uint32_t key;               // 0x08
    uint16_t next;              // 0x0c
    uint16_t pad2;
};

struct Bucket
{
    uint64_t pad;
    Entry* entries;   // 0x08
    bool InRange(uint32_t i, uint32_t lo, uint32_t hi) const { const Entry& e = entries[i]; return e.key >= lo && e.key <= hi; }
    uint64_t pad2;
};

struct Head
{
    uint32_t first;
    uint32_t pad;
};

struct BSBatchRenderer
{
    Bucket buckets[30];       // 0x000
    char pad2d0[0x10];
    Head heads[30];           // 0x2e0

    bool BSBatchRenderer_QPassesWithinRange(int index, uint32_t lo, uint32_t hi);
};

bool BSBatchRenderer::BSBatchRenderer_QPassesWithinRange(int aiShader, uint32_t auiStartRange, uint32_t auiEndRange)
{
    Bucket* b = &buckets[aiShader];
    uint32_t i = heads[aiShader].first;
    bool found = false;
    while (i != 0xffff && !found)
    {
        found = b->InRange(i, auiStartRange, auiEndRange);
        i = b->entries[i].next;
    }
    return found;
}
}   // namespace ns_BSBatchRenderer_QPassesWithinRange

// @f4 0x14287fd20  bsshader/BSBatchRenderer.cpp:897
namespace ns_BSBatchRenderer_RenderPassImmediately_Skinned {
// Stand-in for the engine object the class forwards its work to.
class BSShader {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void SetupTechnique();
    virtual void RestoreTechnique();
    virtual void SetupMaterial();
    virtual void RestoreMaterial();
    virtual void SetupMaterialSecondary();
    virtual void SetupGeometry(void* owner);
    virtual void RestoreGeometry(void* owner);
};

// The object that owns the scene object and the two context pointers.
class BSShaderProperty;
class BSGeometry;
class BSRenderPass {
public:
    void BSBatchRenderer_RenderPassImmediately_Skinned(bool flag);

    void* pCommandBuffer;           // 0x00
    BSShader* pShader;   // 0x08
    BSShaderProperty* pShaderProperty;         // 0x10
    BSGeometry* pGeometry;           // 0x18
};

extern BSShader* BSSkyShader_pInstance;

void BSShader_InvalidateSkinInstance();
void* BSRenderPass_GetAlphaProperty(void* owner);
void BSShader_SetupGeometryAlphaBlending(void* object, void* key, void* value);
void BSShader_FlushBoneMatrices(void* object, void* state);
void BSBatchRenderer_Draw(void* owner);

void BSRenderPass::BSBatchRenderer_RenderPassImmediately_Skinned(bool abAlphaPass)
{
    void* state = this->pGeometry;
    BSShader* object = this->pShader;

    BSShader_InvalidateSkinInstance();
    if (object != BSSkyShader_pInstance && abAlphaPass) {
        BSShader_SetupGeometryAlphaBlending(object, BSRenderPass_GetAlphaProperty(this), this->pShaderProperty);
    }
    object->SetupGeometry(this);
    BSShader_FlushBoneMatrices(object, state);
    BSBatchRenderer_Draw(this);
    object->RestoreGeometry(this);
}
}   // namespace ns_BSBatchRenderer_RenderPassImmediately_Skinned

// @f4 0x14287fdc0  bsshader/BSBatchRenderer.cpp:884
namespace ns_BSBatchRenderer_RenderPassImmediately_Custom {
class BSShader {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t SetupGeometry(uint64_t) = 0;
};
uint64_t BSRenderPass_GetAlphaProperty(uint64_t);
uint64_t BSShader_SetupGeometryAlphaBlending(uint64_t, uint64_t, uint64_t);
uint64_t BSBatchRenderer_Draw(uint64_t);
class DispatchInterface_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t RestoreGeometry(uint64_t) = 0;
};

uint64_t BSBatchRenderer_RenderPassImmediately_Custom(uint64_t apRenderPass)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apRenderPass + 0x8);
    reinterpret_cast<BSShader*>(value1)->SetupGeometry(apRenderPass);
    const uint64_t callResult2 = BSRenderPass_GetAlphaProperty(apRenderPass);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(apRenderPass + 0x10);
    BSShader_SetupGeometryAlphaBlending(value1, callResult2, value5);
    BSBatchRenderer_Draw(apRenderPass);
    return reinterpret_cast<DispatchInterface_4f*>(value1)->RestoreGeometry(apRenderPass);
}
}   // namespace ns_BSBatchRenderer_RenderPassImmediately_Custom

// @f4 0x14287fe20  bsshader/BSBatchRenderer.cpp:326
namespace ns_BSBatchRenderer_AddToPassMap {
// src: PC_PDB_2019 0x14287fe20

class BSBatchRenderer;

// One pass of one shader: the command buffer the pass fills in when it runs,
// the pass key the map searches for, and the link to the next pass of the group.
struct PassGroup {
    void* pCommandBuffer;
    unsigned int uiPass;
    unsigned short uiNext;
    unsigned short uiUnused;
};

// The engine's dynamic array: the heap allocator's block first, then the count.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::data); }

    // Grows the block by one element and returns its index, or -1 if the allocator refused.
    unsigned int Add() {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, Allocator::capacity, sizeof(T));
    }

    T& operator[](unsigned int auiIndex) { return GetData()[auiIndex]; }
};

// One shader's hash table over its pass groups: each slot holds the group index
// in its high half and the next slot of the chain in its low half.
struct PassMapEntry {
    unsigned int uiUnknown0;
    unsigned int uiUnknown4;
    unsigned int* puiTable;
    unsigned int uiSize;
    unsigned int uiMask;
    unsigned int uiFreeCount;
    unsigned int uiLastFree;
};

// The first and last pass group of one shader's active list.
struct ActivePassIndexList {
    unsigned int uiFirst;
    unsigned int uiLast;
};

struct IndexHashTable;
class IndexedHashEntries;
bool InsertHashIndexWithGrowth(IndexHashTable* pTable, unsigned int auiIndex, IndexedHashEntries const* pEntries);

class BSBatchRenderer {
public:
    char m_pad0[8];                                                    // +0x000
    BSTArray<PassGroup, BSTArrayHeapAllocator> RenderPassA[13];         // +0x008
    PassMapEntry RenderPassMap[13];                                    // +0x140
    ActivePassIndexList kActivePassIndexListA[13];                     // +0x2e0

protected:
    void AddToPassMap(unsigned int& aruiGroupIndex, int aiShader, unsigned int auiPassEnum);
};

void BSBatchRenderer::AddToPassMap(unsigned int& aruiGroupIndex, int aiShader, unsigned int auiPassEnum)
{
    BSTArray<PassGroup, BSTArrayHeapAllocator>& passGroups = RenderPassA[aiShader];
    PassMapEntry& passMap = RenderPassMap[aiShader];

    unsigned int uiIndex = 0xffffffff;
    unsigned int uiEntry = passMap.puiTable[auiPassEnum & passMap.uiMask];
    if ((uiEntry & 0xffff0000) == 0xffff0000)
        goto add_new;
    {
        PassGroup* pGroups = passGroups.GetData();
        unsigned int uiCandidate = uiEntry >> 16;
        if (pGroups[uiCandidate].uiPass == auiPassEnum) {
            uiIndex = uiCandidate;
            if (uiCandidate != 0xffffffff)
                goto found;
        }

        while ((uiEntry & 0xffff) != 0xffff) {
            uiEntry = passMap.puiTable[uiEntry & 0xffff];
            uiCandidate = uiEntry >> 16;
            if (pGroups[uiCandidate].uiPass == auiPassEnum)
                uiIndex = uiCandidate;
            if (uiIndex == 0xffffffff)
                continue;
            break;
        }
    }

add_new:
    if (uiIndex == 0xffffffff) {
        unsigned int uiNew = passGroups.Add();
        if (uiNew != 0xffffffff) {
            PassGroup* pNew = &passGroups[uiNew];
            if (pNew) {
                pNew->uiNext = 0xffff;
                pNew->uiUnused = 0xffff;
                pNew->pCommandBuffer = 0;
                pNew->uiPass = 0;
            }
        }
        uiIndex = uiNew;
        passGroups[uiIndex].uiPass = auiPassEnum;
        InsertHashIndexWithGrowth((IndexHashTable*)&passMap, uiIndex, (IndexedHashEntries const*)&passGroups);
    }

found:
    if (passGroups[uiIndex].pCommandBuffer == 0) {
        unsigned int uiLast = kActivePassIndexListA[aiShader].uiLast;
        if (uiLast == 0xffff)
            kActivePassIndexListA[aiShader].uiFirst = uiIndex;
        else
            passGroups[uiLast].uiNext = (unsigned short)uiIndex;
        kActivePassIndexListA[aiShader].uiLast = uiIndex;
        passGroups[uiIndex].uiNext = 0xffff;
    }

    aruiGroupIndex = uiIndex;
}
}   // namespace ns_BSBatchRenderer_AddToPassMap

// @f4 0x142880030  bsshader/BSBatchRenderer.cpp:1926
namespace ns_BSBatchRenderer_RenderPassImpl {
class BSBatchRenderer;

bool BSBatchRenderer_RenderPassImmediately(BSRenderPass* node, uint32_t mode, bool force);
void BSBatchRenderer_RenderPassImmediatelySameTechnique(BSRenderPass* node, bool force);

class BSShader {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void SetupTechnique();
    virtual void Finish(uint32_t result);
};

extern BSShader* BSBatchRenderer_pLastShader;
extern uint32_t BSBatchRenderer_uiLastPass;
extern bool BSBatchRenderer_bPIXEventStarted;
extern void* BSBatchRenderer_pLastMaterial;
extern uint8_t BSGraphics_gRenderer;
void BSGraphics_Renderer_PopDebugMarker(uint8_t* event);

// Applies the update to the node and its siblings, then finishes the pending task.
uint32_t BSBatchRenderer_RenderPassImpl(BSBatchRenderer* unused, BSRenderPass* apPass, uint32_t auiPass, bool abAlphaPass) {
    if (BSBatchRenderer_RenderPassImmediately(apPass, auiPass, abAlphaPass)) {
        for (BSRenderPass* sibling = apPass->pPassGroupNext; sibling; sibling = sibling->pPassGroupNext) {
            BSBatchRenderer_RenderPassImmediatelySameTechnique(sibling, abAlphaPass);
        }
    }
    if (BSBatchRenderer_pLastShader) {
        BSBatchRenderer_pLastShader->Finish(BSBatchRenderer_uiLastPass);
    }
    if (BSBatchRenderer_bPIXEventStarted) {
        BSGraphics_Renderer_PopDebugMarker(&BSGraphics_gRenderer);
    }
    BSBatchRenderer_pLastShader = 0;
    BSBatchRenderer_uiLastPass = 0;
    BSBatchRenderer_pLastMaterial = 0;
    return 0;
}
}   // namespace ns_BSBatchRenderer_RenderPassImpl

// @f4 0x1428800d0  bsshader/BSBatchRenderer.cpp:1955
namespace ns_BSBatchRenderer_RenderCommandBufferPassesImpl {
// src: PC_PDB_2019 0x1428800d0
// BSBatchRenderer::RenderCommandBufferPassesImpl

struct BSRenderPass
{
    void* pDeferredOwner;          // +0x00, passes with an owner are rendered elsewhere
    uint64_t passData[7];
    BSRenderPass* pPassGroupNext;  // +0x40
};

struct BSShader
{
    virtual void v0();
    virtual void DeleteThis();
    virtual bool SetupTechnique(uint32_t technique);   // +0x10
    virtual void RestoreTechnique(uint32_t technique); // +0x18
};

struct PassGroup
{
    BSRenderPass* pPassHead;
    uint32_t uiTechniqueID;
};

struct PassGroupArray
{
    PassGroup* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint64_t allocatorData;
};

struct CommandBufferPassesData
{
    char pBuffer[0x10000];
    char** pCurrentBuffer;          // +0x10000
    CommandBufferPassesData* pNext; // +0x10008
    uint32_t uiFrame;               // +0x10010
    uint32_t OwnerIndex;            // +0x10014
};

struct Renderer;

extern BSShader* BSBatchRenderer_pLastShader;   // current shader
extern uint32_t BSBatchRenderer_uiLastPass;    // current technique
extern bool BSBatchRenderer_bPIXEventStarted;        // a debug marker is pushed for the current pass
extern void* BSBatchRenderer_pLastMaterial;       // current pass
extern Renderer BSGraphics_gRenderer;

void BSGraphics_Renderer_PopDebugMarker(Renderer* renderer);                                  // Renderer::PopDebugMarker
void BSGraphics_Renderer_ProcessCommandBuffer(Renderer* renderer, char** buffer);                   // Renderer::ProcessCommandBuffer
BSShader* BSShaderManager_GetShader(int shader);                                     // BSShaderManager::GetShader
void BSBatchRenderer_RenderPassImmediatelySameTechnique(BSRenderPass* pass, bool alphaPass);                  // RenderPassImmediatelySameTechnique

struct BSBatchRenderer
{
    void* vtable;
    PassGroupArray RenderPassA[13]; // +0x08

    void RenderCommandBufferPassesImpl(int aiShaderC, CommandBufferPassesData* apCommandBufferPassesData, unsigned int auiGroupIndexC,
                       bool abAlphaPassC);
};

inline void ClearShaderAndTechnique()
{
    if (BSBatchRenderer_pLastShader)
        BSBatchRenderer_pLastShader->RestoreTechnique(BSBatchRenderer_uiLastPass);
    if (BSBatchRenderer_bPIXEventStarted)
        BSGraphics_Renderer_PopDebugMarker(&BSGraphics_gRenderer);
    BSBatchRenderer_pLastShader = 0;
    BSBatchRenderer_uiLastPass = 0;
    BSBatchRenderer_pLastMaterial = 0;
}

void BSBatchRenderer::RenderCommandBufferPassesImpl(int aiShaderC, CommandBufferPassesData* apCommandBufferPassesData,
                                    unsigned int auiGroupIndexC, bool abAlphaPassC)
{
    ClearShaderAndTechnique();
    BSShader* shader = BSShaderManager_GetShader(aiShaderC);
    PassGroup& group = RenderPassA[aiShaderC].pData[auiGroupIndexC];
    const uint32_t technique = group.uiTechniqueID;
    if (shader->SetupTechnique(technique))
    {
        BSBatchRenderer_pLastShader = shader;
        BSBatchRenderer_uiLastPass = technique;
        *apCommandBufferPassesData->pCurrentBuffer = 0;
        BSGraphics_Renderer_ProcessCommandBuffer(&BSGraphics_gRenderer, reinterpret_cast<char**>(apCommandBufferPassesData));
        for (BSRenderPass* pass = group.pPassHead; pass; pass = pass->pPassGroupNext)
        {
            if (!pass->pDeferredOwner)
                BSBatchRenderer_RenderPassImmediatelySameTechnique(pass, abAlphaPassC);
        }
    }
    else
        BSBatchRenderer_pLastShader = 0;
    apCommandBufferPassesData->uiFrame = 0xffffffff;
}
}   // namespace ns_BSBatchRenderer_RenderCommandBufferPassesImpl

// @f4 0x1428801f0  bsshader/BSBatchRenderer.cpp:1991
namespace ns_BSBatchRenderer_RenderPersistentPassListImpl {
struct RenderPassState {
  unsigned int dirty;
  unsigned char renderBindings[0xa4];
  unsigned int depthMode;
  unsigned int stencilMode;
  unsigned int stencilState;
  unsigned int stencilReference;
  unsigned int rasterState;
  unsigned int cullMode;
  unsigned int depthBias;
  unsigned int rasterOptions;
  unsigned int blendMode;
  unsigned int blendOptions;
  unsigned int writeMode;
};

struct RenderPassContext {
  unsigned char contextData[0x1b70];
  RenderPassState state;
};

extern __declspec(thread) RenderPassContext *BSGraphics_pCurContext;
extern RenderPassContext *BSGraphics_pDefaultContext;

inline RenderPassState &CurrentPassState() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

struct BSShader {
  virtual void Destroy() = 0;
  virtual void Reload() = 0;
  virtual bool SetupTechnique(unsigned) = 0;
  virtual void RestoreTechnique(unsigned) = 0;
};
class BSGeometry;
struct RenderManager;
extern BSShader *BSBatchRenderer_pLastShader;
extern unsigned BSBatchRenderer_uiLastPass;
extern bool BSBatchRenderer_bPIXEventStarted;
extern void *BSBatchRenderer_pLastMaterial;
extern bool BSShaderManager_bUseDepthBias;
extern RenderManager BSGraphics_gRenderer;
extern void BSGraphics_Renderer_PopDebugMarker(RenderManager *);
extern void BSBatchRenderer_RenderPassImmediately(BSRenderPass *, unsigned, unsigned char);

inline void EndTechnique() {
  if (BSBatchRenderer_pLastShader)
    BSBatchRenderer_pLastShader->RestoreTechnique(BSBatchRenderer_uiLastPass);
  if (BSBatchRenderer_bPIXEventStarted)
    BSGraphics_Renderer_PopDebugMarker(&BSGraphics_gRenderer);
  BSBatchRenderer_pLastShader = 0;
  BSBatchRenderer_uiLastPass = 0;
  BSBatchRenderer_pLastMaterial = 0;
}

inline void setDepthMode(unsigned value) {
  RenderPassState &state = CurrentPassState();
  if (state.depthMode != value) {
    state.dirty |= 4;
    state.depthMode = value;
  }
}

inline void setDepthBias(unsigned value) {
  RenderPassState &state = CurrentPassState();
  if (state.depthBias != value) {
    state.dirty |= 8;
    state.depthBias = value;
  }
}

inline void setCullMode(unsigned value) {
  RenderPassState &state = CurrentPassState();
  if (state.cullMode != value) {
    state.dirty |= 8;
    state.cullMode = value;
  }
}

void BSBatchRenderer_RenderPersistentPassListImpl(PersistentPassList& arPassList, bool abAlphaPass) {
  EndTechnique();
  for (BSRenderPass *pass = arPassList.pHead; pass; pass = pass->pPassGroupNext) {
    unsigned technique = pass->uiPassEnum;
    if (pass->pGeometry) {
      BSShaderProperty *material = pass->pShaderProperty;
      bool decal = (material->ulFlags & (1ULL << 26)) > 0 ||
                   (material->ulFlags & (1ULL << 27)) > 0;
      if (decal) {
        setDepthMode(1);
        setDepthBias(BSShaderManager_bUseDepthBias ? 1 : 0);
      }
      if ((material->ulFlags & (1ULL << 36)) > 0)
        setCullMode(0);
      BSBatchRenderer_RenderPassImmediately(pass, technique, abAlphaPass);
      if ((material->ulFlags & (1ULL << 36)) > 0)
        setCullMode(1);
      if (decal) {
        setDepthMode(3);
        setDepthBias(0);
      }
    }
  }
  arPassList.pHead = 0;
  arPassList.pTail = 0;
  EndTechnique();
}
}   // namespace ns_BSBatchRenderer_RenderPersistentPassListImpl

// @f4 0x1428804e0  bsshader/BSBatchRenderer.cpp:1913
namespace ns_BSBatchRenderer_KillSDM {
extern "C" void BSSimpleList_unsigned_int_RemoveAll(void* self, int a, int b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* BSBatchRenderer_CacheInfo;

struct Node {
    uint8_t unk00[8];
    Node* next;
};

struct List {
    uint32_t count;
    uint8_t unk04[4];
    Node* head;
};

extern "C" void BSBatchRenderer_KillSDM()
{
    List* list = static_cast<List*>(BSBatchRenderer_CacheInfo);
    if (list == nullptr) {
        return;
    }
    if (list->head != nullptr) {
        do {
            Node* node = list->head;
            Node* next = node->next;
            node->next = nullptr;
            Node* cur = list->head;
            if (cur != nullptr) {
                BSSimpleList_unsigned_int_RemoveAll(cur, 0, 0);
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, cur, false);
            }
            list->head = next;
            if (next == nullptr) {
                break;
            }
        } while (true);
    }
    list->count = 0;
}
}   // namespace ns_BSBatchRenderer_KillSDM

// @f4 0x142880590  bsshader/BSBatchRenderer.cpp:1466
// A reference-counted object: its first virtual slot releases one reference.
// src: reasoned name (vtable call with a single count argument).
struct CountedObject {
    virtual void Release(uint32_t refCount) = 0;
};

// A owning handle holding one pointer at offset 0.
// src: reasoned name.
struct ObjectHandle {
    CountedObject* object;
};

// Drops the handle's reference and clears it.
void BSBatchRenderer_GeometryGroup_dtor(ObjectHandle* handle) {
    CountedObject* object = handle->object;
    if (object != nullptr) {
        object->Release(1);
        handle->object = nullptr;
    }
}

// @f4 0x1428806f0  bsshader/BSBatchRenderer.cpp:1512
namespace ns_BSBatchRenderer_GeometryGroup_ClearPasses {
// src: PC_PDB_2019 0x1428806f0

extern "C" __declspec(thread) int etMemContextS;

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~MemoryContextScope() { etMemContextS = iOld; }
    int iOld;
};


template <class T>
struct BSTArrayIterator
{
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T& operator*() const { return *pItem; }
    T* operator->() const { return pItem; }
    T* pItem;
};

struct PassGroup
{
    BSRenderPass* pPass;
    void* pPad08;
};

struct PassGroupArray
{
    typedef BSTArrayIterator<PassGroup> iterator;
    iterator begin() { return iterator(!uiSize ? 0 : pData); }
    iterator end() { return iterator(!uiSize ? 0 : pData + uiSize); }

    PassGroup* pData;          // +0x00
    unsigned int uiCapacity;   // +0x08
    unsigned int uiPad0c;
    unsigned int uiSize;       // +0x10
    unsigned int uiPad14;
};

struct PassRange
{
    unsigned int uiStart;
    unsigned int uiEnd;
};

class BSBatchRenderer
{
public:
    enum { NUM_SHADERS = 13 };

    virtual ~BSBatchRenderer();

    __forceinline void ClearShaderPasses(int aiShader)
    {
        for (PassGroupArray::iterator it = kPassGroups[aiShader].begin(), itEnd = kPassGroups[aiShader].end(); it != itEnd; ++it)
            it->pPass = 0;
        ResetRange(aiShader);
    }

    __forceinline void ResetRange(unsigned int auiShader)
    {
        kRanges[auiShader].uiEnd = 0xFFFF;
        kRanges[auiShader].uiStart = 0xFFFF;
    }

    __forceinline void ClearRenderPasses(int aiShader)
    {
        MemoryContextScope kScope(0x1e);
        if (aiShader == NUM_SHADERS) {
            for (int i = 0; i < NUM_SHADERS; ++i)
                ClearShaderPasses(i);
        }
        else {
            ClearShaderPasses(aiShader);
        }
    }

    class GeometryGroup;

    PassGroupArray kPassGroups[NUM_SHADERS];   // +0x008
    char pad140[0x2e0 - 0x140];
    PassRange kRanges[NUM_SHADERS];            // +0x2e0
};

struct PersistentPassList
{
    void Clear()
    {
        pHead = 0;
        pTail = 0;
    }
    BSRenderPass* pHead;
    BSRenderPass* pTail;
};

class BSBatchRenderer::GeometryGroup
{
public:
    void ClearPasses(int aiShader);

    BSBatchRenderer* pBatchRenderer;   // +0x00
    PersistentPassList PassList;       // +0x08
    float fDepth;                      // +0x18
    unsigned int uiCount;              // +0x1c
    unsigned char ucFlags;             // +0x20
    unsigned char ucGroup;             // +0x21
};

void BSBatchRenderer::GeometryGroup::ClearPasses(int aiShader)
{
    MemoryContextScope kScope(0x1e);
    PassList.Clear();
    if (pBatchRenderer)
        pBatchRenderer->ClearRenderPasses(aiShader);
    uiCount = 0;
}
}   // namespace ns_BSBatchRenderer_GeometryGroup_ClearPasses

// @f4 0x142880830  bsshader/BSBatchRenderer.cpp:1533
namespace ns_BSBatchRenderer_GeometryGroup_ClearAndFreePasses {

// Thread-local memory context at .tls + 0x9c0.
extern __declspec(thread) int etMemContextS;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(int context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }
    int saved;
};

class BSRenderPass
{
public:
    ~BSRenderPass() throw();
    static void operator delete(void* memory, size_t size) throw();

    char pad00[0x40];
    BSRenderPass* pNext;        // 0x40
    char pad48[0x10];
};

class BSBatchRenderer
{
public:
    void ClearRenderPasses(int aiShader, bool abA, bool abB) throw();
};

struct PersistentPassList
{
    BSRenderPass* pHead;
    BSRenderPass* pTail;
    void Clear() throw() { pHead = nullptr; pTail = nullptr; }
};

// src: PC_PDB_2019 0x142880830
struct GeometryGroup
{
    BSBatchRenderer* pBatchRenderer;    // 0x00
    PersistentPassList PassList;        // 0x08
    float fDepth;                       // 0x18
    uint32_t uiCount;                   // 0x1c

    void ClearAndFreePasses(int aiShader);
};

void GeometryGroup::ClearAndFreePasses(int aiShader)
{
    ScopedMemoryContext scope(0x1e);
    BSRenderPass* pass = PassList.pHead;
    while (pass)
    {
        BSRenderPass* next = pass->pNext;
        delete pass;
        pass = next;
    }
    PassList.Clear();
    if (pBatchRenderer)
        pBatchRenderer->ClearRenderPasses(aiShader, false, true);
    uiCount = 0;
}
}   // namespace ns_BSBatchRenderer_GeometryGroup_ClearAndFreePasses

// @f4 0x1428808f0  bsshader/BSBatchRenderer.cpp:1553
namespace ns_BSBatchRenderer_GeometryGroup_Render {


struct BatchLimit {
  unsigned int uiMax;
  unsigned int uiMin;
};

class BSBatchRenderer {
public:
  class GeometryGroup {
  public:
    BSBatchRenderer* pBatchRenderer;
    PersistentPassList PassList;
    float fDepth;
    unsigned int uiCount;
    unsigned char ucFlags;
    unsigned char ucGroup;

    void Render(bool abAlphaPass);
  };

  char pad0[0x2E0];
  BatchLimit limits[13];
  char pad1[0x350 - 0x2E0 - sizeof(BatchLimit) * 13];
  bool bAutoClearPasses;

  void RenderBatches(int aiFirstGroup, bool abAlphaPass, unsigned int auiGroup);
  static void RenderPersistentPassListImpl(PersistentPassList& aList, bool abAlphaPass);
};

// src: PC_PDB_2019 0x1428808f0
void BSBatchRenderer::GeometryGroup::Render(bool abAlphaPass) {
  if ((ucFlags & 1u) > 0u) {
    if (PassList.pHead)
      BSBatchRenderer::RenderPersistentPassListImpl(PassList, abAlphaPass);
  } else if (pBatchRenderer) {
    for (unsigned int i = 0; i < 13; i++)
      pBatchRenderer->RenderBatches(i, false, ucGroup);
  }
  if (pBatchRenderer) {
    if (!pBatchRenderer->bAutoClearPasses)
      return;
    for (unsigned int i = 0; i < 13; ++i) {
      BSBatchRenderer* renderer = pBatchRenderer;
      renderer->limits[i].uiMin = 0xFFFF;
      renderer->limits[i].uiMax = 0xFFFF;
    }
  }
  uiCount = 0;
}
}   // namespace ns_BSBatchRenderer_GeometryGroup_Render

// @f4 0x1428810c0  bsshader/BSBatchRenderer.cpp:1449
namespace ns_BSBatchRenderer_RegisterAlphaPass {
extern __declspec(thread) int32_t BSBatchRenderer_iGroupingAlphas;
extern __declspec(thread) void* BSBatchRenderer_pCurrentAlphaGroup;

class BSGeometry;

struct BSBatchRenderer {
    uint8_t pad[0x410];
    void* fallback;
    void RegisterAlphaPass(BSRenderPass* argument);
};

void BSShader_SetupBoneMatrices(void* first, void* second, uint32_t a, uint32_t b, uint32_t c);
void BSBatchRenderer_RegisterGeometryGroupPass(BSBatchRenderer* handler, BSRenderPass* argument, int32_t index, void* context, uint8_t flag);

void BSBatchRenderer::RegisterAlphaPass(BSRenderPass* apRenderPass)
{
    BSShader_SetupBoneMatrices(apRenderPass->pShader, apRenderPass->pGeometry, 0, 0, 0);
    if (BSBatchRenderer_iGroupingAlphas > 0)
        BSBatchRenderer_RegisterGeometryGroupPass(this, apRenderPass, -1, BSBatchRenderer_pCurrentAlphaGroup, 0);
    else
        BSBatchRenderer_RegisterGeometryGroupPass(this, apRenderPass, -1, fallback, 0);
}
}   // namespace ns_BSBatchRenderer_RegisterAlphaPass

// @f4 0x142881340  bsshader/BSBatchRenderer.cpp:1630
void BSBatchRenderer_ResetGroupingAlphaGroups(void* self)
{
    *reinterpret_cast<uint32_t*>(static_cast<unsigned char*>(self) + 0x418) = 0;
}

// @f4 0x142881360  bsshader/BSBatchRenderer.cpp:1624
namespace ns_BSBatchRenderer_SortGroupingAlphaGroups {
struct BSBatchRenderer {
    char pad00[0x418];
    uint32_t uiGroupingAlphasGroupCount;   // 418
    char pad41c[4];
    void* pGroupingAlphasGroup;    // 420
    void SortGroupingAlphaGroups();
};
int GroupingAlphaCompare(const void* a, const void* b);

// Sorts the 0x28-byte entries with the comparison at 0x142882280.
void BSBatchRenderer::SortGroupingAlphaGroups()
{
    qsort(pGroupingAlphasGroup, uiGroupingAlphasGroupCount, 0x28, GroupingAlphaCompare);
}
}   // namespace ns_BSBatchRenderer_SortGroupingAlphaGroups

// @f4 0x142881390  bsshader/BSBatchRenderer.cpp:1607
namespace ns_BSBatchRenderer_GetNextGroupingAlphasGroup {
struct GeometryGroup
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct BSBatchRenderer
{
    uint8_t unk000[0x418];
    uint32_t count;
    GeometryGroup* entries;
    GeometryGroup* GetNextGroupingAlphasGroup();
};

GeometryGroup* BSBatchRenderer::GetNextGroupingAlphasGroup()
{
    uint32_t index = count;
    if (index < 0x1ff)
    {
        uint32_t next = index + 1;
        uint32_t limit = 0x1ff;
        count = next;
        if (next < limit)
            limit = next;
        index = limit;
    }
    return &entries[index - 1];
}
}   // namespace ns_BSBatchRenderer_GetNextGroupingAlphasGroup

// @f4 0x1428813d0  bsshader/BSBatchRenderer.cpp:1810
struct Arr {
    char m_arr[0x9];
};
struct Obj {
    char m_pad_0[0x410];
    Arr* m_p;
};

extern "C" void PersistentPassList_AlphaSort(void*);
void BSBatchRenderer_SortAlphaPasses(Obj* self) { PersistentPassList_AlphaSort(&self->m_p->m_arr[0x8]); }

// @f4 0x1428813f0  bsshader/BSBatchRenderer.cpp:1815
// src: PC_PDB_2019 0x1428813f0


class BSGeometry {
public:
    char unk00[0xb0];
    NiBound kWorldBound;
};


class BSBatchRenderer {
public:
    // One entry of the alpha pass list: the passes of a group and the depth it was sorted to
    class GeometryGroup {
    public:
        BSBatchRenderer* pBatchRenderer;
        BSRenderPass* pPassListHead;
        BSRenderPass* pPassListTail;
        float fDepth;
        unsigned int uiCount;
        unsigned char ucFlags;
        unsigned char ucGroup;
    };

    float GetNextAlphaDepth(const NiPoint3& arViewDir, float afRadiusMultiplier);

    char unk00[0x410];
    GeometryGroup* pAlphaGroup;
    unsigned int uiGroupingAlphasGroupCount;
    GeometryGroup* pGroupingAlphasGroup;
};

float BSBatchRenderer::GetNextAlphaDepth(const NiPoint3& arViewDir, float afRadiusMultiplier) {
    float fDepth = -3.402823466e+38f;
    // Q14: the view direction is taken apart before the alpha group is checked; read inside the branch it
    // compiles to the other operand order of the x product
    const float fViewX = arViewDir.x;
    const float fViewY = arViewDir.y;
    const float fViewZ = arViewDir.z;
    BSRenderPass* pPass = pAlphaGroup->pPassListHead;
    if (pPass && pPass->pGeometry) {
        // depth of the bound's nearest point along the view direction
        const NiBound& kBound = pPass->pGeometry->kWorldBound;
        fDepth = fViewX * kBound.m_kCenter.x + fViewY * kBound.m_kCenter.y + fViewZ * kBound.m_kCenter.z - afRadiusMultiplier * kBound.m_fRadius;
        if (uiGroupingAlphasGroupCount) {
            float fLastDepth = pGroupingAlphasGroup[uiGroupingAlphasGroupCount - 1].fDepth;
            if (fLastDepth > fDepth)
                fDepth = fLastDepth;
        }
    } else if (uiGroupingAlphasGroupCount)
        fDepth = pGroupingAlphasGroup[uiGroupingAlphasGroupCount - 1].fDepth;
    return fDepth;
}

// @f4 0x1428814a0  bsshader/BSBatchRenderer.cpp:1840
namespace ns_BSBatchRenderer_RenderNextAlpha {
// The renderer's cached pipeline state: what is bound, and which parts changed.
struct ShadowState
{
    uint32_t dirtyFlags;           // 0x00
    uint8_t unk04[0xa8 - 0x04];
    uint32_t unka8;                      // 0xa8 (flag 4)
    uint8_t unkac[0xbc - 0xac];
    uint32_t unkbc;                      // 0xbc (flag 8)
    uint32_t unkc0;                      // 0xc0 (flag 8)
};

// Per-context renderer data; the shadow state sits 0x1b70 bytes in.
struct RenderContext
{
    uint8_t unk0000[0x1b70];
    ShadowState stateBlock;     // 0x1b70
};



// An object the pass draws; its type and draw flags.
class DrawableObject
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual const void* vfn02();

    uint8_t unk08[0x30 - 0x08];
    uint64_t flags;                      // 0x30
};

// The geometry of a queued draw: its plane and the object it draws.
struct BSGeometry
{
    uint8_t unk000[0xb0];
    NiBound m_kWorldBound;                         // 0xb0
    uint8_t unkc0[0x138 - 0xc0];
    DrawableObject* object;              // 0x138
};

// One queued draw.
struct BSRenderPass
{
    uint8_t unk00[0x18];
    BSGeometry* geometry;            // 0x18
    uint8_t unk20[0x40 - 0x20];
    BSRenderPass* pPassGroupNext;                    // 0x40
    uint32_t uiPassEnum;                      // 0x48
};

// A singly linked queue of draws.
struct GeometryGroup
{
    uint8_t unk00[0x08];
    BSRenderPass* head;                    // 0x08
    BSRenderPass* PassList_pTail;                    // 0x10
    uint8_t unk18[0x1c - 0x18];
    uint32_t uiCount;                      // 0x1c

    BSGeometry* FrontGeometry() const
    {
        return head != NULL ? head->geometry : NULL;
    }

    void PopFront()
    {
        if (head != NULL)
        {
            BSRenderPass* front = head;
            --uiCount;
            head = front->pPassGroupNext;
            if (head == NULL)
                PassList_pTail = NULL;
        }
    }
};

// A pending layer's slot pair.
struct LayerSlot
{
    uint32_t first;                      // 0x00
    uint32_t second;                     // 0x04
};

// The owner of a pending layer.
struct BSBatchRenderer
{
    uint8_t unk000[0x2e0];
    LayerSlot slots[13];                 // 0x2e0
    uint8_t unk348[0x350 - 0x348];
    bool bAutoClearPasses;                         // 0x350
};

struct PersistentPassList
{
    BSRenderPass* pHead;                        // 0x00
};

// A pending layer, sorted by distance.
struct PendingLayer
{
    BSBatchRenderer* owner;                   // 0x00
    PersistentPassList handle;                  // 0x08
    uint8_t unk10[0x18 - 0x10];
    float distance;                      // 0x18
    uint32_t unk1c;                      // 0x1c
    uint8_t flags;                       // 0x20
    uint8_t mode;                        // 0x21
    uint8_t unk22[0x28 - 0x22];
};

// The pass that interleaves queued draws with pending layers.
struct LayeredDrawPass
{
    uint8_t unk000[0x410];
    GeometryGroup* queue;                    // 0x410
    uint32_t pendingCount;               // 0x418
    PendingLayer* pending;               // 0x420
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

extern const float real_ba83126f;
extern uint8_t BSEffectShaderProperty_ms_RTTI;
extern int32_t BSShaderManager_usRenderMode;
extern const bool BSShaderManager_bUseDepthBias;

void BSBatchRenderer_RenderPersistentPassListImpl(PersistentPassList* handle, bool release);
void BSBatchRenderer_RenderBatches(BSBatchRenderer* owner, uint32_t slot, int flags, uint8_t mode);
void BSBatchRenderer_RenderPassImmediately(BSRenderPass* draw, uint32_t pass, bool apply);

static inline ShadowState* GetShadowState()
{
    RenderContext* context = BSGraphics_pCurContext;
    return context != NULL ? &context->stateBlock : &BSGraphics_pDefaultContext->stateBlock;
}

static inline void SetShadowStateA8(uint32_t value)
{
    ShadowState* state = GetShadowState();
    if (state->unka8 != value)
    {
        state->dirtyFlags |= 4;
        state->unka8 = value;
    }
}

static inline void SetShadowStateBC(uint32_t value)
{
    ShadowState* state = GetShadowState();
    if (state->unkbc != value)
    {
        state->dirtyFlags |= 8;
        state->unkbc = value;
    }
}

static inline void SetShadowStateC0(uint32_t value)
{
    ShadowState* state = GetShadowState();
    if (state->unkc0 != value)
    {
        state->dirtyFlags |= 8;
        state->unkc0 = value;
    }
}

// Draws the queued geometry in front-to-back order, finishing every pending
// layer that lies in front of the next draw first.
void BSBatchRenderer_RenderNextAlpha(LayeredDrawPass* pass, const NiPoint3& arViewDir, float afRadiusMultiplier, float afStopDepth)
{
    float distance = 0.0f;
    bool drewAny = true;
    afStopDepth += real_ba83126f;
    BSGeometry* front = pass->queue->FrontGeometry();

    while ((front != NULL || pass->pendingCount > 0) && drewAny)
    {
        drewAny = false;
        GeometryGroup* queue = pass->queue;
        BSRenderPass* draw = queue->uiCount > 0 ? queue->head : NULL;
        if (draw != NULL)
        {
            const BSGeometry* geometry = draw->geometry;
            distance = arViewDir.Dot(geometry->m_kWorldBound.m_kCenter) - afRadiusMultiplier * geometry->m_kWorldBound.m_fRadius;
        }

        for (; pass->pendingCount > 0; --pass->pendingCount)
        {
            PendingLayer& layer = pass->pending[pass->pendingCount - 1];
            if (!(layer.distance > distance) && draw != NULL)
                break;
            if (!(layer.distance >= afStopDepth))
                break;

            if ((layer.flags & 1) > 0)
            {
                if (layer.handle.pHead != NULL)
                    BSBatchRenderer_RenderPersistentPassListImpl(&layer.handle, true);
            }
            else if (layer.owner != NULL)
            {
                for (uint32_t slot = 0; slot < 13; ++slot)
                    BSBatchRenderer_RenderBatches(layer.owner, slot, 0, layer.mode);
            }

            if (layer.owner != NULL)
            {
                if (!layer.owner->bAutoClearPasses)
                    continue;
                for (uint32_t slot = 0; slot < 13; ++slot)
                {
                    BSBatchRenderer* owner = layer.owner;
                    owner->slots[slot].second = 0xffff;
                    owner->slots[slot].first = 0xffff;
                }
            }
            layer.unk1c = 0;
        }

        if (draw == NULL || !(distance >= afStopDepth))
            continue;

        DrawableObject* object = draw->geometry->object;
        if (object != NULL
            && (object->vfn02() != &BSEffectShaderProperty_ms_RTTI || (BSShaderManager_usRenderMode != 0x12 && BSShaderManager_usRenderMode != 0x25)))
        {
            bool restoreBlend;
            if ((object->flags & 0x4000000) > 0 || (object->flags & 0x8000000) > 0)
            {
                restoreBlend = true;
                SetShadowStateA8(1);
                SetShadowStateC0(BSShaderManager_bUseDepthBias != 0);
            }
            else
            {
                restoreBlend = false;
            }

            if ((object->flags & 0x1000000000) > 0)
                SetShadowStateBC(0);
            BSBatchRenderer_RenderPassImmediately(draw, draw->uiPassEnum, true);
            if ((object->flags & 0x1000000000) > 0)
                SetShadowStateBC(1);

            if (restoreBlend)
            {
                SetShadowStateA8(3);
                SetShadowStateC0(0);
            }
        }

        drewAny = true;
        pass->queue->PopFront();
        front = pass->queue->FrontGeometry();
    }
}
}   // namespace ns_BSBatchRenderer_RenderNextAlpha

// @f4 0x1428818e0  bsshader/BSBatchRenderer.cpp:2061
namespace ns_BSBatchRenderer_RegisterPass {
class BSBatchRenderer;
class BSRenderPass;
bool BSMTAManager_QEnabled();
bool BSMTAManager_QIsExecuting();
void BSMTAManager_DeferRegisterBatchRendererPass(void* first, void* second);
void BSBatchRenderer_RegisterPassImpl(void* first, void* second);

// Queues a pair when the dispatcher is enabled and idle; otherwise handles it directly.
void BSBatchRenderer_RegisterPass(BSBatchRenderer* first, BSRenderPass* apRenderPass)
{
    if (BSMTAManager_QEnabled() && BSMTAManager_QIsExecuting())
        BSMTAManager_DeferRegisterBatchRendererPass(first, apRenderPass);
    else
        BSBatchRenderer_RegisterPassImpl(first, apRenderPass);
}
}   // namespace ns_BSBatchRenderer_RegisterPass

// @f4 0x142881940  bsshader/BSBatchRenderer.cpp:2098
namespace ns_BSBatchRenderer_RegisterGeometryGroupPass {
class BSBatchRenderer;

extern unsigned char BSBatchRenderer_bRegisterCommandBuffers;

bool BSMTAManager_QEnabled(void* a) throw();
bool BSMTAManager_QIsExecuting() throw();
void BSMTAManager_DeferRegisterGeometryGroupPass(void* a, void* b, int c, void* d, unsigned char e) throw();
void BSBatchRenderer_GeometryGroup_RegisterPass(void* a, void* b, unsigned char c, unsigned char d) throw();
void BSBatchRenderer_UpdateCommandBufferPasses(void* a, int b, int c, void* d, int64_t e) throw();

void BSBatchRenderer_RegisterGeometryGroupPass(void* apThis, BSRenderPass* apRenderPass, int aGroup, void* apGeometryGroup, bool aAddToFront)
{
    if (BSMTAManager_QEnabled(apThis) && BSMTAManager_QIsExecuting())
    {
        BSMTAManager_DeferRegisterGeometryGroupPass(apThis, apRenderPass, aGroup, apGeometryGroup, aAddToFront);
    }
    else
    {
        if (apRenderPass->pCommandBuffer != 0 && BSBatchRenderer_bRegisterCommandBuffers != 0)
        {
            void* group = ((void**)((uint8_t*)apThis + 0x358))[aGroup];
            int lastPass = apRenderPass->uiPassEnum;
            void* passes = 0;
            void* vtbl = *(void**)group;
            int groupIdx = aGroup;
            if (vtbl != 0)
            {
                apThis = vtbl;
            }
            BSBatchRenderer_UpdateCommandBufferPasses(apThis, groupIdx, lastPass, apRenderPass->pCommandBuffer, (int64_t)passes);
        }
        BSBatchRenderer_GeometryGroup_RegisterPass(apGeometryGroup, apRenderPass, aAddToFront, 1);
    }
}
}   // namespace ns_BSBatchRenderer_RegisterGeometryGroupPass

// @f4 0x142881a00  bsshader/BSBatchRenderer.cpp:2079
namespace ns_BSBatchRenderer_RegisterPassImpl {
struct BSShader
{
    void* unk00;
    void* unk08;
    void* unk10;
    int iShaderType;
};

class BSGeometry;
class BSInstanceGroupPass;
struct BSRenderPass
{
    void* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    BSInstanceGroupPass* pInstanceGroupPass;
    void* pDebrisInstanceGroupPass;
    void* ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned int uiPassEnum;
};

struct HashBucket
{
    BSRenderPass* head;
    void* unk08;
};

struct HashTable
{
    HashBucket* buckets;
    void* m_next;
    void* m_meta;
};

extern bool BSBatchRenderer_bRegisterCommandBuffers;

struct BSBatchRenderer
{
    void* unk00;
    HashTable tables[1];

    void BSBatchRenderer_AddToPassMap(unsigned int* slot, int tableIndex, unsigned int key);
    void BSBatchRenderer_UpdateCommandBufferPasses(int index, unsigned int key, void* data, HashBucket* bucket);
    void BSBatchRenderer_RegisterPassImpl(BSRenderPass* item);
};

// Finds the bucket for the item's key and pushes the item onto the front of that bucket's list.
void BSBatchRenderer::BSBatchRenderer_RegisterPassImpl(BSRenderPass* apRenderPass)
{
    unsigned int key = apRenderPass->uiPassEnum;
    int tableIndex = apRenderPass->pShader->iShaderType;
    unsigned int uigroupIndex = 0;
    BSBatchRenderer_AddToPassMap(&uigroupIndex, tableIndex, key);
    if (apRenderPass->pCommandBuffer && BSBatchRenderer_bRegisterCommandBuffers)
    {
        BSBatchRenderer_UpdateCommandBufferPasses(-1, apRenderPass->uiPassEnum, apRenderPass->pCommandBuffer, &tables[apRenderPass->pShader->iShaderType].buckets[uigroupIndex]);
    }
    HashBucket* bucket = &tables[apRenderPass->pShader->iShaderType].buckets[uigroupIndex];
    apRenderPass->pPassGroupNext = bucket->head;
    bucket->head = apRenderPass;
}
}   // namespace ns_BSBatchRenderer_RegisterPassImpl

// @f4 0x142881aa0  bsshader/BSBatchRenderer.cpp:2119
namespace ns_BSBatchRenderer_RegisterGeometryGroupPassImpl {
extern uint8_t BSBatchRenderer_bRegisterCommandBuffers;

struct GeometryGroup
{
    void* pBatchRenderer;
};


struct BSBatchRenderer
{
    char pad000[0x358];
    GeometryGroup* holders[1];   // 0x358

    void BSBatchRenderer_RegisterGeometryGroupPassImpl(BSRenderPass* item, int slot, void* extra, bool flag);
};

void BSBatchRenderer_UpdateCommandBufferPasses(void* target, int slot, uint32_t value, void* first, void* unused);
void BSBatchRenderer_GeometryGroup_RegisterPass(void* extra, BSRenderPass* item, uint8_t flag, bool enable);

void BSBatchRenderer::BSBatchRenderer_RegisterGeometryGroupPassImpl(BSRenderPass* apRenderPass, int aGroup, void* apGeometryGroup, bool aAddToFront)
{
    void* first = apRenderPass->pCommandBuffer;
    if (first && BSBatchRenderer_bRegisterCommandBuffers) {
        void* target = holders[aGroup]->pBatchRenderer;
        BSBatchRenderer_UpdateCommandBufferPasses(target ? target : this, aGroup, apRenderPass->uiPassEnum, first, 0);
    }
    BSBatchRenderer_GeometryGroup_RegisterPass(apGeometryGroup, apRenderPass, aAddToFront, true);
}
}   // namespace ns_BSBatchRenderer_RegisterGeometryGroupPassImpl

// @f4 0x142881b10  bsshader/BSBatchRenderer.cpp:1229
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSBatchRenderer_UpdateCommandBufferPasses {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSRenderPass;

// Frame counter used by the command-buffer pass cache.
extern unsigned int BSGraphics_gState_uiFrameCount;
// Last warning frame for a full command buffer (pdb data name).
extern unsigned int uilastwarningframe;

// BSTArray_inst.h supplies the layout only. The inline insertion uses the allocator
// functor and element stride from the kept AddUninitialized body.
template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->QAllocSize(), sizeof(T));
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// Scatter-table layout also appears in the BSShaderAccumulator renderer declaration.
template <class Container, class Access> struct BSTSmallIndexScatterTableTraits { typedef Container ContainerType; };

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint32_t* puiUnknown08; // meaning unknown
    uint32_t uiUnknown10;  // meaning unknown
    uint32_t uiUnknown14;  // meaning unknown
    uint32_t uiUnknown18;  // meaning unknown
    uint32_t uiUnknown1C;  // meaning unknown

    void Insert(unsigned int auiIndex, const typename Traits::ContainerType& arArray);
};
// src: PC_PDB_2019 0x142881b10 (BSBatchRenderer and PassGroup layouts)
class BSBatchRenderer
{
public:
    class PassGroup
    {
    public:
        BSRenderPass* pPassHead;            // 00
        unsigned int uiPassEnum;            // 08
        unsigned short usNextPassGroup;     // 0c
        unsigned short usCommandBufferPasses;  // 0e
    };

    struct GeometryGroup;

    // Command slots followed by the write cursor and frame stamp.
    struct CommandBufferPassesData
    {
        char* apUnknown00[8192];          // meaning unknown; buffer of command pointers used below
        char** ppUnknown10000;            // meaning unknown
        uint64_t uiUnknown10008;          // meaning unknown
        unsigned int uiUnknown10010;      // meaning unknown
    };

    struct CommandBufferPassesDataEntry
    {
        CommandBufferPassesData* pUnknown00;  // meaning unknown
        unsigned __int64 uiUnknown08;          // meaning unknown
    };

    struct RenderPassMapAccess;
    struct CommandBufferPassesMapAccess;

    virtual ~BSBatchRenderer();

private:
    CommandBufferPassesData* AllocateCommandBufferPassesData(unsigned int auiIndex);
    void UpdateCommandBufferPasses(unsigned int auiGroup, unsigned int auiPassEnum, char* apCommandBuffer,
                                   PassGroup* apPassGroup);

public:
    BSTArray<PassGroup, BSTArrayHeapAllocator> RenderPassA[13];
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<
        BSTArray<PassGroup, BSTArrayHeapAllocator>, RenderPassMapAccess> > RenderPassMap[13];
    unsigned int kActivePassIndexListA[13][2];  // PDB active-pass index lists
    unsigned int uiCurrentFirstPass;
    unsigned int uiCurrentLastPass;
    bool bAutoClearPasses;
    GeometryGroup* pGeometryGroupsA[23];
    GeometryGroup* pAlphaGroup;
    unsigned int uiGroupingAlphasGroupCount;
    GeometryGroup* pGroupingAlphasGroup;
    BSTArray<CommandBufferPassesDataEntry, BSTArrayHeapAllocator> CommandBufferPassesA;  // 428
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<
        BSTArray<CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, CommandBufferPassesMapAccess> > CommandBufferPasses;
};

// src: PC_PDB_2019 0x142881b10
void BSBatchRenderer::UpdateCommandBufferPasses(unsigned int auiGroup, unsigned int auiPassEnum,
                                               char* apCommandBuffer, PassGroup* apPassGroup)
{
    CommandBufferPassesData* pData = 0;

    if (auiGroup == 0xffffffff && apPassGroup && apPassGroup->usCommandBufferPasses != 0xffff)
    {
        unsigned short usIndex = apPassGroup->usCommandBufferPasses;
        pData = CommandBufferPassesA[usIndex].pUnknown00;
        if (!pData)
            pData = AllocateCommandBufferPassesData(usIndex);
        else
        {
            if (pData->uiUnknown10010 != BSGraphics_gState_uiFrameCount)
            {
                pData->ppUnknown10000 = pData->apUnknown00;
                pData->uiUnknown10010 = BSGraphics_gState_uiFrameCount;
            }
        }
    }
    else
    {
        auto& rMap = CommandBufferPasses;  // Q14: preserves index register at insertion
        unsigned int uiSlot = (auiPassEnum + auiGroup) & CommandBufferPasses.uiUnknown14;
        unsigned int uiEntry = CommandBufferPasses.puiUnknown08[uiSlot];
        unsigned __int64 uiKey = (static_cast<unsigned __int64>(auiGroup) << 32) | auiPassEnum;
        unsigned int uiIndex = 0;

        if ((uiEntry & 0xffff0000) != 0xffff0000)
        {
            uiIndex = uiEntry >> 16;
            if (CommandBufferPassesA[uiIndex].uiUnknown08 == uiKey)
                pData = CommandBufferPassesA[uiIndex].pUnknown00;
            while (!pData && (uiEntry & 0xffff) != 0xffff)
            {
                uiEntry = CommandBufferPasses.puiUnknown08[uiEntry & 0xffff];
                uiIndex = uiEntry >> 16;
                if (CommandBufferPassesA[uiIndex].uiUnknown08 == uiKey)
                {
                    pData = CommandBufferPassesA[uiIndex].pUnknown00;
                    if (!pData)
                        pData = AllocateCommandBufferPassesData(uiIndex);
                }
            }
        }

        if (pData)
        {
            if (pData->uiUnknown10010 != BSGraphics_gState_uiFrameCount)
            {
                pData->ppUnknown10000 = pData->apUnknown00;
                pData->uiUnknown10010 = BSGraphics_gState_uiFrameCount;
            }
        }
        else
        {
            uiIndex = CommandBufferPassesA.AddUninitialized();
            if (uiIndex != 0xffffffff)
            {
                const CommandBufferPassesDataEntry kEmptyEntry = { 0, 0 };
                new (&CommandBufferPassesA[uiIndex]) CommandBufferPassesDataEntry(kEmptyEntry);
            }
            pData = AllocateCommandBufferPassesData(uiIndex);
            CommandBufferPassesA[uiIndex].uiUnknown08 = uiKey;
            rMap.Insert(uiIndex, CommandBufferPassesA);
        }

        if (auiGroup == 0xffffffff && apPassGroup)
            apPassGroup->usCommandBufferPasses = static_cast<unsigned short>(uiIndex);
    }

    if (pData->ppUnknown10000 != &pData->apUnknown00[8192])
    {
        *pData->ppUnknown10000 = apCommandBuffer;
        ++pData->ppUnknown10000;
    }
    else
    {
        unsigned int uiLastWarningFrame = uilastwarningframe;
        if (BSGraphics_gState_uiFrameCount != uiLastWarningFrame)
            uiLastWarningFrame = BSGraphics_gState_uiFrameCount;
        uilastwarningframe = uiLastWarningFrame;
    }
}
}   // namespace ns_BSBatchRenderer_UpdateCommandBufferPasses
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x142881d90  bsshader/BSBatchRenderer.cpp:435
namespace ns_BSBatchRenderer_GetCommandBufferPasses {
// BSBatchRenderer::GetCommandBufferPasses  // src: PDB 1.10.155
// Finds the command-buffer pass data that covers a group / pass pair.

struct CommandBufferPassesData;  // src: PDB 1.10.155

// src: PDB 1.10.155
struct PassGroup {
    void* pPassHead;
    uint32_t uiPassEnum;
    uint16_t usNextPassGroup;
    uint16_t usCommandBufferPasses;
};

// src: PDB 1.10.155
struct PassesDataEntry {
    CommandBufferPassesData* pData;
    unsigned __int64 uiGroupAndPass;
};

// Array objects use the shared allocator and base layouts.
struct PassGroupArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t reserved;
};

struct PassesDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t reserved;
};

// src: PDB 1.10.155
struct SmallIndexScatterTable {
    uint8_t gap0;
    uint32_t* volatile pTableA;
    uint32_t uiSize;
    uint32_t uiMask;
    uint32_t uiAvail;
    uint32_t uiLastFree;

    uint32_t At(uint32_t index) const { return pTableA[index]; }
};

class GeometryGroup;  // src: PDB 1.10.155

// src: PDB 1.10.155
struct BSBatchRenderer {
    void* vftable;
    PassGroupArray RenderPassA[13];
    SmallIndexScatterTable RenderPassMap[13];
    uint32_t kActivePassIndexListA[13][2];
    uint32_t uiCurrentFirstPass;
    uint32_t uiCurrentLastPass;
    bool bAutoClearPasses;
    GeometryGroup* pGeometryGroupsA[23];
    GeometryGroup* pAlphaGroup;
    uint32_t uiGroupingAlphasGroupCount;
    GeometryGroup* pGroupingAlphasGroup;
    PassesDataArray CommandBufferPassesA;
    SmallIndexScatterTable CommandBufferPasses;
    CommandBufferPassesData* pBufferPassesCurr;
    CommandBufferPassesData* pBufferPassesHead;
    CommandBufferPassesData** ppBufferPassesTail;
    uint32_t BufferPassesCurrAllocFrame;

    // src: PDB 1.10.155
    CommandBufferPassesData* GetCommandBufferPasses(uint32_t group, uint32_t passEnum, PassGroup* passGroup);
};

CommandBufferPassesData* BSBatchRenderer::GetCommandBufferPasses(uint32_t auiGroup, uint32_t auiPassEnum, PassGroup* apPassGroup)
{
    CommandBufferPassesData* found = nullptr;

    if (auiGroup == 0xFFFFFFFFu) {
        uint16_t passIndex = apPassGroup->usCommandBufferPasses;
        if (passIndex != 0xFFFFu)
            return ((PassesDataEntry*)this->CommandBufferPassesA.data)[passIndex].pData;
    } else {
        const SmallIndexScatterTable& map = this->CommandBufferPasses;
        int entry = (int)map.pTableA[(auiGroup + auiPassEnum) & map.uiMask];
        if (((uint32_t)entry & 0xFFFF0000u) != 0xFFFF0000u) {
            unsigned __int64 key = ((unsigned __int64)auiGroup << 32) | auiPassEnum;
            PassesDataEntry* buffer = (PassesDataEntry*)this->CommandBufferPassesA.data;
            uint32_t bufferIndex = (uint32_t)entry >> 16;
            if (buffer[bufferIndex].uiGroupAndPass != key || (found = buffer[bufferIndex].pData) == nullptr) {
                do {
                    if ((entry & 0xFFFF) == 0xFFFF)
                        break;
                    entry = map.pTableA[(uint16_t)entry];
                    bufferIndex = (uint32_t)entry >> 16;
                    if (buffer[bufferIndex].uiGroupAndPass == key)
                        found = buffer[bufferIndex].pData;
                } while (found == nullptr);
            }
        }
    }
    return found;
}
}   // namespace ns_BSBatchRenderer_GetCommandBufferPasses

// @f4 0x142881e70  bsshader/BSBatchRenderer.cpp:1187
namespace ns_BSBatchRenderer_AllocateCommandBufferPassesData {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned BSGraphics_gState_uiFrameCount;

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned* state);
};

class BSBatchRenderer {
    struct CommandBufferPassesData {
        CommandBufferPassesData() : writePosition(commands), next(0), lastFrame(BSGraphics_gState_uiFrameCount) {}

        char commands[0x10000];
        char* writePosition;
        CommandBufferPassesData* next;
        unsigned lastFrame;
        unsigned entryIndex;
    };

    struct CommandBufferPassesDataEntry {
        CommandBufferPassesData* data;
        uint64_t key;
    };

    CommandBufferPassesData* AllocateCommandBufferPassesData(unsigned entryIndex);

    char unknownRendererState[0x428];
    CommandBufferPassesDataEntry* passesByIndex;
    char unknownPassIndexState[0x30];
    CommandBufferPassesData* reuseCursor;
    CommandBufferPassesData* ownedHead;
    CommandBufferPassesData** ownedTailLink;
    unsigned allocationFrame;
};

// src: PC_PDB_2019 0x142881e70
BSBatchRenderer::CommandBufferPassesData* BSBatchRenderer::AllocateCommandBufferPassesData(unsigned aOwnerIndex)
{
    if (allocationFrame != BSGraphics_gState_uiFrameCount) {
        allocationFrame = BSGraphics_gState_uiFrameCount;
        reuseCursor = ownedHead;
    }

    CommandBufferPassesData* data = reuseCursor;
    while (data && data->lastFrame == BSGraphics_gState_uiFrameCount)
        data = data->next;

    if (data) {
        reuseCursor = data->next;
        data->writePosition = data->commands;
        data->lastFrame = BSGraphics_gState_uiFrameCount;
        passesByIndex[data->entryIndex].data = 0;
    } else {
        void* storage = MemoryManager::GetSingleton()->Allocate(sizeof(CommandBufferPassesData), 0, false);
        data = storage ? new (storage) CommandBufferPassesData() : 0;
        *ownedTailLink = data;
        ownedTailLink = &data->next;
    }

    data->entryIndex = aOwnerIndex;
    passesByIndex[aOwnerIndex].data = data;
    return data;
}
}   // namespace ns_BSBatchRenderer_AllocateCommandBufferPassesData

// @f4 0x142881fc0  bsshader/BSBatchRenderer.cpp:377
namespace ns_GetSegmentedShapeParams {

// src: PC_PDB_2019 (BSGeometrySegmentData; only what is used here)
class BSGeometrySegmentData
{
public:
    // src: reasoned names (one draw: first index and index count)
    struct Segment
    {
        unsigned int uiStartIndex;   // 0x0
        unsigned int uiNumIndices;   // 0x4
    };

    void UpdateDrawData();   // 0x141b9ddb0

    char unk00[0x20];
    Segment* pSegments;              // 0x20
    unsigned int uiNumSegments;      // 0x28
    unsigned int unk2c;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalIndices;     // 0x34
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bSingleDraw;                // 0x3d
};


// src: PC_PDB_2019 (BSTriShape : BSGeometry, 0x170)
class BSTriShape
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void UpdatePropertyControllers();
    virtual BSGeometrySegmentData* GetSegmentData();   // slot 59 (+0x1d8), src: reasoned name

    char unk008[0x138 - 0x8];
    BSShaderProperty* pShaderProperty;   // 0x138
    char unk140[0x160 - 0x140];
    unsigned int TriangleCount;          // 0x160
    unsigned short VertexCount;          // 0x164
};


extern bool BSSubIndexTriShape_bDisableSegmentedTriShapes;            // src: reasoned name (segmented draws disabled)
extern unsigned int BSShaderManager_usRenderMode;    // src: reasoned name (the current render mode)

namespace
{
// src: PC_PDB_2019 0x142881fc0
void GetSegmentedShapeParams(BSTriShape* apShape, BSRenderPass* apPass, unsigned char& auiNumDraws, unsigned int* apuiStartIndex, unsigned int* apuiNumIndices)
{
    BSGeometrySegmentData* pSegmentData = apShape->GetSegmentData();
    if (!pSegmentData || BSSubIndexTriShape_bDisableSegmentedTriShapes || apPass->eAccumulationHint == 0x15
        || ((apShape->pShaderProperty->ulFlags & 0x10000000000000ull) > 0 && BSShaderManager_usRenderMode - 0x21 > 3))   // Q14: '> 0' spelling gives the game's jbe
    {
        auiNumDraws = 1;
        *apuiStartIndex = 0;
        *apuiNumIndices = apShape->TriangleCount * 3;
    }
    else
    {
        pSegmentData->UpdateDrawData();
        auiNumDraws = (pSegmentData->bSingleDraw && pSegmentData->uiTotalIndices > 0) ? 1 : pSegmentData->uiNumSegments;
        for (unsigned int i = 0; i < auiNumDraws; ++i)
        {
            // Q14: both output slots taken by reference first (the game zero-extends the index once per draw)
            unsigned int& ruiStart = apuiStartIndex[i];
            unsigned int& ruiCount = apuiNumIndices[i];
            if (pSegmentData->bSingleDraw)
            {
                ruiStart = 0;
                ruiCount = pSegmentData->uiTotalIndices;
            }
            else
            {
                const BSGeometrySegmentData::Segment& kSegment = pSegmentData->pSegments[i];
                ruiStart = kSegment.uiStartIndex;
                ruiCount = kSegment.uiNumIndices;
            }
            ruiCount *= 3;
        }
    }
}
}
}   // namespace ns_GetSegmentedShapeParams

// @f4 0x1428820e0  bsshader/BSBatchRenderer.cpp:406
namespace ns_DrawSegmentedShape {
namespace BSGraphics {
    class IndexBuffer;
    class TriShape;
    class DynamicTriShape;
    class DynamicTriShapeDrawData;
    class Renderer {
    public:
        void DrawTriShape(TriShape*, unsigned int, unsigned int, IndexBuffer*);
        void DrawDynamicTriShape(DynamicTriShape*, DynamicTriShapeDrawData&, unsigned int, unsigned int, IndexBuffer*);
    };
}
class BSGeometrySegmentData {
public:
    struct DrawRange { unsigned int startIndex, triangleCount; };
    unsigned char unk000[0x20];
    DrawRange* ranges;
    unsigned char rangeCount;
    unsigned char unk029[0xb];
    unsigned int totalTriangles;
    unsigned char unk038[5];
    bool drawWhole;
    void GetDrawRange(unsigned int i, unsigned int& startIndex, unsigned int& numPrims) const
    {
        if (drawWhole) {
            startIndex = 0;
            numPrims = totalTriangles;
        } else {
            startIndex = ranges[i].startIndex;
            numPrims = ranges[i].triangleCount;
        }
    }
    unsigned char GetDrawCount() const {
        if (drawWhole && totalTriangles > 0)
            return 1;
        return rangeCount;
    }
    void UpdateDrawData();
};
class BSTriShape;
struct GeometryVTable {
    void* earlier[0x3b];
    BSGeometrySegmentData* (*GetSegmentData)(BSTriShape*);
    void* unk3c;
    BSGraphics::IndexBuffer* (*GetCustomIndexBuffer)(BSTriShape*);
};
class BSShaderProperty {
public:
    unsigned char unk000[0x30];
    unsigned __int64 flags;
};
class BSTriShape {
public:
    GeometryVTable* vtable;
    unsigned char unk008[0x130];
    BSShaderProperty* shaderProperty;
    void* spSkinInstance;
    void* pRendererData;
    unsigned char unk150[0x10];
    unsigned int TriangleCount;
};
extern bool BSSubIndexTriShape_bDisableSegmentedTriShapes;
extern unsigned int BSShaderManager_usRenderMode;
extern BSGraphics::Renderer BSGraphics_gRenderer;

// src: PC_PDB_2019 0x1428820e0
void DrawSegmentedShape(BSTriShape* apShape, BSRenderPass* apPass, BSGraphics::DynamicTriShapeDrawData* apDynamicDrawData)
{
    void* rendererData = apShape->pRendererData;
    BSGeometrySegmentData* segments = apShape->vtable->GetSegmentData(apShape);
    unsigned int uistartIndex[10], uinumPrims[10];
    unsigned char rangeCount;
    if (segments && !BSSubIndexTriShape_bDisableSegmentedTriShapes && apPass->eAccumulationHint != 21 &&
        ((apShape->shaderProperty->flags & (1ull << 52)) <= 0 || BSShaderManager_usRenderMode - 33 <= 3)) {
        segments->UpdateDrawData();
        rangeCount = segments->GetDrawCount();
        for (unsigned int i = 0; i < rangeCount; ++i) {
            segments->GetDrawRange(i, uistartIndex[i], uinumPrims[i]);
            uinumPrims[i] *= 3;
        }
    } else {
        rangeCount = 1;
        uistartIndex[0] = 0;
        uinumPrims[0] = apShape->TriangleCount * 3;
    }
    for (unsigned int i = 0; i < rangeCount; ++i) {
        BSGraphics::IndexBuffer* indices = apShape->vtable->GetCustomIndexBuffer(apShape);
        if (apDynamicDrawData)
            BSGraphics_gRenderer.DrawDynamicTriShape(static_cast<BSGraphics::DynamicTriShape*>(rendererData),
                *apDynamicDrawData, uistartIndex[i], uinumPrims[i] / 3, indices);
        else
            BSGraphics_gRenderer.DrawTriShape(static_cast<BSGraphics::TriShape*>(rendererData),
                uistartIndex[i], uinumPrims[i] / 3, indices);
    }
}
}   // namespace ns_DrawSegmentedShape

// @f4 0x142882280  bsshader/BSBatchRenderer.cpp:1601
namespace ns_GroupingAlphaCompare {
struct AlphaGroupEntry
{
    uint64_t unk00, unk08, unk10;
    float sortDepth;    // 0x18
    uint32_t unk1c;
    uint64_t unk20;
};

// qsort comparison of BSBatchRenderer::SortGroupingAlphaGroups: lowest value first.
int GroupingAlphaCompare(const void* a, const void* b)
{
    return static_cast<int>(static_cast<const AlphaGroupEntry*>(a)->sortDepth - static_cast<const AlphaGroupEntry*>(b)->sortDepth);
}
}   // namespace ns_GroupingAlphaCompare

// @f4 0x1428822b0  bsmain/BSQueuedResourceCollection.h:216
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSBatchRenderer_lambda_252f7754_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}

// @f4 0x142882340  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSBatchRenderer_lambda_c45c5823_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSBatchRenderer_lambda_c45c5823_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSBatchRenderer_lambda_c45c5823_operator_call

// @f4 0x142882360  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSBatchRenderer_lambda_c45c5823_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSBatchRenderer_lambda_c45c5823_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSBatchRenderer_lambda_c45c5823_helper_func_cdecl

// @f4 0x142882390  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSBatchRenderer {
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
RecordArray* BSTArray_ctor_BSBatchRenderer(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSBatchRenderer

// @f4 0x1428823b0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSBatchRenderer_PassGroup_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSBatchRenderer_PassGroup_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x142882540  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSBatchRenderer {
struct BSBatchRenderer_CommandBufferPassesDataEntry;  // BSBatchRenderer::CommandBufferPassesDataEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>
struct BSBatchRenderer_CommandBufferPassesDataEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSBatchRenderer();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSBatchRenderer_CommandBufferPassesDataEntryArray::BSTArray_dtor_BSBatchRenderer()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSBatchRenderer

// @f4 0x142882580  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSBatchRenderer_PassGroup_BSTArrayHeapAllocator_dtor {
struct BSBatchRenderer_PassGroup;  // BSBatchRenderer::PassGroup
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>
struct BSBatchRenderer_PassGroupArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSBatchRenderer_PassGroup_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSBatchRenderer_PassGroupArray::BSTArray_BSBatchRenderer_PassGroup_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSBatchRenderer_PassGroup_BSTArrayHeapAllocator_dtor

// @f4 0x142882770
namespace ns_BSBatchRenderer_GeometryGroup_vector_deleting_dtor {
struct BSBatchRenderer {
    virtual void unk00(int flags) = 0;
};

struct GeometryGroup {
    BSBatchRenderer* pBatchRenderer;
    uint64_t PassList_pHead;
    uint64_t PassList_pTail;
    uint64_t unk18;
    uint64_t unk20;
};

struct ArrayHeader {
    int32_t count;
    int32_t unk04;
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t*,int*);

void* BSBatchRenderer_GeometryGroup_vector_deleting_dtor(GeometryGroup* data, uint32_t flags)
{
    if (flags & 2)
    {
        int32_t index = reinterpret_cast<ArrayHeader*>(data)[-1].count;
        GeometryGroup* current = data + index;
        for (--index; index >= 0; --index)
        {
            --current;
            BSBatchRenderer* object = current->pBatchRenderer;
            if (object != 0)
            {
                object->unk00(1);
                current->pBatchRenderer = 0;
            }
        }
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(data) - 1;
        if (flags & 1)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState((uint64_t*)(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
            (*reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)).Deallocate(header, false);
        }
        return header;
    }

    BSBatchRenderer* object = data->pBatchRenderer;
    if (object != 0)
    {
        object->unk00(1);
        data->pBatchRenderer = 0;
    }
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((uint64_t*)(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        (*reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)).Deallocate(data, false);
    }
    return data;
}
}   // namespace ns_BSBatchRenderer_GeometryGroup_vector_deleting_dtor

// @f4 0x1428828a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSimpleList_unsigned_int_RemoveAll(void*, int, int);

void* BSSimpleList_unsigned_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSSimpleList_unsigned_int_RemoveAll(apArg1, 0, 0);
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

// @f4 0x142882900
namespace ns_BSBatchRenderer_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSBatchRenderer_dtor(void*, int);

void* BSBatchRenderer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSBatchRenderer_dtor(apArg1, apArg2);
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
}   // namespace ns_BSBatchRenderer_scalar_deleting_dtor

// @f4 0x142882960
namespace ns_BSBatchRenderer_CommandBufferPassesData_scalar_deleting_dtor {
struct MemoryManager;
struct HeapObject;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

HeapObject* BSBatchRenderer_CommandBufferPassesData_scalar_deleting_dtor(HeapObject* object, uint32_t deleteFlags)
{
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSBatchRenderer_CommandBufferPassesData_scalar_deleting_dtor

// @f4 0x1428829b0
namespace ns_BSBatchRenderer_CommandBufferPassesDataEntry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSBatchRenderer_CommandBufferPassesDataEntry_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSBatchRenderer_CommandBufferPassesDataEntry_scalar_deleting_dtor

// @f4 0x142882a00
namespace ns_BSBatchRenderer_GeometryGroup_scalar_deleting_dtor {
struct GeometryGroup;
struct BSBatchRenderer;

struct GeometryGroup
{
    BSBatchRenderer* pBatchRenderer; // +0x0
};

struct BSBatchRenderer
{
    virtual void vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSBatchRenderer_GeometryGroup_scalar_deleting_dtor(GeometryGroup* apArg1, int apArg2)
{
    if (apArg1->pBatchRenderer != 0)
    {
        apArg1->pBatchRenderer->vf0(1);
        apArg1->pBatchRenderer = 0;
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
}   // namespace ns_BSBatchRenderer_GeometryGroup_scalar_deleting_dtor

// @f4 0x142882a70
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSBatchRenderer_PassGroup_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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

// @f4 0x142882ac0  bscore/BSTArray.inl:616
namespace ns_BSTArray_Add_CommandBufferPassesDataEntry {
// BSBatchRenderer::CommandBufferPassesDataEntry  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct CommandBufferPassesDataEntry {
    CommandBufferPassesDataEntry() : first(0), second(0) {}

    void* first;  // src: reasoned (cleared by the constructor)
    void* second;  // src: reasoned (cleared by the constructor)
};

// BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>
struct CommandBufferPassesDataEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t CommandBufferPassesDataEntryArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CommandBufferPassesDataEntry));
    if (index != (uint32_t)-1) {
        new (&static_cast<CommandBufferPassesDataEntry*>(data)[index]) CommandBufferPassesDataEntry;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_CommandBufferPassesDataEntry

// @f4 0x142882b20  bscore/BSTArray.inl:616
namespace ns_BSTArray_BSBatchRenderer_PassGroup_BSTArrayHeapAllocator_Add {
// BSBatchRenderer::PassGroup  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct PassGroup {
    PassGroup() : passes(0), count(0), index(0xFFFFFFFF) {}

    void* passes;  // src: reasoned (cleared by the constructor)
    uint32_t count;  // src: reasoned (0)
    uint32_t index;  // src: reasoned (-1: none)
};

// BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>
struct PassGroupArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t PassGroupArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PassGroup));
    if (index != (uint32_t)-1) {
        new (&static_cast<PassGroup*>(data)[index]) PassGroup;
    }
    return index;
}
}   // namespace ns_BSTArray_BSBatchRenderer_PassGroup_BSTArrayHeapAllocator_Add

// @f4 0x142882bd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CommandBufferPassesDataEntry {
struct BSBatchRenderer_CommandBufferPassesDataEntry;  // BSBatchRenderer::CommandBufferPassesDataEntry

// BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>
struct BSBatchRenderer_CommandBufferPassesDataEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSBatchRenderer_CommandBufferPassesDataEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSBatchRenderer::CommandBufferPassesDataEntry) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CommandBufferPassesDataEntry

// @f4 0x142882c10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PassGroup {
struct BSBatchRenderer_PassGroup;  // BSBatchRenderer::PassGroup

// BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>
struct BSBatchRenderer_PassGroupArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSBatchRenderer_PassGroupArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSBatchRenderer::PassGroup) */);
}
}   // namespace ns_BSTArray_AddUninitialized_PassGroup

// @f4 0x142882c60  bscore/BSTSmallIndexScatterTable.h:115
namespace ns_BSTSmallIndexScatterTable_BaseInsert_CommandBufferPassesDataEntry {
// Inserts an index into a small scatter table: each slot holds (index << 16) | next, 0xFFFFFFFF marks a free slot.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};


class BSBatchRenderer
{
public:
    struct CommandBufferPassesDataEntry
    {
        uint64_t unk00;
        uint64_t unk08;
    };

    struct CommandBufferPassesMapAccess
    {
        // src: reasoned name
        static uint32_t GetHash(const BSTArray<CommandBufferPassesDataEntry, BSTArrayHeapAllocator>& entries, unsigned int index)
        {
            uint64_t key = entries[index].unk08;
            return static_cast<uint32_t>(key) + static_cast<uint32_t>(key >> 32);
        }
    };
};

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType Container;
    typedef typename Traits::AccessType Access;

    enum
    {
        kEmpty = 0xFFFFFFFF,
        kEndOfChain = 0xFFFF
    };

private:
    bool BaseInsert(unsigned int index, const Container& container);

    uint64_t unk00;
    uint32_t* table;
    uint32_t size;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// src: PC_PDB_2019 0x142882c60
template <class Traits>
bool BSTSmallIndexScatterTable<Traits>::BaseInsert(unsigned int auiIndex, const Container& arContainer)
{
    uint32_t hash = Access::GetHash(arContainer, auiIndex) & mask;
    uint32_t& home = table[hash];
    if (home == kEmpty)
    {
        home = (auiIndex << 16) | kEndOfChain;
        --freeCount;
        return true;
    }

    if (freeCount != 0)
    {
        do
        {
            freeCursor = (freeCursor - 1) & mask;
        } while (table[freeCursor] != kEmpty);

        uint32_t slot = freeCursor;

        uint32_t occupant = home;
        uint32_t occupantHash = Access::GetHash(arContainer, occupant >> 16) & mask;
        if (occupantHash == hash)
        {
            table[slot] = (auiIndex << 16) | (occupant & 0xFFFF);
            table[hash] = (table[hash] & 0xFFFF0000) | slot;
        }
        else
        {
            uint32_t prev = occupantHash;
            for (uint32_t next = static_cast<uint16_t>(table[prev]); next != hash; next = static_cast<uint16_t>(table[prev]))
                prev = next;
            table[slot] = occupant;
            table[prev] = (table[prev] & 0xFFFF0000) | slot;
            table[hash] = (auiIndex << 16) | kEndOfChain;
        }
        --freeCount;
        return true;
    }
    return false;
}
typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, BSBatchRenderer::CommandBufferPassesMapAccess> > CommandBufferScatterTable;

template bool CommandBufferScatterTable::BaseInsert(unsigned int, const BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>&);
}   // namespace ns_BSTSmallIndexScatterTable_BaseInsert_CommandBufferPassesDataEntry

// @f4 0x142882db0  bscore/BSTSmallIndexScatterTable.h:115
namespace ns_BSTSmallIndexScatterTable_BaseInsert_PassGroup {
// Inserts an index into a small scatter table: each slot holds (index << 16) | next, 0xFFFFFFFF marks a free slot.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};


class BSBatchRenderer
{
public:
    class PassGroup
    {
    public:
        uint64_t unk00;
        uint32_t unk08;
        uint32_t unk0C;
    };

    struct RenderPassMapAccess
    {
        // src: reasoned name
        static uint32_t GetHash(const BSTArray<PassGroup, BSTArrayHeapAllocator>& groups, unsigned int index) { return groups[index].unk08; }
    };
};

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType Container;
    typedef typename Traits::AccessType Access;

    enum
    {
        kEmpty = 0xFFFFFFFF,
        kEndOfChain = 0xFFFF
    };

private:
    bool BaseInsert(unsigned int index, const Container& container);

    uint64_t unk00;
    uint32_t* table;
    uint32_t size;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// src: PC_PDB_2019 0x142882db0
template <class Traits>
bool BSTSmallIndexScatterTable<Traits>::BaseInsert(unsigned int auiIndex, const Container& arContainer)
{
    uint32_t hash = Access::GetHash(arContainer, auiIndex) & mask;
    uint32_t& home = table[hash];
    if (home == kEmpty)
    {
        home = (auiIndex << 16) | kEndOfChain;
        --freeCount;
        return true;
    }

    if (freeCount != 0)
    {
        do
        {
            freeCursor = (freeCursor - 1) & mask;
        } while (table[freeCursor] != kEmpty);

        uint32_t slot = freeCursor;

        uint32_t occupant = home;
        uint32_t occupantHash = Access::GetHash(arContainer, occupant >> 16) & mask;
        if (occupantHash == hash)
        {
            table[slot] = (auiIndex << 16) | (occupant & 0xFFFF);
            table[hash] = (table[hash] & 0xFFFF0000) | slot;
        }
        else
        {
            uint32_t prev = occupantHash;
            for (uint32_t next = static_cast<uint16_t>(table[prev]); next != hash; next = static_cast<uint16_t>(table[prev]))
                prev = next;
            table[slot] = occupant;
            table[prev] = (table[prev] & 0xFFFF0000) | slot;
            table[hash] = (auiIndex << 16) | kEndOfChain;
        }
        --freeCount;
        return true;
    }
    return false;
}
typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess> > PassGroupScatterTable;

template bool PassGroupScatterTable::BaseInsert(unsigned int, const BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>&);
}   // namespace ns_BSTSmallIndexScatterTable_BaseInsert_PassGroup

// @f4 0x142882f20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSBatchRenderer {
struct BSBatchRenderer_CommandBufferPassesDataEntry;  // BSBatchRenderer::CommandBufferPassesDataEntry

// BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>
struct BSBatchRenderer_CommandBufferPassesDataEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSBatchRenderer_CommandBufferPassesDataEntryArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSBatchRenderer

// @f4 0x142882f50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSBatchRenderer_PassGroup_BSTArrayHeapAllocator_Clear {
struct BSBatchRenderer_PassGroup;  // BSBatchRenderer::PassGroup

// BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>
struct BSBatchRenderer_PassGroupArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSBatchRenderer_PassGroupArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSBatchRenderer_PassGroup_BSTArrayHeapAllocator_Clear

// @f4 0x142882f80  bscore/BSTSmallIndexScatterTable.h:226
namespace ns_BSTSmallIndexScatterTable_Clear_BSBatchRenderer {
extern unsigned char BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

void BSTSmallIndexScatterTableUtil_DeleteTable(unsigned char* pointer);
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(unsigned char* pointer, int32_t count);

struct Object
{
    uint8_t unknown000[0x8];
    unsigned char* unknown008;
    int32_t unknown010;
    int32_t unknown014;
    int32_t unknown018;
    int32_t unknown01c;
};

void BSTSmallIndexScatterTable_Clear_BSBatchRenderer(Object* object, bool abFreeMemory)
{
    unsigned char* pointer = object->unknown008;
    if (pointer == BSTSmallIndexScatterTableUtil_uiInvalidTableA)
        return;

    if (abFreeMemory)
    {
        BSTSmallIndexScatterTableUtil_DeleteTable(pointer);
        object->unknown008 = BSTSmallIndexScatterTableUtil_uiInvalidTableA;
        object->unknown014 = 1;
        object->unknown010 = 2;
        object->unknown018 = 0;
        object->unknown01c = 1;
        return;
    }

    BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(pointer, object->unknown010);
    int32_t value = object->unknown010;
    object->unknown018 = value;
    object->unknown01c = value - 1;
}
}   // namespace ns_BSTSmallIndexScatterTable_Clear_BSBatchRenderer

// @f4 0x142882ff0  bsshader/BSBatchRenderer.h:204
namespace ns_BSBatchRenderer_PassGroup_Clear {
extern "C" void BSRenderPass_dtor(void* self);
extern "C" void BSRenderPass_operator_delete(void* self, uint32_t a);

struct Node {
    uint8_t unk00[0x40];
    Node* next;
};

extern "C" void BSBatchRenderer_PassGroup_Clear(Node** self, uint32_t abReportNotEmpty, bool abFreePasses)
{
    if (abFreePasses) {
        Node* node = *self;
        if (node != nullptr) {
            do {
                Node* next = node->next;
                BSRenderPass_dtor(node);
                BSRenderPass_operator_delete(node, 0x58);
                node = next;
            } while (node != nullptr);
            *self = node;
            return;
        }
        *self = nullptr;
        return;
    }
    *self = nullptr;
}
}   // namespace ns_BSBatchRenderer_PassGroup_Clear

// @f4 0x142883210  bscore/BSTSmallIndexScatterTable.h:250
namespace ns_BSTSmallIndexScatterTable_Insert_CommandBufferPassesDataEntry {
class IndexedHashEntries;

struct IndexHashTable {
    void* unknown00;
    int32_t* buckets;
    uint32_t size;
    uint32_t mask;
    uint32_t capacity;
};

extern int32_t BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

int32_t* BSTSmallIndexScatterTableUtil_NewTable(uint32_t capacity);
bool BSTSmallIndexScatterTable_BaseInsert_CommandBufferPassesDataEntry(IndexHashTable* table, uint32_t index, const IndexedHashEntries* entries);
void BSTSmallIndexScatterTable_Resize_CommandBufferPassesDataEntry(IndexHashTable* table, const IndexedHashEntries* entries);

// src: reasoned name from initializing empty buckets and retrying insertion after a grow.
bool InsertHashIndexWithGrowth(IndexHashTable* table, uint32_t auiIndex, const IndexedHashEntries* arContainer)
{
    if (table->buckets == BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        int32_t* buckets = BSTSmallIndexScatterTableUtil_NewTable(2);
        table->capacity = 2;
        table->buckets = buckets;
    } else {
        const bool inserted = BSTSmallIndexScatterTable_BaseInsert_CommandBufferPassesDataEntry(table, auiIndex, arContainer);
        if (inserted) {
            return inserted;
        }
        BSTSmallIndexScatterTable_Resize_CommandBufferPassesDataEntry(table, arContainer);
    }

    return BSTSmallIndexScatterTable_BaseInsert_CommandBufferPassesDataEntry(table, auiIndex, arContainer);
}
}   // namespace ns_BSTSmallIndexScatterTable_Insert_CommandBufferPassesDataEntry

// @f4 0x142883280  bscore/BSTSmallIndexScatterTable.h:250
namespace ns_BSTSmallIndexScatterTable_Insert_PassGroup {
class IndexedHashEntries;

struct IndexHashTable {
    void* unknown00;
    int32_t* buckets;
    uint32_t size;
    uint32_t mask;
    uint32_t capacity;
};

extern int32_t BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

int32_t* BSTSmallIndexScatterTableUtil_NewTable(uint32_t capacity);
bool BSTSmallIndexScatterTable_BaseInsert_PassGroup(IndexHashTable* table, uint32_t index, const IndexedHashEntries* entries);
void BSTSmallIndexScatterTable_Resize_PassGroup(IndexHashTable* table, const IndexedHashEntries* entries);

// src: reasoned name from initializing empty buckets and retrying insertion after a grow.
bool InsertHashIndexWithGrowth(IndexHashTable* table, uint32_t auiIndex, const IndexedHashEntries* arContainer)
{
    if (table->buckets == BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        int32_t* buckets = BSTSmallIndexScatterTableUtil_NewTable(2);
        table->capacity = 2;
        table->buckets = buckets;
    } else {
        const bool inserted = BSTSmallIndexScatterTable_BaseInsert_PassGroup(table, auiIndex, arContainer);
        if (inserted) {
            return inserted;
        }
        BSTSmallIndexScatterTable_Resize_PassGroup(table, arContainer);
    }

    return BSTSmallIndexScatterTable_BaseInsert_PassGroup(table, auiIndex, arContainer);
}
}   // namespace ns_BSTSmallIndexScatterTable_Insert_PassGroup

// @f4 0x1428833d0  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_unsigned_int_RemoveAll {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state);

struct Node;
typedef void (*NodeCallback)(Node* node, void* arg);

struct Node
{
    uint32_t count;             // 0x00
    uint32_t pad04;
    Node* head;       // 0x08

    void BSSimpleList_unsigned_int_RemoveAll(NodeCallback callback, void* arg);
};

void Node::BSSimpleList_unsigned_int_RemoveAll(NodeCallback apDeallocateFn, void* apArg)
{
    while (head)
    {
        Node* next = head->head;
        head->head = 0;
        if (apDeallocateFn)
            apDeallocateFn(head, apArg);
        else if (head)
        {
            Node* node = head;
            node->BSSimpleList_unsigned_int_RemoveAll(0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(node, false);
        }
        head = next;
    }
    count = 0;
}
}   // namespace ns_BSSimpleList_unsigned_int_RemoveAll

// @f4 0x1428834d0  bscore/BSTSmallIndexScatterTable.h:164
namespace ns_BSTSmallIndexScatterTable_Resize_CommandBufferPassesDataEntry {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t i) const
    {
        return static_cast<const T*>(this->data)[i];
    }
};

class BSBatchRenderer
{
public:
    struct CommandBufferPassesDataEntry
    {
        uint64_t pData;
        uint64_t uiKey;
    };

    struct CommandBufferPassesMapAccess
    {
        static uint32_t Hash(uint64_t auiKey)
        {
            return static_cast<uint32_t>(auiKey >> 32) + static_cast<uint32_t>(auiKey);
        }
    };
};


template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
    : public BSTSmallIndexScatterTableUtil
    , public Traits::AccessType
{
public:
    typedef typename Traits::ContainerType ContainerType;

private:
    void Resize(const ContainerType& arContainer);

    unsigned int* pTableA;
    unsigned int uiSize;
    unsigned int uiMask;
    unsigned int uiAvail;
    unsigned int uiLastFree;
};

// src: PC_PDB_2019 0x1428834d0
template <>
void BSTSmallIndexScatterTable<
    BSTSmallIndexScatterTableTraits<
        BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>,
        BSBatchRenderer::CommandBufferPassesMapAccess> >::Resize(
    const BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>& arContainer)
{
    unsigned int uiOldSize = uiSize;
    unsigned int* pOldTable = pTableA;
    unsigned int uiNewSize = 2;
    if (uiOldSize * 2 > uiNewSize)
        uiNewSize = uiOldSize * 2;

    pTableA = NewTable(uiNewSize);
    uiAvail = uiNewSize;
    uiSize = uiNewSize;
    uiMask = uiNewSize - 1;
    uiLastFree = uiNewSize - 1;

    for (unsigned int i = 0; i < uiOldSize; ++i) {
        unsigned int uiEntryIdx = pOldTable[i] >> 16;
        if (uiEntryIdx != 0xFFFFu) {
            unsigned int mask = uiMask;
            unsigned int bucket = Hash(arContainer[uiEntryIdx].uiKey) & mask;
            unsigned int* table = pTableA;
            if (table[bucket] == 0xFFFFFFFFu) {
                table[bucket] = (uiEntryIdx << 16) | 0xFFFFu;
                --uiAvail;
            } else if (uiAvail != 0) {
                do {
                    uiLastFree = (uiLastFree - 1) & mask;
                } while (table[uiLastFree] != 0xFFFFFFFFu);
                unsigned int freeIdx = uiLastFree;

                unsigned int existing = table[bucket];
                unsigned int existingBucket = Hash(arContainer[existing >> 16].uiKey) & mask;
                if (existingBucket == bucket) {
                    table[freeIdx] = (uiEntryIdx << 16) | (existing & 0xFFFFu);
                    pTableA[bucket] = (pTableA[bucket] & 0xFFFF0000u) | freeIdx;
                } else {
                    unsigned int prev = existingBucket;
                    unsigned int cur = table[prev] & 0xFFFFu;
                    while (cur != bucket) {
                        prev = cur;
                        cur = table[cur] & 0xFFFFu;
                    }
                    table[freeIdx] = existing;
                    pTableA[prev] = (pTableA[prev] & 0xFFFF0000u) | freeIdx;
                    pTableA[bucket] = (uiEntryIdx << 16) | 0xFFFFu;
                }
                --uiAvail;
            }
        }
    }

    DeleteTable(pOldTable);
}
}   // namespace ns_BSTSmallIndexScatterTable_Resize_CommandBufferPassesDataEntry

// @f4 0x142883680  bscore/BSTSmallIndexScatterTable.h:164
namespace ns_BSTSmallIndexScatterTable_Resize_PassGroup {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t i) const
    {
        return static_cast<const T*>(this->data)[i];
    }
};

class BSBatchRenderer
{
public:
    class PassGroup
    {
    public:
        uint64_t pData;
        uint32_t uiKey;
        uint32_t uiFlags;
    };

    struct RenderPassMapAccess
    {
        static uint32_t Hash(uint32_t auiKey)
        {
            return auiKey;
        }
    };
};


template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
    : public BSTSmallIndexScatterTableUtil
    , public Traits::AccessType
{
public:
    typedef typename Traits::ContainerType ContainerType;

private:
    void Resize(const ContainerType& arContainer);

    unsigned int* pTableA;
    unsigned int uiSize;
    unsigned int uiMask;
    unsigned int uiAvail;
    unsigned int uiLastFree;
};

// src: PC_PDB_2019 0x142883680
template <>
void BSTSmallIndexScatterTable<
    BSTSmallIndexScatterTableTraits<
        BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>,
        BSBatchRenderer::RenderPassMapAccess> >::Resize(
    const BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>& arContainer)
{
    unsigned int uiOldSize = uiSize;
    unsigned int* pOldTable = pTableA;
    unsigned int uiNewSize = 2;
    if (uiOldSize * 2 > uiNewSize)
        uiNewSize = uiOldSize * 2;

    pTableA = NewTable(uiNewSize);
    uiAvail = uiNewSize;
    uiSize = uiNewSize;
    uiMask = uiNewSize - 1;
    uiLastFree = uiNewSize - 1;

    for (unsigned int i = 0; i < uiOldSize; ++i) {
        unsigned int uiEntryIdx = pOldTable[i] >> 16;
        if (uiEntryIdx != 0xFFFFu) {
            unsigned int mask = uiMask;
            unsigned int bucket = Hash(arContainer[uiEntryIdx].uiKey) & mask;
            unsigned int* table = pTableA;
            if (table[bucket] == 0xFFFFFFFFu) {
                table[bucket] = (uiEntryIdx << 16) | 0xFFFFu;
                --uiAvail;
            } else if (uiAvail != 0) {
                do {
                    uiLastFree = (uiLastFree - 1) & mask;
                } while (table[uiLastFree] != 0xFFFFFFFFu);
                unsigned int freeIdx = uiLastFree;

                unsigned int existing = table[bucket];
                unsigned int existingBucket = Hash(arContainer[existing >> 16].uiKey) & mask;
                if (existingBucket == bucket) {
                    table[freeIdx] = (uiEntryIdx << 16) | (existing & 0xFFFFu);
                    pTableA[bucket] = (pTableA[bucket] & 0xFFFF0000u) | freeIdx;
                } else {
                    unsigned int prev = existingBucket;
                    unsigned int cur = table[prev] & 0xFFFFu;
                    while (cur != bucket) {
                        prev = cur;
                        cur = table[cur] & 0xFFFFu;
                    }
                    table[freeIdx] = existing;
                    pTableA[prev] = (pTableA[prev] & 0xFFFF0000u) | freeIdx;
                    pTableA[bucket] = (uiEntryIdx << 16) | 0xFFFFu;
                }
                --uiAvail;
            }
        }
    }

    DeleteTable(pOldTable);
}
}   // namespace ns_BSTSmallIndexScatterTable_Resize_PassGroup

// @f4 0x142883890  bsshader/BSBatchRenderer.cpp:614
namespace ns_BSBatchRenderer_ShaderSetup {
class BSShader;
struct BSRenderPass;

class BSShader
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void SetupTechnique();
	virtual void RestoreTechnique();
	virtual void SetupMaterial();
	virtual void RestoreMaterial();
	virtual void SetupMaterialSecondary();
	virtual unsigned __int64 SetupGeometry(BSRenderPass*);
};

struct BSRenderPass
{
	char pad00[0x10];
	unsigned __int64 pShaderProperty;
};

unsigned __int64 BSRenderPass_GetAlphaProperty(BSRenderPass*);
void BSShader_SetupGeometryAlphaBlending(BSShader*, unsigned __int64, unsigned __int64);

void BSBatchRenderer_ShaderSetup(BSRenderPass* apRenderPass, BSShader* apShader)
{
	unsigned __int64 r0 = apShader->SetupGeometry(apRenderPass);
	unsigned __int64 v0 = r0;
	unsigned __int64 alphaProperty = BSRenderPass_GetAlphaProperty(apRenderPass);
	BSShader_SetupGeometryAlphaBlending(apShader, alphaProperty, apRenderPass->pShaderProperty);
}
}   // namespace ns_BSBatchRenderer_ShaderSetup

// @f4 0x1428838d0  bsshader/BSBatchRenderer.cpp:597
namespace ns_BSBatchRenderer_ShaderSetup_bool {
struct VisitState;
struct VisitInfo;
struct BSRenderPass;

// Node visited by the owner; only the virtual this function calls is named.
class BSShader
{
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void SetupTechnique();
    virtual void RestoreTechnique();
    virtual void SetupMaterial();
    virtual void RestoreMaterial();
    virtual void SetupMaterialSecondary();
    virtual void Accept(BSRenderPass* owner);  // slot 7
};

struct BSRenderPass
{
    void* pCommandBuffer;
    uint64_t pShader;
    VisitState* pShaderProperty;  // 0x10
};

extern BSShader* BSSkyShader_pInstance;

VisitInfo* BSRenderPass_GetAlphaProperty(BSRenderPass* owner);
void BSShader_SetupGeometryAlphaBlending(BSShader* node, VisitInfo* info, VisitState* state);

// Records the visit (unless node is the shared placeholder or recording is off), then lets node accept the owner.
void BSBatchRenderer_ShaderSetup_bool(BSRenderPass* apRenderPass, BSShader* apShader, bool abAlphaPass)
{
    if (apShader != BSSkyShader_pInstance && abAlphaPass)
        BSShader_SetupGeometryAlphaBlending(apShader, BSRenderPass_GetAlphaProperty(apRenderPass), apRenderPass->pShaderProperty);
    apShader->Accept(apRenderPass);
}
}   // namespace ns_BSBatchRenderer_ShaderSetup_bool
