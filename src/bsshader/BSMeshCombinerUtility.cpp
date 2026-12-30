// Functions of bsshader/BSMeshCombinerUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdlib.h>
#include <windows.h>
#include "types/ScrapHeap.h"
#include "types/MemoryManager.h"
#include "shared/BSEventFlag.h"
#include "types/BSComputeShader.h"
#include "types/BSMeshCombinerUtility.h"

// @f4 0x14285a090  bsshader/BSMeshCombinerUtility.cpp:17

void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* allocator, size_t size, size_t alignment);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Allocates sixteen-byte aligned memory: small sizes come from the pool's allocator, large ones directly from the pool.
void*BSMeshCombinerUtility::TryScrapAlloc(uint32_t size)
{
    if (size < 0x100000) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), size, 16);
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 16, true);
}


// @f4 0x14285a120  bsshader/BSMeshCombinerUtility.cpp:29
namespace ns_BSMeshCombinerUtility_TryScrapFree {


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
bool ScrapHeap_IsHeapOf(ScrapHeap* heap, void* block);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

inline MemoryManager* GetManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return &MemoryManager_Instance_cbuffer;
}

void BSMeshCombinerUtility_TryScrapFree(void* apMem)
{
	if (ScrapHeap_IsHeapOf(GetManager()->GetThreadScrapHeap(), apMem))
		ScrapHeap_Deallocate(GetManager()->GetThreadScrapHeap(), apMem);
	else
		GetManager()->Deallocate(apMem, true);
}
}   // namespace ns_BSMeshCombinerUtility_TryScrapFree

// @f4 0x14285a1e0  bsshader/BSMeshCombinerUtility.cpp:63
namespace ns_BSMeshCombinerUtility_CopyVertexBuffer {
struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;
struct ID3D11Query;

namespace BSGraphics
{
	class Buffer;

	class VertexBuffer;

	class StructuredBuffer
	{
	public:
		ID3D11Buffer*              pBuffer;
		ID3D11ShaderResourceView*  pShaderResource;
		ID3D11UnorderedAccessView* pUnorderedAccess;
		ID3D11Buffer*              pReadBackBuffer;
		ID3D11Query*               pQuery;
		BSEventFlag*               pRequestEventToWait;
		unsigned int               PendingRequests;
		unsigned int               uiElements;
		unsigned int               uiRefCount;
	};

	// Per-thread render context (class name from the symbol map, Context::Context at 0x141d09960).
	// Only the first field is used here.
	struct Context
	{
		void* pUnknown00;   // meaning unknown; when set the thread does not take the renderer lock
	};

	class Renderer
	{
	public:
		void CSSetStructuredBufferUAV(unsigned int auiSlot, StructuredBuffer* apBuffer);
		void SetComputeConstants(unsigned char* apData, unsigned int auiSize);
		void ClearComputeShader();
		void ClearBufferUAVSRV(VertexBuffer* apBuffer);
	};
}


class BSMeshCombinerUtility
{
public:
	struct VBCopyConstantBuffer
	{
		unsigned int DstDescOffset;
		unsigned int SrcDescSize;
		unsigned int DstDescSize;
		unsigned int ShapeId;
		unsigned int VertexOffset;
		unsigned int VertCount;
		unsigned int pad[2];   // pdb: real padding to 32 bytes for the constant buffer
	};

