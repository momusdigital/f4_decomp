#include "MemoryManager.h"
#include <string.h>
#include "types/ScrapHeap.h"
#include "types/ID3D11Buffer.h"
#include "types/ID3D11ShaderResourceView.h"
#include "shared/BSEventFlag.h"


extern __declspec(thread) unsigned BSGraphics_uiStreamingDynamicFlags;
extern __declspec(thread) bool BSD3DResourceCreator_bCreateBypassHeap;

struct ID3D11UnorderedAccessView;

namespace BSGraphics {
class Buffer {
public:
  ID3D11Buffer *pBuffer;
  void *pData;
  Buffer *pNext;
  ID3D11ShaderResourceView *pShaderResource;
  ID3D11UnorderedAccessView *pUnorderedAccess;
  BSEventFlag *pRequestEventToWait;
  unsigned uiMaxDataSize, uiDataSize, uiRefCount;
  unsigned SRAcquire, UAVAcquire, PendingRequests, DataOffset;
  bool InvalidCpuData, HeapAllocated;
  volatile bool PendingCopy;

  void Initialize() {
    pBuffer = 0;
    pData = 0;
    pNext = 0;
    pShaderResource = 0;
    pUnorderedAccess = 0;
    pRequestEventToWait = 0;
    uiMaxDataSize = -1;
    uiDataSize = 0;
    uiRefCount = 0;
    SRAcquire = 0;
    UAVAcquire = 0;
    PendingRequests = 0;
    DataOffset = 0;
    InvalidCpuData = false;
    HeapAllocated = false;
    PendingCopy = false;
  }
};

class VertexBuffer : public Buffer {};
}

class BSD3DResourceCreator {
public:
  enum ResourceType { Vertex };
  struct BufferCreationRequest {
    BSGraphics::Buffer *pBufferToProcess;
    ResourceType TypeToCreate;
    unsigned DataSize;
    bool bBypassHeap;
  };
  BSGraphics::Buffer *AddBufferToCreate(const BufferCreationRequest &arRequest, const void *apSrcData);
};

namespace BSGraphics {
struct RendererData {
  class RendererShadowState *pShadowState;
  BSD3DResourceCreator *D3DResourceCreator;
};

class Renderer {
public:
  bool bSkipNextPresent;
  void (*ResetRenderTargets)();
  RendererData Data;
  VertexBuffer *CreateVertexBuffer(unsigned &auiDataSize, void *apData, unsigned auiStride, uint64_t);
};

VertexBuffer vb_BSGraphicsRenderer_BSGraphics_Renderer_CreateVertexBuffer;
extern unsigned S20_BSGraphicsRenderer;

// src: PC_PDB_2019 0x141d0d530
VertexBuffer *Renderer::CreateVertexBuffer(unsigned &auiDataSize, void *apData,
                                           unsigned auiStride, uint64_t) {
  if (BSGraphics_uiStreamingDynamicFlags && auiStride) {
    const unsigned count = auiDataSize / auiStride;
    const unsigned positionSize = count * 12;
    const unsigned attributeStride = auiStride - 8;
    const unsigned attributeSize = count * attributeStride;
    unsigned char *positions = static_cast<unsigned char *>(
        MemoryManager::Instance().GetThreadScrapHeap()->Allocate(positionSize, 8));
    unsigned char *attributes = static_cast<unsigned char *>(
        MemoryManager::Instance().GetThreadScrapHeap()->Allocate(attributeSize * 2, 8));
    if (apData) {
      unsigned char *position = positions;
      const unsigned char *vertex = static_cast<const unsigned char *>(apData);
      unsigned char *attribute = attributes;
      for (unsigned i = 0; i < count; ++i) {
        memcpy_s(position, 8, vertex, 8);
        position += 8;
        *position = 0;
        position += 4;
        vertex += 8;
        memcpy_s(attribute, attributeStride, vertex, attributeStride);
        vertex += attributeStride;
        attribute += attributeStride;
      }
    } else {
      memset(positions, 0, positionSize);
      memset(attributes, 0, attributeSize * 2);
    }
    BSD3DResourceCreator::BufferCreationRequest bufferCreationRequest;
    bufferCreationRequest.TypeToCreate = BSD3DResourceCreator::Vertex;
    bufferCreationRequest.DataSize = attributeSize;
    bufferCreationRequest.bBypassHeap = BSD3DResourceCreator_bCreateBypassHeap;
    VertexBuffer *result = static_cast<VertexBuffer *>(
        Data.D3DResourceCreator->AddBufferToCreate(bufferCreationRequest, attributes));
    auiDataSize = positionSize;
    if (apData)
      memcpy_s(apData, positionSize, positions, positionSize);
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(attributes);
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(positions);
    return result;
  }
  if (!auiDataSize) {
    VertexBuffer &empty = vb_BSGraphicsRenderer_BSGraphics_Renderer_CreateVertexBuffer;
    if (!(S20_BSGraphicsRenderer & 1)) {
      S20_BSGraphicsRenderer |= 1;
      empty.Initialize();
    }
    empty.uiRefCount = -1;
    return &empty;
  }
  BSD3DResourceCreator::BufferCreationRequest bufferCreationRequest;
  bufferCreationRequest.TypeToCreate = BSD3DResourceCreator::Vertex;
  bufferCreationRequest.DataSize = auiDataSize;
  bufferCreationRequest.bBypassHeap = BSD3DResourceCreator_bCreateBypassHeap;
  VertexBuffer *result = static_cast<VertexBuffer *>(
      Data.D3DResourceCreator->AddBufferToCreate(bufferCreationRequest, apData));
  auiDataSize = 0;
  return result;
}
} // namespace BSGraphics