	static void CopyVertexBuffer(BSGraphics::VertexBuffer* apSrc, BSGraphics::VertexBuffer* apDst, VBCopyConstantBuffer& arConstantBuffer, BSGraphics::StructuredBuffer* apShapeIds);
};

void BSGraphics_Renderer_Lock(BSGraphics::Renderer* apRenderer);   // pdb: BSGraphics::Renderer::Unlock (enters the renderer lock)
void BSGraphics_Renderer_Unlock(BSGraphics::Renderer* apRenderer);   // pdb: BSGraphics::Renderer::Unlock
void BSGraphics_Renderer_CSSetBufferUAV_VertexBuffer(BSGraphics::Renderer* apRenderer, unsigned int auiSlot, BSGraphics::VertexBuffer* apBuffer);   // pdb: BSGraphics::Renderer::CSSetBufferSR
void BSGraphics_Renderer_CSSetBufferSR_VertexBuffer(BSGraphics::Renderer* apRenderer, unsigned int auiSlot, BSGraphics::VertexBuffer* apBuffer);   // pdb: BSGraphics::Renderer::CSSetBufferSR
void BSGraphics_Renderer_CreateBufferSR_VertexBuffer(BSGraphics::Renderer* apRenderer, BSGraphics::VertexBuffer* apBuffer);   // pdb: BSGraphics::Renderer::CreateBufferUAV

extern BSGraphics::Renderer BSGraphics_gRenderer;                    // the renderer
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext; // this thread's render context
extern BSComputeShader* BSMeshCombinerComputeShader_pVertexBufferCopyCS;                        // the vertex copy compute shader (guess)
extern unsigned int BSMeshCombinerComputeShader_Threads2ExponentS;                            // log2 of the thread group size

// src: PC_PDB_2019 0x14285a1e0
void BSMeshCombinerUtility::CopyVertexBuffer(BSGraphics::VertexBuffer* apSrc, BSGraphics::VertexBuffer* apDst, VBCopyConstantBuffer& arConstantBuffer, BSGraphics::StructuredBuffer* apShapeIds)
{
	bool bHasContext = false;
	if (BSGraphics_pCurContext->pUnknown00)
		bHasContext = true;
	unsigned int uiTechnique = apShapeIds ? 0 : 1;
	unsigned int uiGroupSize = 1 << BSMeshCombinerComputeShader_Threads2ExponentS;
	unsigned int uiGroups = ((arConstantBuffer.VertCount - 1 + uiGroupSize) & ~(uiGroupSize - 1)) >> BSMeshCombinerComputeShader_Threads2ExponentS;

	// take the renderer lock only when the thread has no context of its own (the game tests the field again)
	if (!bHasContext && !BSGraphics_pCurContext->pUnknown00)
		BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);

	BSGraphics_Renderer_CreateBufferSR_VertexBuffer(&BSGraphics_gRenderer, apSrc);
	BSGraphics_Renderer_CSSetBufferSR_VertexBuffer(&BSGraphics_gRenderer, 0, apSrc);
	BSGraphics_Renderer_CSSetBufferUAV_VertexBuffer(&BSGraphics_gRenderer, 0, apDst);
	if (apShapeIds)
		BSGraphics_gRenderer.CSSetStructuredBufferUAV(1, apShapeIds);
	BSGraphics_gRenderer.SetComputeConstants((unsigned char*)&arConstantBuffer, sizeof(VBCopyConstantBuffer));
	BSMeshCombinerComputeShader_pVertexBufferCopyCS->Run(uiTechnique, uiGroups, 1, 1);

	BSGraphics_Renderer_CSSetBufferSR_VertexBuffer(&BSGraphics_gRenderer, 0, 0);
	BSGraphics_Renderer_CSSetBufferUAV_VertexBuffer(&BSGraphics_gRenderer, 0, 0);
	if (apShapeIds)
		BSGraphics_gRenderer.CSSetStructuredBufferUAV(1, 0);
	BSGraphics_gRenderer.ClearComputeShader();

	if (!bHasContext && !BSGraphics_pCurContext->pUnknown00)
		BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);

	BSGraphics_gRenderer.ClearBufferUAVSRV(apSrc);
}
}   // namespace ns_BSMeshCombinerUtility_CopyVertexBuffer

// @f4 0x14285a390  bsshader/BSMeshCombinerUtility.cpp:114
namespace ns_BSMeshCombinerUtility_CopyIndexBuffer {
namespace BSGraphics {
    class Buffer {
    public:
        char pad00[0x50];
    };

    class IndexBuffer : public Buffer {
    };

    // The per-thread render context (layout as used here).
    struct RenderContext {
        void* pLockedContext;  // 00: set while the renderer is locked
    };

    class Renderer {
    public:
        void BSGraphics_Renderer_Lock();  // lock
        void BSGraphics_Renderer_Unlock();  // unlock
        void CSSetBufferUAV(unsigned int uiSlot, Buffer* pBuffer);  // bind a compute buffer
        void CSSetBufferSR(unsigned int uiSlot, Buffer* pBuffer);  // bind a compute buffer
        void SetComputeConstants(unsigned char* pData, unsigned int uiSize);
    };
}

extern __declspec(thread) BSGraphics::RenderContext* BSGraphics_pCurContext;  // this thread's render context
extern BSGraphics::Renderer BSGraphics_gRenderer;                           // the renderer
extern unsigned int BSMeshCombinerComputeShader_Threads2ExponentS;                                   // log2 of the copy shader's group size

// The compute shader that copies index ranges.
class BSComputeShader {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void Run(unsigned int uiTechnique, unsigned int uiGroupsX, unsigned int uiGroupsY,
                          unsigned int uiGroupsZ);  // 10
};

extern BSComputeShader* BSMeshCombinerComputeShader_pIndexBufferOffsetCS;

class BSMeshCombinerUtility {
public:
    struct IBOffsetConstantBuffer {
        unsigned int NumThreads;    // 00
        unsigned int SrcStartByte;  // 04
        unsigned int DstStartByte;  // 08
        unsigned int Offsets;       // 0C
        unsigned int IndexCount;    // 10
        unsigned int pad[3];        // 14
    };

    static void CopyIndexBuffer(BSGraphics::IndexBuffer* apSrc, BSGraphics::IndexBuffer* apDst,
                                IBOffsetConstantBuffer& arConstantBuffer);
};

// src: PC_PDB_2019 0x14285a390
void BSMeshCombinerUtility::CopyIndexBuffer(BSGraphics::IndexBuffer* apSrc, BSGraphics::IndexBuffer* apDst,
                                            IBOffsetConstantBuffer& arConstantBuffer)
{
    bool bAlreadyLocked = false;
    if (BSGraphics_pCurContext->pLockedContext)
        bAlreadyLocked = true;

    unsigned int uiGroupMask = (1 << BSMeshCombinerComputeShader_Threads2ExponentS) - 1;
    unsigned int uiGroups = ((arConstantBuffer.NumThreads + uiGroupMask) & ~uiGroupMask) >> BSMeshCombinerComputeShader_Threads2ExponentS;
    unsigned int uiTechnique = ((arConstantBuffer.DstStartByte & 3) ? 1 : 0) |
                               ((arConstantBuffer.SrcStartByte & 3) ? 2 : 0) |
                               ((arConstantBuffer.IndexCount & 1) << 2);

    if (!bAlreadyLocked && !BSGraphics_pCurContext->pLockedContext)
        BSGraphics_gRenderer.BSGraphics_Renderer_Lock();
    BSGraphics_gRenderer.CSSetBufferUAV(0, apDst);
    BSGraphics_gRenderer.CSSetBufferSR(0, apSrc);
    BSGraphics_gRenderer.SetComputeConstants(reinterpret_cast<unsigned char*>(&arConstantBuffer),
                                      sizeof(IBOffsetConstantBuffer));
    BSMeshCombinerComputeShader_pIndexBufferOffsetCS->Run(uiTechnique, uiGroups, 1, 1);
    if (!bAlreadyLocked && !BSGraphics_pCurContext->pLockedContext)
        BSGraphics_gRenderer.BSGraphics_Renderer_Unlock();
}
}   // namespace ns_BSMeshCombinerUtility_CopyIndexBuffer

// @f4 0x14285a4d0  bsshader/BSMeshCombinerUtility.cpp:144
namespace ns_BSMeshCombinerUtility_ProcessBuffers {
namespace BSGraphics {
class Context;
class StructuredBuffer;
class VertexBuffer;

class Renderer {
public:
    StructuredBuffer* CreateStructuredBuffer(unsigned int, unsigned int, bool, bool, const void*, bool, bool);
    void BSGraphics_Renderer_Lock(); // Enter the renderer critical section.
    void BSGraphics_Renderer_Unlock(); // Leave the renderer critical section.
    void CSSetStructuredBufferSR(unsigned int, StructuredBuffer*);
    void BSGraphics_Renderer_CSSetBufferUAV_VertexBuffer(unsigned int, VertexBuffer*); // Bind a vertex buffer as a compute UAV.
    void CSSetStructuredBufferUAV(unsigned int, StructuredBuffer*);
    void SetComputeConstants(unsigned char*, unsigned int);
    void ClearComputeShader();
    void DecRef(StructuredBuffer*);
};
}


struct RendererThreadContext {
    BSGraphics::Context* context;
};

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSComputeShader* BSMeshCombinerComputeShader_pMeshCombinerCS;
extern unsigned int BSMeshCombinerComputeShader_Threads2ExponentS;
extern __declspec(thread) RendererThreadContext* BSGraphics_pCurContext;

struct MeshCombinerVertexTransform;

struct MeshCombinerOrigin {
    float x;
    float y;
    float z;
};

class BSMeshCombinerUtility {
public:
    struct VertexBufferCSData {
        const MeshCombinerVertexTransform* transforms;
        BSGraphics::StructuredBuffer* vertexTransformIndices;
        BSGraphics::VertexBuffer* destination;
        const MeshCombinerOrigin* origin;
        uint64_t sourceDesc;
        uint64_t destinationDesc;
        unsigned int sourcePositionOffset;
        unsigned int vertexCount;
        unsigned int transformCount;
        bool writeColors;
        bool expandPositions;
    };

    static void ProcessBuffers(VertexBufferCSData& data);
};

namespace {
struct MeshCombinerConstants {
    unsigned int sourceNormalOffset;
    unsigned int destinationNormalOffset;
    unsigned int sourceTangentOffset;
    unsigned int destinationTangentOffset;
    unsigned int sourceColorOffset;
    unsigned int destinationColorOffset;
    unsigned int sourcePositionOffset;
    unsigned int destinationStride;
    MeshCombinerOrigin origin;
    unsigned int vertexCount;
};

const uint64_t kNormalAttributes = (1ULL << 47) | (1ULL << 57);
const uint64_t kTangentAttributes = (1ULL << 48) | (1ULL << 58);
const uint64_t kColorAttributes = (1ULL << 49) | (1ULL << 59);
const unsigned int kOffsetMask = 0x3c;

enum MeshCombinerTechnique {
    kExpandPositions = 1,
    kWriteNormals = 2,
    kWriteTangents = 4,
    kWriteColors = 8,
    kReadColors = 16
};
}

// src: PC_PDB_2019 0x14285a4d0
void BSMeshCombinerUtility::ProcessBuffers(VertexBufferCSData& arVBufferData)
{
    bool hasRenderContext = false;
    if (BSGraphics_pCurContext->context) {
        hasRenderContext = true;
    }

    const unsigned int groupShift = BSMeshCombinerComputeShader_Threads2ExponentS;
    const unsigned int groupSize = 1u << groupShift;
    const unsigned int paddedCount = (groupSize - 1) + arVBufferData.vertexCount;
    const unsigned int groupsX = (paddedCount & ~(groupSize - 1)) >> groupShift;

    unsigned int technique = arVBufferData.writeColors ? kWriteColors : 0;
    if (arVBufferData.expandPositions) {
        technique |= kExpandPositions;
    }

    MeshCombinerConstants cbDesc;
    const uint64_t destinationDesc = arVBufferData.destinationDesc;
    if (destinationDesc & kNormalAttributes) {
        cbDesc.sourceNormalOffset = ((arVBufferData.sourceDesc >> 14) & kOffsetMask) + arVBufferData.sourcePositionOffset;
        cbDesc.destinationNormalOffset = (destinationDesc >> 14) & kOffsetMask;
        technique |= kWriteNormals;
    }
    if (destinationDesc & kTangentAttributes) {
        cbDesc.sourceTangentOffset = ((arVBufferData.sourceDesc >> 18) & kOffsetMask) + arVBufferData.sourcePositionOffset;
        cbDesc.destinationTangentOffset = (destinationDesc >> 18) & kOffsetMask;
        technique |= kWriteTangents;
    }
    if (arVBufferData.writeColors) {
        technique |= kWriteColors;
        cbDesc.sourceColorOffset = ((arVBufferData.sourceDesc >> 22) & kOffsetMask) + arVBufferData.sourcePositionOffset;
        cbDesc.destinationColorOffset = (destinationDesc >> 22) & kOffsetMask;
        if (arVBufferData.sourceDesc & kColorAttributes) {
            technique |= kReadColors;
        }
    }

    cbDesc.sourcePositionOffset = arVBufferData.sourcePositionOffset;
    cbDesc.vertexCount = arVBufferData.vertexCount;
    cbDesc.destinationStride = static_cast<unsigned int>((destinationDesc & 0xf) << 2);
    cbDesc.origin.x = arVBufferData.origin->x;
    cbDesc.origin.y = arVBufferData.origin->y;
    cbDesc.origin.z = arVBufferData.origin->z;

    BSGraphics::StructuredBuffer* transforms = BSGraphics_gRenderer.CreateStructuredBuffer(
        80, arVBufferData.transformCount, false, false, arVBufferData.transforms, false, false);
    if (!hasRenderContext && !BSGraphics_pCurContext->context) {
        BSGraphics_gRenderer.BSGraphics_Renderer_Lock();
    }
    BSGraphics_gRenderer.CSSetStructuredBufferSR(0, transforms);
    BSGraphics_gRenderer.CSSetStructuredBufferSR(1, arVBufferData.vertexTransformIndices);
    BSGraphics_gRenderer.BSGraphics_Renderer_CSSetBufferUAV_VertexBuffer(0, arVBufferData.destination);
    BSGraphics_gRenderer.SetComputeConstants(reinterpret_cast<unsigned char*>(&cbDesc), sizeof(cbDesc));
    BSMeshCombinerComputeShader_pMeshCombinerCS->Run(technique, groupsX, 1, 1);
    BSGraphics_gRenderer.CSSetStructuredBufferSR(0, nullptr);
    BSGraphics_gRenderer.CSSetStructuredBufferSR(1, nullptr);
    BSGraphics_gRenderer.CSSetStructuredBufferUAV(0, nullptr);
    BSGraphics_gRenderer.ClearComputeShader();
    if (!hasRenderContext && !BSGraphics_pCurContext->context) {
        BSGraphics_gRenderer.BSGraphics_Renderer_Unlock();
    }
    BSGraphics_gRenderer.DecRef(transforms);
}
}   // namespace ns_BSMeshCombinerUtility_ProcessBuffers

// @f4 0x14285a780  bsshader/BSMeshCombinerUtility.cpp:53
extern uint8_t BSMeshCombinerUtility_ComputeShaderEnabledS;
extern uint8_t bDisableComputeShaderOnCombinations_uValue_str;

bool BSMeshCombinerUtility_QComputeShaderEnabledS()
{
    if (BSMeshCombinerUtility_ComputeShaderEnabledS != 0) {
        if (bDisableComputeShaderOnCombinations_uValue_str == 0) {
            return true;
        }
    }
    return false;
}

// @f4 0x14285a7a0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSMeshCombinerUtility_lambda_9dda3d21_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14285a7b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSMeshCombinerUtility_lambda_9dda3d21_operator_call {
struct Manager {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct LocalVisitor {
    uint32_t id;

    bool BSMeshCombinerUtility_lambda_9dda3d21_operator_call(void* const* object);
};

bool LocalVisitor::BSMeshCombinerUtility_lambda_9dda3d21_operator_call(void* const* aHandle)
{
    if (*aHandle != NULL)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->handles, *aHandle, id);
    }
    return false;
}
}   // namespace ns_BSMeshCombinerUtility_lambda_9dda3d21_operator_call

// @f4 0x14285a840  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BSMeshCombinerUtility_lambda_46394764_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x14285a860  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMeshCombinerUtility_lambda_46394764_helper_func_cdecl {
// A global object pointer passed as the first argument to the helper below.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

// Helper bound to its address in the shared symbol map.
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* a, void* b);

bool BSMeshCombinerUtility_lambda_46394764_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSMeshCombinerUtility_lambda_46394764_helper_func_cdecl

// @f4 0x142b4ca10  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSMeshCombinerUtility();

void init_BSResource_StreamerTraits_MaxKeyValue_BSMeshCombinerUtility()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSMeshCombinerUtility);
}

// @f4 0x142c09d40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSMeshCombinerUtility {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSMeshCombinerUtility()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSMeshCombinerUtility
