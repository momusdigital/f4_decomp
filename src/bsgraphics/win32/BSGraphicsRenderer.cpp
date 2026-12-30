// Functions of bsgraphics/win32/BSGraphicsRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <windows.h>
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <d3d11.h>
#include <xmmintrin.h>
#include <string.h>
#include <stdlib.h>
#include <atomic>
#include <emmintrin.h>
#include "Setting.h"
#include "MemoryManager.h"
#include <comdef.h>
#include "NiTransform.h"
#include "NiPoint3.h"
#include <Windows.h>
#include "BSSpinLock.h"
#include <dxgiformat.h>
#include "BSTArray.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/Bucket.h"
#include "shared/HandleOwner.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/Position.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/Shader.h"
#include "shared/TableEntry.h"
#include "shared/XMMATRIX.h"
#include "NiPoint3A.h"
#include "shared/NiBinaryStream.h"
#include "BSNonReentrantSpinLock.h"
#include "shared/BSEventFlag.h"
#include "shared/BSTAtomicValue.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/VirtualObject.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/Texture.h"
#include "shared/NiColorA.h"
#include "types/NiSearchPath.h"
#include "types/NiStream.h"
#include "types/ScrapHeap.h"
#include "types/NiAlphaProperty.h"
#include "types/NiCamera.h"
#include "enums/BSGraphics.h"
#include "enums/DirectX.h"

// @f4 0x141d097b0  bsgraphics/win32/BSGraphicsRenderer.cpp:4431
namespace ns_BSGraphics_WaitBufferUntilReady_bool {
extern "C" __declspec(dllimport) unsigned long WaitForSingleObjectEx(void* handle, unsigned long ms, int alertable);

extern "C" unsigned __int64 BSGraphics_pData;

void BSD3DResourceCreator_EscalatePriorityForResource(void* creator, void* buffer, int priority);


struct Buffer
{
    char pad0[0x28];
    BSEventFlag* pRequestEventToWait;
    char pad30[0x14];
    unsigned int PendingRequests;
};

struct RendererData
{
    char pad0[8];
    void* D3DResourceCreator;
};

// BSGraphics::WaitBufferUntilReady  // src: PDB 1.10.155
void BSGraphics_WaitBufferUntilReady_bool(Buffer* apBuffer, bool aShouldEscalateRequest)
{
    if (aShouldEscalateRequest && apBuffer->PendingRequests > 0)
        BSD3DResourceCreator_EscalatePriorityForResource(((RendererData*)BSGraphics_pData)->D3DResourceCreator, apBuffer, 0);

    if (apBuffer != nullptr && apBuffer->PendingRequests > 0)
        WaitForSingleObjectEx(apBuffer->pRequestEventToWait->hEvent, 0xFFFFFFFF, 0);
}
}   // namespace ns_BSGraphics_WaitBufferUntilReady_bool

// @f4 0x141d09810  bsgraphics/win32/BSGraphicsRenderer.cpp:4443
namespace ns_BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext {
struct ID3D11DeviceContext;

struct BSEventFlag
{
    HANDLE handle;
};

namespace BSGraphics
{
struct Buffer
{
    void* pBuffer;
    void* pData;
    Buffer* pNext;
    void* pShaderResource;
    void* pUnorderedAccess;
    BSEventFlag* pRequestEventToWait;
    uint32_t uiMaxDataSize;
    uint32_t uiDataSize;
    uint32_t uiRefCount;
    uint32_t SRAcquire;
    uint32_t UAVAcquire;
    uint32_t PendingRequests;
    uint32_t DataOffset;
    bool InvalidCpuData;
    bool HeapAllocated;
    volatile bool PendingCopy;
};
}

struct BSD3DResourceCreator
{
    uint8_t unk00[8];
};

struct GlobalService
{
    void* unk00;
    BSD3DResourceCreator* creator;
};

extern GlobalService* BSGraphics_pData;

void BSD3DResourceCreator_EscalatePriorityForResource(BSD3DResourceCreator* creator, const BSGraphics::Buffer* buffer, uint32_t id);
void BSD3DResourceCreator_Flush(BSD3DResourceCreator* creator, ID3D11DeviceContext* context);

namespace BSGraphics
{
// src: PC_PDB_2019 0x141d09810
void WaitBufferUntilReady(Buffer const* apBuffer, ID3D11DeviceContext* apContext)
{
    if (!apBuffer)
        return;

    if (apBuffer->PendingRequests > 0)
        BSD3DResourceCreator_EscalatePriorityForResource(BSGraphics_pData->creator, apBuffer, 0);

    while (apBuffer->PendingCopy)
        BSD3DResourceCreator_Flush(BSGraphics_pData->creator, apContext);

    if (apBuffer->PendingRequests > 0)
        WaitForSingleObjectEx(apBuffer->pRequestEventToWait->handle, 0xFFFFFFFF, FALSE);
}
}
}   // namespace ns_BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext

// @f4 0x141d098d0  bsgraphics/win32/BSGraphicsRenderer.cpp:4465
namespace ns_BSGraphics_WaitStructuredBufferUntilReady {
// The manager pointer and its per-object list operation.  src: reasoned name
extern "C" uint8_t* BSGraphics_pData;
extern "C" void BSD3DResourceCreator_EscalatePriorityForResource(void* pManager, void* pObject, uint32_t uiKind);

extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* hHandle, uint32_t uiMilliseconds, int bAlertable);


// The object tracked by the manager.  src: reasoned name
struct StructuredBuffer
{
    uint8_t m_auUnk000[0x28];
    BSEventFlag* m_pWaitTarget;  // 0x28
    uint32_t m_uiCount;         // 0x30
};

// Registers the object and waits for its handle.  src: reasoned name
void BSGraphics_WaitStructuredBufferUntilReady(StructuredBuffer* apBuffer, bool aShouldEscalateRequest)
{
    if (aShouldEscalateRequest && apBuffer->m_uiCount > 0)
        BSD3DResourceCreator_EscalatePriorityForResource(*(void**)(BSGraphics_pData + 8), apBuffer, 1);
    if (apBuffer != NULL && apBuffer->m_uiCount > 0)
        WaitForSingleObjectEx(apBuffer->m_pWaitTarget->hEvent, 0xFFFFFFFF, 0);
}
}   // namespace ns_BSGraphics_WaitStructuredBufferUntilReady

// @f4 0x141d09930  bsgraphics/win32/BSGraphicsRenderer.cpp:4476
void BSGraphics_WaitTextureUntilReady(uint64_t apTexture, uint64_t arg2)
{
    if (apTexture == 0) {
        return;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apTexture + 0x30);
    if (value1 <= 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(apTexture + 0x20);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    static_cast<uint32_t>(WaitForSingleObjectEx(reinterpret_cast<void*>(value3), static_cast<DWORD>((static_cast<uint32_t>(arg2) | 0xffffffffu)), static_cast<BOOL>(0)));
    return;
}

// @f4 0x141d099e0  bsgraphics/win32/BSGraphicsRenderer.cpp:8956
namespace ns_BSGraphics_Context_GetConstantBuffer_VertexShader {
// Thread-local vertex-shader constant data block at .tls + 0xB30.
extern __declspec(thread) float fscratchS_BSGraphicsRenderer;

struct ID3D11Buffer;

namespace BSGraphics
{
    enum ConstantGroupLevel : int
    {
        CONSTANT_GROUP_LEVEL_TECHNIQUE = 0,
        CONSTANT_GROUP_LEVEL_MATERIAL = 1,
        CONSTANT_GROUP_LEVEL_GEOMETRY = 2,
        CONSTANT_GROUP_LEVEL_COUNT = 3,
    };  // src: PDB 1.10.155

    struct __declspec(align(8)) ConstantGroup  // src: PDB 1.10.155
    {
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    struct VertexShader  // src: PDB 1.10.155
    {
        unsigned int uiID;
        void* pShader;
        unsigned int uiByteCodeSize;
        ConstantGroup ConstantBuffers[3];
    };

    struct __declspec(align(16)) Context  // src: PDB 1.10.155
    {
        void* pDeferredContext;
        ID3D11Buffer* ShaderConstantBuffer[541];
        ID3D11Buffer* VertexShaderConstantBufferTechnique[20];
        ID3D11Buffer* VertexShaderConstantBufferMaterial[10];
        ID3D11Buffer* VertexShaderConstantBufferGeometry[28];
        ID3D11Buffer* HullShaderConstantBufferTechnique[20];
        ID3D11Buffer* HullShaderConstantBufferMaterial[10];
        ID3D11Buffer* HullShaderConstantBufferGeometry[20];
        ID3D11Buffer* DomainShaderConstantBufferTechnique[20];
        ID3D11Buffer* DomainShaderConstantBufferMaterial[10];
        ID3D11Buffer* DomainShaderConstantBufferGeometry[20];
        ID3D11Buffer* PixelShaderConstantBufferTechnique[36];
        ID3D11Buffer* PixelShaderConstantBufferMaterial[20];
        ID3D11Buffer* PixelShaderConstantBufferGeometry[40];
        ID3D11Buffer* ComputeShaderConstantBufferTechnique[20];
        ID3D11Buffer* ComputeShaderConstantBufferMaterial[20];
        ID3D11Buffer* ComputeShaderConstantBufferGeometry[34];
        ID3D11Buffer* AlphaTestConstantBuffer;
        ID3D11Buffer* PerFrameConstantBuffer;
        ID3D11Buffer* ComputeConstantBuffer;
        ID3D11Buffer* InstanceTransformConstantBuffer;
        ConstantGroup MiscConstantGroup;
        unsigned char pad_1b68[0x2e48 - 0x1b68];
        ConstantGroup VertexConstantBuffersA[3];
    };
}

// BSGraphics::Context::GetConstantBuffer  // src: PDB 1.10.155
BSGraphics::ConstantGroup* BSGraphics_Context_GetConstantBuffer_VertexShader(BSGraphics::Context* apContext,
    BSGraphics::VertexShader* apShader, BSGraphics::ConstantGroupLevel aeLevel)
{
    float* pScratchData = &fscratchS_BSGraphicsRenderer;
    BSGraphics::ConstantGroup* pGroup = &apContext->VertexConstantBuffersA[aeLevel];
    unsigned int uiBuffer = (unsigned int)(uintptr_t)apShader->ConstantBuffers[aeLevel].pBuffer;

    if (uiBuffer != 0)
    {
        switch (aeLevel)
        {
        case BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE:
            pGroup->pBuffer = apContext->VertexShaderConstantBufferTechnique[uiBuffer];
            break;
        case BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL:
            pGroup->pBuffer = apContext->VertexShaderConstantBufferMaterial[uiBuffer];
            break;
        case BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY:
            pGroup->pBuffer = apContext->VertexShaderConstantBufferGeometry[uiBuffer];
            break;
        default:
            break;
        }
    }
    else
    {
        pGroup->pBuffer = nullptr;
        pGroup->pData = pScratchData;
    }

    return pGroup;
}
}   // namespace ns_BSGraphics_Context_GetConstantBuffer_VertexShader

// @f4 0x141d09a70  bsgraphics/win32/BSGraphicsRenderer.cpp:8968
struct ThreadScratch
{
    unsigned char state;
};

struct BufferSlot
{
    void* buffer;
    ThreadScratch* scratch;
    uint32_t bufferIndex;
    uint32_t flags;
};

extern __declspec(thread) ThreadScratch fscratchS_BSGraphicsRenderer_2;

BufferSlot* BSGraphics_Context_GetConstantBuffer_PixelShader(unsigned char* cache, const BufferSlot* requests, int32_t bank)
{
    const size_t firstBankOffset = 0x15e0;
    const size_t secondBankOffset = 0x1700;
    const size_t thirdBankOffset = 0x17a0;
    const size_t resultsOffset = 0x2e90;

    ThreadScratch* scratch = &fscratchS_BSGraphicsRenderer_2;
    BufferSlot* result = reinterpret_cast<BufferSlot*>(cache + resultsOffset) + bank;
    const uint32_t index = requests[bank].bufferIndex;
    if (index != 0)
    {
        switch (bank)
        {
        case 0:
            result->buffer = reinterpret_cast<void**>(cache + firstBankOffset)[index];
            break;
        case 1:
            result->buffer = reinterpret_cast<void**>(cache + secondBankOffset)[index];
            break;
        case 2:
            result->buffer = reinterpret_cast<void**>(cache + thirdBankOffset)[index];
            break;
        }
    }
    else
    {
        result->buffer = 0;
        result->scratch = scratch;
    }
    return result;
}

// @f4 0x141d09b00  bsgraphics/win32/BSGraphicsRenderer.cpp:8980
namespace ns_BSGraphics_Context_GetConstantBuffer_DomainShader {
// src: PC_PDB_2019 0x141d09b00
// BSGraphics::ConstantGroup& BSGraphics::Context::GetConstantBuffer(BSGraphics::DomainShader*, BSGraphics::ConstantGroupLevel)
// (BSGraphics/Win32/BSGraphicsRenderer.cpp)

struct ID3D11Buffer;
struct ID3D11DomainShader;

// The thread's CPU-side work buffer for constants that have no D3D buffer of their own.
extern __declspec(thread) float fscratchS_BSGraphicsRenderer_3[];

namespace BSGraphics
{
    enum ConstantGroupLevel
    {
        CONSTANT_GROUP_LEVEL_TECHNIQUE = 0,
        CONSTANT_GROUP_LEVEL_MATERIAL = 1,
        CONSTANT_GROUP_LEVEL_GEOMETRY = 2,
        CONSTANT_GROUP_LEVEL_COUNT = 3
    };

    // src: PC_PDB_2019
    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;              // 00
        float* pData;                       // 08
        bool DataIsCpuWorkBuffer;           // 10
    };

    // src: PC_PDB_2019 (reduced)
    class DomainShader
    {
    public:
        unsigned int uiID;                  // 00
        ID3D11DomainShader* pShader;        // 08
        unsigned int uiByteCodeSize;        // 10
        ConstantGroup ConstantBuffers[CONSTANT_GROUP_LEVEL_COUNT];  // 18: pBuffer holds the buffer size index on load
    };

    // src: PC_PDB_2019 (reduced: only the fields this function reads)
    class Context
    {
    public:
        ConstantGroup& GetConstantBuffer(DomainShader* apShader, ConstantGroupLevel aeLevel);

        char pad0000[0x1450];
        ID3D11Buffer* DomainShaderConstantBufferTechnique[20];    // 1450
        ID3D11Buffer* DomainShaderConstantBufferMaterial[10];     // 14f0
        ID3D11Buffer* DomainShaderConstantBufferGeometry[20];     // 1540
        char pad15e0[0x2ed8 - 0x15e0];
        ConstantGroup DomainConstantBuffersA[CONSTANT_GROUP_LEVEL_COUNT];   // 2ed8
    };

    ConstantGroup& Context::GetConstantBuffer(DomainShader* apShader, ConstantGroupLevel aeLevel)
    {
        float* pWorkBuffer = fscratchS_BSGraphicsRenderer_3;
        ConstantGroup& group = DomainConstantBuffersA[aeLevel];
        unsigned int uiSize = (unsigned int)(uintptr_t)apShader->ConstantBuffers[aeLevel].pBuffer;
        if (uiSize) {
            switch (aeLevel) {
            case CONSTANT_GROUP_LEVEL_TECHNIQUE:
                group.pBuffer = DomainShaderConstantBufferTechnique[uiSize];
                break;
            case CONSTANT_GROUP_LEVEL_MATERIAL:
                group.pBuffer = DomainShaderConstantBufferMaterial[uiSize];
                break;
            case CONSTANT_GROUP_LEVEL_GEOMETRY:
                group.pBuffer = DomainShaderConstantBufferGeometry[uiSize];
                break;
            }
        } else {
            group.pBuffer = 0;
            group.pData = pWorkBuffer;
        }
        return group;
    }
}
}   // namespace ns_BSGraphics_Context_GetConstantBuffer_DomainShader

// @f4 0x141d09b90  bsgraphics/win32/BSGraphicsRenderer.cpp:8992
namespace ns_BSGraphics_Context_GetConstantBuffer_HullShader {
struct ID3D11Buffer;

// Per-thread CPU work buffer the constant groups point at when no GPU buffer is used.
extern __declspec(thread) float fscratchS_BSGraphicsRenderer_4[];

namespace BSGraphics
{
    enum ConstantGroupLevel
    {
        CONSTANT_GROUP_LEVEL_TECHNIQUE = 0,
        CONSTANT_GROUP_LEVEL_MATERIAL = 1,
        CONSTANT_GROUP_LEVEL_GEOMETRY = 2,
    };

    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;          // 0x00
        float* pData;                   // 0x08
        bool DataIsCpuWorkBuffer;       // 0x10
    };

    class HullShader
    {
    public:
        unsigned int uiID;              // 0x00
        void* pShader;                  // 0x08 ID3D11HullShader*
        unsigned int uiByteCodeSize;    // 0x10
        ConstantGroup ConstantBuffers[3];   // 0x18
        unsigned __int64 uiShaderDesc;  // 0x60
        unsigned char ConstantTable[32];    // 0x68
    };

    class Context
    {
    public:
        ConstantGroup& GetConstantBuffer(HullShader* apShader, ConstantGroupLevel aeLevel);

        char pad0000[4800];
        ID3D11Buffer* HullShaderConstantBufferTechnique[20];   // 4800
        ID3D11Buffer* HullShaderConstantBufferMaterial[10];    // 4960
        ID3D11Buffer* HullShaderConstantBufferGeometry[20];    // 5040
        char pad1450[12064 - 5200];
        ConstantGroup HullConstantBuffersA[3];                 // 12064
    };

    // src: PC_PDB_2019 0x141d09b90
    ConstantGroup& Context::GetConstantBuffer(HullShader* apShader, ConstantGroupLevel aeLevel)
    {
        float* pWorkBuffer = fscratchS_BSGraphicsRenderer_4;
        ConstantGroup& group = HullConstantBuffersA[aeLevel];
        unsigned int uiIndex = (unsigned int)(unsigned __int64)apShader->ConstantBuffers[aeLevel].pBuffer;
        if (uiIndex != 0)
        {
            switch (aeLevel)
            {
            case CONSTANT_GROUP_LEVEL_TECHNIQUE:
                group.pBuffer = HullShaderConstantBufferTechnique[uiIndex];
                break;
            case CONSTANT_GROUP_LEVEL_MATERIAL:
                group.pBuffer = HullShaderConstantBufferMaterial[uiIndex];
                break;
            case CONSTANT_GROUP_LEVEL_GEOMETRY:
                group.pBuffer = HullShaderConstantBufferGeometry[uiIndex];
                break;
            }
        }
        else
        {
            group.pBuffer = 0;
            group.pData = pWorkBuffer;
        }
        return group;
    }
}
}   // namespace ns_BSGraphics_Context_GetConstantBuffer_HullShader

// @f4 0x141d09c20  bsgraphics/win32/BSGraphicsRenderer.cpp:9004
namespace ns_BSGraphics_Context_GetConstantBuffer_ComputeShader {
extern __declspec(thread) float fscratchS_BSGraphicsRenderer_5;

namespace BSGraphics
{
    enum ConstantGroupLevel { Technique, Material, Geometry };
    class ConstantGroup
    {
    public:
        void* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };
    class ComputeShader
    {
    public:
        unsigned int uiID;
        void* pShader;
        unsigned int uiByteCodeSize;
        ConstantGroup ConstantBuffers[3];
    };
    class Context
    {
    public:
        ConstantGroup& GetConstantBuffer(ComputeShader* apShader, ConstantGroupLevel aeLevel);
    };

    // src: PC_PDB_2019 0x141d09c20
    ConstantGroup& Context::GetConstantBuffer(ComputeShader* apShader, ConstantGroupLevel aeLevel)
    {
        float* workBuffer = &fscratchS_BSGraphicsRenderer_5;
        unsigned char* data = reinterpret_cast<unsigned char*>(this);
        ConstantGroup& group = reinterpret_cast<ConstantGroup*>(data + 0x2f68)[aeLevel];
        const unsigned int bufferIndex = *reinterpret_cast<const unsigned int*>(
            &apShader->ConstantBuffers[aeLevel].pBuffer);
        if (bufferIndex)
        {
            switch (aeLevel)
            {
            case Technique:
                group.pBuffer = reinterpret_cast<void**>(data + 0x18e0)[bufferIndex];
                break;
            case Material:
                group.pBuffer = reinterpret_cast<void**>(data + 0x1980)[bufferIndex];
                break;
            case Geometry:
                group.pBuffer = reinterpret_cast<void**>(data + 0x1a20)[bufferIndex];
                break;
            }
        }
        else
        {
            group.pBuffer = 0;
            group.pData = workBuffer;
        }
        return group;
    }
}
}   // namespace ns_BSGraphics_Context_GetConstantBuffer_ComputeShader

// @f4 0x141d09cb0  bsgraphics/win32/BSGraphicsRenderer.cpp:1338
namespace ns_BSGraphics_Renderer_ctor {
uint64_t BSGraphics_RendererData_ctor(uint64_t);

extern uint64_t BSGraphics_pData;
extern __declspec(thread) uint64_t BSGraphics_pCurContext;
extern uint64_t BSGraphics_pDefaultContext;

uint64_t BSGraphics_Renderer_ctor(uint64_t self)
{
    *reinterpret_cast<uint8_t*>(self) = 0;
    BSGraphics_RendererData_ctor(self + 0x10);
    BSGraphics_pData = self + 0x10;
    const uint64_t value591 = BSGraphics_pCurContext;
    if (value591 != 0) {
        *reinterpret_cast<uint64_t*>(self + 0x10) = (value591 + 0x1b70);
    } else {
        const uint64_t value681 = BSGraphics_pDefaultContext;
        *reinterpret_cast<uint64_t*>(self + 0x10) = (value681 + 0x1b70);
    }
    *reinterpret_cast<uint64_t*>(self + 0x1d60) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1d80) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1da0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1dc0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1d68) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1d88) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1da8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1dc8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1d70) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1d90) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1db0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1dd0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1d78) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1d98) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1db8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1dd8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1de0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1de8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x1d58) = static_cast<uint64_t>(0);
    return self;
}
}   // namespace ns_BSGraphics_Renderer_ctor

// @f4 0x141d0a370  bsgraphics/win32/BSGraphicsRenderer.cpp:2307
// Does nothing (an empty override or callback).
void BSGraphics_Renderer_ClearResources()
{
}

// @f4 0x141d0a380  bsgraphics/win32/BSGraphicsRenderer.cpp:2315
namespace ns_BSGraphics_Renderer_Shutdown {
extern "C" __declspec(dllimport) int __stdcall DestroyWindow(void* window);
extern "C" __declspec(dllimport) int __stdcall UnregisterClassA(const char* className, void* instance);

// COM's base interface.  src: Windows SDK (method order)
struct IUnknown {
    virtual long __stdcall QueryInterface(const void* iid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

// The Direct3D 11 device context. Parameters are left out: this file only calls ClearState and Flush.
// src: Windows SDK (method order)
struct ID3D11DeviceContext : IUnknown {
    virtual void __stdcall GetDevice() = 0;
    virtual void __stdcall GetPrivateData() = 0;
    virtual void __stdcall SetPrivateData() = 0;
    virtual void __stdcall SetPrivateDataInterface() = 0;
    virtual void __stdcall VSSetConstantBuffers() = 0;
    virtual void __stdcall PSSetShaderResources() = 0;
    virtual void __stdcall PSSetShader() = 0;
    virtual void __stdcall PSSetSamplers() = 0;
    virtual void __stdcall VSSetShader() = 0;
    virtual void __stdcall DrawIndexed() = 0;
    virtual void __stdcall Draw() = 0;
    virtual void __stdcall Map() = 0;
    virtual void __stdcall Unmap() = 0;
    virtual void __stdcall PSSetConstantBuffers() = 0;
    virtual void __stdcall IASetInputLayout() = 0;
    virtual void __stdcall IASetVertexBuffers() = 0;
    virtual void __stdcall IASetIndexBuffer() = 0;
    virtual void __stdcall DrawIndexedInstanced() = 0;
    virtual void __stdcall DrawInstanced() = 0;
    virtual void __stdcall GSSetConstantBuffers() = 0;
    virtual void __stdcall GSSetShader() = 0;
    virtual void __stdcall IASetPrimitiveTopology() = 0;
    virtual void __stdcall VSSetShaderResources() = 0;
    virtual void __stdcall VSSetSamplers() = 0;
    virtual void __stdcall Begin() = 0;
    virtual void __stdcall End() = 0;
    virtual void __stdcall GetData() = 0;
    virtual void __stdcall SetPredication() = 0;
    virtual void __stdcall GSSetShaderResources() = 0;
    virtual void __stdcall GSSetSamplers() = 0;
    virtual void __stdcall OMSetRenderTargets() = 0;
    virtual void __stdcall OMSetRenderTargetsAndUnorderedAccessViews() = 0;
    virtual void __stdcall OMSetBlendState() = 0;
    virtual void __stdcall OMSetDepthStencilState() = 0;
    virtual void __stdcall SOSetTargets() = 0;
    virtual void __stdcall DrawAuto() = 0;
    virtual void __stdcall DrawIndexedInstancedIndirect() = 0;
    virtual void __stdcall DrawInstancedIndirect() = 0;
    virtual void __stdcall Dispatch() = 0;
    virtual void __stdcall DispatchIndirect() = 0;
    virtual void __stdcall RSSetState() = 0;
    virtual void __stdcall RSSetViewports() = 0;
    virtual void __stdcall RSSetScissorRects() = 0;
    virtual void __stdcall CopySubresourceRegion() = 0;
    virtual void __stdcall CopyResource() = 0;
    virtual void __stdcall UpdateSubresource() = 0;
    virtual void __stdcall CopyStructureCount() = 0;
    virtual void __stdcall ClearRenderTargetView() = 0;
    virtual void __stdcall ClearUnorderedAccessViewUint() = 0;
    virtual void __stdcall ClearUnorderedAccessViewFloat() = 0;
    virtual void __stdcall ClearDepthStencilView() = 0;
    virtual void __stdcall GenerateMips() = 0;
    virtual void __stdcall SetResourceMinLOD() = 0;
    virtual void __stdcall GetResourceMinLOD() = 0;
    virtual void __stdcall ResolveSubresource() = 0;
    virtual void __stdcall ExecuteCommandList() = 0;
    virtual void __stdcall HSSetShaderResources() = 0;
    virtual void __stdcall HSSetShader() = 0;
    virtual void __stdcall HSSetSamplers() = 0;
    virtual void __stdcall HSSetConstantBuffers() = 0;
    virtual void __stdcall DSSetShaderResources() = 0;
    virtual void __stdcall DSSetShader() = 0;
    virtual void __stdcall DSSetSamplers() = 0;
    virtual void __stdcall DSSetConstantBuffers() = 0;
    virtual void __stdcall CSSetShaderResources() = 0;
    virtual void __stdcall CSSetUnorderedAccessViews() = 0;
    virtual void __stdcall CSSetShader() = 0;
    virtual void __stdcall CSSetSamplers() = 0;
    virtual void __stdcall CSSetConstantBuffers() = 0;
    virtual void __stdcall VSGetConstantBuffers() = 0;
    virtual void __stdcall PSGetShaderResources() = 0;
    virtual void __stdcall PSGetShader() = 0;
    virtual void __stdcall PSGetSamplers() = 0;
    virtual void __stdcall VSGetShader() = 0;
    virtual void __stdcall PSGetConstantBuffers() = 0;
    virtual void __stdcall IAGetInputLayout() = 0;
    virtual void __stdcall IAGetVertexBuffers() = 0;
    virtual void __stdcall IAGetIndexBuffer() = 0;
    virtual void __stdcall GSGetConstantBuffers() = 0;
    virtual void __stdcall GSGetShader() = 0;
    virtual void __stdcall IAGetPrimitiveTopology() = 0;
    virtual void __stdcall VSGetShaderResources() = 0;
    virtual void __stdcall VSGetSamplers() = 0;
    virtual void __stdcall GetPredication() = 0;
    virtual void __stdcall GSGetShaderResources() = 0;
    virtual void __stdcall GSGetSamplers() = 0;
    virtual void __stdcall OMGetRenderTargets() = 0;
    virtual void __stdcall OMGetRenderTargetsAndUnorderedAccessViews() = 0;
    virtual void __stdcall OMGetBlendState() = 0;
    virtual void __stdcall OMGetDepthStencilState() = 0;
    virtual void __stdcall SOGetTargets() = 0;
    virtual void __stdcall RSGetState() = 0;
    virtual void __stdcall RSGetViewports() = 0;
    virtual void __stdcall RSGetScissorRects() = 0;
    virtual void __stdcall HSGetShaderResources() = 0;
    virtual void __stdcall HSGetShader() = 0;
    virtual void __stdcall HSGetSamplers() = 0;
    virtual void __stdcall HSGetConstantBuffers() = 0;
    virtual void __stdcall DSGetShaderResources() = 0;
    virtual void __stdcall DSGetShader() = 0;
    virtual void __stdcall DSGetSamplers() = 0;
    virtual void __stdcall DSGetConstantBuffers() = 0;
    virtual void __stdcall CSGetShaderResources() = 0;
    virtual void __stdcall CSGetUnorderedAccessViews() = 0;
    virtual void __stdcall CSGetShader() = 0;
    virtual void __stdcall CSGetSamplers() = 0;
    virtual void __stdcall CSGetConstantBuffers() = 0;
    virtual void __stdcall ClearState() = 0;
    virtual void __stdcall Flush() = 0;
};

struct IDXGIOutput;

// A DXGI swap chain. Parameters are left out except for SetFullscreenState.  src: Windows SDK (method order)
struct IDXGISwapChain : IUnknown {
    virtual void __stdcall SetPrivateData() = 0;
    virtual void __stdcall SetPrivateDataInterface() = 0;
    virtual void __stdcall GetPrivateData() = 0;
    virtual void __stdcall GetParent() = 0;
    virtual void __stdcall GetDevice() = 0;
    virtual void __stdcall Present() = 0;
    virtual void __stdcall GetBuffer() = 0;
    virtual long __stdcall SetFullscreenState(int fullscreen, IDXGIOutput* target) = 0;
};

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);
};

// The MemoryManager singleton.  src: PC_PDB_2019 (data name cbuffer)
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: PC_PDB_2019 (data name uiinitFence)
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}


namespace BSGraphics {
    class StructuredBuffer;
}

// An arena of objects in pages of N items, used as a queue.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned
    struct Page {
        T items[N];
        Page* next;
    };

    ~BSTObjectArena();
    static void operator delete(void* block) { GetMemoryManager().Deallocate(block, false); }

    // Removes the first page and frees it.  src: reasoned
    void RemoveHeadPage()
    {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        this->Deallocate(head);
        head = next;
    }

    // Drops the front item (items need no destructor); past the end of the first page, frees that page.  src: reasoned
    void ClearFront()
    {
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            this->Deallocate(page);
            head = next;
        }
        --size;
    }

    // Removes every item.  src: reasoned
    void ClearAll()
    {
        while (size) {
            ClearFront();
        }
    }

    // Frees every page and empties the arena.  src: reasoned
    void FreeAllPages()
    {
        while (head) {
            RemoveHeadPage();
        }
        tail = &head;
        last = 0;
        back = 0;
        front = 0;
    }

    // Frees the pages kept for reuse.  src: reasoned
    void FreeSparePages()
    {
        while (freePages) {
            Page* next = freePages->next;
            this->Deallocate(freePages);
            freePages = next;
        }
    }

    // Removes every item and frees every page.  src: reasoned
    void Clear()
    {
        ClearAll();
        FreeAllPages();
        FreeSparePages();
    }

    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

typedef BSTObjectArena<BSGraphics::StructuredBuffer*, BSTObjectArenaHeapAlloc, 128> StructuredBufferArena;

// An object the renderer owns and destroys in place.  src: reasoned
class RendererObject {
public:
    virtual ~RendererObject();
};

// An object the renderer deletes.  src: reasoned
class BSD3DResourceCreator {
public:
    virtual ~BSD3DResourceCreator();
};

// The object at NVHBAO_pAOContext: told to shut down.  src: reasoned
class GFSDK_SSAO_Context_D3D11 {
public:
    virtual void GetAllocatedVideoMemoryBytes() = 0;
    virtual void RenderAO() = 0;
    virtual void PreCreateRTs() = 0;
    virtual void Shutdown() = 0;
};

// Renderer creation settings (only the NVAPI flag is read here).  src: reasoned
struct RendererSettings {
    uint8_t pad0000[0x25b8];
    bool nvapiLoaded;  // src: reasoned (+0x25b8)
};

// A COM object with a slot in a 16-byte table entry.  src: reasoned
struct ResourceEntry {
    IUnknown* resource;
    void* unk08;
};

namespace BSGraphics {
    class Context;

    // The render target manager.  src: PC_PDB_2019 (class name)
    class RenderTargetManager {
    public:
        // BSGraphics::RenderTargetManager::DestroyRenderTargets  // src: PC_PDB_2019 0x141d32d80
        void DestroyRenderTargets();
    };

    // BSGraphics::ShutdownEventQueries  // src: PC_PDB_2019 0x141d166e0
    void ShutdownEventQueries();
    // BSGraphics::ReleaseStateObjects  // src: PC_PDB_2019 0x141d512b0
    void ReleaseStateObjects();

    // One output window and its swap chain (0x50 bytes).  src: reasoned
    struct RendererWindow {
        void* window;               // +0x00
        uint8_t pad08[0x10];
        IDXGISwapChain* swapChain;  // +0x18
        uint8_t pad20[0x30];
    };

    // The renderer's state.  src: PC_PDB_2019 (class name); layout src: reasoned (offsets from the code)
    struct RendererData {
        uint8_t pad000[0x8];
        BSD3DResourceCreator* unk08;               // +0x08
        uint8_t pad010[0x38];
        IUnknown* device;                 // +0x48
        IUnknown* factory;                // +0x50
        RendererWindow windows[32];       // +0x58
        IUnknown* unkA58;                 // +0xa58
        IUnknown* unkA60;
        IUnknown* unkA68;
        IUnknown* unkA70;
        IUnknown* unkA78;
        IUnknown* unkA80;
        uint8_t padA88[0x25a8 - 0xa88];
        const char* className;            // +0x25a8
        void* instance;                   // +0x25b0
    };

    // The renderer.  src: PC_PDB_2019
    class Renderer {
    public:
        void Shutdown();
        // BSGraphics::Renderer::DestroyContext  // src: PC_PDB_2019 0x141d14bc0
        void DestroyContext(Context* context);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

namespace NVGodrays {
    // NVGodrays::Shutdown  // src: PC_PDB_2019 0x142878560
    void Shutdown();
}

// NvAPI_Unload  // src: PC_PDB_2019 0x142938400
extern "C" int NvAPI_Unload();

// The thread's Direct3D context.  src: reasoned
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

extern RendererObject* BSGraphics_TriShapeCache_pAlloc;  // src: reasoned (five renderer-owned objects, 0x50 apart)
extern RendererObject* BSGraphics_DynamicTriShapeCache_pAlloc;
extern RendererObject* BSGraphics_LineShapeCache_pAlloc;
extern RendererObject* BSGraphics_DynamicLineShapeCache_pAlloc;
extern RendererObject* BSGraphics_TriShapeDataAccessCache_pAlloc;
extern ResourceEntry BSGraphics_OcclusionQueryA[256];  // src: reasoned
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;  // src: reasoned (the render target manager singleton)
extern BSGraphics::Context* BSGraphics_pDefaultContext;  // src: reasoned (the immediate context)
extern RendererSettings* BSGraphics_pData;     // src: reasoned
extern GFSDK_SSAO_Context_D3D11* NVHBAO_pAOContext;       // src: reasoned
extern void* BSGraphics_pUCodeBuffer;                 // src: reasoned
extern StructuredBufferArena* BSGraphics_pPendingStructuredBuffer;  // src: reasoned
extern StructuredBufferArena* BSGraphics_pPendingStructuredBufferSwap;  // src: reasoned

// Releases everything the renderer created.  src: PC_PDB_2019 0x141d0a380
void BSGraphics::Renderer::Shutdown()
{
    BSGraphics_TriShapeCache_pAlloc->~RendererObject();
    BSGraphics_TriShapeCache_pAlloc = 0;
    BSGraphics_DynamicTriShapeCache_pAlloc->~RendererObject();
    BSGraphics_DynamicTriShapeCache_pAlloc = 0;
    BSGraphics_LineShapeCache_pAlloc->~RendererObject();
    BSGraphics_LineShapeCache_pAlloc = 0;
    BSGraphics_DynamicLineShapeCache_pAlloc->~RendererObject();
    BSGraphics_DynamicLineShapeCache_pAlloc = 0;
    BSGraphics_TriShapeDataAccessCache_pAlloc->~RendererObject();
    BSGraphics_TriShapeDataAccessCache_pAlloc = 0;
    BSGraphics_pContext->ClearState();
    BSGraphics_pContext->Flush();
    for (uint32_t i = 0; i < 256; ++i) {
        if (BSGraphics_OcclusionQueryA[i].resource) {
            BSGraphics_OcclusionQueryA[i].resource->Release();
        }
    }
    ShutdownEventQueries();
    ReleaseStateObjects();
    if (Data.unkA68) {
        Data.unkA68->Release();
        if (Data.unkA70) {
            Data.unkA70->Release();
        }
        if (Data.unkA80) {
            Data.unkA80->Release();
        }
        if (Data.unkA58) {
            Data.unkA58->Release();
        }
        Data.unkA68 = 0;
        Data.unkA70 = 0;
        Data.unkA58 = 0;
        if (Data.unkA60) {
            Data.unkA60->Release();
            if (Data.unkA78) {
                Data.unkA78->Release();
            }
            Data.unkA60 = 0;
            Data.unkA78 = 0;
        }
    }
    BSGraphics_gRenderTargetManager.DestroyRenderTargets();
    BSGraphics_pContext->ClearState();
    BSGraphics_pContext->Flush();
    DestroyContext(BSGraphics_pDefaultContext);
    if (BSGraphics_pData->nvapiLoaded) {
        NvAPI_Unload();
    }
    NVGodrays::Shutdown();
    if (NVHBAO_pAOContext) {
        NVHBAO_pAOContext->Shutdown();
    }
    delete Data.unk08;
    Data.unk08 = 0;
    Data.factory->Release();
    for (uint32_t i = 0; i < 32; ++i) {
        RendererWindow& w = Data.windows[i];
        if (w.swapChain) {
            w.swapChain->SetFullscreenState(0, 0);
            w.swapChain->Release();
            w.swapChain = 0;
            DestroyWindow(w.window);
        }
    }
    Data.device->Release();
    UnregisterClassA(Data.className, Data.instance);
    GetMemoryManager().Deallocate(BSGraphics_pUCodeBuffer, false);
    if (BSGraphics_pPendingStructuredBuffer) {
        BSGraphics_pPendingStructuredBuffer->Clear();
        delete BSGraphics_pPendingStructuredBuffer;
        BSGraphics_pPendingStructuredBuffer = 0;
    }
    if (BSGraphics_pPendingStructuredBufferSwap) {
        BSGraphics_pPendingStructuredBufferSwap->Clear();
        delete BSGraphics_pPendingStructuredBufferSwap;
        BSGraphics_pPendingStructuredBufferSwap = 0;
    }
}
}   // namespace ns_BSGraphics_Renderer_Shutdown

// @f4 0x141d0a870  bsgraphics/win32/BSGraphicsRenderer.cpp:10808
// Does nothing (an empty override or callback).
void BSGraphics_Renderer_PushDebugMarker()
{
}

// @f4 0x141d0a880  bsgraphics/win32/BSGraphicsRenderer.cpp:10826
// Does nothing (an empty override or callback).
void BSGraphics_Renderer_PopDebugMarker()
{
}

// @f4 0x141d0a890  bsgraphics/win32/BSGraphicsRenderer.cpp:2441
namespace ns_BSGraphics_Renderer_QWindow {
struct RendererWindow
{
    void* value;
    uint8_t unknown008[0x10];
    void* other;
    uint8_t unknown020[0x30];
};

struct Renderer
{
    uint8_t unknown000[0x68];
    RendererWindow entries[0x20];
    int QWindow(void** target);
};

int Renderer::QWindow(void** aWindowData)
{
    for (uint32_t index = 0; index < 0x20; ++index)
    {
        RendererWindow* entry = &entries[index];
        if (entry->other != 0 && entry->value == *aWindowData)
            return (int)index;
    }
    return -1;
}
}   // namespace ns_BSGraphics_Renderer_QWindow

// @f4 0x141d0a8d0  bsgraphics/win32/BSGraphicsRenderer.cpp:2459
void BSGraphics_Renderer_SetWindowPosition(uint64_t self, uint64_t auiIndex, uint64_t aiX, uint64_t aiY)
{
    *reinterpret_cast<uint32_t*>(self + ((static_cast<uint64_t>(static_cast<uint32_t>(auiIndex)) + (static_cast<uint64_t>(static_cast<uint32_t>(auiIndex)) * 4) + static_cast<uint64_t>(static_cast<uint32_t>(auiIndex)) + (static_cast<uint64_t>(static_cast<uint32_t>(auiIndex)) * 4)) * 8) + 0x70) = static_cast<uint32_t>(aiX);
    *reinterpret_cast<uint32_t*>(self + ((static_cast<uint64_t>(static_cast<uint32_t>(auiIndex)) + (static_cast<uint64_t>(static_cast<uint32_t>(auiIndex)) * 4) + static_cast<uint64_t>(static_cast<uint32_t>(auiIndex)) + (static_cast<uint64_t>(static_cast<uint32_t>(auiIndex)) * 4)) * 8) + 0x74) = static_cast<uint32_t>(aiY);
}

// @f4 0x141d0a8f0  bsgraphics/win32/BSGraphicsRenderer.cpp:2472
namespace ns_BSGraphics_Renderer_ResizeWindow {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace BSGraphics
{

struct RendererData
{
    uint8_t unknown000[0x30];
    bool fullscreen;
    bool borderless;
    uint8_t unknown032[0x36];
    struct WindowDimension
    {
        uint32_t width;
        uint32_t height;
        uint8_t unknown008[0x48];
    } windowDimensions[10];
    uint8_t unknown388[0x2238];
};

class Renderer
{
public:
    void ResizeWindow(unsigned int auiIndex, unsigned int auiWidth, unsigned int auiHeight, bool abFullscreen, bool abBorderless);
    void ResetWindow(unsigned int auiIndex);
    void WindowSizeChanged(unsigned int auiIndex);

    bool bSkipNextPresent;
    uint8_t unknown001[0x7];
    void (*ResetRenderTargets)();
    RendererData Data;
};

void Renderer::ResizeWindow(unsigned int auiIndex, unsigned int auiWidth, unsigned int auiHeight, bool abFullscreen, bool abBorderless)
{
    WindowSizeChanged(auiIndex);
    Data.windowDimensions[auiIndex].height = auiHeight;
    Data.windowDimensions[auiIndex].width = auiWidth;
    Data.fullscreen = abFullscreen;
    Data.borderless = abBorderless;
    ResetWindow(auiIndex);
}

}
}   // namespace ns_BSGraphics_Renderer_ResizeWindow

// @f4 0x141d0a960  bsgraphics/win32/BSGraphicsRenderer.cpp:2482
// name: caller strings iLocation X/Y:Display

// src: reasoned name (stores a new cell/coordinate pair unless already set or unchanged)
void SetPendingWindowLocation(void* self, uint32_t x, uint32_t y)
{
    if (*(uint8_t*)((char*)self + 0x40) != 0)
        return;
    if (x == *(uint32_t*)((char*)self + 0x78) && y == *(uint32_t*)((char*)self + 0x7c))
        return;
    *(uint8_t*)((char*)self + 0x44) = 1;
    *(uint32_t*)((char*)self + 0x48) = x;
    *(uint32_t*)((char*)self + 0x4c) = y;
}

// @f4 0x141d0a990  bsgraphics/win32/BSGraphicsRenderer.cpp:2492
namespace ns_BSGraphics_Renderer_SetWindowActiveState {
struct IDXGISwapChain
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void GetPrivateData();
    virtual void GetParent();
    virtual void GetDevice();
    virtual void Present();
    virtual void GetBuffer();
    virtual void SetFullscreenState(uint64_t unknown, uint64_t value);
};

struct Renderer
{
    uint8_t QueryInterface[0x40];
    uint8_t active;
    uint8_t unknown041[0x27];
    void* handle;
    uint8_t unknown070[0x10];
    IDXGISwapChain* target;
    void SetWindowActiveState(bool flag);
};

extern void (*imp_ShowWindow)(HWND window, int command);

void Renderer::SetWindowActiveState(bool abActive)
{
    if (active == 0)
        return;

    IDXGISwapChain* target = this->target;
    if (target == NULL)
        return;

    if (abActive)
        return;

    target->SetFullscreenState(0, 0);
    imp_ShowWindow((HWND)handle, 0xb);
}
}   // namespace ns_BSGraphics_Renderer_SetWindowActiveState

// @f4 0x141d0a9e0  bsgraphics/win32/BSGraphicsRenderer.cpp:2504
namespace ns_BSGraphics_Renderer_KillWindow {
struct Resource;
struct ResourceMethods {
  void *query, *addRef;
  unsigned long (*release)(Resource *);
};
struct Resource { ResourceMethods *methods; void release() { methods->release(this); } };
struct Context;
struct ContextMethods {
  void *deviceMethods[33];
  void (*setTargets)(Context *, unsigned, Resource **, Resource *);
};
struct Context { ContextMethods *methods; };
struct Pipeline {
  char state[0x14];
  unsigned dirtyTextures, dirtySamplers;
  char resources[0x360-0x1c];
  unsigned addressModes[16], filters[16];
  Resource *textures[16];
};
struct RenderState { char deviceData[0x1b70]; Pipeline pipeline; };
extern __declspec(thread) Context *BSGraphics_pContext;
extern __declspec(thread) RenderState *BSGraphics_pCurContext;
extern RenderState *BSGraphics_pDefaultContext;
struct RenderWindow {
  void *window;
  char clientData[16];
  Resource *swapChain;
  char presentationData[16];
  Resource *backBuffer, *target;
  void *targetData;
  Resource *view;

};
struct Renderer {
  char rendererData[0x68];
  RenderWindow windows[32];
  Resource *color, *depth, *colorView, *depthView, *depthTexture, *boundView;
    void KillWindow(unsigned index);
};
extern int BSGraphics_gRenderTargetManager;
extern void BSGraphics_RenderTargetManager_DestroyRenderTargets(int *);
extern void BSGraphics_SetDirtyStates(bool,unsigned);
extern "C" __declspec(dllimport) int DestroyWindow(void *);
void Renderer::KillWindow(unsigned auiIndex) {
  if (!windows[auiIndex].swapChain) return;
  BSGraphics_pContext->methods->setTargets(BSGraphics_pContext, 0, 0, 0);
  windows[auiIndex].backBuffer->release();
  windows[auiIndex].target->release();
  windows[auiIndex].view->release();
  windows[auiIndex].backBuffer = 0;
  windows[auiIndex].target = 0;
  windows[auiIndex].view = 0;
  colorView = 0;
  depthView = 0;
  boundView = 0;
  for (unsigned slot = 0; slot < 16; ++slot) {
    Pipeline &samplers = BSGraphics_pCurContext ? BSGraphics_pCurContext->pipeline : BSGraphics_pDefaultContext->pipeline;
    if (samplers.addressModes[slot] != 0) {
      samplers.addressModes[slot] = 0;
      samplers.dirtySamplers |= 1u << slot;
    }
    if (samplers.filters[slot] != 3) {
      samplers.filters[slot] = 3;
      samplers.dirtySamplers |= 1u << slot;
    }
    Pipeline &resources = BSGraphics_pCurContext ? BSGraphics_pCurContext->pipeline : BSGraphics_pDefaultContext->pipeline;
    if (resources.textures[slot]) {
      resources.textures[slot] = 0;
      resources.dirtyTextures |= 1u << slot;
    }
  }
  BSGraphics_SetDirtyStates(true,0);
  if (!auiIndex) {
    if (colorView) {
      colorView->release();
      if (depthView) depthView->release();
      if (color) color->release();
      colorView = 0; depthView = 0; color = 0;
      if (depth) {
        depth->release();
        if (depthTexture) depthTexture->release();
        depth = 0; depthTexture = 0;
      }
    }
    BSGraphics_RenderTargetManager_DestroyRenderTargets(&BSGraphics_gRenderTargetManager);
  }
  windows[auiIndex].swapChain->release();
  windows[auiIndex].swapChain = 0;
  DestroyWindow(windows[auiIndex].window);
}
}   // namespace ns_BSGraphics_Renderer_KillWindow

// @f4 0x141d0ac00  bsgraphics/win32/BSGraphicsRenderer.cpp:2575
namespace ns_BSGraphics_Renderer_WindowSizeChanged {

class BSD3DResourceCreator;

namespace BSGraphics
{
    struct ViewData
    {
        struct { float left, right, top, bottom; } viewPort;
        struct { float minDepth, maxDepth; } viewDepthRange;
        __m128 viewUp, viewRight, viewDir;
        __m128 viewMat[4], projMat[4], viewProjMat[4], viewProjUnjittered[4];
        __m128 currentViewProjUnjittered[4], previousViewProjUnjittered[4], inv1stPersonProjMat[4];
    };
    class DomainShader;
    class HullShader;
    class PixelShader;
    class VertexShader;
    enum AlphaBlendAlphaToCoverage : int;
    enum AlphaBlendMode : int;
    enum AlphaBlendWriteMode : int;
    enum DepthStencilDepthMode : int;
    enum DepthStencilExtraMode : int;
    enum DepthStencilStencilMode : int;
    enum RasterStateCullMode : int;
    enum RasterStateDepthBiasMode : int;
    enum RasterStateFillMode : int;
    enum RasterStateScissorMode : int;
    enum SetRenderTargetMode : int;
    enum TextureAddressMode : int;
    enum TextureFilterMode : int;
    struct __declspec(align(16)) RendererShadowState
    {
        void Invalidate();
        int uiDirty;
        int uiVSTextureDirty;
        int uiVSTextureStateDirty;
        int uiDSTextureDirty;
        int uiDSTextureStateDirty;
        int uiPSTextureDirty;
        int uiPSTextureStateDirty;
        int uiCSTextureDirty;
        int uiCSTextureStateDirty;
        int uiCSUAVDirty;
        bool bReadOnlyDepth;
        bool bReadOnlyStencil;
        bool UsesVertexIndexBuffer;
        int iRenderTargets[8];
        int iDepthStencil;
        int iDepthStencilSlice;
        int iCubeMapRenderTarget;
        int iCubeMapRenderTargetView;
        SetRenderTargetMode eSetRenderTargetMode[8];
        SetRenderTargetMode eSetDepthStencilMode;
        SetRenderTargetMode eSetCubeMapRenderTargetMode;
        int CurrentRenderTargetIndex;
        int CurrentDepthStencilTargetIndex;
        int CurrentCubeMapRenderTargetIndex;
        D3D11_VIEWPORT ViewPort;
        DepthStencilDepthMode eDepthStencilDepthMode;
        DepthStencilStencilMode eDepthStencilStencilMode;
        DepthStencilExtraMode eDepthStencilExMode;
        unsigned int uiStencilRef;
        RasterStateFillMode eRasterStateFillMode;
        RasterStateCullMode eRasterStateCullMode;
        RasterStateDepthBiasMode eRasterStateDepthBiasMode;
        RasterStateScissorMode eRasterStateScissorMode;
        AlphaBlendMode eAlphaBlendMode;
        AlphaBlendAlphaToCoverage eAlphaBlendAlphaToCoverage;
        AlphaBlendWriteMode eAlphaBlendWriteMode;
        bool bAlphaTestEnabled;
        float fAlphaTestRef;
        TextureAddressMode eVSTextureAddressMode[16];
        TextureFilterMode eVSTextureFilterMode[16];
        ID3D11ShaderResourceView* pVSTexture[16];
        unsigned int uiVSTextureMinLodMode[16];
        TextureAddressMode eDSTextureAddressMode[16];
        TextureFilterMode eDSTextureFilterMode[16];
        ID3D11ShaderResourceView* pDSTexture[16];
        unsigned int uiDSTextureMinLodMode[16];
        TextureAddressMode ePSTextureAddressMode[16];
        TextureFilterMode ePSTextureFilterMode[16];
        ID3D11ShaderResourceView* pPSTexture[16];
        unsigned int uiPSTextureMinLodMode[16];
        TextureAddressMode eCSTextureAddressMode[16];
        TextureFilterMode eCSTextureFilterMode[16];
        ID3D11ShaderResourceView* pCSTexture[16];
        unsigned int uiCSTextureMinLodMode[16];
        ID3D11UnorderedAccessView* pCSUAV[8];
        ID3D11Buffer* pVertexConstantBuffer[3];
        ID3D11Buffer* pPixelConstantBuffer[3];
        ID3D11Buffer* pDomainConstantBuffer[3];
        ID3D11Buffer* pHullConstantBuffer[3];
        unsigned __int64 uiVertexDesc;
        VertexShader* pCurrentVertexShader;
        DomainShader* pCurrentDomainShader;
        HullShader* pCurrentHullShader;
        PixelShader* pCurrentPixelShader;
        D3D_PRIMITIVE_TOPOLOGY eTopology;
        NiPoint3A PosAdjust;
        NiPoint3A PreviousPosAdjust;
        ViewData CameraData;
        float ClearColor[4];
        float PreviousClearColor[4];
        unsigned char ClearStencil;
    };

    struct ConstantGroup
    {
        ID3D11Buffer* buffer;
        float* data;
        bool dataIsCPUWorkBuffer;
    };

    template<unsigned int Techniques, unsigned int Materials, unsigned int Geometries>
    struct StageBuffers
    {
        ID3D11Buffer* technique[Techniques];
        ID3D11Buffer* material[Materials];
        ID3D11Buffer* geometry[Geometries];
    };

    class Context
    {
    public:
        ID3D11DeviceContext* deferredContext;
        ID3D11Buffer* shaderConstantBuffer[541];
        StageBuffers<20, 10, 28> vertexBuffers;
        StageBuffers<20, 10, 20> hullBuffers, domainBuffers;
        StageBuffers<36, 20, 40> pixelBuffers;
        StageBuffers<20, 20, 34> computeBuffers;
        ID3D11Buffer* alphaTestConstantBuffer;
        ID3D11Buffer* perFrameConstantBuffer;
        ID3D11Buffer* computeConstantBuffer;
        ID3D11Buffer* instanceTransformConstantBuffer;
        ConstantGroup miscConstantGroup;
        RendererShadowState shadowState;
        RendererShadowState lastDrawCallShadowState;
    };
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    enum Format : int { RGBA8 = DXGI_FORMAT_R8G8B8A8_UNORM };
    struct RenderTargetProperties
    {
        unsigned int uiWidth, uiHeight;
        Format eFormat;
        unsigned int uiMultiSample;
        bool bCopyable, bSupportUnorderedAccess, bAllowMipGeneration, bForceLinear;
        int iMipLevel;
        unsigned int uiTextureTarget;
        bool bEnableFastClear;
    };

    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
    };


    class Renderer
    {
    public:
        void UpdateViewPort(RendererShadowState&, unsigned int, unsigned int, bool);
        void UpdatePendingBufferStatus();
        void WindowSizeChanged(unsigned int);
        void ResetWindow(unsigned int);
        void SetPerFrameConstants();
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}


class BSD3DResourceCreator
{
public:
    void FrameUpdate(ID3D11DeviceContext*);
};
namespace BSGraphics
{
    class RenderTargetManager
    {
    public:
        void DestroyRenderTargets();
    };
}
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern unsigned int BSGraphics_gState_uiFrameCount, BSGraphics_FrameIndex;
extern unsigned int BSGraphics_ZPrePassDrawDataCount, BSGraphics_FPZPrePassDrawDataCount, BSGraphics_AlphaTestZPrePassDrawDataCount, BSGraphics_FPAlphaTestZPrePassDrawDataCount, BSGraphics_MergeInstancedZPrePassDrawDataCount, BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount;


namespace BSGraphics { void CreateSwapChainRenderTarget(unsigned int); }
extern void (*BSGraphics_gRenderTargetManager_Create)();

// src: PC_PDB_2019 0x141d0ac00
void BSGraphics::Renderer::WindowSizeChanged(unsigned int auiIndex)
{
    if (!Data.renderWindow[auiIndex].swapChain)
        return;

    RECT rect;
    GetWindowRect(Data.renderWindow[auiIndex].window, &rect);
    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;
    BOOL bfullscreen;
    Data.renderWindow[auiIndex].swapChain->GetFullscreenState(&bfullscreen, 0);
    if (height > 0 && (bfullscreen != Data.fullScreen || width != Data.renderWindow[auiIndex].width ||
                       height != Data.renderWindow[auiIndex].height)) {
        BSGraphics_pContext->ClearState();
        BSGraphics_pContext->Flush();
        RendererShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
        state.Invalidate();
        (BSGraphics_pCurContext ? BSGraphics_pCurContext->lastDrawCallShadowState : BSGraphics_pDefaultContext->lastDrawCallShadowState).Invalidate();

        Data.renderWindow[auiIndex].swapChainRenderTarget.rtView->Release();
        Data.renderWindow[auiIndex].swapChainRenderTarget.srView->Release();
        Data.renderWindow[auiIndex].swapChainRenderTarget.uaView->Release();
        Data.renderWindow[auiIndex].swapChainRenderTarget.rtView = 0;
        Data.renderWindow[auiIndex].swapChainRenderTarget.srView = 0;
        Data.renderWindow[auiIndex].swapChainRenderTarget.uaView = 0;
        Data.renderTargets[0].rtView = 0;
        Data.renderTargets[0].srView = 0;
        Data.renderTargets[0].uaView = 0;
        BSGraphics_gRenderTargetManager.DestroyRenderTargets();
        BSGraphics_pContext->Flush();
        Data.renderWindow[auiIndex].swapChain->ResizeBuffers(0, 0, 0, DXGI_FORMAT_UNKNOWN, DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH);
        CreateSwapChainRenderTarget(auiIndex);
        BSGraphics_gRenderTargetManager.DestroyRenderTargets();
        if (BSGraphics_gRenderTargetManager_Create)
            BSGraphics_gRenderTargetManager_Create();

        Data.renderTargets[0].rtView = Data.renderWindow[auiIndex].swapChainRenderTarget.rtView;
        Data.renderTargets[0].srView = Data.renderWindow[auiIndex].swapChainRenderTarget.srView;
        Data.renderTargets[0].uaView = Data.renderWindow[auiIndex].swapChainRenderTarget.uaView;
        UpdateViewPort(state, 0, 0, false);
        state.Invalidate();
        (BSGraphics_pCurContext ? BSGraphics_pCurContext->lastDrawCallShadowState : BSGraphics_pDefaultContext->lastDrawCallShadowState).Invalidate();
        Data.fullScreen = bfullscreen;
        Data.renderWindow[auiIndex].width = width;
        Data.renderWindow[auiIndex].height = height;
    }
}
}   // namespace ns_BSGraphics_Renderer_WindowSizeChanged

// @f4 0x141d0b020  bsgraphics/win32/BSGraphicsRenderer.cpp:2730
namespace ns_BSGraphics_Renderer_UpdateViewPort {

namespace BSGraphics
{
    struct ViewData
    {
        struct { float left, right, top, bottom; } viewPort;
        struct { float minDepth, maxDepth; } viewDepthRange;
        __m128 viewUp, viewRight, viewDir;
        __m128 viewMat[4], projMat[4], viewProjMat[4], viewProjUnjittered[4];
        __m128 currentViewProjUnjittered[4], previousViewProjUnjittered[4], inv1stPersonProjMat[4];
    };
    class DomainShader;
    class HullShader;
    class PixelShader;
    class VertexShader;
    enum AlphaBlendAlphaToCoverage : int;
    enum AlphaBlendMode : int;
    enum AlphaBlendWriteMode : int;
    enum DepthStencilDepthMode : int;
    enum DepthStencilExtraMode : int;
    enum DepthStencilStencilMode : int;
    enum RasterStateCullMode : int;
    enum RasterStateDepthBiasMode : int;
    enum RasterStateFillMode : int;
    enum RasterStateScissorMode : int;
    enum SetRenderTargetMode : int;
    enum TextureAddressMode : int;
    enum TextureFilterMode : int;
    struct __declspec(align(16)) RendererShadowState
    {
        int uiDirty;
        int uiVSTextureDirty;
        int uiVSTextureStateDirty;
        int uiDSTextureDirty;
        int uiDSTextureStateDirty;
        int uiPSTextureDirty;
        int uiPSTextureStateDirty;
        int uiCSTextureDirty;
        int uiCSTextureStateDirty;
        int uiCSUAVDirty;
        bool bReadOnlyDepth;
        bool bReadOnlyStencil;
        bool UsesVertexIndexBuffer;
        int iRenderTargets[8];
        int iDepthStencil;
        int iDepthStencilSlice;
        int iCubeMapRenderTarget;
        int iCubeMapRenderTargetView;
        SetRenderTargetMode eSetRenderTargetMode[8];
        SetRenderTargetMode eSetDepthStencilMode;
        SetRenderTargetMode eSetCubeMapRenderTargetMode;
        int CurrentRenderTargetIndex;
        int CurrentDepthStencilTargetIndex;
        int CurrentCubeMapRenderTargetIndex;
        D3D11_VIEWPORT ViewPort;
        DepthStencilDepthMode eDepthStencilDepthMode;
        DepthStencilStencilMode eDepthStencilStencilMode;
        DepthStencilExtraMode eDepthStencilExMode;
        unsigned int uiStencilRef;
        RasterStateFillMode eRasterStateFillMode;
        RasterStateCullMode eRasterStateCullMode;
        RasterStateDepthBiasMode eRasterStateDepthBiasMode;
        RasterStateScissorMode eRasterStateScissorMode;
        AlphaBlendMode eAlphaBlendMode;
        AlphaBlendAlphaToCoverage eAlphaBlendAlphaToCoverage;
        AlphaBlendWriteMode eAlphaBlendWriteMode;
        bool bAlphaTestEnabled;
        float fAlphaTestRef;
        TextureAddressMode eVSTextureAddressMode[16];
        TextureFilterMode eVSTextureFilterMode[16];
        ID3D11ShaderResourceView* pVSTexture[16];
        unsigned int uiVSTextureMinLodMode[16];
        TextureAddressMode eDSTextureAddressMode[16];
        TextureFilterMode eDSTextureFilterMode[16];
        ID3D11ShaderResourceView* pDSTexture[16];
        unsigned int uiDSTextureMinLodMode[16];
        TextureAddressMode ePSTextureAddressMode[16];
        TextureFilterMode ePSTextureFilterMode[16];
        ID3D11ShaderResourceView* pPSTexture[16];
        unsigned int uiPSTextureMinLodMode[16];
        TextureAddressMode eCSTextureAddressMode[16];
        TextureFilterMode eCSTextureFilterMode[16];
        ID3D11ShaderResourceView* pCSTexture[16];
        unsigned int uiCSTextureMinLodMode[16];
        ID3D11UnorderedAccessView* pCSUAV[8];
        ID3D11Buffer* pVertexConstantBuffer[3];
        ID3D11Buffer* pPixelConstantBuffer[3];
        ID3D11Buffer* pDomainConstantBuffer[3];
        ID3D11Buffer* pHullConstantBuffer[3];
        unsigned __int64 uiVertexDesc;
        VertexShader* pCurrentVertexShader;
        DomainShader* pCurrentDomainShader;
        HullShader* pCurrentHullShader;
        PixelShader* pCurrentPixelShader;
        D3D_PRIMITIVE_TOPOLOGY eTopology;
        NiPoint3A PosAdjust;
        NiPoint3A PreviousPosAdjust;
        ViewData CameraData;
        float ClearColor[4];
        float PreviousClearColor[4];
        unsigned char ClearStencil;
    };

    struct ConstantGroup
    {
        ID3D11Buffer* buffer;
        float* data;
        bool dataIsCPUWorkBuffer;
    };

    template<unsigned int Techniques, unsigned int Materials, unsigned int Geometries>
    struct StageBuffers
    {
        ID3D11Buffer* technique[Techniques];
        ID3D11Buffer* material[Materials];
        ID3D11Buffer* geometry[Geometries];
    };

    class Context
    {
    public:
        ID3D11DeviceContext* deferredContext;
        ID3D11Buffer* shaderConstantBuffer[541];
        StageBuffers<20, 10, 28> vertexBuffers;
        StageBuffers<20, 10, 20> hullBuffers, domainBuffers;
        StageBuffers<36, 20, 40> pixelBuffers;
        StageBuffers<20, 20, 34> computeBuffers;
        ID3D11Buffer* alphaTestConstantBuffer;
        ID3D11Buffer* perFrameConstantBuffer;
        ID3D11Buffer* computeConstantBuffer;
        ID3D11Buffer* instanceTransformConstantBuffer;
        ConstantGroup miscConstantGroup;
        RendererShadowState shadowState;
    };


    class RenderTargetManager
    {
    public:
        unsigned int QCurrentRenderTargetWidth() const;
        unsigned int QCurrentRenderTargetHeight() const;
        unsigned int QCurrentCubeMapRenderTargetWidth() const;
        unsigned int QCurrentCubeMapRenderTargetHeight() const;
    };

    class Renderer
    {
    public:
        void UpdateViewPort(RendererShadowState&, unsigned int, unsigned int, bool);
    };
}

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;

// src: PC_PDB_2019 0x141d0b020
void BSGraphics::Renderer::UpdateViewPort(RendererShadowState& arShadowState, unsigned int aiWidth,
                                          unsigned int aiHeight, bool abForceMatchRenderTarget)
{
    float width, height;
    float widthScale = 1.0f;
    float heightScale = 1.0f;
    if (aiWidth) {
        width = static_cast<float>(aiWidth);
        height = static_cast<float>(aiHeight);
    } else {
        if (!abForceMatchRenderTarget) {
            widthScale = BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
            heightScale = BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
        }
        if (arShadowState.iCubeMapRenderTarget != -1) {
            width = static_cast<float>(BSGraphics_gRenderTargetManager.QCurrentCubeMapRenderTargetWidth());
            height = static_cast<float>(BSGraphics_gRenderTargetManager.QCurrentCubeMapRenderTargetHeight());
        } else {
            width = static_cast<float>(BSGraphics_gRenderTargetManager.QCurrentRenderTargetWidth());
            height = static_cast<float>(BSGraphics_gRenderTargetManager.QCurrentRenderTargetHeight());
        }
    }
    const RendererShadowState& current = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    const ViewData& camera = current.CameraData;
    arShadowState.ViewPort.TopLeftX = width * camera.viewPort.left;
    arShadowState.ViewPort.TopLeftY = (1.0f - camera.viewPort.top) * height;
    arShadowState.ViewPort.Width = (camera.viewPort.right - camera.viewPort.left) * width * widthScale;
    arShadowState.ViewPort.Height = (camera.viewPort.top - camera.viewPort.bottom) * height * heightScale;
    arShadowState.ViewPort.MinDepth = camera.viewDepthRange.minDepth;
    arShadowState.ViewPort.MaxDepth = camera.viewDepthRange.maxDepth;
    arShadowState.uiDirty |= 2;
}
}   // namespace ns_BSGraphics_Renderer_UpdateViewPort

// @f4 0x141d0b1b0  bsgraphics/win32/BSGraphicsRenderer.cpp:2226
namespace ns_BSGraphics_Renderer_CreateSwapChain {
class BSD3DResourceCreator;
namespace BSGraphics
{
    struct RendererShadowState;
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    enum Format : int { RGBA8 = DXGI_FORMAT_R8G8B8A8_UNORM };
    struct RenderTargetProperties
    {
        unsigned int uiWidth, uiHeight;
        Format eFormat;
        unsigned int uiMultiSample;
        bool bCopyable, bSupportUnorderedAccess, bAllowMipGeneration, bForceLinear;
        int iMipLevel;
        unsigned int uiTextureTarget;
        bool bEnableFastClear;
    };

    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
    };


    struct RendererSwapChainData { HWND hWnd; };
    void CreateSwapChainRenderTarget(unsigned int);
    class Renderer
    {
    public:
        unsigned int CreateSwapChain(RendererSwapChainData& aSCData, bool bCreateSwapChainRenderTarget);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

extern const IID GUID_54ec77fa_1377_44e6_8c32_88fd5f44c84c;  // IID_IDXGIDevice
extern const IID GUID_2411e7e1_12ac_4ccf_bd14_9798e8534dc0;  // IID_IDXGIAdapter
extern const IID GUID_7b7166ec_21c7_44ae_b21a_c9ae321ae369;  // IID_IDXGIFactory
extern ID3D11Device* BSGraphics_pDevice;
extern BSGraphics::RendererWindow* BSGraphics_pCurrentRenderWindow;

// src: PC_PDB_2019 0x141d0b1b0
unsigned int BSGraphics::Renderer::CreateSwapChain(RendererSwapChainData& aSCData, bool bCreateSwapChainRenderTarget)
{
    IDXGIDevice* pDXGIDevice;
    IDXGIAdapter* pDXGIAdapter;
    IDXGIFactory* pIDXGIFactory;
    BSGraphics_pDevice->QueryInterface(GUID_54ec77fa_1377_44e6_8c32_88fd5f44c84c, reinterpret_cast<void**>(&pDXGIDevice));
    pDXGIDevice->GetParent(GUID_2411e7e1_12ac_4ccf_bd14_9798e8534dc0, reinterpret_cast<void**>(&pDXGIAdapter));
    pDXGIAdapter->GetParent(GUID_7b7166ec_21c7_44ae_b21a_c9ae321ae369, reinterpret_cast<void**>(&pIDXGIFactory));

    DXGI_SWAP_CHAIN_DESC swapChainDesc;
    memset(&swapChainDesc, 0, sizeof(swapChainDesc));
    swapChainDesc.OutputWindow = aSCData.hWnd ? aSCData.hWnd : Data.renderWindow[0].window;
    RECT rect;
    GetClientRect(swapChainDesc.OutputWindow, &rect);
    swapChainDesc.BufferDesc.Width = rect.right;
    swapChainDesc.BufferDesc.Height = rect.bottom;
    swapChainDesc.BufferCount = 2;
    swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    swapChainDesc.BufferDesc.RefreshRate = Data.actualRefreshRate;
    swapChainDesc.BufferUsage = DXGI_USAGE_SHADER_INPUT | DXGI_USAGE_RENDER_TARGET_OUTPUT | DXGI_USAGE_UNORDERED_ACCESS;
    swapChainDesc.SampleDesc.Count = 1;
    swapChainDesc.SampleDesc.Quality = 0;
    swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_SEQUENTIAL;
    swapChainDesc.Windowed = !Data.appFullScreen;
    swapChainDesc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

    unsigned int index;
    for (index = 0; index < 32; ++index) {
        if (!Data.renderWindow[index].swapChain) {
            if (SUCCEEDED(pIDXGIFactory->CreateSwapChain(BSGraphics_pDevice, &swapChainDesc, &Data.renderWindow[index].swapChain))) {
                Data.renderWindow[index].window = aSCData.hWnd;
                GetWindowRect(aSCData.hWnd, &rect);
                Data.renderWindow[index].width = rect.right - rect.left;
                Data.renderWindow[index].height = rect.bottom - rect.top;
                break;
            }
            Data.renderWindow[index].swapChain = 0;
        }
    }
    if (bCreateSwapChainRenderTarget) {
        BSGraphics_pCurrentRenderWindow = &Data.renderWindow[index];
        CreateSwapChainRenderTarget(index);
    }
    pIDXGIFactory->MakeWindowAssociation(Data.renderWindow[index].window, DXGI_MWA_NO_ALT_ENTER | DXGI_MWA_NO_WINDOW_CHANGES);
    pDXGIAdapter->Release();
    pIDXGIFactory->Release();
    return index;
}
}   // namespace ns_BSGraphics_Renderer_CreateSwapChain

// @f4 0x141d0b390  bsgraphics/win32/BSGraphicsRenderer.cpp:2777
namespace ns_BSGraphics_Renderer_Lock {
struct Renderer;

struct Renderer
{
    uint8_t pad0[0x2590];
    unsigned char m2590; // +0x2590
    void Lock();
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);

void Renderer::Lock()
{
    EnterCriticalSection(&m2590);
}
}   // namespace ns_BSGraphics_Renderer_Lock

// @f4 0x141d0b3b0  bsgraphics/win32/BSGraphicsRenderer.cpp:2789
namespace ns_BSGraphics_Renderer_Unlock {
struct Renderer;

struct Renderer
{
    uint8_t pad0[0x2590];
    unsigned char m2590; // +0x2590
    void Unlock();
};

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void Renderer::Unlock()
{
    LeaveCriticalSection(&m2590);
}
}   // namespace ns_BSGraphics_Renderer_Unlock

// @f4 0x141d0b3d0  bsgraphics/win32/BSGraphicsRenderer.cpp:2801
bool BSGraphics_Renderer_TryLock(uint64_t self)
{
    const uint32_t callResult1 = static_cast<uint32_t>(TryEnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>((self + 0x2590))));
    return callResult1 != 0;
}

// @f4 0x141d0b400  bsgraphics/win32/BSGraphicsRenderer.cpp:2814
// Always false (a trivial override).
bool BSGraphics_Renderer_TryUnlockForDebugGeometry()
{
    return false;
}

// @f4 0x141d0b410  bsgraphics/win32/BSGraphicsRenderer.cpp:2829
// Does nothing (an empty override or callback).
void BSGraphics_Renderer_LockForDebugGeometry()
{
}

// @f4 0x141d0b420  bsgraphics/win32/BSGraphicsRenderer.cpp:2839
namespace ns_BSGraphics_Renderer_Begin {

class BSD3DResourceCreator;

namespace BSGraphics
{
    struct ViewData
    {
        struct { float left, right, top, bottom; } viewPort;
        struct { float minDepth, maxDepth; } viewDepthRange;
        __m128 viewUp, viewRight, viewDir;
        __m128 viewMat[4], projMat[4], viewProjMat[4], viewProjUnjittered[4];
        __m128 currentViewProjUnjittered[4], previousViewProjUnjittered[4], inv1stPersonProjMat[4];
    };
    class DomainShader;
    class HullShader;
    class PixelShader;
    class VertexShader;
    enum AlphaBlendAlphaToCoverage : int;
    enum AlphaBlendMode : int;
    enum AlphaBlendWriteMode : int;
    enum DepthStencilDepthMode : int;
    enum DepthStencilExtraMode : int;
    enum DepthStencilStencilMode : int;
    enum RasterStateCullMode : int;
    enum RasterStateDepthBiasMode : int;
    enum RasterStateFillMode : int;
    enum RasterStateScissorMode : int;
    enum SetRenderTargetMode : int;
    enum TextureAddressMode : int;
    enum TextureFilterMode : int;
    struct __declspec(align(16)) RendererShadowState
    {
        void Invalidate();
        int uiDirty;
        int uiVSTextureDirty;
        int uiVSTextureStateDirty;
        int uiDSTextureDirty;
        int uiDSTextureStateDirty;
        int uiPSTextureDirty;
        int uiPSTextureStateDirty;
        int uiCSTextureDirty;
        int uiCSTextureStateDirty;
        int uiCSUAVDirty;
        bool bReadOnlyDepth;
        bool bReadOnlyStencil;
        bool UsesVertexIndexBuffer;
        int iRenderTargets[8];
        int iDepthStencil;
        int iDepthStencilSlice;
        int iCubeMapRenderTarget;
        int iCubeMapRenderTargetView;
        SetRenderTargetMode eSetRenderTargetMode[8];
        SetRenderTargetMode eSetDepthStencilMode;
        SetRenderTargetMode eSetCubeMapRenderTargetMode;
        int CurrentRenderTargetIndex;
        int CurrentDepthStencilTargetIndex;
        int CurrentCubeMapRenderTargetIndex;
        D3D11_VIEWPORT ViewPort;
        DepthStencilDepthMode eDepthStencilDepthMode;
        DepthStencilStencilMode eDepthStencilStencilMode;
        DepthStencilExtraMode eDepthStencilExMode;
        unsigned int uiStencilRef;
        RasterStateFillMode eRasterStateFillMode;
        RasterStateCullMode eRasterStateCullMode;
        RasterStateDepthBiasMode eRasterStateDepthBiasMode;
        RasterStateScissorMode eRasterStateScissorMode;
        AlphaBlendMode eAlphaBlendMode;
        AlphaBlendAlphaToCoverage eAlphaBlendAlphaToCoverage;
        AlphaBlendWriteMode eAlphaBlendWriteMode;
        bool bAlphaTestEnabled;
        float fAlphaTestRef;
        TextureAddressMode eVSTextureAddressMode[16];
        TextureFilterMode eVSTextureFilterMode[16];
        ID3D11ShaderResourceView* pVSTexture[16];
        unsigned int uiVSTextureMinLodMode[16];
        TextureAddressMode eDSTextureAddressMode[16];
        TextureFilterMode eDSTextureFilterMode[16];
        ID3D11ShaderResourceView* pDSTexture[16];
        unsigned int uiDSTextureMinLodMode[16];
        TextureAddressMode ePSTextureAddressMode[16];
        TextureFilterMode ePSTextureFilterMode[16];
        ID3D11ShaderResourceView* pPSTexture[16];
        unsigned int uiPSTextureMinLodMode[16];
        TextureAddressMode eCSTextureAddressMode[16];
        TextureFilterMode eCSTextureFilterMode[16];
        ID3D11ShaderResourceView* pCSTexture[16];
        unsigned int uiCSTextureMinLodMode[16];
        ID3D11UnorderedAccessView* pCSUAV[8];
        ID3D11Buffer* pVertexConstantBuffer[3];
        ID3D11Buffer* pPixelConstantBuffer[3];
        ID3D11Buffer* pDomainConstantBuffer[3];
        ID3D11Buffer* pHullConstantBuffer[3];
        unsigned __int64 uiVertexDesc;
        VertexShader* pCurrentVertexShader;
        DomainShader* pCurrentDomainShader;
        HullShader* pCurrentHullShader;
        PixelShader* pCurrentPixelShader;
        D3D_PRIMITIVE_TOPOLOGY eTopology;
        NiPoint3A PosAdjust;
        NiPoint3A PreviousPosAdjust;
        ViewData CameraData;
        float ClearColor[4];
        float PreviousClearColor[4];
        unsigned char ClearStencil;
    };

    struct ConstantGroup
    {
        ID3D11Buffer* buffer;
        float* data;
        bool dataIsCPUWorkBuffer;
    };

    template<unsigned int Techniques, unsigned int Materials, unsigned int Geometries>
    struct StageBuffers
    {
        ID3D11Buffer* technique[Techniques];
        ID3D11Buffer* material[Materials];
        ID3D11Buffer* geometry[Geometries];
    };

    class Context
    {
    public:
        ID3D11DeviceContext* deferredContext;
        ID3D11Buffer* shaderConstantBuffer[541];
        StageBuffers<20, 10, 28> vertexBuffers;
        StageBuffers<20, 10, 20> hullBuffers, domainBuffers;
        StageBuffers<36, 20, 40> pixelBuffers;
        StageBuffers<20, 20, 34> computeBuffers;
        ID3D11Buffer* alphaTestConstantBuffer;
        ID3D11Buffer* perFrameConstantBuffer;
        ID3D11Buffer* computeConstantBuffer;
        ID3D11Buffer* instanceTransformConstantBuffer;
        ConstantGroup miscConstantGroup;
        RendererShadowState shadowState;
        RendererShadowState lastDrawCallShadowState;
    };
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    enum Format : int { RGBA8 = DXGI_FORMAT_R8G8B8A8_UNORM };
    struct RenderTargetProperties
    {
        unsigned int uiWidth, uiHeight;
        Format eFormat;
        unsigned int uiMultiSample;
        bool bCopyable, bSupportUnorderedAccess, bAllowMipGeneration, bForceLinear;
        int iMipLevel;
        unsigned int uiTextureTarget;
        bool bEnableFastClear;
    };

    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
    };


    class Renderer
    {
    public:
        void Begin(unsigned int auiSwapChain);
        void UpdatePendingBufferStatus();
        void WindowSizeChanged(unsigned int);
        void ResetWindow(unsigned int);
        void SetPerFrameConstants();
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}


class BSD3DResourceCreator
{
public:
    void FrameUpdate(ID3D11DeviceContext*);
};
namespace BSGraphics
{
    class RenderTargetManager
    {
    public:
        void SetFrameBufferProperties(const RenderTargetProperties&);
    };
}
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern ID3D11DeviceContext* BSGraphics_pImmediateContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern unsigned int BSGraphics_gState_uiFrameCount, BSGraphics_FrameIndex;
extern bool BSGraphics_gState_bInsideFrame;
extern BSGraphics::RendererWindow* BSGraphics_pCurrentRenderWindow;
extern unsigned int BSGraphics_ZPrePassDrawDataCount, BSGraphics_FPZPrePassDrawDataCount, BSGraphics_AlphaTestZPrePassDrawDataCount, BSGraphics_FPAlphaTestZPrePassDrawDataCount, BSGraphics_MergeInstancedZPrePassDrawDataCount, BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount;

// src: PC_PDB_2019 0x141d0b420
void BSGraphics::Renderer::Begin(unsigned int auiSwapChain)
{
    UpdatePendingBufferStatus();
    Data.resourceCreator->FrameUpdate(BSGraphics_pImmediateContext);
    BOOL isFullScreen = FALSE;
    if (Data.renderWindow[0].swapChain)
        Data.renderWindow[0].swapChain->GetFullscreenState(&isFullScreen, 0);
    HWND foreground = GetForegroundWindow();
    if (Data.requestWindowSizeChange) {
        bool borderless = Data.borderlessWindow;
        bool fullScreen = Data.appFullScreen;
        unsigned int height = Data.newHeight;
        unsigned int width = Data.newWidth;
        Data.requestWindowSizeChange = false;
        WindowSizeChanged(0);
        Data.renderWindow[0].height = height;
        Data.renderWindow[0].width = width;
        Data.appFullScreen = fullScreen;
        Data.borderlessWindow = borderless;
        ResetWindow(0);
    } else if (Data.appFullScreen && !isFullScreen && foreground == Data.renderWindow[0].window) {
        ResetWindow(0);
    }
    ++BSGraphics_gState_uiFrameCount;
    BSGraphics_gState_bInsideFrame = true;
    BSGraphics_pContext->ClearState();
    (BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState).Invalidate();
    (BSGraphics_pCurContext ? BSGraphics_pCurContext->lastDrawCallShadowState : BSGraphics_pDefaultContext->lastDrawCallShadowState).Invalidate();
    BSGraphics_pCurrentRenderWindow = Data.renderWindow[auiSwapChain].swapChain ? &Data.renderWindow[auiSwapChain] : &Data.renderWindow[0];
    Data.renderTargets[0].rtView = BSGraphics_pCurrentRenderWindow->swapChainRenderTarget.rtView;
    Data.renderTargets[0].srView = BSGraphics_pCurrentRenderWindow->swapChainRenderTarget.srView;
    Data.renderTargets[0].uaView = BSGraphics_pCurrentRenderWindow->swapChainRenderTarget.uaView;
    RECT rect;
    GetClientRect(BSGraphics_pCurrentRenderWindow->window, &rect);
    RenderTargetProperties props;
    props.uiHeight = rect.bottom;
    props.uiWidth = rect.right;


    props.bCopyable = false;
    props.bSupportUnorderedAccess = true;
    props.eFormat = RGBA8;
    props.uiMultiSample = 0;
    BSGraphics_gRenderTargetManager.SetFrameBufferProperties(props);
    SetPerFrameConstants();
    BSGraphics_ZPrePassDrawDataCount = 0;
    BSGraphics_FPZPrePassDrawDataCount = 0;
    BSGraphics_AlphaTestZPrePassDrawDataCount = 0;
    BSGraphics_FPAlphaTestZPrePassDrawDataCount = 0;
    BSGraphics_MergeInstancedZPrePassDrawDataCount = 0;
    BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount = 0;
    if (++BSGraphics_FrameIndex == 5)
        BSGraphics_FrameIndex = 0;
}
}   // namespace ns_BSGraphics_Renderer_Begin

// @f4 0x141d0b670  bsgraphics/win32/BSGraphicsRenderer.cpp:2910
namespace ns_BSGraphics_Renderer_End {
extern int (__stdcall *imp_SwitchToThread)(void);

class IDXGISwapChain
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void GetPrivateData();
    virtual void GetParent();
    virtual void GetDevice();
    virtual long Present(uint32_t syncInterval, uint32_t flags);
};

struct Renderer
{
    char pad[0x18];
    IDXGISwapChain* swapChain;
};

struct Window
{
    char pad[0x40];
    uint32_t syncInterval;
};

extern Renderer* BSGraphics_pCurrentRenderWindow;
extern Window* BSGraphics_pData;
extern uint32_t BSGraphics_gState_PresentFlag;
extern uint32_t BSGraphics_PresentBarrier;
extern uint8_t BSGraphics_gState_bInsideFrame;

void BSSystemMonitor_StopTimer(int index) throw();
void BSSystemMonitor_StartTimer(int index) throw();

void BSGraphics_Renderer_End(uint8_t* skip)
{
    BSSystemMonitor_StopTimer(1);
    BSSystemMonitor_StartTimer(2);
    if (*skip == 0)
    {
        BSGraphics_PresentBarrier = 1;
        long hr = BSGraphics_pCurrentRenderWindow->swapChain->Present(BSGraphics_pData->syncInterval, BSGraphics_gState_PresentFlag);
        if (BSGraphics_gState_PresentFlag == 8 && hr == (long)0x887a000a)
        {
            do
            {
                imp_SwitchToThread();
                hr = BSGraphics_pCurrentRenderWindow->swapChain->Present(BSGraphics_pData->syncInterval, BSGraphics_gState_PresentFlag);
            } while (hr == (long)0x887a000a);
        }
        BSGraphics_PresentBarrier = 0;
    }
    else
    {
        *skip = 0;
    }
    BSSystemMonitor_StopTimer(2);
    BSSystemMonitor_StartTimer(1);
    BSGraphics_gState_bInsideFrame = 0;
}
}   // namespace ns_BSGraphics_Renderer_End

// @f4 0x141d0b760  bsgraphics/win32/BSGraphicsRenderer.cpp:2969
namespace ns_BSGraphics_Renderer_Flush {
void BSGraphics_SetDirtyStates(unsigned char, int);

void BSGraphics_Renderer_Flush()
{
    BSGraphics_SetDirtyStates(1, 0);
}
}   // namespace ns_BSGraphics_Renderer_Flush

// @f4 0x141d0b770  bsgraphics/win32/BSGraphicsRenderer.cpp:2987
namespace ns_BSGraphics_Renderer_SetClearColor {
namespace BSGraphics {
struct ClearColor {
    float r, g, b, a;
};

struct RenderTargetState {
    char targetSettings[0x8e0];
    ClearColor current, previous;
};

struct RenderContext {
    char renderSettings[0x1b70];
    RenderTargetState targets;
};

class Renderer {
public:
    void SetClearColor(float r, float g, float b, float a);
};
}

extern __declspec(thread) BSGraphics::RenderContext* BSGraphics_pCurContext;
extern BSGraphics::RenderContext* BSGraphics_pDefaultContext;

// src: PC_PDB_2019 0x141d0b770
void BSGraphics::Renderer::SetClearColor(float r, float g, float b, float a)
{
    RenderTargetState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->targets : BSGraphics_pDefaultContext->targets;
    state.previous.r = state.current.r;
    state.previous.g = state.current.g;
    state.current.r = r;
    state.current.g = g;
    state.previous.b = state.current.b;
    state.previous.a = state.current.a;
    state.current.b = b;
    state.current.a = a;
}
}   // namespace ns_BSGraphics_Renderer_SetClearColor

// @f4 0x141d0b800  bsgraphics/win32/BSGraphicsRenderer.cpp:3003
namespace ns_BSGraphics_Renderer_RestorePreviousClearColor {
// The clear colour the renderer restores after a pass, and the copy saved before it.
namespace BSGraphics
{
struct ClearColor
{
    unsigned int r;   // 00
    unsigned int g;   // 04
    unsigned int b;   // 08
    unsigned int a;   // 0c
};

// Renderer state block holding the live clear colour and the previous one.
struct ClearColorState
{
    unsigned int unk0000, unk0004, unk0008, unk000c, unk0010, unk0014, unk0018, unk001c, unk0020, unk0024, unk0028, unk002c;
    unsigned int unk0030, unk0034, unk0038, unk003c, unk0040, unk0044, unk0048, unk004c, unk0050, unk0054, unk0058, unk005c;
    unsigned int unk0060, unk0064, unk0068, unk006c, unk0070, unk0074, unk0078, unk007c, unk0080, unk0084, unk0088, unk008c;
    unsigned int unk0090, unk0094, unk0098, unk009c, unk00a0, unk00a4, unk00a8, unk00ac, unk00b0, unk00b4, unk00b8, unk00bc;
    unsigned int unk00c0, unk00c4, unk00c8, unk00cc, unk00d0, unk00d4, unk00d8, unk00dc, unk00e0, unk00e4, unk00e8, unk00ec;
    unsigned int unk00f0, unk00f4, unk00f8, unk00fc, unk0100, unk0104, unk0108, unk010c, unk0110, unk0114, unk0118, unk011c;
    unsigned int unk0120, unk0124, unk0128, unk012c, unk0130, unk0134, unk0138, unk013c, unk0140, unk0144, unk0148, unk014c;
    unsigned int unk0150, unk0154, unk0158, unk015c, unk0160, unk0164, unk0168, unk016c, unk0170, unk0174, unk0178, unk017c;
    unsigned int unk0180, unk0184, unk0188, unk018c, unk0190, unk0194, unk0198, unk019c, unk01a0, unk01a4, unk01a8, unk01ac;
    unsigned int unk01b0, unk01b4, unk01b8, unk01bc, unk01c0, unk01c4, unk01c8, unk01cc, unk01d0, unk01d4, unk01d8, unk01dc;
    unsigned int unk01e0, unk01e4, unk01e8, unk01ec, unk01f0, unk01f4, unk01f8, unk01fc, unk0200, unk0204, unk0208, unk020c;
    unsigned int unk0210, unk0214, unk0218, unk021c, unk0220, unk0224, unk0228, unk022c, unk0230, unk0234, unk0238, unk023c;
    unsigned int unk0240, unk0244, unk0248, unk024c, unk0250, unk0254, unk0258, unk025c, unk0260, unk0264, unk0268, unk026c;
    unsigned int unk0270, unk0274, unk0278, unk027c, unk0280, unk0284, unk0288, unk028c, unk0290, unk0294, unk0298, unk029c;
    unsigned int unk02a0, unk02a4, unk02a8, unk02ac, unk02b0, unk02b4, unk02b8, unk02bc, unk02c0, unk02c4, unk02c8, unk02cc;
    unsigned int unk02d0, unk02d4, unk02d8, unk02dc, unk02e0, unk02e4, unk02e8, unk02ec, unk02f0, unk02f4, unk02f8, unk02fc;
    unsigned int unk0300, unk0304, unk0308, unk030c, unk0310, unk0314, unk0318, unk031c, unk0320, unk0324, unk0328, unk032c;
    unsigned int unk0330, unk0334, unk0338, unk033c, unk0340, unk0344, unk0348, unk034c, unk0350, unk0354, unk0358, unk035c;
    unsigned int unk0360, unk0364, unk0368, unk036c, unk0370, unk0374, unk0378, unk037c, unk0380, unk0384, unk0388, unk038c;
    unsigned int unk0390, unk0394, unk0398, unk039c, unk03a0, unk03a4, unk03a8, unk03ac, unk03b0, unk03b4, unk03b8, unk03bc;
    unsigned int unk03c0, unk03c4, unk03c8, unk03cc, unk03d0, unk03d4, unk03d8, unk03dc, unk03e0, unk03e4, unk03e8, unk03ec;
    unsigned int unk03f0, unk03f4, unk03f8, unk03fc, unk0400, unk0404, unk0408, unk040c, unk0410, unk0414, unk0418, unk041c;
    unsigned int unk0420, unk0424, unk0428, unk042c, unk0430, unk0434, unk0438, unk043c, unk0440, unk0444, unk0448, unk044c;
    unsigned int unk0450, unk0454, unk0458, unk045c, unk0460, unk0464, unk0468, unk046c, unk0470, unk0474, unk0478, unk047c;
    unsigned int unk0480, unk0484, unk0488, unk048c, unk0490, unk0494, unk0498, unk049c, unk04a0, unk04a4, unk04a8, unk04ac;
    unsigned int unk04b0, unk04b4, unk04b8, unk04bc, unk04c0, unk04c4, unk04c8, unk04cc, unk04d0, unk04d4, unk04d8, unk04dc;
    unsigned int unk04e0, unk04e4, unk04e8, unk04ec, unk04f0, unk04f4, unk04f8, unk04fc, unk0500, unk0504, unk0508, unk050c;
    unsigned int unk0510, unk0514, unk0518, unk051c, unk0520, unk0524, unk0528, unk052c, unk0530, unk0534, unk0538, unk053c;
    unsigned int unk0540, unk0544, unk0548, unk054c, unk0550, unk0554, unk0558, unk055c, unk0560, unk0564, unk0568, unk056c;
    unsigned int unk0570, unk0574, unk0578, unk057c, unk0580, unk0584, unk0588, unk058c, unk0590, unk0594, unk0598, unk059c;
    unsigned int unk05a0, unk05a4, unk05a8, unk05ac, unk05b0, unk05b4, unk05b8, unk05bc, unk05c0, unk05c4, unk05c8, unk05cc;
    unsigned int unk05d0, unk05d4, unk05d8, unk05dc, unk05e0, unk05e4, unk05e8, unk05ec, unk05f0, unk05f4, unk05f8, unk05fc;
    unsigned int unk0600, unk0604, unk0608, unk060c, unk0610, unk0614, unk0618, unk061c, unk0620, unk0624, unk0628, unk062c;
    unsigned int unk0630, unk0634, unk0638, unk063c, unk0640, unk0644, unk0648, unk064c, unk0650, unk0654, unk0658, unk065c;
    unsigned int unk0660, unk0664, unk0668, unk066c, unk0670, unk0674, unk0678, unk067c, unk0680, unk0684, unk0688, unk068c;
    unsigned int unk0690, unk0694, unk0698, unk069c, unk06a0, unk06a4, unk06a8, unk06ac, unk06b0, unk06b4, unk06b8, unk06bc;
    unsigned int unk06c0, unk06c4, unk06c8, unk06cc, unk06d0, unk06d4, unk06d8, unk06dc, unk06e0, unk06e4, unk06e8, unk06ec;
    unsigned int unk06f0, unk06f4, unk06f8, unk06fc, unk0700, unk0704, unk0708, unk070c, unk0710, unk0714, unk0718, unk071c;
    unsigned int unk0720, unk0724, unk0728, unk072c, unk0730, unk0734, unk0738, unk073c, unk0740, unk0744, unk0748, unk074c;
    unsigned int unk0750, unk0754, unk0758, unk075c, unk0760, unk0764, unk0768, unk076c, unk0770, unk0774, unk0778, unk077c;
    unsigned int unk0780, unk0784, unk0788, unk078c, unk0790, unk0794, unk0798, unk079c, unk07a0, unk07a4, unk07a8, unk07ac;
    unsigned int unk07b0, unk07b4, unk07b8, unk07bc, unk07c0, unk07c4, unk07c8, unk07cc, unk07d0, unk07d4, unk07d8, unk07dc;
    unsigned int unk07e0, unk07e4, unk07e8, unk07ec, unk07f0, unk07f4, unk07f8, unk07fc, unk0800, unk0804, unk0808, unk080c;
    unsigned int unk0810, unk0814, unk0818, unk081c, unk0820, unk0824, unk0828, unk082c, unk0830, unk0834, unk0838, unk083c;
    unsigned int unk0840, unk0844, unk0848, unk084c, unk0850, unk0854, unk0858, unk085c, unk0860, unk0864, unk0868, unk086c;
    unsigned int unk0870, unk0874, unk0878, unk087c, unk0880, unk0884, unk0888, unk088c, unk0890, unk0894, unk0898, unk089c;
    unsigned int unk08a0, unk08a4, unk08a8, unk08ac, unk08b0, unk08b4, unk08b8, unk08bc, unk08c0, unk08c4, unk08c8, unk08cc;
    unsigned int unk08d0, unk08d4, unk08d8, unk08dc;
    ClearColor m_clearColor;          // 08e0
    ClearColor m_previousClearColor;  // 08f0
};

// Data block of the renderer; the state sits at 1b60.
struct RendererData
{
    unsigned int unk0000, unk0004, unk0008, unk000c, unk0010, unk0014, unk0018, unk001c, unk0020, unk0024, unk0028, unk002c;
    unsigned int unk0030, unk0034, unk0038, unk003c, unk0040, unk0044, unk0048, unk004c, unk0050, unk0054, unk0058, unk005c;
    unsigned int unk0060, unk0064, unk0068, unk006c, unk0070, unk0074, unk0078, unk007c, unk0080, unk0084, unk0088, unk008c;
    unsigned int unk0090, unk0094, unk0098, unk009c, unk00a0, unk00a4, unk00a8, unk00ac, unk00b0, unk00b4, unk00b8, unk00bc;
    unsigned int unk00c0, unk00c4, unk00c8, unk00cc, unk00d0, unk00d4, unk00d8, unk00dc, unk00e0, unk00e4, unk00e8, unk00ec;
    unsigned int unk00f0, unk00f4, unk00f8, unk00fc, unk0100, unk0104, unk0108, unk010c, unk0110, unk0114, unk0118, unk011c;
    unsigned int unk0120, unk0124, unk0128, unk012c, unk0130, unk0134, unk0138, unk013c, unk0140, unk0144, unk0148, unk014c;
    unsigned int unk0150, unk0154, unk0158, unk015c, unk0160, unk0164, unk0168, unk016c, unk0170, unk0174, unk0178, unk017c;
    unsigned int unk0180, unk0184, unk0188, unk018c, unk0190, unk0194, unk0198, unk019c, unk01a0, unk01a4, unk01a8, unk01ac;
    unsigned int unk01b0, unk01b4, unk01b8, unk01bc, unk01c0, unk01c4, unk01c8, unk01cc, unk01d0, unk01d4, unk01d8, unk01dc;
    unsigned int unk01e0, unk01e4, unk01e8, unk01ec, unk01f0, unk01f4, unk01f8, unk01fc, unk0200, unk0204, unk0208, unk020c;
    unsigned int unk0210, unk0214, unk0218, unk021c, unk0220, unk0224, unk0228, unk022c, unk0230, unk0234, unk0238, unk023c;
    unsigned int unk0240, unk0244, unk0248, unk024c, unk0250, unk0254, unk0258, unk025c, unk0260, unk0264, unk0268, unk026c;
    unsigned int unk0270, unk0274, unk0278, unk027c, unk0280, unk0284, unk0288, unk028c, unk0290, unk0294, unk0298, unk029c;
    unsigned int unk02a0, unk02a4, unk02a8, unk02ac, unk02b0, unk02b4, unk02b8, unk02bc, unk02c0, unk02c4, unk02c8, unk02cc;
    unsigned int unk02d0, unk02d4, unk02d8, unk02dc, unk02e0, unk02e4, unk02e8, unk02ec, unk02f0, unk02f4, unk02f8, unk02fc;
    unsigned int unk0300, unk0304, unk0308, unk030c, unk0310, unk0314, unk0318, unk031c, unk0320, unk0324, unk0328, unk032c;
    unsigned int unk0330, unk0334, unk0338, unk033c, unk0340, unk0344, unk0348, unk034c, unk0350, unk0354, unk0358, unk035c;
    unsigned int unk0360, unk0364, unk0368, unk036c, unk0370, unk0374, unk0378, unk037c, unk0380, unk0384, unk0388, unk038c;
    unsigned int unk0390, unk0394, unk0398, unk039c, unk03a0, unk03a4, unk03a8, unk03ac, unk03b0, unk03b4, unk03b8, unk03bc;
    unsigned int unk03c0, unk03c4, unk03c8, unk03cc, unk03d0, unk03d4, unk03d8, unk03dc, unk03e0, unk03e4, unk03e8, unk03ec;
    unsigned int unk03f0, unk03f4, unk03f8, unk03fc, unk0400, unk0404, unk0408, unk040c, unk0410, unk0414, unk0418, unk041c;
    unsigned int unk0420, unk0424, unk0428, unk042c, unk0430, unk0434, unk0438, unk043c, unk0440, unk0444, unk0448, unk044c;
    unsigned int unk0450, unk0454, unk0458, unk045c, unk0460, unk0464, unk0468, unk046c, unk0470, unk0474, unk0478, unk047c;
    unsigned int unk0480, unk0484, unk0488, unk048c, unk0490, unk0494, unk0498, unk049c, unk04a0, unk04a4, unk04a8, unk04ac;
    unsigned int unk04b0, unk04b4, unk04b8, unk04bc, unk04c0, unk04c4, unk04c8, unk04cc, unk04d0, unk04d4, unk04d8, unk04dc;
    unsigned int unk04e0, unk04e4, unk04e8, unk04ec, unk04f0, unk04f4, unk04f8, unk04fc, unk0500, unk0504, unk0508, unk050c;
    unsigned int unk0510, unk0514, unk0518, unk051c, unk0520, unk0524, unk0528, unk052c, unk0530, unk0534, unk0538, unk053c;
    unsigned int unk0540, unk0544, unk0548, unk054c, unk0550, unk0554, unk0558, unk055c, unk0560, unk0564, unk0568, unk056c;
    unsigned int unk0570, unk0574, unk0578, unk057c, unk0580, unk0584, unk0588, unk058c, unk0590, unk0594, unk0598, unk059c;
    unsigned int unk05a0, unk05a4, unk05a8, unk05ac, unk05b0, unk05b4, unk05b8, unk05bc, unk05c0, unk05c4, unk05c8, unk05cc;
    unsigned int unk05d0, unk05d4, unk05d8, unk05dc, unk05e0, unk05e4, unk05e8, unk05ec, unk05f0, unk05f4, unk05f8, unk05fc;
    unsigned int unk0600, unk0604, unk0608, unk060c, unk0610, unk0614, unk0618, unk061c, unk0620, unk0624, unk0628, unk062c;
    unsigned int unk0630, unk0634, unk0638, unk063c, unk0640, unk0644, unk0648, unk064c, unk0650, unk0654, unk0658, unk065c;
    unsigned int unk0660, unk0664, unk0668, unk066c, unk0670, unk0674, unk0678, unk067c, unk0680, unk0684, unk0688, unk068c;
    unsigned int unk0690, unk0694, unk0698, unk069c, unk06a0, unk06a4, unk06a8, unk06ac, unk06b0, unk06b4, unk06b8, unk06bc;
    unsigned int unk06c0, unk06c4, unk06c8, unk06cc, unk06d0, unk06d4, unk06d8, unk06dc, unk06e0, unk06e4, unk06e8, unk06ec;
    unsigned int unk06f0, unk06f4, unk06f8, unk06fc, unk0700, unk0704, unk0708, unk070c, unk0710, unk0714, unk0718, unk071c;
    unsigned int unk0720, unk0724, unk0728, unk072c, unk0730, unk0734, unk0738, unk073c, unk0740, unk0744, unk0748, unk074c;
    unsigned int unk0750, unk0754, unk0758, unk075c, unk0760, unk0764, unk0768, unk076c, unk0770, unk0774, unk0778, unk077c;
    unsigned int unk0780, unk0784, unk0788, unk078c, unk0790, unk0794, unk0798, unk079c, unk07a0, unk07a4, unk07a8, unk07ac;
    unsigned int unk07b0, unk07b4, unk07b8, unk07bc, unk07c0, unk07c4, unk07c8, unk07cc, unk07d0, unk07d4, unk07d8, unk07dc;
    unsigned int unk07e0, unk07e4, unk07e8, unk07ec, unk07f0, unk07f4, unk07f8, unk07fc, unk0800, unk0804, unk0808, unk080c;
    unsigned int unk0810, unk0814, unk0818, unk081c, unk0820, unk0824, unk0828, unk082c, unk0830, unk0834, unk0838, unk083c;
    unsigned int unk0840, unk0844, unk0848, unk084c, unk0850, unk0854, unk0858, unk085c, unk0860, unk0864, unk0868, unk086c;
    unsigned int unk0870, unk0874, unk0878, unk087c, unk0880, unk0884, unk0888, unk088c, unk0890, unk0894, unk0898, unk089c;
    unsigned int unk08a0, unk08a4, unk08a8, unk08ac, unk08b0, unk08b4, unk08b8, unk08bc, unk08c0, unk08c4, unk08c8, unk08cc;
    unsigned int unk08d0, unk08d4, unk08d8, unk08dc, unk08e0, unk08e4, unk08e8, unk08ec, unk08f0, unk08f4, unk08f8, unk08fc;
    unsigned int unk0900, unk0904, unk0908, unk090c, unk0910, unk0914, unk0918, unk091c, unk0920, unk0924, unk0928, unk092c;
    unsigned int unk0930, unk0934, unk0938, unk093c, unk0940, unk0944, unk0948, unk094c, unk0950, unk0954, unk0958, unk095c;
    unsigned int unk0960, unk0964, unk0968, unk096c, unk0970, unk0974, unk0978, unk097c, unk0980, unk0984, unk0988, unk098c;
    unsigned int unk0990, unk0994, unk0998, unk099c, unk09a0, unk09a4, unk09a8, unk09ac, unk09b0, unk09b4, unk09b8, unk09bc;
    unsigned int unk09c0, unk09c4, unk09c8, unk09cc, unk09d0, unk09d4, unk09d8, unk09dc, unk09e0, unk09e4, unk09e8, unk09ec;
    unsigned int unk09f0, unk09f4, unk09f8, unk09fc, unk0a00, unk0a04, unk0a08, unk0a0c, unk0a10, unk0a14, unk0a18, unk0a1c;
    unsigned int unk0a20, unk0a24, unk0a28, unk0a2c, unk0a30, unk0a34, unk0a38, unk0a3c, unk0a40, unk0a44, unk0a48, unk0a4c;
    unsigned int unk0a50, unk0a54, unk0a58, unk0a5c, unk0a60, unk0a64, unk0a68, unk0a6c, unk0a70, unk0a74, unk0a78, unk0a7c;
    unsigned int unk0a80, unk0a84, unk0a88, unk0a8c, unk0a90, unk0a94, unk0a98, unk0a9c, unk0aa0, unk0aa4, unk0aa8, unk0aac;
    unsigned int unk0ab0, unk0ab4, unk0ab8, unk0abc, unk0ac0, unk0ac4, unk0ac8, unk0acc, unk0ad0, unk0ad4, unk0ad8, unk0adc;
    unsigned int unk0ae0, unk0ae4, unk0ae8, unk0aec, unk0af0, unk0af4, unk0af8, unk0afc, unk0b00, unk0b04, unk0b08, unk0b0c;
    unsigned int unk0b10, unk0b14, unk0b18, unk0b1c, unk0b20, unk0b24, unk0b28, unk0b2c, unk0b30, unk0b34, unk0b38, unk0b3c;
    unsigned int unk0b40, unk0b44, unk0b48, unk0b4c, unk0b50, unk0b54, unk0b58, unk0b5c, unk0b60, unk0b64, unk0b68, unk0b6c;
    unsigned int unk0b70, unk0b74, unk0b78, unk0b7c, unk0b80, unk0b84, unk0b88, unk0b8c, unk0b90, unk0b94, unk0b98, unk0b9c;
    unsigned int unk0ba0, unk0ba4, unk0ba8, unk0bac, unk0bb0, unk0bb4, unk0bb8, unk0bbc, unk0bc0, unk0bc4, unk0bc8, unk0bcc;
    unsigned int unk0bd0, unk0bd4, unk0bd8, unk0bdc, unk0be0, unk0be4, unk0be8, unk0bec, unk0bf0, unk0bf4, unk0bf8, unk0bfc;
    unsigned int unk0c00, unk0c04, unk0c08, unk0c0c, unk0c10, unk0c14, unk0c18, unk0c1c, unk0c20, unk0c24, unk0c28, unk0c2c;
    unsigned int unk0c30, unk0c34, unk0c38, unk0c3c, unk0c40, unk0c44, unk0c48, unk0c4c, unk0c50, unk0c54, unk0c58, unk0c5c;
    unsigned int unk0c60, unk0c64, unk0c68, unk0c6c, unk0c70, unk0c74, unk0c78, unk0c7c, unk0c80, unk0c84, unk0c88, unk0c8c;
    unsigned int unk0c90, unk0c94, unk0c98, unk0c9c, unk0ca0, unk0ca4, unk0ca8, unk0cac, unk0cb0, unk0cb4, unk0cb8, unk0cbc;
    unsigned int unk0cc0, unk0cc4, unk0cc8, unk0ccc, unk0cd0, unk0cd4, unk0cd8, unk0cdc, unk0ce0, unk0ce4, unk0ce8, unk0cec;
    unsigned int unk0cf0, unk0cf4, unk0cf8, unk0cfc, unk0d00, unk0d04, unk0d08, unk0d0c, unk0d10, unk0d14, unk0d18, unk0d1c;
    unsigned int unk0d20, unk0d24, unk0d28, unk0d2c, unk0d30, unk0d34, unk0d38, unk0d3c, unk0d40, unk0d44, unk0d48, unk0d4c;
    unsigned int unk0d50, unk0d54, unk0d58, unk0d5c, unk0d60, unk0d64, unk0d68, unk0d6c, unk0d70, unk0d74, unk0d78, unk0d7c;
    unsigned int unk0d80, unk0d84, unk0d88, unk0d8c, unk0d90, unk0d94, unk0d98, unk0d9c, unk0da0, unk0da4, unk0da8, unk0dac;
    unsigned int unk0db0, unk0db4, unk0db8, unk0dbc, unk0dc0, unk0dc4, unk0dc8, unk0dcc, unk0dd0, unk0dd4, unk0dd8, unk0ddc;
    unsigned int unk0de0, unk0de4, unk0de8, unk0dec, unk0df0, unk0df4, unk0df8, unk0dfc, unk0e00, unk0e04, unk0e08, unk0e0c;
    unsigned int unk0e10, unk0e14, unk0e18, unk0e1c, unk0e20, unk0e24, unk0e28, unk0e2c, unk0e30, unk0e34, unk0e38, unk0e3c;
    unsigned int unk0e40, unk0e44, unk0e48, unk0e4c, unk0e50, unk0e54, unk0e58, unk0e5c, unk0e60, unk0e64, unk0e68, unk0e6c;
    unsigned int unk0e70, unk0e74, unk0e78, unk0e7c, unk0e80, unk0e84, unk0e88, unk0e8c, unk0e90, unk0e94, unk0e98, unk0e9c;
    unsigned int unk0ea0, unk0ea4, unk0ea8, unk0eac, unk0eb0, unk0eb4, unk0eb8, unk0ebc, unk0ec0, unk0ec4, unk0ec8, unk0ecc;
    unsigned int unk0ed0, unk0ed4, unk0ed8, unk0edc, unk0ee0, unk0ee4, unk0ee8, unk0eec, unk0ef0, unk0ef4, unk0ef8, unk0efc;
    unsigned int unk0f00, unk0f04, unk0f08, unk0f0c, unk0f10, unk0f14, unk0f18, unk0f1c, unk0f20, unk0f24, unk0f28, unk0f2c;
    unsigned int unk0f30, unk0f34, unk0f38, unk0f3c, unk0f40, unk0f44, unk0f48, unk0f4c, unk0f50, unk0f54, unk0f58, unk0f5c;
    unsigned int unk0f60, unk0f64, unk0f68, unk0f6c, unk0f70, unk0f74, unk0f78, unk0f7c, unk0f80, unk0f84, unk0f88, unk0f8c;
    unsigned int unk0f90, unk0f94, unk0f98, unk0f9c, unk0fa0, unk0fa4, unk0fa8, unk0fac, unk0fb0, unk0fb4, unk0fb8, unk0fbc;
    unsigned int unk0fc0, unk0fc4, unk0fc8, unk0fcc, unk0fd0, unk0fd4, unk0fd8, unk0fdc, unk0fe0, unk0fe4, unk0fe8, unk0fec;
    unsigned int unk0ff0, unk0ff4, unk0ff8, unk0ffc, unk1000, unk1004, unk1008, unk100c, unk1010, unk1014, unk1018, unk101c;
    unsigned int unk1020, unk1024, unk1028, unk102c, unk1030, unk1034, unk1038, unk103c, unk1040, unk1044, unk1048, unk104c;
    unsigned int unk1050, unk1054, unk1058, unk105c, unk1060, unk1064, unk1068, unk106c, unk1070, unk1074, unk1078, unk107c;
    unsigned int unk1080, unk1084, unk1088, unk108c, unk1090, unk1094, unk1098, unk109c, unk10a0, unk10a4, unk10a8, unk10ac;
    unsigned int unk10b0, unk10b4, unk10b8, unk10bc, unk10c0, unk10c4, unk10c8, unk10cc, unk10d0, unk10d4, unk10d8, unk10dc;
    unsigned int unk10e0, unk10e4, unk10e8, unk10ec, unk10f0, unk10f4, unk10f8, unk10fc, unk1100, unk1104, unk1108, unk110c;
    unsigned int unk1110, unk1114, unk1118, unk111c, unk1120, unk1124, unk1128, unk112c, unk1130, unk1134, unk1138, unk113c;
    unsigned int unk1140, unk1144, unk1148, unk114c, unk1150, unk1154, unk1158, unk115c, unk1160, unk1164, unk1168, unk116c;
    unsigned int unk1170, unk1174, unk1178, unk117c, unk1180, unk1184, unk1188, unk118c, unk1190, unk1194, unk1198, unk119c;
    unsigned int unk11a0, unk11a4, unk11a8, unk11ac, unk11b0, unk11b4, unk11b8, unk11bc, unk11c0, unk11c4, unk11c8, unk11cc;
    unsigned int unk11d0, unk11d4, unk11d8, unk11dc, unk11e0, unk11e4, unk11e8, unk11ec, unk11f0, unk11f4, unk11f8, unk11fc;
    unsigned int unk1200, unk1204, unk1208, unk120c, unk1210, unk1214, unk1218, unk121c, unk1220, unk1224, unk1228, unk122c;
    unsigned int unk1230, unk1234, unk1238, unk123c, unk1240, unk1244, unk1248, unk124c, unk1250, unk1254, unk1258, unk125c;
    unsigned int unk1260, unk1264, unk1268, unk126c, unk1270, unk1274, unk1278, unk127c, unk1280, unk1284, unk1288, unk128c;
    unsigned int unk1290, unk1294, unk1298, unk129c, unk12a0, unk12a4, unk12a8, unk12ac, unk12b0, unk12b4, unk12b8, unk12bc;
    unsigned int unk12c0, unk12c4, unk12c8, unk12cc, unk12d0, unk12d4, unk12d8, unk12dc, unk12e0, unk12e4, unk12e8, unk12ec;
    unsigned int unk12f0, unk12f4, unk12f8, unk12fc, unk1300, unk1304, unk1308, unk130c, unk1310, unk1314, unk1318, unk131c;
    unsigned int unk1320, unk1324, unk1328, unk132c, unk1330, unk1334, unk1338, unk133c, unk1340, unk1344, unk1348, unk134c;
    unsigned int unk1350, unk1354, unk1358, unk135c, unk1360, unk1364, unk1368, unk136c, unk1370, unk1374, unk1378, unk137c;
    unsigned int unk1380, unk1384, unk1388, unk138c, unk1390, unk1394, unk1398, unk139c, unk13a0, unk13a4, unk13a8, unk13ac;
    unsigned int unk13b0, unk13b4, unk13b8, unk13bc, unk13c0, unk13c4, unk13c8, unk13cc, unk13d0, unk13d4, unk13d8, unk13dc;
    unsigned int unk13e0, unk13e4, unk13e8, unk13ec, unk13f0, unk13f4, unk13f8, unk13fc, unk1400, unk1404, unk1408, unk140c;
    unsigned int unk1410, unk1414, unk1418, unk141c, unk1420, unk1424, unk1428, unk142c, unk1430, unk1434, unk1438, unk143c;
    unsigned int unk1440, unk1444, unk1448, unk144c, unk1450, unk1454, unk1458, unk145c, unk1460, unk1464, unk1468, unk146c;
    unsigned int unk1470, unk1474, unk1478, unk147c, unk1480, unk1484, unk1488, unk148c, unk1490, unk1494, unk1498, unk149c;
    unsigned int unk14a0, unk14a4, unk14a8, unk14ac, unk14b0, unk14b4, unk14b8, unk14bc, unk14c0, unk14c4, unk14c8, unk14cc;
    unsigned int unk14d0, unk14d4, unk14d8, unk14dc, unk14e0, unk14e4, unk14e8, unk14ec, unk14f0, unk14f4, unk14f8, unk14fc;
    unsigned int unk1500, unk1504, unk1508, unk150c, unk1510, unk1514, unk1518, unk151c, unk1520, unk1524, unk1528, unk152c;
    unsigned int unk1530, unk1534, unk1538, unk153c, unk1540, unk1544, unk1548, unk154c, unk1550, unk1554, unk1558, unk155c;
    unsigned int unk1560, unk1564, unk1568, unk156c, unk1570, unk1574, unk1578, unk157c, unk1580, unk1584, unk1588, unk158c;
    unsigned int unk1590, unk1594, unk1598, unk159c, unk15a0, unk15a4, unk15a8, unk15ac, unk15b0, unk15b4, unk15b8, unk15bc;
    unsigned int unk15c0, unk15c4, unk15c8, unk15cc, unk15d0, unk15d4, unk15d8, unk15dc, unk15e0, unk15e4, unk15e8, unk15ec;
    unsigned int unk15f0, unk15f4, unk15f8, unk15fc, unk1600, unk1604, unk1608, unk160c, unk1610, unk1614, unk1618, unk161c;
    unsigned int unk1620, unk1624, unk1628, unk162c, unk1630, unk1634, unk1638, unk163c, unk1640, unk1644, unk1648, unk164c;
    unsigned int unk1650, unk1654, unk1658, unk165c, unk1660, unk1664, unk1668, unk166c, unk1670, unk1674, unk1678, unk167c;
    unsigned int unk1680, unk1684, unk1688, unk168c, unk1690, unk1694, unk1698, unk169c, unk16a0, unk16a4, unk16a8, unk16ac;
    unsigned int unk16b0, unk16b4, unk16b8, unk16bc, unk16c0, unk16c4, unk16c8, unk16cc, unk16d0, unk16d4, unk16d8, unk16dc;
    unsigned int unk16e0, unk16e4, unk16e8, unk16ec, unk16f0, unk16f4, unk16f8, unk16fc, unk1700, unk1704, unk1708, unk170c;
    unsigned int unk1710, unk1714, unk1718, unk171c, unk1720, unk1724, unk1728, unk172c, unk1730, unk1734, unk1738, unk173c;
    unsigned int unk1740, unk1744, unk1748, unk174c, unk1750, unk1754, unk1758, unk175c, unk1760, unk1764, unk1768, unk176c;
    unsigned int unk1770, unk1774, unk1778, unk177c, unk1780, unk1784, unk1788, unk178c, unk1790, unk1794, unk1798, unk179c;
    unsigned int unk17a0, unk17a4, unk17a8, unk17ac, unk17b0, unk17b4, unk17b8, unk17bc, unk17c0, unk17c4, unk17c8, unk17cc;
    unsigned int unk17d0, unk17d4, unk17d8, unk17dc, unk17e0, unk17e4, unk17e8, unk17ec, unk17f0, unk17f4, unk17f8, unk17fc;
    unsigned int unk1800, unk1804, unk1808, unk180c, unk1810, unk1814, unk1818, unk181c, unk1820, unk1824, unk1828, unk182c;
    unsigned int unk1830, unk1834, unk1838, unk183c, unk1840, unk1844, unk1848, unk184c, unk1850, unk1854, unk1858, unk185c;
    unsigned int unk1860, unk1864, unk1868, unk186c, unk1870, unk1874, unk1878, unk187c, unk1880, unk1884, unk1888, unk188c;
    unsigned int unk1890, unk1894, unk1898, unk189c, unk18a0, unk18a4, unk18a8, unk18ac, unk18b0, unk18b4, unk18b8, unk18bc;
    unsigned int unk18c0, unk18c4, unk18c8, unk18cc, unk18d0, unk18d4, unk18d8, unk18dc, unk18e0, unk18e4, unk18e8, unk18ec;
    unsigned int unk18f0, unk18f4, unk18f8, unk18fc, unk1900, unk1904, unk1908, unk190c, unk1910, unk1914, unk1918, unk191c;
    unsigned int unk1920, unk1924, unk1928, unk192c, unk1930, unk1934, unk1938, unk193c, unk1940, unk1944, unk1948, unk194c;
    unsigned int unk1950, unk1954, unk1958, unk195c, unk1960, unk1964, unk1968, unk196c, unk1970, unk1974, unk1978, unk197c;
    unsigned int unk1980, unk1984, unk1988, unk198c, unk1990, unk1994, unk1998, unk199c, unk19a0, unk19a4, unk19a8, unk19ac;
    unsigned int unk19b0, unk19b4, unk19b8, unk19bc, unk19c0, unk19c4, unk19c8, unk19cc, unk19d0, unk19d4, unk19d8, unk19dc;
    unsigned int unk19e0, unk19e4, unk19e8, unk19ec, unk19f0, unk19f4, unk19f8, unk19fc, unk1a00, unk1a04, unk1a08, unk1a0c;
    unsigned int unk1a10, unk1a14, unk1a18, unk1a1c, unk1a20, unk1a24, unk1a28, unk1a2c, unk1a30, unk1a34, unk1a38, unk1a3c;
    unsigned int unk1a40, unk1a44, unk1a48, unk1a4c, unk1a50, unk1a54, unk1a58, unk1a5c, unk1a60, unk1a64, unk1a68, unk1a6c;
    unsigned int unk1a70, unk1a74, unk1a78, unk1a7c, unk1a80, unk1a84, unk1a88, unk1a8c, unk1a90, unk1a94, unk1a98, unk1a9c;
    unsigned int unk1aa0, unk1aa4, unk1aa8, unk1aac, unk1ab0, unk1ab4, unk1ab8, unk1abc, unk1ac0, unk1ac4, unk1ac8, unk1acc;
    unsigned int unk1ad0, unk1ad4, unk1ad8, unk1adc, unk1ae0, unk1ae4, unk1ae8, unk1aec, unk1af0, unk1af4, unk1af8, unk1afc;
    unsigned int unk1b00, unk1b04, unk1b08, unk1b0c, unk1b10, unk1b14, unk1b18, unk1b1c, unk1b20, unk1b24, unk1b28, unk1b2c;
    unsigned int unk1b30, unk1b34, unk1b38, unk1b3c, unk1b40, unk1b44, unk1b48, unk1b4c, unk1b50, unk1b54, unk1b58, unk1b5c;
    ClearColorState m_state;   // 1b60
};

class Renderer
{
public:
    bool bSkipNextPresent;                    // 0000
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    void* ResetRenderTargets;                 // 0008
    RendererData Data;                        // 0010

    void RestorePreviousClearColor();
};
}

extern __declspec(thread) BSGraphics::Renderer* BSGraphics_pCurContext;  // renderer bound to this thread
extern BSGraphics::Renderer* BSGraphics_pDefaultContext;                     // default renderer

// Restores the clear colour saved before the pass.
// src: PC_PDB_2019 0x141d0b800

void BSGraphics::Renderer::RestorePreviousClearColor()
{
    ClearColorState* pState;
    if (BSGraphics_pCurContext)
        pState = &BSGraphics_pCurContext->Data.m_state;
    else
        pState = &BSGraphics_pDefaultContext->Data.m_state;

    pState->m_clearColor = pState->m_previousClearColor;
}
}   // namespace ns_BSGraphics_Renderer_RestorePreviousClearColor

// @f4 0x141d0b870  bsgraphics/win32/BSGraphicsRenderer.cpp:3015
namespace ns_BSGraphics_Renderer_SetClearStencil {
extern __declspec(thread) uint64_t BSGraphics_pCurContext;
extern uint64_t BSGraphics_pDefaultContext;

void BSGraphics_Renderer_SetClearStencil(uint64_t self, uint64_t auiStencil)
{
    const uint64_t value251 = BSGraphics_pCurContext;
    if (!(value251 == 0)) {
        *reinterpret_cast<uint8_t*>(value251 + 0x2470) = static_cast<uint8_t>(auiStencil);
    } else {
        const uint64_t value411 = BSGraphics_pDefaultContext;
        *reinterpret_cast<uint8_t*>(value411 + 0x2470) = static_cast<uint8_t>(auiStencil);
    }
}
}   // namespace ns_BSGraphics_Renderer_SetClearStencil

// @f4 0x141d0b8b0  bsgraphics/win32/BSGraphicsRenderer.cpp:3024
namespace ns_BSGraphics_Renderer_ClearColor {

class BSD3DResourceCreator;

namespace BSGraphics
{
    struct ViewData
    {
        struct { float left, right, top, bottom; } viewPort;
        struct { float minDepth, maxDepth; } viewDepthRange;
        __m128 viewUp, viewRight, viewDir;
        __m128 viewMat[4], projMat[4], viewProjMat[4], viewProjUnjittered[4];
        __m128 currentViewProjUnjittered[4], previousViewProjUnjittered[4], inv1stPersonProjMat[4];
    };
    class DomainShader;
    class HullShader;
    class PixelShader;
    class VertexShader;
    enum AlphaBlendAlphaToCoverage : int;
    enum AlphaBlendMode : int;
    enum AlphaBlendWriteMode : int;
    enum DepthStencilDepthMode : int;
    enum DepthStencilExtraMode : int;
    enum DepthStencilStencilMode : int;
    enum RasterStateCullMode : int;
    enum RasterStateDepthBiasMode : int;
    enum RasterStateFillMode : int;
    enum RasterStateScissorMode : int;
    enum SetRenderTargetMode : int;
    enum TextureAddressMode : int;
    enum TextureFilterMode : int;
    struct __declspec(align(16)) RendererShadowState
    {
        int uiDirty;
        int uiVSTextureDirty;
        int uiVSTextureStateDirty;
        int uiDSTextureDirty;
        int uiDSTextureStateDirty;
        int uiPSTextureDirty;
        int uiPSTextureStateDirty;
        int uiCSTextureDirty;
        int uiCSTextureStateDirty;
        int uiCSUAVDirty;
        bool bReadOnlyDepth;
        bool bReadOnlyStencil;
        bool UsesVertexIndexBuffer;
        int iRenderTargets[8];
        int iDepthStencil;
        int iDepthStencilSlice;
        int iCubeMapRenderTarget;
        int iCubeMapRenderTargetView;
        SetRenderTargetMode eSetRenderTargetMode[8];
        SetRenderTargetMode eSetDepthStencilMode;
        SetRenderTargetMode eSetCubeMapRenderTargetMode;
        int CurrentRenderTargetIndex;
        int CurrentDepthStencilTargetIndex;
        int CurrentCubeMapRenderTargetIndex;
        D3D11_VIEWPORT ViewPort;
        DepthStencilDepthMode eDepthStencilDepthMode;
        DepthStencilStencilMode eDepthStencilStencilMode;
        DepthStencilExtraMode eDepthStencilExMode;
        unsigned int uiStencilRef;
        RasterStateFillMode eRasterStateFillMode;
        RasterStateCullMode eRasterStateCullMode;
        RasterStateDepthBiasMode eRasterStateDepthBiasMode;
        RasterStateScissorMode eRasterStateScissorMode;
        AlphaBlendMode eAlphaBlendMode;
        AlphaBlendAlphaToCoverage eAlphaBlendAlphaToCoverage;
        AlphaBlendWriteMode eAlphaBlendWriteMode;
        bool bAlphaTestEnabled;
        float fAlphaTestRef;
        TextureAddressMode eVSTextureAddressMode[16];
        TextureFilterMode eVSTextureFilterMode[16];
        ID3D11ShaderResourceView* pVSTexture[16];
        unsigned int uiVSTextureMinLodMode[16];
        TextureAddressMode eDSTextureAddressMode[16];
        TextureFilterMode eDSTextureFilterMode[16];
        ID3D11ShaderResourceView* pDSTexture[16];
        unsigned int uiDSTextureMinLodMode[16];
        TextureAddressMode ePSTextureAddressMode[16];
        TextureFilterMode ePSTextureFilterMode[16];
        ID3D11ShaderResourceView* pPSTexture[16];
        unsigned int uiPSTextureMinLodMode[16];
        TextureAddressMode eCSTextureAddressMode[16];
        TextureFilterMode eCSTextureFilterMode[16];
        ID3D11ShaderResourceView* pCSTexture[16];
        unsigned int uiCSTextureMinLodMode[16];
        ID3D11UnorderedAccessView* pCSUAV[8];
        ID3D11Buffer* pVertexConstantBuffer[3];
        ID3D11Buffer* pPixelConstantBuffer[3];
        ID3D11Buffer* pDomainConstantBuffer[3];
        ID3D11Buffer* pHullConstantBuffer[3];
        unsigned __int64 uiVertexDesc;
        VertexShader* pCurrentVertexShader;
        DomainShader* pCurrentDomainShader;
        HullShader* pCurrentHullShader;
        PixelShader* pCurrentPixelShader;
        D3D_PRIMITIVE_TOPOLOGY eTopology;
        NiPoint3A PosAdjust;
        NiPoint3A PreviousPosAdjust;
        ViewData CameraData;
        float ClearColor[4];
        float PreviousClearColor[4];
        unsigned char ClearStencil;
    };

    struct ConstantGroup
    {
        ID3D11Buffer* buffer;
        float* data;
        bool dataIsCPUWorkBuffer;
    };

    template<unsigned int Techniques, unsigned int Materials, unsigned int Geometries>
    struct StageBuffers
    {
        ID3D11Buffer* technique[Techniques];
        ID3D11Buffer* material[Materials];
        ID3D11Buffer* geometry[Geometries];
    };

    class Context
    {
    public:
        ID3D11DeviceContext* deferredContext;
        ID3D11Buffer* shaderConstantBuffer[541];
        StageBuffers<20, 10, 28> vertexBuffers;
        StageBuffers<20, 10, 20> hullBuffers, domainBuffers;
        StageBuffers<36, 20, 40> pixelBuffers;
        StageBuffers<20, 20, 34> computeBuffers;
        ID3D11Buffer* alphaTestConstantBuffer;
        ID3D11Buffer* perFrameConstantBuffer;
        ID3D11Buffer* computeConstantBuffer;
        ID3D11Buffer* instanceTransformConstantBuffer;
        ConstantGroup miscConstantGroup;
        RendererShadowState shadowState;
    };


    class RenderTargetManager
    {
    public:
        int QCurrentPlatformRenderTarget() const;
    };

    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
    };


    class Renderer
    {
    public:
        void ClearColor();
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0b8b0
void BSGraphics::Renderer::ClearColor()
{
    RendererShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    BSGraphics_pContext->ClearRenderTargetView(
        Data.renderTargets[BSGraphics_gRenderTargetManager.QCurrentPlatformRenderTarget()].rtView, state.ClearColor);
}
}   // namespace ns_BSGraphics_Renderer_ClearColor

// @f4 0x141d0b970  bsgraphics/win32/BSGraphicsRenderer.cpp:3034
namespace ns_BSGraphics_Renderer_ClearDepthStencil {

class BSD3DResourceCreator;

namespace BSGraphics
{
    struct ViewData
    {
        struct { float left, right, top, bottom; } viewPort;
        struct { float minDepth, maxDepth; } viewDepthRange;
        __m128 viewUp, viewRight, viewDir;
        __m128 viewMat[4], projMat[4], viewProjMat[4], viewProjUnjittered[4];
        __m128 currentViewProjUnjittered[4], previousViewProjUnjittered[4], inv1stPersonProjMat[4];
    };
    class DomainShader;
    class HullShader;
    class PixelShader;
    class VertexShader;
    enum AlphaBlendAlphaToCoverage : int;
    enum AlphaBlendMode : int;
    enum AlphaBlendWriteMode : int;
    enum DepthStencilDepthMode : int;
    enum DepthStencilExtraMode : int;
    enum DepthStencilStencilMode : int;
    enum RasterStateCullMode : int;
    enum RasterStateDepthBiasMode : int;
    enum RasterStateFillMode : int;
    enum RasterStateScissorMode : int;
    enum SetRenderTargetMode : int;
    enum TextureAddressMode : int;
    enum TextureFilterMode : int;
    struct __declspec(align(16)) RendererShadowState
    {
        int uiDirty;
        int uiVSTextureDirty;
        int uiVSTextureStateDirty;
        int uiDSTextureDirty;
        int uiDSTextureStateDirty;
        int uiPSTextureDirty;
        int uiPSTextureStateDirty;
        int uiCSTextureDirty;
        int uiCSTextureStateDirty;
        int uiCSUAVDirty;
        bool bReadOnlyDepth;
        bool bReadOnlyStencil;
        bool UsesVertexIndexBuffer;
        int iRenderTargets[8];
        int iDepthStencil;
        int iDepthStencilSlice;
        int iCubeMapRenderTarget;
        int iCubeMapRenderTargetView;
        SetRenderTargetMode eSetRenderTargetMode[8];
        SetRenderTargetMode eSetDepthStencilMode;
        SetRenderTargetMode eSetCubeMapRenderTargetMode;
        int CurrentRenderTargetIndex;
        int CurrentDepthStencilTargetIndex;
        int CurrentCubeMapRenderTargetIndex;
        D3D11_VIEWPORT ViewPort;
        DepthStencilDepthMode eDepthStencilDepthMode;
        DepthStencilStencilMode eDepthStencilStencilMode;
        DepthStencilExtraMode eDepthStencilExMode;
        unsigned int uiStencilRef;
        RasterStateFillMode eRasterStateFillMode;
        RasterStateCullMode eRasterStateCullMode;
        RasterStateDepthBiasMode eRasterStateDepthBiasMode;
        RasterStateScissorMode eRasterStateScissorMode;
        AlphaBlendMode eAlphaBlendMode;
        AlphaBlendAlphaToCoverage eAlphaBlendAlphaToCoverage;
        AlphaBlendWriteMode eAlphaBlendWriteMode;
        bool bAlphaTestEnabled;
        float fAlphaTestRef;
        TextureAddressMode eVSTextureAddressMode[16];
        TextureFilterMode eVSTextureFilterMode[16];
        ID3D11ShaderResourceView* pVSTexture[16];
        unsigned int uiVSTextureMinLodMode[16];
        TextureAddressMode eDSTextureAddressMode[16];
        TextureFilterMode eDSTextureFilterMode[16];
        ID3D11ShaderResourceView* pDSTexture[16];
        unsigned int uiDSTextureMinLodMode[16];
        TextureAddressMode ePSTextureAddressMode[16];
        TextureFilterMode ePSTextureFilterMode[16];
        ID3D11ShaderResourceView* pPSTexture[16];
        unsigned int uiPSTextureMinLodMode[16];
        TextureAddressMode eCSTextureAddressMode[16];
        TextureFilterMode eCSTextureFilterMode[16];
        ID3D11ShaderResourceView* pCSTexture[16];
        unsigned int uiCSTextureMinLodMode[16];
        ID3D11UnorderedAccessView* pCSUAV[8];
        ID3D11Buffer* pVertexConstantBuffer[3];
        ID3D11Buffer* pPixelConstantBuffer[3];
        ID3D11Buffer* pDomainConstantBuffer[3];
        ID3D11Buffer* pHullConstantBuffer[3];
        unsigned __int64 uiVertexDesc;
        VertexShader* pCurrentVertexShader;
        DomainShader* pCurrentDomainShader;
        HullShader* pCurrentHullShader;
        PixelShader* pCurrentPixelShader;
        D3D_PRIMITIVE_TOPOLOGY eTopology;
        NiPoint3A PosAdjust;
        NiPoint3A PreviousPosAdjust;
        ViewData CameraData;
        float ClearColor[4];
        float PreviousClearColor[4];
        unsigned char ClearStencil;
    };

    struct ConstantGroup
    {
        ID3D11Buffer* buffer;
        float* data;
        bool dataIsCPUWorkBuffer;
    };

    template<unsigned int Techniques, unsigned int Materials, unsigned int Geometries>
    struct StageBuffers
    {
        ID3D11Buffer* technique[Techniques];
        ID3D11Buffer* material[Materials];
        ID3D11Buffer* geometry[Geometries];
    };

    class Context
    {
    public:
        ID3D11DeviceContext* deferredContext;
        ID3D11Buffer* shaderConstantBuffer[541];
        StageBuffers<20, 10, 28> vertexBuffers;
        StageBuffers<20, 10, 20> hullBuffers, domainBuffers;
        StageBuffers<36, 20, 40> pixelBuffers;
        StageBuffers<20, 20, 34> computeBuffers;
        ID3D11Buffer* alphaTestConstantBuffer;
        ID3D11Buffer* perFrameConstantBuffer;
        ID3D11Buffer* computeConstantBuffer;
        ID3D11Buffer* instanceTransformConstantBuffer;
        ConstantGroup miscConstantGroup;
        RendererShadowState shadowState;
    };


    class RenderTargetManager
    {
    public:
        int QCurrentPlatformDepthStencilTarget() const;
    };

    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
    };

    enum ClearDepthStencilTarget : int;
    class Renderer
    {
    public:
        void ClearDepthStencil(ClearDepthStencilTarget aeClearFlags);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0b970
void BSGraphics::Renderer::ClearDepthStencil(ClearDepthStencilTarget aeClearFlags)
{
    RendererShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    state.bReadOnlyDepth = false;
    BSGraphics_pContext->ClearDepthStencilView(
        Data.depthStencilTargets[BSGraphics_gRenderTargetManager.QCurrentPlatformDepthStencilTarget()].dsView[state.iDepthStencilSlice],
        aeClearFlags, 1.0f, state.ClearStencil);
}
}   // namespace ns_BSGraphics_Renderer_ClearDepthStencil

// @f4 0x141d0ba30  bsgraphics/win32/BSGraphicsRenderer.cpp:3458
namespace ns_BSGraphics_Renderer_CreateTriShape_NiStream {


extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t, size_t);
        ~AutoScrapBuffer();
        void* data;
    };
    ScrapHeap* GetThreadScrapHeap();
    void* Allocate(size_t, unsigned int, bool);
    static MemoryManager* Get()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }
};

namespace BSSmallBlockAllocatorUtil
{
    template <int Size, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

namespace BSGraphics
{
    struct ResourceCacheAllocator;
    class Buffer;
    class IndexBuffer;
    class VertexBuffer;
}

class BSD3DResourceCreator
{
public:
    struct BufferCreationRequest
    {
        void* unk00;
        unsigned int bufferType;
        unsigned int byteSize;
        unsigned char creationFlags;
    };

    BSGraphics::Buffer* AddBufferToCreate(const BufferCreationRequest&, const void*);
};

extern BSSmallBlockAllocatorUtil::TLockingUserPool<32, BSGraphics::ResourceCacheAllocator,
                                                   BSNonReentrantSpinLock>* BSGraphics_TriShapeCache_pAlloc;
extern __declspec(thread) unsigned char BSD3DResourceCreator_bCreateBypassHeap;

namespace BSGraphics
{
    class TriShape
    {
    public:
        TriShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}

        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    struct RendererData
    {
        void* unk00;
        BSD3DResourceCreator* resourceCreator;
    };

    class Renderer
    {
    public:
        VertexBuffer* CreateVertexBuffer(unsigned int&, void*, unsigned int, unsigned __int64);
        TriShape* CreateTriShape(NiStream&, unsigned __int64, unsigned int, unsigned int, char*&);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d0ba30
BSGraphics::TriShape* BSGraphics::Renderer::CreateTriShape(NiStream& kStream, unsigned __int64 auiVertexDesc,
                                                          unsigned int auiVertexCount, unsigned int auiIndexCount,
                                                          char*& apDynData)
{
    const unsigned int stride = static_cast<unsigned int>((auiVertexDesc << 2) & 0x3C);
    const unsigned int vertexBytes = stride * auiVertexCount;
    unsigned int uidatasize = vertexBytes;
    const unsigned int indexBytes = auiIndexCount * 2;
    ScrapHeap* heap = MemoryManager::Get()->GetThreadScrapHeap();
    void* vertexData = heap->Allocate(vertexBytes * 2, 8);
    MemoryManager::AutoScrapBuffer ibbuf(indexBytes * 2, 8);
    kStream.m_pkIstr->Read(vertexData, vertexBytes);
    kStream.m_pkIstr->Read(ibbuf.data, indexBytes);
    TriShape* shape = new (BSGraphics_TriShapeCache_pAlloc->Allocate()) TriShape;
    shape->pVB = CreateVertexBuffer(uidatasize, vertexData, stride, auiVertexDesc);

    if (uidatasize && !apDynData) {
        const size_t bytes = uidatasize;
        char* copy = static_cast<char*>(MemoryManager::Get()->Allocate(bytes, 0, false));
        memcpy_s(copy, bytes, vertexData, bytes);
        apDynData = copy;
    }
    MemoryManager::Get()->GetThreadScrapHeap()->Deallocate(vertexData);

    BSD3DResourceCreator::BufferCreationRequest request;
    request.bufferType = 1;
    request.byteSize = indexBytes;
    request.creationFlags = BSD3DResourceCreator_bCreateBypassHeap;
    shape->pIB = reinterpret_cast<IndexBuffer*>(Data.resourceCreator->AddBufferToCreate(request, ibbuf.data));
    shape->uiVertexDesc = auiVertexDesc;
    shape->uiRefCount = 1;
    return shape;
}
}   // namespace ns_BSGraphics_Renderer_CreateTriShape_NiStream

// @f4 0x141d0bc70  bsgraphics/win32/BSGraphicsRenderer.cpp:3504
namespace ns_BSGraphics_Renderer_CreateTriShape_uint_ushort {
class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
    template <int Size, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

namespace BSGraphics
{
    struct ResourceCacheAllocator;
    class Buffer;
    class IndexBuffer;
    class VertexBuffer;
}

class BSD3DResourceCreator
{
public:
    struct BufferCreationRequest
    {
        void* unk00;
        unsigned int bufferType;
        unsigned int byteSize;
        unsigned char creationFlags;
    };

    BSGraphics::Buffer* AddBufferToCreate(const BufferCreationRequest&, const void*);
};

extern BSSmallBlockAllocatorUtil::TLockingUserPool<32, BSGraphics::ResourceCacheAllocator,
                                                   BSNonReentrantSpinLock>* BSGraphics_TriShapeCache_pAlloc;
extern __declspec(thread) unsigned char BSD3DResourceCreator_bCreateBypassHeap;

namespace BSGraphics
{
    class TriShape
    {
    public:
        TriShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}

        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    struct RendererData
    {
        void* unk00;
        BSD3DResourceCreator* resourceCreator;
    };

    class Renderer
    {
    public:
        VertexBuffer* CreateVertexBuffer(unsigned int&, void*, unsigned int, unsigned __int64);
        TriShape* CreateTriShape(unsigned int&, void*, unsigned __int64, unsigned short*, unsigned int);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d0bc70
BSGraphics::TriShape* BSGraphics::Renderer::CreateTriShape(unsigned int& arDataSize, void* apVertexData,
                                                          unsigned __int64 auiVertexDesc,
                                                          unsigned short* apIndices, unsigned int auiIndexCount)
{
    const unsigned int stride = static_cast<unsigned int>((auiVertexDesc << 2) & 0x3C);
    TriShape* shape = new (BSGraphics_TriShapeCache_pAlloc->Allocate()) TriShape;
    shape->pVB = CreateVertexBuffer(arDataSize, apVertexData, stride, auiVertexDesc);

    BSD3DResourceCreator::BufferCreationRequest request;
    request.bufferType = 1;
    request.byteSize = auiIndexCount * sizeof(*apIndices);
    request.creationFlags = BSD3DResourceCreator_bCreateBypassHeap;
    shape->pIB = reinterpret_cast<IndexBuffer*>(Data.resourceCreator->AddBufferToCreate(request, apIndices));
    shape->uiVertexDesc = auiVertexDesc;
    shape->uiRefCount = 1;
    return shape;
}
}   // namespace ns_BSGraphics_Renderer_CreateTriShape_uint_ushort

// @f4 0x141d0bd60  bsgraphics/win32/BSGraphicsRenderer.cpp:3522
namespace ns_BSGraphics_Renderer_CreateTriShape_uint_IndexBuffer {
class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
    template <int Size, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

namespace BSGraphics
{
    struct ResourceCacheAllocator;

    class Buffer
    {
    public:
        void AddRef()
        {
            _InterlockedIncrement(reinterpret_cast<long*>(reinterpret_cast<char*>(this) + 0x38));
        }
    };
    class IndexBuffer : public Buffer {};
    class VertexBuffer;
}

extern BSSmallBlockAllocatorUtil::TLockingUserPool<32, BSGraphics::ResourceCacheAllocator,
                                                   BSNonReentrantSpinLock>* BSGraphics_TriShapeCache_pAlloc;

namespace BSGraphics
{
    class TriShape
    {
    public:
        TriShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}

        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class Renderer
    {
    public:
        VertexBuffer* CreateVertexBuffer(unsigned int&, void*, unsigned int, unsigned __int64);
        TriShape* CreateTriShape(unsigned int&, void*, unsigned __int64, IndexBuffer*);

    };
}

// src: PC_PDB_2019 0x141d0bd60
BSGraphics::TriShape* BSGraphics::Renderer::CreateTriShape(unsigned int& arDataSize, void* apData,
                                                          unsigned __int64 auiVertexDesc,
                                                          IndexBuffer* apIndexBuffer)
{
    const unsigned int stride = static_cast<unsigned int>((auiVertexDesc << 2) & 0x3C);
    TriShape* shape = new (BSGraphics_TriShapeCache_pAlloc->Allocate()) TriShape;
    shape->pVB = CreateVertexBuffer(arDataSize, apData, stride, auiVertexDesc);

    apIndexBuffer->AddRef();
    shape->pIB = apIndexBuffer;
    shape->uiVertexDesc = auiVertexDesc;
    shape->uiRefCount = 1;
    return shape;
}
}   // namespace ns_BSGraphics_Renderer_CreateTriShape_uint_IndexBuffer

// @f4 0x141d0be10  bsgraphics/win32/BSGraphicsRenderer.cpp:3535
namespace ns_BSGraphics_Renderer_CreateTriShape_VertexBuffer_ushort {
struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;
class BSEventFlag;

class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
    template <int Size, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

namespace BSGraphics
{
    struct ResourceCacheAllocator;
    class Buffer
    {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
    };
    class IndexBuffer;
    class VertexBuffer : public Buffer {};
}

class BSD3DResourceCreator
{
public:
    struct BufferCreationRequest
    {
        void* unk00;
        unsigned int bufferType;
        unsigned int byteSize;
        unsigned char creationFlags;
    };

    BSGraphics::Buffer* AddBufferToCreate(const BufferCreationRequest&, const void*);
};

extern BSSmallBlockAllocatorUtil::TLockingUserPool<32, BSGraphics::ResourceCacheAllocator,
                                                   BSNonReentrantSpinLock>* BSGraphics_TriShapeCache_pAlloc;
extern __declspec(thread) unsigned char BSD3DResourceCreator_bCreateBypassHeap;

namespace BSGraphics
{
    class TriShape
    {
    public:
        TriShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}

        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    struct RendererData
    {
        void* unk00;
        BSD3DResourceCreator* resourceCreator;
    };

    class Renderer
    {
    public:

        TriShape* CreateTriShape(VertexBuffer*, unsigned __int64, unsigned short*, unsigned int);

        IndexBuffer* CreateIndexBuffer(unsigned int auiIndexCount, const unsigned short* apIndices)
        {
            BSD3DResourceCreator::BufferCreationRequest request;
            request.bufferType = 1;
            request.byteSize = auiIndexCount * sizeof(*apIndices);
            request.creationFlags = BSD3DResourceCreator_bCreateBypassHeap;
            return reinterpret_cast<IndexBuffer*>(Data.resourceCreator->AddBufferToCreate(request, apIndices));
        }
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d0be10
BSGraphics::TriShape* BSGraphics::Renderer::CreateTriShape(VertexBuffer* apVertexBuffer,
                                                          unsigned __int64 auiVertexDesc,
                                                          unsigned short* apIndices, unsigned int auiIndexCount)
{

    TriShape* shape = new (BSGraphics_TriShapeCache_pAlloc->Allocate()) TriShape;
    _InterlockedIncrement(&apVertexBuffer->uiRefCount);
    shape->pVB = apVertexBuffer;

    shape->pIB = CreateIndexBuffer(auiIndexCount, apIndices);
    shape->uiVertexDesc = auiVertexDesc;
    shape->uiRefCount = 1;
    return shape;
}
}   // namespace ns_BSGraphics_Renderer_CreateTriShape_VertexBuffer_ushort

// @f4 0x141d0bee0  bsgraphics/win32/BSGraphicsRenderer.cpp:3552
namespace ns_BSGraphics_Renderer_CreateTriShape_VertexBuffer_IndexBuffer {
struct TriShape;
struct VertexBuffer;
struct IndexBuffer;

struct TriShape
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};

struct VertexBuffer
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};

struct IndexBuffer
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};


extern void* BSGraphics_TriShapeCache_pAlloc;
TriShape* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_32_BSGraphics(void*, void*, void*, void*);

TriShape* BSGraphics_Renderer_CreateTriShape_IndexBuffer(void* apArg1, VertexBuffer* apVertexBuffer, void* auiVertexDesc, IndexBuffer* apIndices)
{
    TriShape* result = (TriShape*)(BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_32_BSGraphics(BSGraphics_TriShapeCache_pAlloc, apVertexBuffer, auiVertexDesc, apIndices));
    TriShape* value2;
    if (result != 0)
    {
        result->m0 = 0;
        result->m8 = 0;
        result->m10 = 0;
        result->m18 = 0;
        value2 = result;
    }
    else
    {
        value2 = 0;
    }
    _InterlockedIncrement((long*)&apVertexBuffer->m38);
    _InterlockedIncrement((long*)&apIndices->m38);
    value2->m10 = apIndices;
    value2->m0 = auiVertexDesc;
    value2->m8 = apVertexBuffer;
    value2->m18 = 1;
    return value2;
}
}   // namespace ns_BSGraphics_Renderer_CreateTriShape_VertexBuffer_IndexBuffer

// @f4 0x141d0bf80  bsgraphics/win32/BSGraphicsRenderer.cpp:3444
extern __declspec(thread) int BSGraphics_uiStreamingDynamicFlags;
void BSGraphics_Renderer_SetTriShapeStreamDynamicFlags(void*, unsigned int value)
{
    BSGraphics_uiStreamingDynamicFlags = value;
}

// @f4 0x141d0bfb0  bsgraphics/win32/BSGraphicsRenderer.cpp:3569
namespace ns_BSGraphics_Renderer_DrawTriShape_BSGraphicsRenderer {

namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        unsigned int SRAcquire, UAVAcquire, PendingRequests, DataOffset;
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    struct ViewData
    {
        struct { float left, right, top, bottom; } viewPort;
        struct { float minDepth, maxDepth; } viewDepthRange;
        __m128 viewUp, viewRight, viewDir;
        __m128 viewMat[4], projMat[4], viewProjMat[4], viewProjUnjittered[4];
        __m128 currentViewProjUnjittered[4], previousViewProjUnjittered[4], inv1stPersonProjMat[4];
    };
    class DomainShader;
    class HullShader;
    class PixelShader;
    class VertexShader;
    enum AlphaBlendAlphaToCoverage : int;
    enum AlphaBlendMode : int;
    enum AlphaBlendWriteMode : int;
    enum DepthStencilDepthMode : int;
    enum DepthStencilExtraMode : int;
    enum DepthStencilStencilMode : int;
    enum RasterStateCullMode : int;
    enum RasterStateDepthBiasMode : int;
    enum RasterStateFillMode : int;
    enum RasterStateScissorMode : int;
    enum SetRenderTargetMode : int;
    enum TextureAddressMode : int;
    enum TextureFilterMode : int;
    struct __declspec(align(16)) RendererShadowState
    {
        int uiDirty;
        int uiVSTextureDirty;
        int uiVSTextureStateDirty;
        int uiDSTextureDirty;
        int uiDSTextureStateDirty;
        int uiPSTextureDirty;
        int uiPSTextureStateDirty;
        int uiCSTextureDirty;
        int uiCSTextureStateDirty;
        int uiCSUAVDirty;
        bool bReadOnlyDepth;
        bool bReadOnlyStencil;
        bool UsesVertexIndexBuffer;
        int iRenderTargets[8];
        int iDepthStencil;
        int iDepthStencilSlice;
        int iCubeMapRenderTarget;
        int iCubeMapRenderTargetView;
        SetRenderTargetMode eSetRenderTargetMode[8];
        SetRenderTargetMode eSetDepthStencilMode;
        SetRenderTargetMode eSetCubeMapRenderTargetMode;
        int CurrentRenderTargetIndex;
        int CurrentDepthStencilTargetIndex;
        int CurrentCubeMapRenderTargetIndex;
        D3D11_VIEWPORT ViewPort;
        DepthStencilDepthMode eDepthStencilDepthMode;
        DepthStencilStencilMode eDepthStencilStencilMode;
        DepthStencilExtraMode eDepthStencilExMode;
        unsigned int uiStencilRef;
        RasterStateFillMode eRasterStateFillMode;
        RasterStateCullMode eRasterStateCullMode;
        RasterStateDepthBiasMode eRasterStateDepthBiasMode;
        RasterStateScissorMode eRasterStateScissorMode;
        AlphaBlendMode eAlphaBlendMode;
        AlphaBlendAlphaToCoverage eAlphaBlendAlphaToCoverage;
        AlphaBlendWriteMode eAlphaBlendWriteMode;
        bool bAlphaTestEnabled;
        float fAlphaTestRef;
        TextureAddressMode eVSTextureAddressMode[16];
        TextureFilterMode eVSTextureFilterMode[16];
        ID3D11ShaderResourceView* pVSTexture[16];
        unsigned int uiVSTextureMinLodMode[16];
        TextureAddressMode eDSTextureAddressMode[16];
        TextureFilterMode eDSTextureFilterMode[16];
        ID3D11ShaderResourceView* pDSTexture[16];
        unsigned int uiDSTextureMinLodMode[16];
        TextureAddressMode ePSTextureAddressMode[16];
        TextureFilterMode ePSTextureFilterMode[16];
        ID3D11ShaderResourceView* pPSTexture[16];
        unsigned int uiPSTextureMinLodMode[16];
        TextureAddressMode eCSTextureAddressMode[16];
        TextureFilterMode eCSTextureFilterMode[16];
        ID3D11ShaderResourceView* pCSTexture[16];
        unsigned int uiCSTextureMinLodMode[16];
        ID3D11UnorderedAccessView* pCSUAV[8];
        ID3D11Buffer* pVertexConstantBuffer[3];
        ID3D11Buffer* pPixelConstantBuffer[3];
        ID3D11Buffer* pDomainConstantBuffer[3];
        ID3D11Buffer* pHullConstantBuffer[3];
        unsigned __int64 uiVertexDesc;
        VertexShader* pCurrentVertexShader;
        DomainShader* pCurrentDomainShader;
        HullShader* pCurrentHullShader;
        PixelShader* pCurrentPixelShader;
        D3D_PRIMITIVE_TOPOLOGY eTopology;
        NiPoint3A PosAdjust;
        NiPoint3A PreviousPosAdjust;
        ViewData CameraData;
        float ClearColor[4];
        float PreviousClearColor[4];
        unsigned char ClearStencil;
    };

    struct ConstantGroup
    {
        ID3D11Buffer* buffer;
        float* data;
        bool dataIsCPUWorkBuffer;
    };

    template<unsigned int Techniques, unsigned int Materials, unsigned int Geometries>
    struct StageBuffers
    {
        ID3D11Buffer* technique[Techniques];
        ID3D11Buffer* material[Materials];
        ID3D11Buffer* geometry[Geometries];
    };

    class Context
    {
    public:
        ID3D11DeviceContext* deferredContext;
        ID3D11Buffer* shaderConstantBuffer[541];
        StageBuffers<20, 10, 28> vertexBuffers;
        StageBuffers<20, 10, 20> hullBuffers, domainBuffers;
        StageBuffers<36, 20, 40> pixelBuffers;
        StageBuffers<20, 20, 34> computeBuffers;
        ID3D11Buffer* alphaTestConstantBuffer;
        ID3D11Buffer* perFrameConstantBuffer;
        ID3D11Buffer* computeConstantBuffer;
        ID3D11Buffer* instanceTransformConstantBuffer;
        ConstantGroup miscConstantGroup;
        RendererShadowState shadowState;
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawTriShape(TriShape*, unsigned int, unsigned int);
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0bfb0
void BSGraphics::Renderer::DrawTriShape(TriShape* apTriShape, unsigned int auiStartIndex,
                                       unsigned int auiNumTriangles)
{
    RendererShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    if (state.UsesVertexIndexBuffer) {
        const unsigned __int64 vertexDesc = apTriShape->uiVertexDesc;
        if (state.uiVertexDesc != vertexDesc) {
            state.uiDirty |= 0x20;
            state.uiVertexDesc = vertexDesc;
        }
    } else {
        state.uiVertexDesc = ~0ULL;
    }
    if (state.eTopology != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST &&
        state.eTopology != D3D11_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST) {
        state.uiDirty |= 0x40;
        state.eTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    }
    SetDirtyStates(false, false);

    if (state.UsesVertexIndexBuffer) {
        WaitBufferUntilReady(apTriShape->pIB, BSGraphics_pContext);
        BSGraphics_pContext->IASetIndexBuffer(apTriShape->pIB->pBuffer, DXGI_FORMAT_R16_UINT, apTriShape->pIB->DataOffset);
        unsigned int uistride = static_cast<unsigned int>((apTriShape->uiVertexDesc << 2) & 0x3C);
        unsigned int uioffset = apTriShape->pVB->DataOffset;
        WaitBufferUntilReady(apTriShape->pVB, BSGraphics_pContext);
        BSGraphics_pContext->IASetVertexBuffers(0, 1, &apTriShape->pVB->pBuffer, &uistride, &uioffset);
        BSGraphics_pContext->DrawIndexed(auiNumTriangles * 3, auiStartIndex, 0);
    } else {
        BSGraphics_pContext->IASetIndexBuffer(0, DXGI_FORMAT_UNKNOWN, 0);
        BSGraphics_pContext->IASetVertexBuffers(0, 0, 0, 0, 0);
        BSGraphics_pContext->Draw(auiNumTriangles * 3, 0);
    }
}
}   // namespace ns_BSGraphics_Renderer_DrawTriShape_BSGraphicsRenderer

// @f4 0x141d0c160  bsgraphics/win32/BSGraphicsRenderer.cpp:3715
namespace ns_BSGraphics_Renderer_DrawTriShape_IndexBuffer {
namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* buffer;

        unsigned int GetByteOffset() const
        {
            return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x48);
        }
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class ShadowState
    {
    public:
        unsigned int dirtyFlags;

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    class Context
    {
    public:
        ShadowState& GetShadowState()
        {
            return *reinterpret_cast<ShadowState*>(reinterpret_cast<char*>(this) + 0x1B70);
        }
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawTriShape(TriShape*, unsigned int, unsigned int, IndexBuffer*);
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0c160
void BSGraphics::Renderer::DrawTriShape(TriShape* apTriShape, unsigned int auiStartIndex,
                                        unsigned int auiNumTriangles, IndexBuffer* apAlternateIndexBuffer)
{
    ShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->GetShadowState() : BSGraphics_pDefaultContext->GetShadowState();
    const unsigned __int64 vertexDesc = apTriShape->uiVertexDesc;
    if (state.VertexDesc() != vertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = vertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST &&
        state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    }
    SetDirtyStates(false, false);

    IndexBuffer* indices = apAlternateIndexBuffer ? apAlternateIndexBuffer : apTriShape->pIB;
    WaitBufferUntilReady(indices, BSGraphics_pContext);
    BSGraphics_pContext->IASetIndexBuffer(indices->buffer, DXGI_FORMAT_R16_UINT, indices->GetByteOffset());

    unsigned int uistride = static_cast<unsigned int>((apTriShape->uiVertexDesc << 2) & 0x3C);
    unsigned int uioffset = apTriShape->pVB->GetByteOffset();
    WaitBufferUntilReady(apTriShape->pVB, BSGraphics_pContext);
    BSGraphics_pContext->IASetVertexBuffers(0, 1, &apTriShape->pVB->buffer, &uistride, &uioffset);
    BSGraphics_pContext->DrawIndexed(auiNumTriangles * 3, auiStartIndex, 0);
}
}   // namespace ns_BSGraphics_Renderer_DrawTriShape_IndexBuffer

// @f4 0x141d0c2a0  bsgraphics/win32/BSGraphicsRenderer.cpp:3620
namespace ns_BSGraphics_Renderer_DrawTriShapeLargeIndices {
namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* buffer;

        unsigned int GetByteOffset() const
        {
            return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x48);
        }
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class ShadowState
    {
    public:
        unsigned int dirtyFlags;

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    class Context
    {
    public:
        ShadowState& GetShadowState()
        {
            return *reinterpret_cast<ShadowState*>(reinterpret_cast<char*>(this) + 0x1B70);
        }
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawTriShapeLargeIndices(TriShape*, unsigned int, unsigned int);
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0c2a0
void BSGraphics::Renderer::DrawTriShapeLargeIndices(TriShape* apTriShape, unsigned int auiStartIndex,
                                        unsigned int auiNumTriangles)
{
    ShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->GetShadowState() : BSGraphics_pDefaultContext->GetShadowState();
    const unsigned __int64 vertexDesc = apTriShape->uiVertexDesc;
    if (state.VertexDesc() != vertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = vertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST &&
        state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    }
    SetDirtyStates(false, false);


    WaitBufferUntilReady(apTriShape->pIB, BSGraphics_pContext);
    BSGraphics_pContext->IASetIndexBuffer(apTriShape->pIB->buffer, DXGI_FORMAT_R32_UINT, apTriShape->pIB->GetByteOffset());

    unsigned int uistride = static_cast<unsigned int>((apTriShape->uiVertexDesc << 2) & 0x3C);
    unsigned int uioffset = apTriShape->pVB->GetByteOffset();
    WaitBufferUntilReady(apTriShape->pVB, BSGraphics_pContext);
    BSGraphics_pContext->IASetVertexBuffers(0, 1, &apTriShape->pVB->buffer, &uistride, &uioffset);
    BSGraphics_pContext->DrawIndexed(auiNumTriangles * 3, auiStartIndex, 0);
}
}   // namespace ns_BSGraphics_Renderer_DrawTriShapeLargeIndices

// @f4 0x141d0c3d0  bsgraphics/win32/BSGraphicsRenderer.cpp:3662
namespace ns_BSGraphics_Renderer_DrawInstancedTriShape {
namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* buffer;

        unsigned int GetByteOffset() const
        {
            return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x48);
        }
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class ShadowState
    {
    public:
        unsigned int dirtyFlags;

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    class Context
    {
    public:
        ShadowState& GetShadowState()
        {
            return *reinterpret_cast<ShadowState*>(reinterpret_cast<char*>(this) + 0x1B70);
        }
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawInstancedTriShape(TriShape*, unsigned int, unsigned int, unsigned int, unsigned __int64, VertexBuffer*);
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0c3d0
void BSGraphics::Renderer::DrawInstancedTriShape(TriShape* apTriShape, unsigned int auiStartIndex,
                                        unsigned int auiNumTrianglesPerInstance, unsigned int auiNumInstances,
                                               unsigned __int64 uiVertexDesc, VertexBuffer* apInstanceVB)
{
    ShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->GetShadowState() : BSGraphics_pDefaultContext->GetShadowState();

    if (state.VertexDesc() != uiVertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = uiVertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    }
    SetDirtyStates(false, false);


    WaitBufferUntilReady(apTriShape->pIB, BSGraphics_pContext);
    BSGraphics_pContext->IASetIndexBuffer(apTriShape->pIB->buffer, DXGI_FORMAT_R16_UINT, apTriShape->pIB->GetByteOffset());

    if (apInstanceVB) {
        unsigned int uistride[2] = {
            static_cast<unsigned int>((uiVertexDesc << 2) & 0x3C),
            static_cast<unsigned int>((uiVertexDesc >> 2) & 0x3C)
        };
        unsigned int uioffset[2] = {apTriShape->pVB->GetByteOffset(), apInstanceVB->GetByteOffset()};
        WaitBufferUntilReady(apTriShape->pVB, BSGraphics_pContext);
        WaitBufferUntilReady(apInstanceVB, BSGraphics_pContext);
        ID3D11Buffer* pbuffers[2] = {apTriShape->pVB->buffer, apInstanceVB->buffer};
        BSGraphics_pContext->IASetVertexBuffers(0, 2, pbuffers, uistride, uioffset);
    } else {
        unsigned int uistride = static_cast<unsigned int>((apTriShape->uiVertexDesc << 2) & 0x3C);
        unsigned int uioffset = apTriShape->pVB->GetByteOffset();
        WaitBufferUntilReady(apTriShape->pVB, BSGraphics_pContext);
        BSGraphics_pContext->IASetVertexBuffers(0, 1, &apTriShape->pVB->buffer, &uistride, &uioffset);
    }
    BSGraphics_pContext->DrawIndexedInstanced(auiNumTrianglesPerInstance * 3, auiNumInstances, auiStartIndex, 0, 0);
}
}   // namespace ns_BSGraphics_Renderer_DrawInstancedTriShape

// @f4 0x141d0c5c0  bsgraphics/win32/BSGraphicsRenderer.cpp:3996
// Object whose reference count is bumped; only the count field is known.
struct RefCountTarget {
    void* unk00;
    void* unk08;
    void* unk10;
    volatile long refCount; // 0x18
};

// src: reasoned name -- atomically increments the second argument's reference count
void BSGraphics_Renderer_IncRef_TriShape(void* context, RefCountTarget* target)
{
    _InterlockedIncrement(&target->refCount);
}

// @f4 0x141d0c5d0  bsgraphics/win32/BSGraphicsRenderer.cpp:4062
namespace ns_BSGraphics_Renderer_DecRef_TriShape {
struct TriShape;
struct Renderer;
struct IndexBuffer;
struct VertexBuffer;

struct TriShape
{
	char pad00[0x8];
	VertexBuffer* p8;
	IndexBuffer* p10;
	volatile long u18;
};

struct Renderer
{
	char pad00[0x18];
	unsigned __int64 u18;
    void DecRef(TriShape* apArg1);
};

struct IndexBuffer
{
	char pad00[0x38];
	volatile long u38;
};

struct VertexBuffer
{
	char pad00[0x38];
	volatile long u38;
};

extern unsigned __int64 BSGraphics_TriShapeCache_pAlloc;
void BSD3DResourceCreator_AddBufferToRelease(unsigned __int64, void*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_32_BSGraphics(unsigned __int64, TriShape*);

void Renderer::DecRef(TriShape* apTriShape)
{
	if (!_InterlockedDecrement(&apTriShape->u18))
	{
	IndexBuffer* p102 = apTriShape->p10;
	if (!_InterlockedDecrement(&apTriShape->p10->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(u18, p102);
	}
	VertexBuffer* v1 = apTriShape->p8;
	if (!_InterlockedDecrement(&apTriShape->p8->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(u18, v1);
	}
	BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_32_BSGraphics(BSGraphics_TriShapeCache_pAlloc, apTriShape);
	}
}
}   // namespace ns_BSGraphics_Renderer_DecRef_TriShape

// @f4 0x141d0c640  bsgraphics/win32/BSGraphicsRenderer.cpp:3759
namespace ns_BSGraphics_Renderer_CreateDynamicTriShape_ushort {
class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
    template <int Size, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

namespace BSGraphics
{
    struct ResourceCacheAllocator;
    class Buffer;
    class IndexBuffer;
    class VertexBuffer;
}

class BSD3DResourceCreator
{
public:
    struct BufferCreationRequest
    {
        void* unk00;
        unsigned int bufferType;
        unsigned int byteSize;
        unsigned char creationFlags;
    };

    BSGraphics::Buffer* AddBufferToCreate(const BufferCreationRequest&, const void*);
};

extern BSSmallBlockAllocatorUtil::TLockingUserPool<40, BSGraphics::ResourceCacheAllocator,
                                                   BSNonReentrantSpinLock>* BSGraphics_DynamicTriShapeCache_pAlloc;
extern __declspec(thread) unsigned char BSD3DResourceCreator_bCreateBypassHeap;

namespace BSGraphics
{
    class TriShape
    {
    public:
        TriShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}

        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class DynamicTriShape : public TriShape
    {
    public:
        DynamicTriShape() : uiDynamicBufferSize(0) {}
        unsigned int uiDynamicBufferSize;
    };

    struct RendererData
    {
        void* unk00;
        BSD3DResourceCreator* resourceCreator;
    };

    class Renderer
    {
    public:
        VertexBuffer* CreateVertexBuffer(unsigned int&, void*, unsigned int, unsigned __int64);
        DynamicTriShape* CreateDynamicTriShape(void*, unsigned int, unsigned __int64, unsigned int, unsigned short*, unsigned int);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d0c640
BSGraphics::DynamicTriShape* BSGraphics::Renderer::CreateDynamicTriShape(void* apStaticData, unsigned int auiStaticDataSize,
                                                          unsigned __int64 auiVertexDesc,
                                                          unsigned int auiVertexCount, unsigned short* apIndices, unsigned int auiIndexCount)
{
    const unsigned int stride = static_cast<unsigned int>((auiVertexDesc << 2) & 0x3C);
    DynamicTriShape* shape = new (BSGraphics_DynamicTriShapeCache_pAlloc->Allocate()) DynamicTriShape;
    shape->pVB = CreateVertexBuffer(auiStaticDataSize, apStaticData, stride, auiVertexDesc);

    BSD3DResourceCreator::BufferCreationRequest request;
    request.bufferType = 1;
    request.byteSize = auiIndexCount * sizeof(*apIndices);
    request.creationFlags = BSD3DResourceCreator_bCreateBypassHeap;
    shape->pIB = reinterpret_cast<IndexBuffer*>(Data.resourceCreator->AddBufferToCreate(request, apIndices));
    shape->uiVertexDesc = auiVertexDesc;
    shape->uiRefCount = 1;
    shape->uiDynamicBufferSize = static_cast<unsigned int>((auiVertexDesc >> 2) & 0x3C) * auiVertexCount;
    return shape;
}
}   // namespace ns_BSGraphics_Renderer_CreateDynamicTriShape_ushort

// @f4 0x141d0c740  bsgraphics/win32/BSGraphicsRenderer.cpp:3771
namespace ns_BSGraphics_Renderer_CreateDynamicTriShape_BSGraphicsRenderer {
inline void* operator new(size_t, void* where) { return where; }

struct Pool {
    uint8_t unk00[0x10];
    void* allocator;
};

struct Allocator;
extern Allocator* BSGraphics_DynamicTriShapeCache_pAlloc;
void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_40_BSGraphics(Allocator* allocator);

struct DynamicTriShape {
    DynamicTriShape() : key(0), value(0), owner(0), refs(0), cost(0) {}

    void* key;
    void* value;
    void* owner;
    uint32_t refs;
    uint32_t unk1c;
    uint32_t cost;
};

struct Renderer {
    DynamicTriShape* BSGraphics_Renderer_CreateDynamicTriShape(void* key, uint32_t scale);
    Pool* BSGraphics_Renderer_GetParticlesDynamicTriShape();
    void* BSGraphics_Renderer_CreateVertexBuffer(uint32_t* status, void* a, void* b, void* key);
};

// Creates a cache node for key.
DynamicTriShape* Renderer::BSGraphics_Renderer_CreateDynamicTriShape(void* auiVertexDesc, uint32_t scale) {
    Pool* pool = BSGraphics_Renderer_GetParticlesDynamicTriShape();
    DynamicTriShape* node = new (BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_40_BSGraphics(BSGraphics_DynamicTriShapeCache_pAlloc)) DynamicTriShape();
    uint32_t status = 0;
    node->value = BSGraphics_Renderer_CreateVertexBuffer(&status, 0, 0, auiVertexDesc);
    node->owner = pool->allocator;
    node->key = auiVertexDesc;
    node->refs = 1;
    node->cost = ((reinterpret_cast<uintptr_t>(auiVertexDesc) >> 2) & 0x3c) * scale;
    return node;
}
}   // namespace ns_BSGraphics_Renderer_CreateDynamicTriShape_BSGraphicsRenderer

// @f4 0x141d0c7f0  bsgraphics/win32/BSGraphicsRenderer.cpp:3808
namespace ns_BSGraphics_Renderer_GetParticlesDynamicTriShape {
// src: PC_PDB_2019 0x141d0c7f0

namespace BSGraphics {

// A dynamic vertex or index buffer: the resource data the renderer owns plus the description it was created from.
class Buffer
{
public:
    void SetData(void* pData)
    {
        uiOffset = 0xFFFFFFFF;
        this->pData = pData;
    }

    void*    pData;          // +0x00  the copy in system memory
    void*    pUnknown08;     // +0x08
    void*    pUnknown10;     // +0x10
    void*    pUnknown18;     // +0x18
    void*    pUnknown20;     // +0x20
    void*    pUnknown28;     // +0x28
    unsigned int uiFlags;    // +0x30  0xFFFFFFFF while the buffer has no resource
    unsigned int uiSize;     // +0x34
    unsigned int uiOffset;   // +0x38  0xFFFFFFFF while the buffer is unbound
    unsigned int uiUnknown3c;// +0x3c
    unsigned int uiCount;    // +0x40
    unsigned int uiUnknown44;// +0x44
    unsigned int uiUnknown48;// +0x48
    unsigned short usUnknown4c; // +0x4c
    unsigned char  ucUnknown4e; // +0x4e
};

// A triangle list kept in the renderer's dynamic buffers.
class DynamicTriShape
{
public:
    unsigned long long uiVertexDesc;        // +0x00  the vertex description the shape needs
    Buffer*            pVertexBuffer;       // +0x08
    Buffer*            pIndexBuffer;        // +0x10
    unsigned int       uiBufferIndex;       // +0x18  0xFFFFFFFF while the shape has no buffer
    unsigned int       uiUnknown1c;         // +0x1c
    unsigned int       uiDynamicBufferSize; // +0x20
    unsigned int       uiUnknown24;         // +0x24
};

class Renderer
{
public:
    DynamicTriShape* GetParticlesDynamicTriShape();
};

}  // namespace BSGraphics

// The renderer's thread-local state: the particle geometry the renderer keeps bound.
struct RENDERER_STATE
{
    unsigned char aucUnknown[0x2e38];   // +0x0000
    void*         pParticleIndexBuffer; // +0x2e38
    void*         pParticleVertexBuffer;// +0x2e40
};

// The particle geometry. The getter fills them in on first use; the mask records which of them are ready.
extern __declspec(align(16)) BSGraphics::Buffer vb_BSGraphicsRenderer;   // vb
extern __declspec(align(16)) BSGraphics::Buffer ib_BSGraphicsRenderer;   // ib
extern BSGraphics::DynamicTriShape  trishape;   // trishape
extern unsigned int                 S19_BSGraphicsRenderer;   // initialised mask (bit 0 vb, bit 1 ib, bit 2 trishape)
extern __declspec(thread) RENDERER_STATE* BSGraphics_pCurContext;

BSGraphics::DynamicTriShape* BSGraphics::Renderer::GetParticlesDynamicTriShape()
{
    unsigned int uiMask = S19_BSGraphicsRenderer;

    if (!(uiMask & 1))
    {
        vb_BSGraphicsRenderer.uiFlags = 0xFFFFFFFF;
        vb_BSGraphicsRenderer.pData = 0;
        vb_BSGraphicsRenderer.pUnknown08 = 0;
        vb_BSGraphicsRenderer.pUnknown10 = 0;
        vb_BSGraphicsRenderer.pUnknown18 = 0;
        vb_BSGraphicsRenderer.pUnknown20 = 0;
        vb_BSGraphicsRenderer.pUnknown28 = 0;
        vb_BSGraphicsRenderer.uiSize = 0;
        vb_BSGraphicsRenderer.uiOffset = 0;
        vb_BSGraphicsRenderer.uiUnknown3c = 0;
        vb_BSGraphicsRenderer.uiCount = 0;
        uiMask |= 1;
        S19_BSGraphicsRenderer = uiMask;
        vb_BSGraphicsRenderer.uiUnknown44 = 0;
        vb_BSGraphicsRenderer.uiUnknown48 = 0;
        vb_BSGraphicsRenderer.usUnknown4c = 0;
        vb_BSGraphicsRenderer.ucUnknown4e = 0;
    }

    if (!(uiMask & 2))
    {
        ib_BSGraphicsRenderer.uiFlags = 0xFFFFFFFF;
        ib_BSGraphicsRenderer.pData = 0;
        ib_BSGraphicsRenderer.pUnknown08 = 0;
        ib_BSGraphicsRenderer.pUnknown10 = 0;
        ib_BSGraphicsRenderer.pUnknown18 = 0;
        ib_BSGraphicsRenderer.pUnknown20 = 0;
        ib_BSGraphicsRenderer.pUnknown28 = 0;
        ib_BSGraphicsRenderer.uiSize = 0;
        ib_BSGraphicsRenderer.uiOffset = 0;
        ib_BSGraphicsRenderer.uiUnknown3c = 0;
        ib_BSGraphicsRenderer.uiCount = 0;
        uiMask |= 2;
        S19_BSGraphicsRenderer = uiMask;
        ib_BSGraphicsRenderer.uiUnknown44 = 0;
        ib_BSGraphicsRenderer.uiUnknown48 = 0;
        ib_BSGraphicsRenderer.usUnknown4c = 0;
        ib_BSGraphicsRenderer.ucUnknown4e = 0;
    }

    RENDERER_STATE* pState = BSGraphics_pCurContext;

    vb_BSGraphicsRenderer.SetData(pState->pParticleVertexBuffer);
    ib_BSGraphicsRenderer.SetData(pState->pParticleIndexBuffer);

    if (!(uiMask & 4))
    {
        trishape.uiBufferIndex = 0xFFFFFFFF;
        trishape.uiVertexDesc = 0x4840203002000041ULL;
        uiMask |= 4;
        S19_BSGraphicsRenderer = uiMask;
        trishape.pVertexBuffer = &vb_BSGraphicsRenderer;
        trishape.uiDynamicBufferSize = 1;
        trishape.pIndexBuffer = &ib_BSGraphicsRenderer;
    }

    return &trishape;
}
}   // namespace ns_BSGraphics_Renderer_GetParticlesDynamicTriShape

// @f4 0x141d0c960  bsgraphics/win32/BSGraphicsRenderer.cpp:3831
namespace ns_BSGraphics_Renderer_MapDynamicTriShapeDynamicData {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);

extern uint32_t BSGraphics_FrameIndex;

struct ID3D11DeviceContext {
public:
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual void unused8() = 0;
    virtual void unused9() = 0;
    virtual void unused10() = 0;
    virtual void unused11() = 0;
    virtual void unused12() = 0;
    virtual void unused13() = 0;
    virtual uint32_t Map(void* resource, uint32_t subresource, uint32_t mapType, uint32_t flags, void* mapped) = 0;
};

class VertexBuffer {
public:
    void* buffer;           // 0x00
    char pad0[0x1c];
    void** waitHandle;      // 0x28
    char pad1[0x14];
    uint32_t waitCount;     // 0x44
};

class BSDynamicTriShape {
public:
    char pad0[0x190];
    VertexBuffer* dynamicData;   // 0x190
    uint32_t uiOffset;            // 0x198
};

namespace BSGraphics {

class DynamicTriShapeDrawData {
public:
    void* pBuffer;          // 0x00
    uint32_t Offset;        // 0x08
};

class DynamicTriShape {
public:
    char pad0[0x20];
    uint32_t uiDynamicBufferSize;   // 0x20
};

class RendererData {
public:
    char pad0[0x2d90];
    void* buffers[8];       // 0x2d90
};

void* AllocateAndMapDynamicVertexBuffer(ID3D11DeviceContext* context, uint32_t size, uint32_t& offset, uint32_t& bufferIndex);

class Renderer {
public:
    // src: PC_PDB_2019 0x141d0c960
    void* MapDynamicTriShapeDynamicData(BSDynamicTriShape* apDynTriShape, DynamicTriShape* apTriShape, DynamicTriShapeDrawData& arDrawData, uint32_t auiSize);
};

} // namespace BSGraphics

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern __declspec(thread) BSGraphics::RendererData* BSGraphics_pCurContext;

struct MappedSubresource {
    void* pData;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

// src: PC_PDB_2019 0x141d0c960
void* BSGraphics::Renderer::MapDynamicTriShapeDynamicData(BSDynamicTriShape* apDynTriShape, DynamicTriShape* apTriShape, DynamicTriShapeDrawData& arDrawData, uint32_t auiSize)
{
    if (apDynTriShape) {
        if (apDynTriShape->dynamicData && apDynTriShape->dynamicData->waitCount > 0)
            WaitForSingleObjectEx(*apDynTriShape->dynamicData->waitHandle, 0xFFFFFFFFu, 0);

        arDrawData.pBuffer = apDynTriShape->dynamicData->buffer;
        arDrawData.Offset = apDynTriShape->uiOffset * BSGraphics_FrameIndex;

        MappedSubresource mappedData;
        BSGraphics_pContext->Map(arDrawData.pBuffer, 0, 5, 0, &mappedData);
        return (char*)mappedData.pData + arDrawData.Offset;
    }

    uint32_t size = auiSize;
    if (size == 0 && apTriShape)
        size = apTriShape->uiDynamicBufferSize;

    uint32_t bufferIndex = 0;
    void* mappedData = AllocateAndMapDynamicVertexBuffer(BSGraphics_pContext, size, arDrawData.Offset, bufferIndex);
    arDrawData.pBuffer = BSGraphics_pCurContext->buffers[bufferIndex];
    return mappedData;
}
}   // namespace ns_BSGraphics_Renderer_MapDynamicTriShapeDynamicData

// @f4 0x141d0ca80  bsgraphics/win32/BSGraphicsRenderer.cpp:3869
namespace ns_BSGraphics_Renderer_UnmapDynamicTriShapeDynamicData {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern __declspec(thread) uint32_t BSGraphics_pContext;

void BSGraphics_Renderer_UnmapDynamicTriShapeDynamicData(uint64_t self,uint64_t apTriShape,uint64_t *arDrawData)
{
  int64_t *value1;

  value1 = *(int64_t **)
            &BSGraphics_pContext;
                     ((Callback3V)(*(uint64_t *)(*value1 + 0x78)))((uint64_t)(value1), (uint64_t)(*arDrawData), (uint64_t)(0));
  return;
}
}   // namespace ns_BSGraphics_Renderer_UnmapDynamicTriShapeDynamicData

// @f4 0x141d0cac0  bsgraphics/win32/BSGraphicsRenderer.cpp:3884
namespace ns_BSGraphics_Renderer_DrawDynamicTriShape {
struct D3DBuffer;
struct Context;
struct ContextMethods {
  void *deviceMethods[12];
  void (*DrawIndexed)(Context *, unsigned, unsigned, int);
  void *more1[5];
  void (*IASetVertexBuffers)(Context *, unsigned, unsigned, D3DBuffer **,
                             unsigned *, unsigned *);
  void (*IASetIndexBuffer)(Context *, D3DBuffer *, unsigned, unsigned);
};
struct Context {
  ContextMethods *methods;
};
struct IndexBuffer {
  D3DBuffer *buffer;
  char data[0x40];
  unsigned offset;
};
struct DrawState {
  unsigned dirtyFlags;
  char pad0[0x67c];
  unsigned long long vertexDesc;
  char pad1[0x20];
  unsigned topology;
};
struct RenderState {
  char deviceData[0x1b70];
  DrawState draw;
};
struct DynamicTriShape {
  unsigned long long vertexDesc;
  IndexBuffer *vertexBuffer;
  IndexBuffer *indexBuffer;
};
struct DynamicTriShapeDrawData {
  D3DBuffer *buffer;
  unsigned offset;
};
extern __declspec(thread) Context *BSGraphics_pContext;
extern __declspec(thread) RenderState *BSGraphics_pCurContext;
extern RenderState *BSGraphics_pDefaultContext;
extern void BSGraphics_SetDirtyStates(bool abFlush, bool abIsComputeShader);

namespace BSGraphics {
struct Renderer {
  void DrawDynamicTriShape(DynamicTriShape *apTriShape,
                           DynamicTriShapeDrawData &arDrawData,
                           unsigned auiStartIndex, unsigned auiNumTriangles,
                           IndexBuffer *apAlternateIndexBuffer);
};
// src: PC_PDB_2019 0x141d0cac0
void Renderer::DrawDynamicTriShape(DynamicTriShape *apTriShape,
                                   DynamicTriShapeDrawData &arDrawData,
                                   unsigned auiStartIndex,
                                   unsigned auiNumTriangles,
                                   IndexBuffer *apAlternateIndexBuffer) {
  DrawState &state =
      BSGraphics_pCurContext ? BSGraphics_pCurContext->draw : BSGraphics_pDefaultContext->draw;
  unsigned long long desc = apTriShape->vertexDesc;
  if (state.vertexDesc != desc) {
    state.dirtyFlags |= 0x20;
    state.vertexDesc = desc;
  }
  if (state.topology != 4) {
    state.dirtyFlags |= 0x40;
    state.topology = 4;
  }
  BSGraphics_SetDirtyStates(false, false);
  IndexBuffer *ib = apAlternateIndexBuffer ? apAlternateIndexBuffer
                                         : apTriShape->indexBuffer;
  BSGraphics_pContext->methods->IASetIndexBuffer(BSGraphics_pContext, ib->buffer, 0x39,
                                           ib->offset);
  unsigned uioffset[2];
  unsigned uistride[2];
  D3DBuffer *pbuffers[2];
  uistride[0] = (unsigned)(apTriShape->vertexDesc << 2) & 0x3c;
  uistride[1] = (unsigned)(apTriShape->vertexDesc >> 2) & 0x3c;
  uioffset[0] = apTriShape->vertexBuffer->offset;
  uioffset[1] = arDrawData.offset;
  pbuffers[0] = apTriShape->vertexBuffer->buffer;
  pbuffers[1] = arDrawData.buffer;
  BSGraphics_pContext->methods->IASetVertexBuffers(BSGraphics_pContext, 0, 2, pbuffers,
                                             uistride, uioffset);
  BSGraphics_pContext->methods->DrawIndexed(BSGraphics_pContext, auiNumTriangles * 3,
                                      auiStartIndex, 0);
}
}
}   // namespace ns_BSGraphics_Renderer_DrawDynamicTriShape

// @f4 0x141d0cc10  bsgraphics/win32/BSGraphicsRenderer.cpp:3913
namespace ns_BSGraphics_Renderer_DrawParticleShaderTriShape {
struct ID3D11InputLayout;
struct ID3D11Device;

enum DXGI_FORMAT {
  DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
  DXGI_FORMAT_R32G32B32_FLOAT = 6,
  DXGI_FORMAT_R8G8B8A8_UINT = 30,
  DXGI_FORMAT_R8G8B8A8_SINT = 32,
  DXGI_FORMAT_R16_UINT = 57,
  DXGI_FORMAT_R8G8B8A8_UNORM = 28,
  DXGI_FORMAT_R16G16_FLOAT = 34,
  DXGI_FORMAT_R32_FLOAT = 41
};

enum D3D11_INPUT_CLASSIFICATION {
  D3D11_INPUT_PER_VERTEX_DATA,
  D3D11_INPUT_PER_INSTANCE_DATA
};

struct D3D11_INPUT_ELEMENT_DESC {
  const char *SemanticName;
  unsigned int SemanticIndex;
  DXGI_FORMAT Format;
  unsigned int InputSlot;
  unsigned int AlignedByteOffset;
  D3D11_INPUT_CLASSIFICATION InputSlotClass;
  unsigned int InstanceDataStepRate;
};

struct DeviceMethods {
  void *earlierMethods[11];
  long (*CreateInputLayout)(ID3D11Device *, const D3D11_INPUT_ELEMENT_DESC *,
                            unsigned int, const void *, unsigned __int64,
                            ID3D11InputLayout **);
};

struct ID3D11Device {
  const DeviceMethods *methods;
};

struct VertexShaderRecord {
  unsigned char header[0x10];
  unsigned int bytecodeLength;
  unsigned char shaderData[0x74];
  unsigned char bytecode[1];
};

struct PipelineState {
  unsigned dirty;
  unsigned char state[0x684];
  VertexShaderRecord *vertexShader;
  char shaderState[0x18];
  unsigned topology;
};

struct RenderContext {
  unsigned char contextData[0x1b70];
  PipelineState pipeline;
  char renderTargets[0x2d90 - 0x1b70 - sizeof(PipelineState)];
  struct ID3D11Buffer *dynamicBuffers[8];
  struct ID3D11Query *completionQueries[8];
  unsigned queryResults[8];
  unsigned currentBuffer, writeOffset;
  ID3D11Buffer *quadIndexBuffer;
  char shaderResources[0x2fe0 - 0x2e40];
  ID3D11InputLayout *quadLayout;
};

extern __declspec(thread) RenderContext *BSGraphics_pCurContext;
extern RenderContext *BSGraphics_pDefaultContext;
extern ID3D11Device *BSGraphics_pDevice;

struct ID3D11DeviceContext;
struct ContextMethods {
  void *deviceMethods[12];
  void (*drawIndexed)(ID3D11DeviceContext *, unsigned, unsigned, int);
  void *misc[2];
  void (*unmap)(ID3D11DeviceContext *, ID3D11Buffer *, unsigned);
  void *setConstantBuffers;
  void (*setLayout)(ID3D11DeviceContext *, ID3D11InputLayout *);
  void (*setVertexBuffers)(ID3D11DeviceContext *, unsigned, unsigned,
                           ID3D11Buffer *const *, const unsigned *,
                           const unsigned *);
  void (*setIndexBuffer)(ID3D11DeviceContext *, ID3D11Buffer *, DXGI_FORMAT,
                         unsigned);
};
struct ID3D11DeviceContext {
  const ContextMethods *methods;
};
extern __declspec(thread) ID3D11DeviceContext *BSGraphics_pContext;
extern void *BSGraphics_AllocateAndMapDynamicVertexBuffer(ID3D11DeviceContext *, unsigned, unsigned &,
                           unsigned &);
extern void BSGraphics_SetDirtyStates(unsigned, unsigned);
struct QuadVertex {
  float position[4], normal[4], texcoord[3];
  unsigned color;
};
void BSGraphics_Renderer_DrawParticleShaderTriShape(void *, const QuadVertex *apVertexData, unsigned count) {
  PipelineState *pipeline =
      BSGraphics_pCurContext ? &BSGraphics_pCurContext->pipeline : &BSGraphics_pDefaultContext->pipeline;
  unsigned uistride = sizeof(QuadVertex), offset = 0, buffer = 0;
  unsigned bytes = count * uistride;
  void *target = BSGraphics_AllocateAndMapDynamicVertexBuffer(BSGraphics_pContext, bytes, offset, buffer);
  memcpy_s(target, bytes, apVertexData, bytes);
  const size_t vertexBuffer = buffer;
  BSGraphics_pContext->methods->unmap(BSGraphics_pContext,
                                BSGraphics_pCurContext->dynamicBuffers[vertexBuffer], 0);
  if (pipeline->topology != 4) {
    pipeline->dirty |= 0x40;
    pipeline->topology = 4;
  }
  pipeline->dirty &= ~0x20u;
  BSGraphics_SetDirtyStates(0, 0);
  ID3D11InputLayout *pparticleInputLayout = BSGraphics_pCurContext->quadLayout;
  if (!pparticleInputLayout) {
    D3D11_INPUT_ELEMENT_DESC elements[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 0,
         D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"NORMAL", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 16,
         D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"TEXCOORD", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 32,
         D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"TEXCOORD", 1, DXGI_FORMAT_R8G8B8A8_SINT, 0, 44,
         D3D11_INPUT_PER_VERTEX_DATA, 0}};
    VertexShaderRecord *shader = pipeline->vertexShader;
    BSGraphics_pDevice->methods->CreateInputLayout(BSGraphics_pDevice, elements, 4,
                                              shader->bytecode,
                                              shader->bytecodeLength, &pparticleInputLayout);
  }
  BSGraphics_pContext->methods->setLayout(BSGraphics_pContext, pparticleInputLayout);
  pipeline->dirty |= 0x20;
  BSGraphics_pContext->methods->setIndexBuffer(
      BSGraphics_pContext, BSGraphics_pCurContext->quadIndexBuffer, DXGI_FORMAT_R16_UINT, 0);
  BSGraphics_pContext->methods->setVertexBuffers(
      BSGraphics_pContext, 0, 1, &BSGraphics_pCurContext->dynamicBuffers[vertexBuffer],
      &uistride, &offset);
  BSGraphics_pContext->methods->drawIndexed(BSGraphics_pContext, (count / 4) * 6, 0, 0);
}
}   // namespace ns_BSGraphics_Renderer_DrawParticleShaderTriShape

// @f4 0x141d0ce60  bsgraphics/win32/BSGraphicsRenderer.cpp:4004
struct CounterContext
{
    long* Count()
    {
        return reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(this) + 0x18);
    }
};

void BSGraphics_Renderer_IncRef_DynamicTriShape(void*, CounterContext* context)
{
    _InterlockedIncrement(context->Count());
}

// @f4 0x141d0ce70  bsgraphics/win32/BSGraphicsRenderer.cpp:4075
namespace ns_BSGraphics_Renderer_DecRef_DynamicTriShape {
struct DynamicTriShape;
struct Renderer;
struct IndexBuffer;
struct VertexBuffer;

struct DynamicTriShape
{
	char pad00[0x8];
	VertexBuffer* p8;
	IndexBuffer* p10;
	volatile long u18;
};

struct Renderer
{
	char pad00[0x18];
	unsigned __int64 u18;
    void DecRef(DynamicTriShape* apArg1);
};

struct IndexBuffer
{
	char pad00[0x38];
	volatile long u38;
};

struct VertexBuffer
{
	char pad00[0x38];
	volatile long u38;
};

extern unsigned __int64 BSGraphics_DynamicTriShapeCache_pAlloc;
void BSD3DResourceCreator_AddBufferToRelease(unsigned __int64, void*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_40_BSGraphics(unsigned __int64, DynamicTriShape*);

void Renderer::DecRef(DynamicTriShape* apTriShape)
{
	if (!_InterlockedDecrement(&apTriShape->u18))
	{
	IndexBuffer* p102 = apTriShape->p10;
	if (!_InterlockedDecrement(&apTriShape->p10->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(u18, p102);
	}
	VertexBuffer* v1 = apTriShape->p8;
	if (!_InterlockedDecrement(&apTriShape->p8->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(u18, v1);
	}
	BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_40_BSGraphics(BSGraphics_DynamicTriShapeCache_pAlloc, apTriShape);
	}
}
}   // namespace ns_BSGraphics_Renderer_DecRef_DynamicTriShape

// @f4 0x141d0cee0  bsgraphics/win32/BSGraphicsRenderer.cpp:4164
namespace ns_BSGraphics_Renderer_CreateLineShape {
struct JobManager;
struct JobQueue;
struct JobPool;
struct JobInput;
struct JobPayload;
struct JobTicket;
struct JobCompletion;

struct LineShape
{
    uintptr_t identifier;
    JobPayload* payload;
    JobTicket* ticket;
    uint32_t state;

    LineShape() : identifier(0), payload(0), ticket(0), state(0) {}
};

struct JobSubmitOptions
{
    void* context;
    uint32_t mode;
    uint32_t batchSize;
    uint8_t threadFlags;
};

struct JobManager
{
    void* dispatch;
    JobPool* entries;
    JobCompletion* completion;
    JobQueue* queue;
};

extern JobPool* BSGraphics_LineShapeCache_pAlloc;
extern __declspec(thread) uint8_t BSD3DResourceCreator_bCreateBypassHeap;

void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_32_BSGraphics(JobPool* pool);
JobPayload* BSGraphics_Renderer_CreateVertexBuffer(JobManager* manager, uint32_t* requestKey,
                          JobInput* input, uint32_t slotOffset, uintptr_t identifier);
JobTicket* BSD3DResourceCreator_AddBufferToCreate(JobQueue* queue, const JobSubmitOptions& options, JobCompletion* completion);

LineShape* BSGraphics_Renderer_CreateLineShape(JobManager* manager, JobInput* apData, uint32_t auiDataSize,
                     uintptr_t auiVertexDesc, void*, JobCompletion* apIndices, uint32_t auiIndexCount)
{
    const size_t slotOffset = (auiVertexDesc * 4) & 0x3c;
    void* memory = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_32_BSGraphics(BSGraphics_LineShapeCache_pAlloc);
    LineShape* entry = memory ? new (memory) LineShape : 0;
    entry->payload = BSGraphics_Renderer_CreateVertexBuffer(manager, &auiDataSize, apData, static_cast<uint32_t>(slotOffset), auiVertexDesc);
    JobSubmitOptions options;
    options.mode = 1;
    options.batchSize = auiIndexCount * 2;
    options.threadFlags = BSD3DResourceCreator_bCreateBypassHeap;
    JobTicket* ticket = BSD3DResourceCreator_AddBufferToCreate(manager->queue, options, apIndices);
    entry->identifier = auiVertexDesc;
    entry->ticket = ticket;
    entry->state = 1;
    return entry;
}
}   // namespace ns_BSGraphics_Renderer_CreateLineShape

// @f4 0x141d0cfd0  bsgraphics/win32/BSGraphicsRenderer.cpp:4230
namespace ns_BSGraphics_Renderer_DrawLineShape {
class BSEventFlag;

namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        unsigned int SRAcquire, UAVAcquire, PendingRequests, DataOffset;
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class LineShape : public TriShape {};

    struct __declspec(align(16)) RendererShadowState
    {
    public:
        unsigned int dirtyFlags;

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    struct ConstantGroup
    {
        ID3D11Buffer* buffer;
        float* data;
        bool dataIsCPUWorkBuffer;
    };

    template<unsigned int Techniques, unsigned int Materials, unsigned int Geometries>
    struct StageBuffers
    {
        ID3D11Buffer* technique[Techniques];
        ID3D11Buffer* material[Materials];
        ID3D11Buffer* geometry[Geometries];
    };

    class Context
    {
    public:
        ID3D11DeviceContext* deferredContext;
        ID3D11Buffer* shaderConstantBuffer[541];
        StageBuffers<20, 10, 28> vertexBuffers;
        StageBuffers<20, 10, 20> hullBuffers, domainBuffers;
        StageBuffers<36, 20, 40> pixelBuffers;
        StageBuffers<20, 20, 34> computeBuffers;
        ID3D11Buffer* alphaTestConstantBuffer;
        ID3D11Buffer* perFrameConstantBuffer;
        ID3D11Buffer* computeConstantBuffer;
        ID3D11Buffer* instanceTransformConstantBuffer;
        ConstantGroup miscConstantGroup;
        RendererShadowState shadowState;
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawLineShape(LineShape*, unsigned int);
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0cfd0
void BSGraphics::Renderer::DrawLineShape(LineShape* apLineShape, unsigned int auiNumLines)
{
    RendererShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    const unsigned __int64 vertexDesc = apLineShape->uiVertexDesc;
    if (state.VertexDesc() != vertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = vertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_LINELIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_LINELIST;
    }
    SetDirtyStates(false, false);


    WaitBufferUntilReady(apLineShape->pIB, BSGraphics_pContext);
    BSGraphics_pContext->IASetIndexBuffer(apLineShape->pIB->pBuffer, DXGI_FORMAT_R16_UINT, apLineShape->pIB->DataOffset);

    unsigned int uistride = static_cast<unsigned int>((apLineShape->uiVertexDesc << 2) & 0x3C);
    unsigned int uioffset = apLineShape->pVB->DataOffset;
    WaitBufferUntilReady(apLineShape->pVB, BSGraphics_pContext);
    BSGraphics_pContext->IASetVertexBuffers(0, 1, &apLineShape->pVB->pBuffer, &uistride, &uioffset);
    BSGraphics_pContext->DrawIndexed(auiNumLines * 2, 0, 0);
}
}   // namespace ns_BSGraphics_Renderer_DrawLineShape

// @f4 0x141d0d0f0  bsgraphics/win32/BSGraphicsRenderer.cpp:4009
namespace ns_BSGraphics_Renderer_IncRef_LineShape {
// Object whose word at offset 0x18 is bumped atomically by BSGraphics_Renderer_IncRef_LineShape.
struct LineShape
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
};

// 32-bit atomic increment intrinsic.
extern "C" long _InterlockedIncrement(int volatile*);

void BSGraphics_Renderer_IncRef_LineShape(void* context, LineShape* apLineShape)
{
    _InterlockedIncrement(&apLineShape->unk18);
}
}   // namespace ns_BSGraphics_Renderer_IncRef_LineShape

// @f4 0x141d0d100  bsgraphics/win32/BSGraphicsRenderer.cpp:4085
namespace ns_BSGraphics_Renderer_DecRef_LineShape {
struct LineShape;
struct Renderer;
struct IndexBuffer;
struct VertexBuffer;

struct LineShape
{
	char pad00[0x8];
	VertexBuffer* p8;
	IndexBuffer* p10;
	volatile long u18;
};

struct Renderer
{
	char pad00[0x18];
	unsigned __int64 u18;
    void DecRef(LineShape* apArg1);
};

struct IndexBuffer
{
	char pad00[0x38];
	volatile long u38;
};

struct VertexBuffer
{
	char pad00[0x38];
	volatile long u38;
};

extern unsigned __int64 BSGraphics_LineShapeCache_pAlloc;
void BSD3DResourceCreator_AddBufferToRelease(unsigned __int64, void*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_32_BSGraphics(unsigned __int64, LineShape*);

void Renderer::DecRef(LineShape* apLineShape)
{
	if (!_InterlockedDecrement(&apLineShape->u18))
	{
	IndexBuffer* p102 = apLineShape->p10;
	if (!_InterlockedDecrement(&apLineShape->p10->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(u18, p102);
	}
	VertexBuffer* v1 = apLineShape->p8;
	if (!_InterlockedDecrement(&apLineShape->p8->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(u18, v1);
	}
	BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_32_BSGraphics(BSGraphics_LineShapeCache_pAlloc, apLineShape);
	}
}
}   // namespace ns_BSGraphics_Renderer_DecRef_LineShape

// @f4 0x141d0d170  bsgraphics/win32/BSGraphicsRenderer.cpp:4176
// Returns a null pointer.
void *BSGraphics_Renderer_CreateDynamicLineShape()
{
    return 0;
}

// @f4 0x141d0d180  bsgraphics/win32/BSGraphicsRenderer.cpp:4195
namespace ns_BSGraphics_Renderer_CreateDynamicLineShape_ushort {
class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
    template <int Size, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

namespace BSGraphics
{
    struct ResourceCacheAllocator;
    class Buffer;
    class IndexBuffer;
    class VertexBuffer;
}

class BSD3DResourceCreator
{
public:
    struct BufferCreationRequest
    {
        void* unk00;
        unsigned int bufferType;
        unsigned int byteSize;
        unsigned char creationFlags;
    };

    BSGraphics::Buffer* AddBufferToCreate(const BufferCreationRequest&, const void*);
};

extern BSSmallBlockAllocatorUtil::TLockingUserPool<48, BSGraphics::ResourceCacheAllocator,
                                                   BSNonReentrantSpinLock>* BSGraphics_DynamicLineShapeCache_pAlloc;
extern __declspec(thread) unsigned char BSD3DResourceCreator_bCreateBypassHeap;

namespace BSGraphics
{
    class LineShape
    {
    public:
        LineShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}

        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class DynamicLineShape : public LineShape
    {
    public:
        DynamicLineShape() : uiDynamicBufferOffset(0), uiDynamicBufferSize(0), DynamicBufferIndex(~0u) {}
        unsigned int uiDynamicBufferOffset;
        unsigned int uiDynamicBufferSize;
        unsigned int DynamicBufferIndex;
    };

    struct RendererData
    {
        void* unk00;
        BSD3DResourceCreator* resourceCreator;
    };

    class Renderer
    {
    public:
        VertexBuffer* CreateVertexBuffer(unsigned int&, void*, unsigned int, unsigned __int64);
        DynamicLineShape* CreateDynamicLineShape(void*, unsigned int, unsigned __int64, unsigned int, unsigned short*, unsigned int);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d0d180
BSGraphics::DynamicLineShape* BSGraphics::Renderer::CreateDynamicLineShape(void* apStaticData, unsigned int auiStaticDataSize,
                                                          unsigned __int64 auiVertexDesc,
                                                          unsigned int auiVertexCount, unsigned short* apIndices, unsigned int auiIndexCount)
{
    const unsigned int stride = static_cast<unsigned int>((auiVertexDesc << 2) & 0x3C);
    DynamicLineShape* shape = new (BSGraphics_DynamicLineShapeCache_pAlloc->Allocate()) DynamicLineShape;
    shape->pVB = CreateVertexBuffer(auiStaticDataSize, apStaticData, stride, auiVertexDesc);

    BSD3DResourceCreator::BufferCreationRequest request;
    request.bufferType = 1;
    request.byteSize = auiIndexCount * sizeof(*apIndices);
    request.creationFlags = BSD3DResourceCreator_bCreateBypassHeap;
    shape->pIB = reinterpret_cast<IndexBuffer*>(Data.resourceCreator->AddBufferToCreate(request, apIndices));
    shape->uiVertexDesc = auiVertexDesc;
    shape->uiRefCount = 1;
    shape->uiDynamicBufferOffset = ~0u;
    shape->uiDynamicBufferSize = static_cast<unsigned int>((auiVertexDesc >> 2) & 0x3C) * auiVertexCount;
    return shape;
}
}   // namespace ns_BSGraphics_Renderer_CreateDynamicLineShape_ushort

// @f4 0x141d0d290  bsgraphics/win32/BSGraphicsRenderer.cpp:4212
namespace ns_BSGraphics_Renderer_MapDynamicLineShapeDynamicData {
struct Context;
struct DynamicLineShape
{
	char pad[0x20];
	uint32_t a;     // 0x20
	uint32_t count; // 0x24
	uint32_t b;     // 0x28
};

extern __declspec(thread) Context* BSGraphics_pContext;

void BSGraphics_AllocateAndMapDynamicVertexBuffer(Context* ctx, uint32_t count, uint32_t* a, uint32_t* b);

void BSGraphics_Renderer_MapDynamicLineShapeDynamicData(void* unused, DynamicLineShape* apLineShape, uint32_t auiSize)
{
	if (!auiSize)
		auiSize = apLineShape->count;
	BSGraphics_AllocateAndMapDynamicVertexBuffer(BSGraphics_pContext, auiSize, &apLineShape->a, &apLineShape->b);
}
}   // namespace ns_BSGraphics_Renderer_MapDynamicLineShapeDynamicData

// @f4 0x141d0d2d0  bsgraphics/win32/BSGraphicsRenderer.cpp:4225
namespace ns_BSGraphics_Renderer_UnmapDynamicLineShapeDynamicData {
// Caller-supplied record whose dispatch index lives at +0x28.
struct DynamicLineShape {
    uint8_t reserved00[0x28];
    uint32_t index;
};

struct Dispatcher;

// Vtable of the per-thread dispatcher; the handler slot is at +0x78.
struct DispatcherVtbl {
    uint8_t reserved00[0x78];
    void (*handler)(Dispatcher* self, void* element, int zero);
};

// The dispatcher object exposes its vtable as the first field.
struct Dispatcher {
    DispatcherVtbl* vtable;
};

// Table whose pointer array begins at +0x2d90.
struct HandlerTable {
    uint8_t reserved00[0x2d90];
    void* items[1];
};

// Per-thread slots at TLS offsets 0xb18 and 0xb20.
extern "C" __declspec(thread) Dispatcher* BSGraphics_pContext_global;
extern "C" __declspec(thread) HandlerTable* BSGraphics_pCurContext_global;

// Routes one element from the per-thread table through the per-thread dispatcher.
void BSGraphics_Renderer_UnmapDynamicLineShapeDynamicData(void* unused, DynamicLineShape* apLineShape)
{
    uint32_t index = apLineShape->index;
    Dispatcher* dispatcher = BSGraphics_pContext_global;
    HandlerTable* table = BSGraphics_pCurContext_global;
    void* element = table->items[index];
    dispatcher->vtable->handler(dispatcher, element, 0);
}
}   // namespace ns_BSGraphics_Renderer_UnmapDynamicLineShapeDynamicData

// @f4 0x141d0d320  bsgraphics/win32/BSGraphicsRenderer.cpp:4264
namespace ns_BSGraphics_Renderer_DrawDynamicLineShape {
class BSEventFlag;

namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        unsigned int SRAcquire, UAVAcquire, PendingRequests, DataOffset;
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class LineShape : public TriShape {};

    class DynamicLineShape : public LineShape
    {
    public:
        unsigned int uiDynamicBufferOffset, uiDynamicBufferSize, DynamicBufferIndex;
    };

    struct __declspec(align(16)) RendererShadowState
    {
    public:
        union {
            unsigned int dirtyFlags;
            unsigned char storage[0x910];
        };

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    struct ConstantGroup
    {
        ID3D11Buffer* buffer;
        float* data;
        bool dataIsCPUWorkBuffer;
    };

    template<unsigned int Techniques, unsigned int Materials, unsigned int Geometries>
    struct StageBuffers
    {
        ID3D11Buffer* technique[Techniques];
        ID3D11Buffer* material[Materials];
        ID3D11Buffer* geometry[Geometries];
    };

    class Context
    {
    public:
        ID3D11DeviceContext* deferredContext;
        ID3D11Buffer* shaderConstantBuffer[541];
        StageBuffers<20, 10, 28> vertexBuffers;
        StageBuffers<20, 10, 20> hullBuffers, domainBuffers;
        StageBuffers<36, 20, 40> pixelBuffers;
        StageBuffers<20, 20, 34> computeBuffers;
        ID3D11Buffer* alphaTestConstantBuffer;
        ID3D11Buffer* perFrameConstantBuffer;
        ID3D11Buffer* computeConstantBuffer;
        ID3D11Buffer* instanceTransformConstantBuffer;
        ConstantGroup miscConstantGroup;
        RendererShadowState shadowState, lastDrawCallShadowState;
        ID3D11Buffer* dynamicVertexBuffer[8];
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawDynamicLineShape(DynamicLineShape*, unsigned int, unsigned int);
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0d320
void BSGraphics::Renderer::DrawDynamicLineShape(DynamicLineShape* apLineShape, unsigned int auiStartIndex,
                                                unsigned int auiNumLines)
{
    RendererShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    const unsigned __int64 vertexDesc = apLineShape->uiVertexDesc;
    if (state.VertexDesc() != vertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = vertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_LINELIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_LINELIST;
    }
    SetDirtyStates(false, false);


    WaitBufferUntilReady(apLineShape->pIB, BSGraphics_pContext);
    BSGraphics_pContext->IASetIndexBuffer(apLineShape->pIB->pBuffer, DXGI_FORMAT_R16_UINT, apLineShape->pIB->DataOffset);

    unsigned int uistride[2] = {
        static_cast<unsigned int>((apLineShape->uiVertexDesc << 2) & 0x3C),
        static_cast<unsigned int>((apLineShape->uiVertexDesc >> 2) & 0x3C)
    };
    unsigned int uioffset[2] = {apLineShape->pVB->DataOffset, apLineShape->uiDynamicBufferOffset};
    WaitBufferUntilReady(apLineShape->pVB, BSGraphics_pContext);
    ID3D11Buffer* pbuffers[2] = {
        apLineShape->pVB->pBuffer,
        BSGraphics_pCurContext->dynamicVertexBuffer[apLineShape->DynamicBufferIndex]
    };
    BSGraphics_pContext->IASetVertexBuffers(0, 2, pbuffers, uistride, uioffset);
    BSGraphics_pContext->DrawIndexed(auiNumLines * 2, auiStartIndex, 0);
    apLineShape->uiDynamicBufferOffset = ~0u;
}
}   // namespace ns_BSGraphics_Renderer_DrawDynamicLineShape

// @f4 0x141d0d4b0  bsgraphics/win32/BSGraphicsRenderer.cpp:4017
struct ReferencePolicy;

struct SharedState
{
    uintptr_t ownerState;
    uintptr_t resourceState;
    uintptr_t cleanupState;
    volatile long referenceCount;
};

void BSGraphics_Renderer_IncRef_DynamicLineShape(ReferencePolicy*, SharedState* state)
{
    _InterlockedIncrement(&state->referenceCount);
}

// @f4 0x141d0d4c0  bsgraphics/win32/BSGraphicsRenderer.cpp:4098
namespace ns_BSGraphics_Renderer_DecRef_DynamicLineShape {
struct DynamicLineShape;
struct Renderer;
struct IndexBuffer;
struct VertexBuffer;

struct DynamicLineShape
{
	char pad00[0x8];
	VertexBuffer* p8;
	IndexBuffer* p10;
	volatile long u18;
};

struct Renderer
{
	char pad00[0x18];
	unsigned __int64 u18;
    void DecRef(DynamicLineShape* apArg1);
};

struct IndexBuffer
{
	char pad00[0x38];
	volatile long u38;
};

struct VertexBuffer
{
	char pad00[0x38];
	volatile long u38;
};

extern unsigned __int64 BSGraphics_DynamicLineShapeCache_pAlloc;
void BSD3DResourceCreator_AddBufferToRelease(unsigned __int64, void*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_48_BSGraphics(unsigned __int64, DynamicLineShape*);

void Renderer::DecRef(DynamicLineShape* apLineShape)
{
	if (!_InterlockedDecrement(&apLineShape->u18))
	{
	IndexBuffer* p102 = apLineShape->p10;
	if (!_InterlockedDecrement(&apLineShape->p10->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(u18, p102);
	}
	VertexBuffer* v1 = apLineShape->p8;
	if (!_InterlockedDecrement(&apLineShape->p8->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(u18, v1);
	}
	BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_48_BSGraphics(BSGraphics_DynamicLineShapeCache_pAlloc, apLineShape);
	}
}
}   // namespace ns_BSGraphics_Renderer_DecRef_DynamicLineShape

// @f4 0x141d0d890  bsgraphics/win32/BSGraphicsRenderer.cpp:4025
namespace ns_BSGraphics_Renderer_IncRef_VertexBuffer {
// Object whose shared counter lives at offset 0x38.
struct VertexBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    long refCount;
};

// Atomically raises the object's reference count.
void BSGraphics_Renderer_IncRef_VertexBuffer(void* unused, VertexBuffer* apVB)
{
    _InterlockedIncrement(&apVB->refCount);
}
}   // namespace ns_BSGraphics_Renderer_IncRef_VertexBuffer

// @f4 0x141d0d8a0  bsgraphics/win32/BSGraphicsRenderer.cpp:4111
namespace ns_BSGraphics_Renderer_DecRef_VertexBuffer {
void BSD3DResourceCreator_AddBufferToRelease(void* object);

struct Object
{
    uint8_t unknown000[0x18];
    void* target;
    uint8_t unknown020[0x18];
    long refCount;
};

void BSGraphics_Renderer_DecRef_VertexBuffer(Object* owner, Object* apVB)
{
    if (_InterlockedDecrement(&apVB->refCount) == 0)
        BSD3DResourceCreator_AddBufferToRelease(owner->target);
}
}   // namespace ns_BSGraphics_Renderer_DecRef_VertexBuffer

// @f4 0x141d0d910  bsgraphics/win32/BSGraphicsRenderer.cpp:4033
namespace ns_BSGraphics_Renderer_IncRef_IndexBuffer {
// A reference-counted object: its reference count is the 32-bit field at offset
// 0x38. The fields before it are not identified yet.
struct IndexBuffer {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    volatile long refCount;
};
static_assert(offsetof(IndexBuffer, refCount) == 0x38, "");

// A handle that owns a reference to a RefCountedObject (its pointer sits at
// offset 0x18). Sibling functions in this block add and drop the reference
// count; when the count reaches zero the object is handed to its manager for
// deletion.
class Renderer {
public:
    void BSGraphics_Renderer_IncRef_IndexBuffer(IndexBuffer* object);
};

// Takes an additional reference on the object.
void Renderer::BSGraphics_Renderer_IncRef_IndexBuffer(IndexBuffer* apIB)
{
    _InterlockedIncrement(&apIB->refCount);
}
}   // namespace ns_BSGraphics_Renderer_IncRef_IndexBuffer

// @f4 0x141d0d920  bsgraphics/win32/BSGraphicsRenderer.cpp:4123
namespace ns_BSGraphics_Renderer_DecRef_IndexBuffer {
void BSD3DResourceCreator_AddBufferToRelease(void* object);

struct Object
{
    uint8_t unknown000[0x18];
    void* target;
    uint8_t unknown020[0x18];
    long refCount;
};

void BSGraphics_Renderer_DecRef_IndexBuffer(Object* owner, Object* apIB)
{
    if (_InterlockedDecrement(&apIB->refCount) == 0)
        BSD3DResourceCreator_AddBufferToRelease(owner->target);
}
}   // namespace ns_BSGraphics_Renderer_DecRef_IndexBuffer

// @f4 0x141d0d940  bsgraphics/win32/BSGraphicsRenderer.cpp:4568
namespace ns_BSGraphics_Renderer_CSSetBufferUAV_VertexBuffer {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(void*, void*, void*);
void BSGraphics_CSSetBufferUAV(int, void*);

void BSGraphics_Renderer_CSSetBufferUAV_VertexBuffer(void* apArg1, unsigned int aSlot, void* apBuffer)
{
    BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(apBuffer, BSGraphics_pImmediateContext, apBuffer);
    BSGraphics_CSSetBufferUAV(aSlot, apBuffer);
}
}   // namespace ns_BSGraphics_Renderer_CSSetBufferUAV_VertexBuffer

// @f4 0x141d0d980  bsgraphics/win32/BSGraphicsRenderer.cpp:4580
namespace ns_BSGraphics_Renderer_CSSetBufferSR_VertexBuffer {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(void*, void*, void*);
void BSGraphics_CSSetBufferSR(int, void*);

void BSGraphics_Renderer_CSSetBufferSR_VertexBuffer(void* apArg1, unsigned int aSlot, void* apBuffer)
{
    BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(apBuffer, BSGraphics_pImmediateContext, apBuffer);
    BSGraphics_CSSetBufferSR(aSlot, apBuffer);
}
}   // namespace ns_BSGraphics_Renderer_CSSetBufferSR_VertexBuffer

// @f4 0x141d0d9c0  bsgraphics/win32/BSGraphicsRenderer.cpp:4644
namespace ns_BSGraphics_Renderer_VSSetBufferSR_VertexBuffer {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(void*, void*, void*);
void BSGraphics_VSSetBufferSR(int, void*);

void BSGraphics_Renderer_VSSetBufferSR_VertexBuffer(void* apArg1, unsigned int aSlot, void* apBuffer)
{
    BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(apBuffer, BSGraphics_pImmediateContext, apBuffer);
    BSGraphics_VSSetBufferSR(aSlot, apBuffer);
}
}   // namespace ns_BSGraphics_Renderer_VSSetBufferSR_VertexBuffer

// @f4 0x141d0da00  bsgraphics/win32/BSGraphicsRenderer.cpp:4656
namespace ns_BSGraphics_Renderer_VSSetBufferSR_IndexBuffer {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(void*, void*, void*);
void BSGraphics_VSSetBufferSR(int, void*);

void BSGraphics_Renderer_VSSetBufferSR_IndexBuffer(void* apArg1, unsigned int aSlot, void* apBuffer)
{
    BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(apBuffer, BSGraphics_pImmediateContext, apBuffer);
    BSGraphics_VSSetBufferSR(aSlot, apBuffer);
}
}   // namespace ns_BSGraphics_Renderer_VSSetBufferSR_IndexBuffer

// @f4 0x141d0da40  bsgraphics/win32/BSGraphicsRenderer.cpp:4668
namespace ns_BSGraphics_Renderer_VSSetBufferSR_ByteBuffer {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(void*, void*, void*);
void BSGraphics_VSSetBufferSR(int, void*);

void BSGraphics_Renderer_VSSetBufferSR_ByteBuffer(void* apArg1, unsigned int aSlot, void* apBuffer)
{
    BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(apBuffer, BSGraphics_pImmediateContext, apBuffer);
    BSGraphics_VSSetBufferSR(aSlot, apBuffer);
}
}   // namespace ns_BSGraphics_Renderer_VSSetBufferSR_ByteBuffer

// @f4 0x141d0da80  bsgraphics/win32/BSGraphicsRenderer.cpp:4698
namespace ns_BSGraphics_Renderer_CreateByteBuffer {
class BSD3DResourceCreator;
namespace BSGraphics {
class Buffer;
class ByteBuffer;
class Renderer;
}
namespace BSGraphics {
class Renderer {
public:
    BSGraphics::ByteBuffer * CreateByteBuffer(unsigned int aDataSize, void const * apData);
};
}
class BSD3DResourceCreator {
public:
    struct BufferCreationRequest;
public:
    BSGraphics::Buffer * AddBufferToCreate(BSD3DResourceCreator::BufferCreationRequest const &, void const *);
};

extern int64_t BSGraphics_pData;
extern __declspec(thread) uint8_t BSD3DResourceCreator_bCreateBypassHeap;

void BSD3DResourceCreator_AddSRVToCreate_Buffer(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x141d0da80
BSGraphics::ByteBuffer * BSGraphics::Renderer::CreateByteBuffer(unsigned int aDataSize, void const * apData)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a2 = (uint8_t *)apData;
    uint8_t *v1;
    struct { uint8_t f0[8]; uint32_t f1; uint32_t f2; uint8_t f3; } bufferCreationRequest;

    bufferCreationRequest.f1 = 2;
    bufferCreationRequest.f2 = aDataSize;
    bufferCreationRequest.f3 = BSD3DResourceCreator_bCreateBypassHeap;
    v1 = ((uint8_t *)(((BSD3DResourceCreator *)(*(uint8_t **)(self + 0x18)))->AddBufferToCreate(*(BSD3DResourceCreator::BufferCreationRequest const *)(bufferCreationRequest.f0), (void const *)(a2))));
    BSD3DResourceCreator_AddSRVToCreate_Buffer(*(uint8_t **)(BSGraphics_pData + 8),v1);
    return (BSGraphics::ByteBuffer *)(v1);
}
}   // namespace ns_BSGraphics_Renderer_CreateByteBuffer

// @f4 0x141d0daf0  bsgraphics/win32/BSGraphicsRenderer.cpp:4041
namespace ns_BSGraphics_Renderer_IncRef_ByteBuffer {
// Object handed over in the second argument register; only its counter field is known here.
struct ByteBuffer {
    uint64_t pBuffer;
    uint64_t pData;
    uint64_t pNext;
    uint64_t pShaderResource;
    uint64_t pUnorderedAccess;
    uint64_t pRequestEventToWait;
    uint64_t unk30;
    long uiRefCount;
};

static_assert(offsetof(ByteBuffer, uiRefCount) == 0x38, "counter sits at 0x38");

// Atomically bumps the target's reference counter.
void BSGraphics_Renderer_IncRef_ByteBuffer(void* self, ByteBuffer* apBuffer) {
    _InterlockedIncrement(&apBuffer->uiRefCount);
}
}   // namespace ns_BSGraphics_Renderer_IncRef_ByteBuffer

// @f4 0x141d0db00  bsgraphics/win32/BSGraphicsRenderer.cpp:4135
namespace ns_BSGraphics_Renderer_DecRef_ByteBuffer {
void BSD3DResourceCreator_AddBufferToRelease(void* object);

struct Object
{
    uint8_t unknown000[0x18];
    void* target;
    uint8_t unknown020[0x18];
    long refCount;
};

void BSGraphics_Renderer_DecRef_ByteBuffer(Object* owner, Object* apBuffer)
{
    if (_InterlockedDecrement(&apBuffer->refCount) == 0)
        BSD3DResourceCreator_AddBufferToRelease(owner->target);
}
}   // namespace ns_BSGraphics_Renderer_DecRef_ByteBuffer

// @f4 0x141d0db20  bsgraphics/win32/BSGraphicsRenderer.cpp:4688
namespace ns_BSGraphics_Renderer_CreateBufferSR_ByteBuffer {
extern "C" {
    extern void* BSGraphics_pData;
}

extern "C" void BSD3DResourceCreator_AddSRVToCreate_Buffer(void* rcx);

void BSGraphics_Renderer_CreateBufferSR_ByteBuffer() {
    void* base = BSGraphics_pData;
    void* target = *(void**)((uint8_t*)base + 0x8);

    BSD3DResourceCreator_AddSRVToCreate_Buffer(target);
}
}   // namespace ns_BSGraphics_Renderer_CreateBufferSR_ByteBuffer

// @f4 0x141d0db40  bsgraphics/win32/BSGraphicsRenderer.cpp:4732
namespace ns_BSGraphics_Renderer_ClearBufferUAVSRV_ByteBuffer {
void BSD3DResourceCreator_AddSRVToRelease_Buffer(void* manager);
void BSD3DResourceCreator_AddUAVToRelease_Buffer(void* manager, void* object);

struct ByteBuffer
{
    uint8_t unknown000[0x3c];
    uint32_t SRAcquire;
    uint32_t UAVAcquire;
};

struct ManagerHolder
{
    uint8_t unknown000[8];
    void* unknown008;
};

extern "C" {
    extern ManagerHolder* BSGraphics_pData;
}

void BSGraphics_Renderer_ClearBufferUAVSRV_ByteBuffer(void* source, ByteBuffer* apBuffer)
{
    if (apBuffer->SRAcquire > 0u)
        BSD3DResourceCreator_AddSRVToRelease_Buffer(BSGraphics_pData->unknown008);
    if (apBuffer->UAVAcquire > 0u)
        BSD3DResourceCreator_AddUAVToRelease_Buffer(BSGraphics_pData->unknown008, apBuffer);
}
}   // namespace ns_BSGraphics_Renderer_ClearBufferUAVSRV_ByteBuffer

// @f4 0x141d0db90  bsgraphics/win32/BSGraphicsRenderer.cpp:4592
namespace ns_BSGraphics_Renderer_CreateBufferSR_VertexBuffer {
extern "C" {
    extern void* BSGraphics_pData;
}

extern "C" void BSD3DResourceCreator_AddSRVToCreate_Buffer(void* rcx);

void BSGraphics_Renderer_CreateBufferSR_VertexBuffer() {
    void* base = BSGraphics_pData;
    void* target = *(void**)((uint8_t*)base + 0x8);

    BSD3DResourceCreator_AddSRVToCreate_Buffer(target);
}
}   // namespace ns_BSGraphics_Renderer_CreateBufferSR_VertexBuffer

// @f4 0x141d0dbb0  bsgraphics/win32/BSGraphicsRenderer.cpp:4601
namespace ns_BSGraphics_Renderer_CreateBufferUAV_VertexBuffer {
extern "C" {
    extern void* BSGraphics_pData;
}

extern "C" void BSD3DResourceCreator_AddUAVToCreate_Buffer(void* rcx);

void BSGraphics_Renderer_CreateBufferUAV_VertexBuffer() {
    void* base = BSGraphics_pData;
    void* target = *(void**)((uint8_t*)base + 0x8);

    BSD3DResourceCreator_AddUAVToCreate_Buffer(target);
}
}   // namespace ns_BSGraphics_Renderer_CreateBufferUAV_VertexBuffer

// @f4 0x141d0dbd0  bsgraphics/win32/BSGraphicsRenderer.cpp:4610
namespace ns_BSGraphics_Renderer_ClearBufferUAVSRV_VertexBuffer {
void BSD3DResourceCreator_AddSRVToRelease_Buffer(void* manager);
void BSD3DResourceCreator_AddUAVToRelease_Buffer(void* manager, void* object);

struct VertexBuffer
{
    uint8_t unknown000[0x3c];
    uint32_t firstCount;
    uint32_t secondCount;
};

struct ManagerHolder
{
    uint8_t unknown000[8];
    void* unknown008;
};

extern "C" {
    extern ManagerHolder* BSGraphics_pData;
}

void BSGraphics_Renderer_ClearBufferUAVSRV_VertexBuffer(void* source, VertexBuffer* apBuffer)
{
    if (apBuffer->firstCount > 0u)
        BSD3DResourceCreator_AddSRVToRelease_Buffer(BSGraphics_pData->unknown008);
    if (apBuffer->secondCount > 0u)
        BSD3DResourceCreator_AddUAVToRelease_Buffer(BSGraphics_pData->unknown008, apBuffer);
}
}   // namespace ns_BSGraphics_Renderer_ClearBufferUAVSRV_VertexBuffer

// @f4 0x141d0dc20  bsgraphics/win32/BSGraphicsRenderer.cpp:4620
namespace ns_BSGraphics_Renderer_CSSetBufferUAV_IndexBuffer {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(void*, void*, void*);
void BSGraphics_CSSetBufferUAV(int, void*);

void BSGraphics_Renderer_CSSetBufferUAV_IndexBuffer(void* apArg1, unsigned int aSlot, void* apBuffer)
{
    BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(apBuffer, BSGraphics_pImmediateContext, apBuffer);
    BSGraphics_CSSetBufferUAV(aSlot, apBuffer);
}
}   // namespace ns_BSGraphics_Renderer_CSSetBufferUAV_IndexBuffer

// @f4 0x141d0dc60  bsgraphics/win32/BSGraphicsRenderer.cpp:4632
namespace ns_BSGraphics_Renderer_CSSetBufferSR_IndexBuffer {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(void*, void*, void*);
void BSGraphics_CSSetBufferSR(int, void*);

void BSGraphics_Renderer_CSSetBufferSR_IndexBuffer(void* apArg1, unsigned int aSlot, void* apBuffer)
{
    BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(apBuffer, BSGraphics_pImmediateContext, apBuffer);
    BSGraphics_CSSetBufferSR(aSlot, apBuffer);
}
}   // namespace ns_BSGraphics_Renderer_CSSetBufferSR_IndexBuffer

// @f4 0x141d0dca0  bsgraphics/win32/BSGraphicsRenderer.cpp:4679
namespace ns_BSGraphics_Renderer_CreateBufferSR_IndexBuffer {
// BSGraphics_Renderer_CreateBufferSR_IndexBuffer: 16 bytes.
// src: disasm analysis - global pointer chain tail call
extern "C" void* BSGraphics_pData;
extern "C" void BSD3DResourceCreator_AddSRVToCreate_Buffer(void*);

void BSGraphics_Renderer_CreateBufferSR_IndexBuffer(void)
{
    void* rcx = *&BSGraphics_pData;
    rcx = *reinterpret_cast<void**>(reinterpret_cast<char*>(rcx) + 8);
    BSD3DResourceCreator_AddSRVToCreate_Buffer(rcx);
}
}   // namespace ns_BSGraphics_Renderer_CreateBufferSR_IndexBuffer

// @f4 0x141d0dcc0  bsgraphics/win32/BSGraphicsRenderer.cpp:4714
namespace ns_BSGraphics_Renderer_CreateBufferUAV_IndexBuffer {
extern "C" {
    extern void* BSGraphics_pData;
}

extern "C" void BSD3DResourceCreator_AddUAVToCreate_Buffer(void* rcx);

void BSGraphics_Renderer_CreateBufferUAV_IndexBuffer() {
    void* base = BSGraphics_pData;
    void* target = *(void**)((uint8_t*)base + 0x8);

    BSD3DResourceCreator_AddUAVToCreate_Buffer(target);
}
}   // namespace ns_BSGraphics_Renderer_CreateBufferUAV_IndexBuffer

// @f4 0x141d0dce0  bsgraphics/win32/BSGraphicsRenderer.cpp:4723
namespace ns_BSGraphics_Renderer_ClearBufferUAVSRV_IndexBuffer {
void BSD3DResourceCreator_AddSRVToRelease_Buffer(void* manager);
void BSD3DResourceCreator_AddUAVToRelease_Buffer(void* manager, void* object);

struct Context
{
    uint8_t unknown000[0x3c];
    uint32_t firstCount;
    uint32_t secondCount;
};

struct ManagerHolder
{
    uint8_t unknown000[8];
    void* unknown008;
};

extern "C" {
    extern ManagerHolder* BSGraphics_pData;
}

void BSGraphics_Renderer_ClearBufferUAVSRV_IndexBuffer(void* source, Context* apBuffer)
{
    if (apBuffer->firstCount > 0u)
        BSD3DResourceCreator_AddSRVToRelease_Buffer(BSGraphics_pData->unknown008);
    if (apBuffer->secondCount > 0u)
        BSD3DResourceCreator_AddUAVToRelease_Buffer(BSGraphics_pData->unknown008, apBuffer);
}
}   // namespace ns_BSGraphics_Renderer_ClearBufferUAVSRV_IndexBuffer

// @f4 0x141d0dd30  bsgraphics/win32/BSGraphicsRenderer.cpp:8755
namespace ns_BSGraphics_Renderer_GetTriShapeDataAccess_TriShape {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

void BSGraphics_CreateTriShapeDataAccess(unsigned __int64, unsigned __int64);

void BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(void*, Arg1* apTriShape)
{
	BSGraphics_CreateTriShapeDataAccess(apTriShape->u8, apTriShape->u10);
}
}   // namespace ns_BSGraphics_Renderer_GetTriShapeDataAccess_TriShape

// @f4 0x141d0dd50  bsgraphics/win32/BSGraphicsRenderer.cpp:8760
namespace ns_BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

void BSGraphics_CreateTriShapeDataAccess(unsigned __int64, unsigned __int64);

void BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(void*, Arg1* apTriShape)
{
	BSGraphics_CreateTriShapeDataAccess(apTriShape->u8, apTriShape->u10);
}
}   // namespace ns_BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess

// @f4 0x141d0dd70  bsgraphics/win32/BSGraphicsRenderer.cpp:8765
namespace ns_BSGraphics_Renderer_GetTriShapeDataAccess_IndexBuffer {
void BSGraphics_CreateTriShapeDataAccess(int);

void BSGraphics_Renderer_GetTriShapeDataAccess_IndexBuffer()
{
    BSGraphics_CreateTriShapeDataAccess(0);
}
}   // namespace ns_BSGraphics_Renderer_GetTriShapeDataAccess_IndexBuffer

// @f4 0x141d0dd80  bsgraphics/win32/BSGraphicsRenderer.cpp:8665
namespace ns_BSGraphics_Renderer_GetTriShapeDataIsReady {
class BSEventFlag;

namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        unsigned int SRAcquire, UAVAcquire, PendingRequests, DataOffset;
        bool invalidCpuData, heapAllocated;
        volatile bool pendingCopy;
    };


    class TriShapeDataAccess
    {
    public:
        ID3D11Query* pQuery;
        ID3D11Buffer* pBuffer;
        Buffer* pVB;
        Buffer* pIB;
        unsigned int uiVBSize;
        void* pData;
        unsigned short* pIndices;
    };

    struct RendererData
    {
        char unk0000[0x2580];
        CRITICAL_SECTION rendererLock;
    };

    class Renderer
    {
    public:
        bool GetTriShapeDataIsReady(TriShapeDataAccess* apTSDA);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

extern ID3D11DeviceContext* BSGraphics_pImmediateContext;

// src: PC_PDB_2019 0x141d0dd80
bool BSGraphics::Renderer::GetTriShapeDataIsReady(TriShapeDataAccess* apTSDA)
{
    if (!apTSDA->pQuery || apTSDA->pData)
        return true;

    EnterCriticalSection(&Data.rendererLock);
    BOOL bdata;
    bool ready = BSGraphics_pImmediateContext->GetData(apTSDA->pQuery, &bdata, sizeof(bdata), 0) == S_OK && bdata == TRUE;
    if (ready) {
        D3D11_MAPPED_SUBRESOURCE msr;
        BSGraphics_pImmediateContext->Map(apTSDA->pBuffer, 0, D3D11_MAP_READ, 0, &msr);
        apTSDA->pData = msr.pData;
        if (apTSDA->pVB && apTSDA->pVB->invalidCpuData && apTSDA->pVB->pData) {
            memcpy_s(apTSDA->pVB->pData, apTSDA->pVB->uiDataSize, msr.pData, apTSDA->pVB->uiDataSize);
            apTSDA->pVB->invalidCpuData = false;
        }
        if (apTSDA->pIB && apTSDA->pIB->invalidCpuData && apTSDA->pIB->pData) {
            memcpy_s(apTSDA->pIB->pData, apTSDA->pIB->uiDataSize,
                     static_cast<unsigned char*>(msr.pData) + apTSDA->uiVBSize, apTSDA->pIB->uiDataSize);
            apTSDA->pIB->invalidCpuData = false;
        }
    }
    LeaveCriticalSection(&Data.rendererLock);
    return ready;
}
}   // namespace ns_BSGraphics_Renderer_GetTriShapeDataIsReady

// @f4 0x141d0dec0  bsgraphics/win32/BSGraphicsRenderer.cpp:8769
namespace ns_BSGraphics_Renderer_ReleaseTriShapeDataAccess {
struct TriShapeDataAccess;
struct Renderer;
class ID3D11Query;
class ID3D11DeviceContext;
class ID3D11Buffer;

struct TriShapeDataAccess
{
	ID3D11Query* p0;
	ID3D11Buffer* p8;
};

struct BSCriticalSection
{
	char data[0x8];
};

struct Renderer
{
	char pad00[0x2590];
	BSCriticalSection k2590;
    void ReleaseTriShapeDataAccess(TriShapeDataAccess* apArg1);
};

class ID3D11Query
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

class ID3D11DeviceContext
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15(ID3D11Buffer*, unsigned int);
};

class ID3D11Buffer
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

extern ID3D11DeviceContext* BSGraphics_pImmediateContext;
extern unsigned __int64 BSGraphics_TriShapeDataAccessCache_pAlloc;
extern char EventQueryPool[];
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
unsigned char BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_TryAdd(void*, ID3D11Query*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_56_BSGraphics(unsigned __int64, TriShapeDataAccess*);

void Renderer::ReleaseTriShapeDataAccess(TriShapeDataAccess* apTSDA)
{
	if (apTSDA->p0)
	{
	EnterCriticalSection(&k2590);
	ID3D11Query* v0 = apTSDA->p0;
	unsigned char r1 = BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_TryAdd(EventQueryPool, apTSDA->p0);
	if (!(unsigned char)r1)
	{
	v0->V2();
	}
	BSGraphics_pImmediateContext->V15(apTSDA->p8, 0);
	apTSDA->p8->V2();
	LeaveCriticalSection(&k2590);
	}
	BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_56_BSGraphics(BSGraphics_TriShapeDataAccessCache_pAlloc, apTSDA);
}
}   // namespace ns_BSGraphics_Renderer_ReleaseTriShapeDataAccess

// @f4 0x141d0df60  bsgraphics/win32/BSGraphicsRenderer.cpp:8788
namespace ns_BSGraphics_Renderer_InvalidateBuffer {
// Object whose flag byte at 0x4c is set; the rest of the layout is not known yet.
struct Buffer {
    uintptr_t unk00;
    uintptr_t unk08;
    uintptr_t unk10;
    uintptr_t unk18;
    uintptr_t unk20;
    uintptr_t unk28;
    uintptr_t unk30;
    uintptr_t unk38;
    uintptr_t unk40;
    uint32_t unk48;
    uint8_t unk4C;
};

static_assert(offsetof(Buffer, unk4C) == 0x4c, "flag byte offset");

void BSGraphics_Renderer_InvalidateBuffer(void* unused, Buffer* aBuffer) {
    aBuffer->unk4C = 1;
}
}   // namespace ns_BSGraphics_Renderer_InvalidateBuffer

// @f4 0x141d0df70  bsgraphics/win32/BSGraphicsRenderer.cpp:3789
namespace ns_BSGraphics_Renderer_ConvertTriShapeToDynamicTriShape {
class BSNonReentrantSpinLock;
namespace BSGraphics { struct ResourceCacheAllocator; }

namespace BSSmallBlockAllocatorUtil
{
    template <unsigned int N, class A, class L>
    class TLockingUserPool
    {
    public:
        void* Allocate() throw();
    };
}

extern BSSmallBlockAllocatorUtil::TLockingUserPool<40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* BSGraphics_DynamicTriShapeCache_pAlloc;

namespace BSGraphics
{
    struct ResourceCacheAllocator {};

    struct VertexBuffer { char pad[0x38]; long uiRefCount; };
    struct IndexBuffer { char pad[0x38]; long uiRefCount; };

    class TriShape
    {
    public:
        TriShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}
        uint64_t uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        uint32_t uiRefCount;
    };

    class DynamicTriShape : public TriShape
    {
    public:
        DynamicTriShape() : uiDynamicBufferSize(0) {}
        static void* operator new(size_t) { return BSGraphics_DynamicTriShapeCache_pAlloc->Allocate(); }
        uint32_t uiDynamicBufferSize;
    };

    class Renderer
    {
    public:
        DynamicTriShape* ConvertTriShapeToDynamicTriShape(TriShape* apTriShape, unsigned int auiVertexCount);
    };

    // src: PC_PDB_2019 0x141d0df70
    DynamicTriShape* Renderer::ConvertTriShapeToDynamicTriShape(TriShape* apTriShape, unsigned int auiVertexCount)
    {
        DynamicTriShape* pDynamic = new DynamicTriShape();
        pDynamic->pIB = apTriShape->pIB;
        pDynamic->pVB = apTriShape->pVB;
        pDynamic->uiRefCount = 1;
        pDynamic->uiVertexDesc = apTriShape->uiVertexDesc;
        pDynamic->uiDynamicBufferSize = (uint32_t)((apTriShape->uiVertexDesc >> 2) & 0x3c) * auiVertexCount;
        _InterlockedIncrement(&apTriShape->pIB->uiRefCount);
        _InterlockedIncrement(&apTriShape->pVB->uiRefCount);
        return pDynamic;
    }
}
}   // namespace ns_BSGraphics_Renderer_ConvertTriShapeToDynamicTriShape

// @f4 0x141d0e000  bsgraphics/win32/BSGraphicsRenderer.cpp:4747
struct InstanceBatch;
struct RenderGeometry
{
    uint8_t geometryState[0x160];
    uint32_t triangleCount;
    uint16_t vertexCount;
};

uint32_t BSGraphics_Renderer_UpdateIndexBufferForInstancing(const InstanceBatch*, const RenderGeometry* geometry)
{
    const uint32_t maxIndexCount = UINT16_MAX;
    const uint32_t indexLimit = maxIndexCount / (geometry->triangleCount * 3);
    const uint32_t vertexLimit = maxIndexCount / geometry->vertexCount;
    return vertexLimit < indexLimit ? vertexLimit : indexLimit;
}

// @f4 0x141d0e040  bsgraphics/win32/BSGraphicsRenderer.cpp:4757
uint64_t BSD3DResourceCreator_AddStructuredBufferToCreate(uint64_t, uint64_t, uint64_t);

uint64_t BSGraphics_Renderer_CreateStructuredBuffer(uint64_t self, uint64_t auiElementSize, uint64_t auiElementCount, uint64_t abCreateUAV, uint64_t abCPUReadback, uint64_t apData, uint64_t abRawPlacementBuffer, uint64_t abDynamic)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint32_t value3;
        uint32_t value4;
        uint8_t value5;
        uint8_t value6;
        uint8_t value7;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    localState1.value4 = static_cast<uint32_t>(auiElementCount);
    localState1.value1 = static_cast<uint64_t>(0);
    localState1.value2 = static_cast<uint64_t>(0);
    localState1.value3 = static_cast<uint32_t>(auiElementSize);
    localState1.value6 = static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(abCPUReadback)));
    localState1.value5 = static_cast<uint8_t>(abCreateUAV);
    localState1.value7 = static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(abDynamic)));
    const uint64_t callResult1 = BSD3DResourceCreator_AddStructuredBufferToCreate(value1, reinterpret_cast<uintptr_t>(&localState1), apData);
    return callResult1;
}

// @f4 0x141d0e0a0  bsgraphics/win32/BSGraphicsRenderer.cpp:4769
namespace ns_BSGraphics_Renderer_CSSetStructuredBufferUAV {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long ms, int alertable);

struct ID3D11UnorderedAccessView;

struct DeviceContext
{
    struct Methods
    {
        void* before[68];
        void (*CSSetUnorderedAccessViews)(DeviceContext* self, unsigned start, unsigned num, ID3D11UnorderedAccessView* const* views, const unsigned* counts);
    };
    Methods* methods;
};

struct EventFlag
{
    void* handle;
};

struct RenderState
{
    char pad[0x24];
    unsigned dirtyMask;
};

struct Context
{
    char pad[0x1b70];
    RenderState state;
};

namespace BSGraphics {

class StructuredBuffer
{
public:
    void* pBuffer;
    void* pShaderResource;
    ID3D11UnorderedAccessView* pUnorderedAccess;
    void* pReadBackBuffer;
    void* pQuery;
    EventFlag* pRequestEventToWait;
    unsigned PendingRequests;
    unsigned uiElements;
    unsigned uiRefCount;
};

class Renderer
{
public:
    void CSSetStructuredBufferUAV(unsigned int auiSlot, StructuredBuffer* apBuffer);
};

}

extern __declspec(thread) DeviceContext* BSGraphics_pContext;
extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;
extern ID3D11UnorderedAccessView* pnullview_BSGraphicsRenderer_4;

// src: PC_PDB_2019 0x141d0e0a0
void BSGraphics::Renderer::CSSetStructuredBufferUAV(unsigned int auiSlot, StructuredBuffer* apBuffer)
{
    ID3D11UnorderedAccessView** view;
    if (apBuffer) {
        if (apBuffer->PendingRequests > 0)
            WaitForSingleObjectEx(apBuffer->pRequestEventToWait->handle, 0xffffffff, 0);
        view = &apBuffer->pUnorderedAccess;
    } else {
        view = &pnullview_BSGraphicsRenderer_4;
    }
    DeviceContext* ctx = BSGraphics_pContext;
    ctx->methods->CSSetUnorderedAccessViews(ctx, auiSlot, 1, view, 0);
    RenderState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    state.dirtyMask &= ~(1u << auiSlot);
}
}   // namespace ns_BSGraphics_Renderer_CSSetStructuredBufferUAV

// @f4 0x141d0e160  bsgraphics/win32/BSGraphicsRenderer.cpp:4782
namespace ns_BSGraphics_Renderer_CSSetStructuredBufferSR {
// src: PC_PDB_2019 0x141d0e160

namespace BSGraphics {

class StructuredBuffer
{
public:
    void* pBuffer;                       // +0x00
    void* pShaderResource;               // +0x08
    void* pUnorderedAccess;              // +0x10
    void* pReadBackBuffer;               // +0x18
    void* pQuery;                        // +0x20
    void* pRequestEventToWait;           // +0x28
    unsigned int PendingRequests;        // +0x30
};

class Renderer
{
public:
    void CSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
};

} // namespace BSGraphics

extern "C" __declspec(thread) void* BSGraphics_pContext;
extern "C" __declspec(thread) void* BSGraphics_pCurContext;
extern "C" unsigned char pnullview_BSGraphicsRenderer_5;
extern "C" void* BSGraphics_pDefaultContext;
extern "C" __declspec(dllimport) unsigned long WaitForSingleObjectEx(void* handle, unsigned long wait, unsigned long alertable);

void BSGraphics::Renderer::CSSetStructuredBufferSR(unsigned int auiSlot, BSGraphics::StructuredBuffer* apBuffer)
{
    void* pView;
    if (apBuffer)
    {
        if (apBuffer->PendingRequests > 0)
            WaitForSingleObjectEx(*(void**)apBuffer->pRequestEventToWait, 0xffffffff, 0);
        pView = &apBuffer->pShaderResource;
    }
    else
    {
        pView = &pnullview_BSGraphicsRenderer_5;
    }

    void* d3dDevice = BSGraphics_pContext;
    unsigned int one = 1;
    ((void (__fastcall **)(void*, unsigned int, unsigned int, void*))*(void**)(d3dDevice))[0x218 / 8](
        d3dDevice, auiSlot, one, pView);

    void* pFinal;
    if (BSGraphics_pCurContext)
        pFinal = (void*)((char*)BSGraphics_pCurContext + 0x1b70);
    else
        pFinal = (void*)((char*)BSGraphics_pDefaultContext + 0x1b70);
    unsigned int mask = ~(one << auiSlot);
    *(unsigned int*)((char*)pFinal + 0x1c) &= mask;
}
}   // namespace ns_BSGraphics_Renderer_CSSetStructuredBufferSR

// @f4 0x141d0e210  bsgraphics/win32/BSGraphicsRenderer.cpp:4795
namespace ns_BSGraphics_Renderer_VSSetStructuredBufferSR {
// src: PC_PDB_2019 0x141d0e210

// Private stand-ins until include/ has the types.


namespace BSGraphics
{
// src: PDB 1.10.155 (members)
class StructuredBuffer
{
public:
    uint8_t unknown000[8];
    ID3D11ShaderResourceView* pShaderResource;
    uint8_t unknown010[0x18];
    BSEventFlag* pRequestEventToWait;
    unsigned int PendingRequests;
    uint8_t unknown034[0xC];
};

// src: PDB 1.10.155 (member, size 0x910)
struct RendererShadowState
{
    uint8_t unknown000[4];
    int uiVSTextureDirty;
    uint8_t unknown008[0x908];
};

// src: PDB 1.10.155 (member)
class Context
{
public:
    uint8_t unknown0000[0x1B70];
    RendererShadowState ShadowState;
    uint8_t unknown2480[0xB70];
};
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;  // this thread's device context
extern ID3D11ShaderResourceView* pnullview_BSGraphicsRenderer_6;                // the null shader resource view

namespace BSGraphics
{
// The renderer state of this thread's context, else of the default context.
inline RendererShadowState& GetRendererShadowState()
{
    Context* pcontext = BSGraphics_pCurContext;
    return pcontext ? pcontext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
}

// src: PDB 1.10.155 (VSSetStructuredBufferSR and its parameters)
class Renderer
{
public:
    void VSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
};

void Renderer::VSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer)
{
    ID3D11ShaderResourceView** ppResource;
    if (apBuffer)
    {
        if (apBuffer->PendingRequests > 0)
            WaitForSingleObjectEx(apBuffer->pRequestEventToWait->hEvent, INFINITE, FALSE);
        ppResource = &apBuffer->pShaderResource;
    }
    else
    {
        ppResource = &pnullview_BSGraphicsRenderer_6;
    }
    BSGraphics_pContext->VSSetShaderResources(auiSlot, 1, ppResource);
    GetRendererShadowState().uiVSTextureDirty &= ~(1 << auiSlot);
}
}
}   // namespace ns_BSGraphics_Renderer_VSSetStructuredBufferSR

// @f4 0x141d0e2c0  bsgraphics/win32/BSGraphicsRenderer.cpp:4808
namespace ns_BSGraphics_Renderer_PSSetStructuredBufferSR {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(
    void* event, unsigned long milliseconds, int alertable);

struct GUID;
struct IUnknown;
struct ID3D11Device;

struct ID3D11Buffer;
struct ID3D11UnorderedAccessView;
struct ID3D11Query;
struct ID3D11ShaderResourceView;

struct ID3D11DeviceContext
{
    virtual long QueryInterface(const GUID& iid, void** object) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual void GetDevice(ID3D11Device** device) = 0;
    virtual long GetPrivateData(const GUID& guid, unsigned int* size, void* data) = 0;
    virtual long SetPrivateData(const GUID& guid, unsigned int size, const void* data) = 0;
    virtual long SetPrivateDataInterface(const GUID& guid, const IUnknown* object) = 0;
    virtual void VSSetConstantBuffers(unsigned int startSlot, unsigned int count, ID3D11Buffer* const* buffers) = 0;
    virtual void PSSetShaderResources(unsigned int startSlot, unsigned int count, ID3D11ShaderResourceView* const* resources) = 0;
};

class BSEventFlag
{
public:
    void* event;

    void Wait() const
    {
        WaitForSingleObjectEx(event, 0xffffffffUL, 0);
    }
};

namespace BSGraphics
{
    class StructuredBuffer
    {
    public:
        ID3D11Buffer* pBuffer;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        ID3D11Buffer* pReadBackBuffer;
        ID3D11Query* pQuery;
        BSEventFlag* pRequestEventToWait;
        unsigned int PendingRequests;
        unsigned int uiElements;
        unsigned int uiRefCount;
    };

    class Renderer
    {
    public:
        void PSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
    };
}

struct ShaderResourceBindings
{
    unsigned int dirtyState;
    unsigned int dirtyVertexResources;
    unsigned int dirtyPixelResources;
    unsigned int dirtyVertexSamplers;
    unsigned int dirtyPixelSamplers;
    unsigned int pendingPixelResources;
};

struct RenderContext
{
    ShaderResourceBindings& Bindings()
    {
        const size_t bindingsOffset = 0x1b70;
        return *reinterpret_cast<ShaderResourceBindings*>(reinterpret_cast<char*>(this) + bindingsOffset);
    }
};

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;
extern ID3D11ShaderResourceView* pnullview_BSGraphicsRenderer_7;

void BSGraphics::Renderer::PSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer)
{
    ID3D11ShaderResourceView* const* resources;
    if (apBuffer)
    {
        if (apBuffer->PendingRequests > 0)
            apBuffer->pRequestEventToWait->Wait();
        resources = &apBuffer->pShaderResource;
    }
    else
    {
        resources = &pnullview_BSGraphicsRenderer_7;
    }

    const unsigned int count = 1;
    BSGraphics_pContext->PSSetShaderResources(auiSlot, count, resources);

    RenderContext* context = BSGraphics_pCurContext;
    ShaderResourceBindings& bindings = context ? context->Bindings() : BSGraphics_pDefaultContext->Bindings();
    bindings.pendingPixelResources &= ~(count << auiSlot);
}
}   // namespace ns_BSGraphics_Renderer_PSSetStructuredBufferSR

// @f4 0x141d0e370  bsgraphics/win32/BSGraphicsRenderer.cpp:4836
namespace ns_BSGraphics_Renderer_MarkStructuredBufferForReadBack {
class BSEventFlag
{
public:
    HANDLE event;
};


namespace BSTLocklessQueue
{
    template <class T, int Capacity, int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
    };
}

template <class T, class Allocator, int Count>
class BSTObjectArena
{
public:
    void Add(T value)
    {
        void* entry = Reserve();
        if (entry)
            new (entry) T(value);
    }

private:
    void* Reserve();
};

namespace BSGraphics
{
    class StructuredBuffer
    {
    public:
        ID3D11Buffer* pBuffer;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        ID3D11Buffer* pReadBackBuffer;
        ID3D11Query* pQuery;
        BSEventFlag* pRequestEventToWait;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int uiElements;
        unsigned int uiRefCount;
    };

    class Renderer
    {
    public:
        void MarkStructuredBufferForReadBack(StructuredBuffer* apBuffer);
    };
}

extern BSTLocklessQueue::PtrMultiProdCons<ID3D11Query, 256, 0> EventQueryPool;
extern ID3D11Device* BSGraphics_pDevice;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern ID3D11DeviceContext* BSGraphics_pImmediateContext;
extern BSTObjectArena<BSGraphics::StructuredBuffer*, BSTObjectArenaHeapAlloc, 128>* BSGraphics_pPendingStructuredBuffer;

// src: PC_PDB_2019 0x141d0e370
void BSGraphics::Renderer::MarkStructuredBufferForReadBack(StructuredBuffer* apBuffer)
{
    if (apBuffer) {
        ID3D11Query* query = EventQueryPool.Next();
        if (!query) {
            D3D11_QUERY_DESC desc = { D3D11_QUERY_EVENT, 0 };
            BSGraphics_pDevice->CreateQuery(&desc, &query);
        }
        apBuffer->pQuery = query;
        if (apBuffer->PendingRequests.value > 0)
            WaitForSingleObjectEx(apBuffer->pRequestEventToWait->event, INFINITE, FALSE);

        ID3D11Resource* presource;
        apBuffer->pShaderResource->GetResource(&presource);
        BSGraphics_pContext->CopyResource(apBuffer->pReadBackBuffer, presource);
        BSGraphics_pImmediateContext->End(apBuffer->pQuery);
        presource->Release();

        if (BSGraphics_pPendingStructuredBuffer)
            BSGraphics_pPendingStructuredBuffer->Add(apBuffer);
    }
}
}   // namespace ns_BSGraphics_Renderer_MarkStructuredBufferForReadBack

// @f4 0x141d0e460  bsgraphics/win32/BSGraphicsRenderer.cpp:4918
namespace ns_BSGraphics_Renderer_UpdateStructuredBuffer {
// src: PC_PDB_2019 0x141d0e460

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

struct ID3D11Buffer;
struct ID3D11Resource;

// The mapped view of a resource.
struct MappedSubresource {
    void* pData;
    unsigned int RowPitch;
    unsigned int DepthPitch;
};

// The immediate device context: Map and Unmap by vtable position.
class ID3D11DeviceContext {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void PSSetSamplers(); virtual void VSSetShader(); virtual void DrawIndexed(); virtual void Draw();
    virtual long Map(ID3D11Resource* pResource, unsigned int Subresource, int MapType, unsigned int MapFlags,
                     MappedSubresource* pMappedResource);
    virtual void Unmap(ID3D11Resource* pResource, unsigned int Subresource);
};

extern ID3D11DeviceContext* BSGraphics_pImmediateContext;

class BSD3DResourceCreator {
public:
    enum EscalationResourceId { };
    void EscalatePriorityForResource(const void* apResource, EscalationResourceId aeId);
};

struct ResourceOwner {
    uint8_t unk00[0x08];
    BSD3DResourceCreator* pCreator;
};

extern ResourceOwner* BSGraphics_pData;


namespace BSGraphics {

class StructuredBuffer {
public:
    ID3D11Buffer* pBuffer;
    void* pShaderResource;
    void* pUnorderedAccess;
    ID3D11Buffer* pReadBackBuffer;
    void* pQuery;
    BSEventFlag* pRequestEventToWait;
    unsigned int PendingRequests;
    unsigned int uiElements;
    unsigned int uiRefCount;
};

class Renderer {
public:
    void UpdateStructuredBuffer(StructuredBuffer* apBuffer, const void* apSrc, unsigned int auiElementSize,
                                unsigned int auiElementCount);
};

// Waits for any pending load of the buffer, then copies the elements into it.
void Renderer::UpdateStructuredBuffer(StructuredBuffer* apBuffer, const void* apSrc, unsigned int auiElementSize,
                                      unsigned int auiElementCount)
{
    if (apBuffer->PendingRequests > 0)
        BSGraphics_pData->pCreator->EscalatePriorityForResource(apBuffer, (BSD3DResourceCreator::EscalationResourceId)1);
    if (apBuffer->PendingRequests > 0)
        WaitForSingleObjectEx(apBuffer->pRequestEventToWait->hEvent, 0xffffffff, 0);
    unsigned int uiCount = auiElementCount;
    if (!uiCount)
        uiCount = apBuffer->uiElements;
    MappedSubresource kmappedResource;
    BSGraphics_pImmediateContext->Map((ID3D11Resource*)apBuffer->pBuffer, 0, 4, 0, &kmappedResource);
    unsigned int uiBytes = uiCount * auiElementSize;
    memcpy_s(kmappedResource.pData, uiBytes, apSrc, uiBytes);
    BSGraphics_pImmediateContext->Unmap((ID3D11Resource*)apBuffer->pBuffer, 0);
}

}
}   // namespace ns_BSGraphics_Renderer_UpdateStructuredBuffer

// @f4 0x141d0e530  bsgraphics/win32/BSGraphicsRenderer.cpp:4861
namespace ns_BSGraphics_Renderer_ReadBackStructuredBuffer {
struct Arg1;
class ID3D11DeviceContext;
struct Localm18;

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x14];
	unsigned int u34;
};

class ID3D11DeviceContext
{

public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
	virtual void GetDevice();
	virtual void GetPrivateData();
	virtual void SetPrivateData();
	virtual void SetPrivateDataInterface();
	virtual void VSSetConstantBuffers();
	virtual void PSSetShaderResources();
	virtual void PSSetShader();
	virtual void PSSetSamplers();
	virtual void VSSetShader();
	virtual void DrawIndexed();
	virtual void Draw();
	virtual void Map(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
	virtual void Unmap(unsigned __int64, unsigned int);
};

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

extern ID3D11DeviceContext* BSGraphics_pImmediateContext;
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void BSGraphics_Renderer_ReadBackStructuredBuffer(void*, Arg1* apBuffer, unsigned __int64 apDestination, unsigned int auiElementSize, unsigned int auiElementCount)
{
	Localm18 kmappedResource;
	unsigned int v0;
	v0 = (unsigned int)auiElementCount;
	if (!(unsigned int)auiElementCount)
	{
	v0 = apBuffer->u34;
	}
	BSGraphics_pImmediateContext->Map(apBuffer->u18, 0, 1, 0, &kmappedResource);
	memcpy_s((void*)apDestination, v0 * (unsigned int)auiElementSize, (const void*)kmappedResource.u0, v0 * (unsigned int)auiElementSize);
	BSGraphics_pImmediateContext->Unmap(apBuffer->u18, 0);
}
}   // namespace ns_BSGraphics_Renderer_ReadBackStructuredBuffer

// @f4 0x141d0e5d0  bsgraphics/win32/BSGraphicsRenderer.cpp:4961
namespace ns_BSGraphics_Renderer_WriteToStructuredBuffer {
struct Arg1;
struct Type1_28;
struct Localm18;
class Type;
class ID3D11View;
struct Local10;
class ID3D11DeviceContext;
class IUnknown;

struct Arg1
{
	char pad00[0x8];
	ID3D11View* p8;
	char pad10[0x8];
	unsigned __int64 u18;
	char pad20[0x8];
	Type1_28* p28;
	unsigned int u30;
	unsigned int u34;
};

struct Type1_28
{
	unsigned __int64 u0;
};

struct Localm18
{
	unsigned __int64 u0;
};

class Type
{

public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
	virtual void GetDevice();
	virtual void GetPrivateData();
	virtual void SetPrivateData();
	virtual void SetPrivateDataInterface();
	virtual void VSSetConstantBuffers();
	virtual void PSSetShaderResources();
	virtual void PSSetShader();
	virtual void PSSetSamplers();
	virtual void VSSetShader();
	virtual void DrawIndexed();
	virtual void Draw();
	virtual void Map(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
	virtual void Unmap(unsigned __int64, unsigned int);
};

class ID3D11View
{

public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
	virtual void GetDevice();
	virtual void GetPrivateData();
	virtual void SetPrivateData();
	virtual void SetPrivateDataInterface();
	virtual void GetResource(void*);
};

struct Local10
{
	IUnknown* p0;
};

class ID3D11DeviceContext
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47(IUnknown*, unsigned __int64);
};

class IUnknown
{

public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

extern Type* BSGraphics_pImmediateContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void*, unsigned long, int);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void BSGraphics_Renderer_WriteToStructuredBuffer(void*, Arg1* apArg1, unsigned __int64 apSource, unsigned int auiElementSize, unsigned int auiElementCount)
{
	Localm18 kmappedResource;
	Local10 kLocal10;
	if (apArg1)
	{
	if (apArg1->u30 > 0)
	{
	WaitForSingleObjectEx((void*)apArg1->p28->u0, (unsigned int)apArg1 | 0xffffffff, 0);
	}
	}
	unsigned int v0;
	v0 = (unsigned int)auiElementCount;
	if (!(unsigned int)auiElementCount)
	{
	v0 = apArg1->u34;
	}
	BSGraphics_pImmediateContext->Map(apArg1->u18, 0, 2, 0, &kmappedResource);
	memcpy_s((void*)kmappedResource.u0, v0 * (unsigned int)auiElementSize, (const void*)apSource, v0 * (unsigned int)auiElementSize);
	BSGraphics_pImmediateContext->Unmap(apArg1->u18, 0);
	apArg1->p8->GetResource(&kLocal10);
	BSGraphics_pContext->V47(kLocal10.p0, apArg1->u18);
	kLocal10.p0->Release();
}
}   // namespace ns_BSGraphics_Renderer_WriteToStructuredBuffer

// @f4 0x141d0e6d0  bsgraphics/win32/BSGraphicsRenderer.cpp:4874
namespace ns_BSGraphics_Renderer_UpdatePendingBufferStatus {
struct EventQuery;
struct QueryMethods {
  void *unknown, *addRef;
  unsigned (*release)(EventQuery *);
};
struct EventQuery {
  QueryMethods *methods;
};
struct RenderJob {
  char renderState[0x20];
  EventQuery *query;
};
struct DeviceContext;
struct ContextMethods {
  void (*deviceMethods[29])();
  long (*getData)(DeviceContext *, EventQuery *, int *, unsigned, unsigned);
};
struct DeviceContext {
  ContextMethods *methods;
};
extern DeviceContext *BSGraphics_pImmediateContext;
struct QueryPool {
  bool BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_TryAdd(EventQuery *);
};
extern QueryPool EventQueryPool;

struct JobPage {
  RenderJob *items[128];
  JobPage *next;
  RenderJob **end() { return items + 128; }
};
struct JobIterator {
  RenderJob **item;
  JobPage *page;
  JobIterator(RenderJob **value, JobPage *p) : item(value), page(p) {}
  JobIterator(const JobIterator &it) : item(it.item), page(it.page) {}
  void advance() {
    if (++item >= page->end()) {
      page = page->next;
      if (page)
        item = page->items;
    }
  }
};
struct JobQueue {
  JobPage *head, **tailLink, *tail, *spare;
  RenderJob **back, **front;
  unsigned size;
  JobIterator end() const {
    RenderJob **value = back;
    if (tail && value >= tail->end() && tail->next)
      value = tail->next->items;
    return JobIterator(value, 0);
  }
  JobIterator begin() const {
    return front == back ? end() : JobIterator(head ? front : 0, head);
  }
  RenderJob **BSTObjectArena_Reserve_BSGraphics();
  void recycle(JobPage *page) {
    JobPage *next = head->next;
    if (page == tail) {
      back = 0;
      front = 0;
      tailLink = &head;
      tail = 0;
    } else {
      front = next->items;
    }
    head->next = spare;
    spare = head;
    head = next;
  }
};
extern JobQueue *BSGraphics_pPendingStructuredBuffer, *BSGraphics_pPendingStructuredBufferSwap;
struct Renderer {
  void UpdatePendingBufferStatus();
};
void Renderer::UpdatePendingBufferStatus() {
  if (BSGraphics_pPendingStructuredBuffer && BSGraphics_pPendingStructuredBufferSwap) {
    for (JobIterator it = BSGraphics_pPendingStructuredBuffer->begin(), stop = BSGraphics_pPendingStructuredBuffer->end();
         it.item != stop.item; it.advance()) {
      RenderJob *job = *it.item;
      if (job->query) {
        int bdata;
        if (BSGraphics_pImmediateContext->methods->getData(BSGraphics_pImmediateContext, job->query,
                                            &bdata, sizeof(bdata),
                                            1) >= 0 &&
            bdata) {
          EventQuery *query = job->query;
          if (!EventQueryPool.BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_TryAdd(query))
            query->methods->release(query);
          job->query = 0;
        } else {
          RenderJob **slot = BSGraphics_pPendingStructuredBufferSwap->BSTObjectArena_Reserve_BSGraphics();
          if (slot)
            *slot = job;
        }
      }
    }
    JobQueue *queue = BSGraphics_pPendingStructuredBuffer;
    while (queue->size) {
      ++queue->front;
      if (queue->front >= queue->head->end())
        queue->recycle(queue->head);
      --queue->size;
    }
    while (queue->head)
      queue->recycle(queue->head);
    queue->tail = 0;
    queue->back = 0;
    queue->front = 0;
    queue->tailLink = &queue->head;
    JobQueue *old = BSGraphics_pPendingStructuredBuffer;
    BSGraphics_pPendingStructuredBuffer = BSGraphics_pPendingStructuredBufferSwap;
    BSGraphics_pPendingStructuredBufferSwap = old;
  }
}
}   // namespace ns_BSGraphics_Renderer_UpdatePendingBufferStatus

// @f4 0x141d0e930  bsgraphics/win32/BSGraphicsRenderer.cpp:4054
// Object whose reference count is kept at offset 0x38. The fields ahead of the
// count are not known yet, so they are named by their offsets.
struct RefCountedAt38 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    long refCount;
};

// Atomically raises the reference count of the object passed in the second
// argument; the first argument is not used.
void BSGraphics_Renderer_IncRef_StructuredBuffer(void* unused, RefCountedAt38* object)
{
    _InterlockedIncrement(&object->refCount);
}

// @f4 0x141d0e940  bsgraphics/win32/BSGraphicsRenderer.cpp:4144
namespace ns_BSGraphics_Renderer_DecRef_StructuredBuffer {
void BSD3DResourceCreator_AddStructuredBufferToRelease(void* object);

struct Object
{
    uint8_t unknown000[0x18];
    void* target;
    uint8_t unknown020[0x18];
    long refCount;
};

void BSGraphics_Renderer_DecRef_StructuredBuffer(Object* owner, Object* apBuffer)
{
    if (_InterlockedDecrement(&apBuffer->refCount) == 0)
        BSD3DResourceCreator_AddStructuredBufferToRelease(owner->target);
}
}   // namespace ns_BSGraphics_Renderer_DecRef_StructuredBuffer

// @f4 0x141d0e960  bsgraphics/win32/BSGraphicsRenderer.cpp:4999
namespace ns_BSGraphics_Renderer_CopyBuffer_VertexBuffer {
struct ID3D11Resource;

struct D3D11_BOX
{
    uint32_t left;
    uint32_t top;
    uint32_t front;
    uint32_t right;
    uint32_t bottom;
    uint32_t back;
};

struct ID3D11DeviceContext
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot1A() = 0;
    virtual void Slot1B() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot1D() = 0;
    virtual void Slot1E() = 0;
    virtual void Slot1F() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot2A() = 0;
    virtual void Slot2B() = 0;
    virtual void Slot2C() = 0;
    virtual void Slot2D() = 0;
    virtual void CopySubresourceRegion(
        ID3D11Resource* pDstResource,
        uint32_t DstSubresource,
        uint32_t DstX,
        uint32_t DstY,
        uint32_t DstZ,
        ID3D11Resource* pSrcResource,
        uint32_t SrcSubresource,
        const D3D11_BOX* pSrcBox) = 0;
};

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

namespace BSGraphics
{
    enum ComputeContextId
    {
        kDefaultComputeContext = 0
    };

    class Buffer
    {
    public:
        ID3D11Resource* pResource;
    };

    class VertexBuffer : public Buffer
    {
    };

    void WaitBufferUntilReady(const Buffer* apBuffer, ID3D11DeviceContext* apContext);

    inline void CopyBufferRegion(
        ID3D11DeviceContext* apContext,
        Buffer* apDstBuffer,
        unsigned int aDstOffsetBytes,
        const Buffer* apSrcBuffer,
        unsigned int aSrcOffsetBytes,
        unsigned int aSizeInBytes)
    {
        D3D11_BOX srcBox;
        srcBox.left = aSrcOffsetBytes;
        srcBox.right = aSrcOffsetBytes + aSizeInBytes;
        srcBox.top = 0;
        srcBox.bottom = 1;
        srcBox.front = 0;
        srcBox.back = 1;

        apContext->CopySubresourceRegion(
            apDstBuffer->pResource,
            0,
            aDstOffsetBytes,
            0,
            0,
            apSrcBuffer->pResource,
            0,
            &srcBox);
    }

    class Renderer
    {
    public:
        void CopyBuffer(
            VertexBuffer* apDstBuffer,
            unsigned int aDstOffsetBytes,
            const VertexBuffer* apSrcBuffer,
            unsigned int aSrcOffsetBytes,
            unsigned int aSizeInBytes,
            bool aFlush,
            ComputeContextId aContextId);
    };
}

// src: PC_PDB_2019 0x141d0e960
void BSGraphics::Renderer::CopyBuffer(
    BSGraphics::VertexBuffer* apDstBuffer,
    unsigned int aDstOffsetBytes,
    const BSGraphics::VertexBuffer* apSrcBuffer,
    unsigned int aSrcOffsetBytes,
    unsigned int aSizeInBytes,
    bool,
    BSGraphics::ComputeContextId)
{
    WaitBufferUntilReady(apDstBuffer, BSGraphics_pContext);
    WaitBufferUntilReady(apSrcBuffer, BSGraphics_pContext);
    CopyBufferRegion(BSGraphics_pContext, apDstBuffer, aDstOffsetBytes, apSrcBuffer, aSrcOffsetBytes, aSizeInBytes);
}
}   // namespace ns_BSGraphics_Renderer_CopyBuffer_VertexBuffer

// @f4 0x141d0ea30  bsgraphics/win32/BSGraphicsRenderer.cpp:5011
namespace ns_BSGraphics_Renderer_CopyBuffer_IndexBuffer {
namespace BSGraphics {
    enum ComputeContextId {
        COMPUTE_CONTEXT_DEFAULT = 0,
    };

    class Buffer {
    public:
        ID3D11Buffer* pBuffer;
    };

    class IndexBuffer : public Buffer {
    };

    void WaitBufferUntilReady(const Buffer* apBuffer, ID3D11DeviceContext* apContext) throw();
    // The renderer's per-thread state; only the device context at +0 is used here.
    struct ThreadContext {
        ID3D11DeviceContext* pContext;
    };

    class Renderer {
    public:
        void CopyBuffer(IndexBuffer* apDstBuffer, unsigned int aDstOffsetBytes, const IndexBuffer* apSrcBuffer,
                        unsigned int aSrcOffsetBytes, unsigned int aSizeInBytes, bool, ComputeContextId);

        int8_t bSkipNextPresent;
    };
}

extern __declspec(thread) BSGraphics::ThreadContext BSGraphics_pContext;   // .tls + 0xb18

// src: PC_PDB_2019 0x141d0ea30
void BSGraphics::Renderer::CopyBuffer(IndexBuffer* apDstBuffer, uint32_t aDstOffsetBytes, const IndexBuffer* apSrcBuffer,
                                      uint32_t aSrcOffsetBytes, uint32_t aSizeInBytes, bool, ComputeContextId)
{
    __declspec(align(8)) D3D11_BOX srcBox;
    WaitBufferUntilReady(apDstBuffer, BSGraphics_pContext.pContext);
    auto t1 = BSGraphics_pContext.pContext;
    WaitBufferUntilReady(apSrcBuffer, t1);

    ID3D11DeviceContext* __restrict pContext = (&BSGraphics_pContext.pContext)[0];

    srcBox.left = aSrcOffsetBytes;
    (&srcBox.right)[0] = aSrcOffsetBytes + aSizeInBytes;
    srcBox.top = 0;
    srcBox.front = 0;
    (&srcBox.bottom)[0] = 1;
    auto t3 = apSrcBuffer->pBuffer;
    (&srcBox.back)[0] = 1;
    pContext->CopySubresourceRegion((apDstBuffer->pBuffer), 0, aDstOffsetBytes, 0, 0, t3, 0, &srcBox);
}
}   // namespace ns_BSGraphics_Renderer_CopyBuffer_IndexBuffer

// @f4 0x141d0eb00  bsgraphics/win32/BSGraphicsRenderer.cpp:5023
namespace ns_BSGraphics_Renderer_CreateEmptyTexture {
class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
    template <int Size, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

class BSEventFlag;
extern unsigned int BSGraphics_gState_uiFrameCount;
namespace BSGraphics { struct ResourceCacheAllocator; }
class BSD3DResourceCreator
{
public:
    unsigned char unk00[0x90];
    BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* texturePool;
};
namespace BSGraphics
{
    struct TextureHeader
    {
        TextureHeader() : height(0), width(0), mipCount(0), format(0), flags(0), tileMode(0) {}
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData;
    struct RendererShadowState;
    class Texture
    {
    public:
        Texture() : pSRView(0), pTexture2D(0), pUAView(0), pStreamData(0), pRequestEventToWait(0),
                    Header(), PendingRequests(0), uiRefCount(0), uiCreationFrame(BSGraphics_gState_uiFrameCount),
                    uiMinLOD(0), uiDegradeLevel(0), usDesiredDegradeLevel(0), usFlags(0) {}

        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
    };


    class Renderer
    {
    public:
        Texture* CreateEmptyTexture(unsigned int auiWidth, unsigned int auiHeight);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

extern ID3D11Device* BSGraphics_pDevice;

namespace BSGraphics { void RegisterD3DTexture(ID3D11Texture2D*); }

// src: PC_PDB_2019 0x141d0eb00
BSGraphics::Texture* BSGraphics::Renderer::CreateEmptyTexture(unsigned int auiWidth, unsigned int auiHeight)
{
    Texture* texture = 0;
    D3D11_SUBRESOURCE_DATA initial;
    initial.pSysMem = 0;
    initial.SysMemPitch = auiWidth * 4;
    D3D11_TEXTURE2D_DESC desc;
    desc.Width = auiWidth;
    desc.Height = auiHeight;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    ID3D11Texture2D* resource;
    if (SUCCEEDED(BSGraphics_pDevice->CreateTexture2D(&desc, initial.pSysMem ? &initial : 0, &resource)) && resource) {
        RegisterD3DTexture(resource);
        texture = new (Data.resourceCreator->texturePool->Allocate()) Texture;
        const DXGI_FORMAT format = desc.Format;
        texture->Header.width = static_cast<unsigned short>(auiWidth);
        texture->Header.height = static_cast<unsigned short>(auiHeight);
        texture->Header.format = static_cast<unsigned char>(format);
        texture->Header.mipCount = 1;
        texture->Header.flags = 0;
        texture->Header.tileMode = 0;
        texture->uiRefCount = 1;
        texture->pTexture2D = resource;
        texture->uiMinLOD = 0;
        D3D11_SHADER_RESOURCE_VIEW_DESC view = {};
        view.Format = desc.Format;
        view.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
        view.Texture2D.MipLevels = desc.MipLevels;
        BSGraphics_pDevice->CreateShaderResourceView(resource, &view, &texture->pSRView);
        texture->pUAView = 0;
    }
    return texture;
}
}   // namespace ns_BSGraphics_Renderer_CreateEmptyTexture

// @f4 0x141d0ec70  bsgraphics/win32/BSGraphicsRenderer.cpp:5032
namespace ns_BSGraphics_Renderer_CreateTextureFromStream {
class BSResourceNiBinaryStream;
void BSGraphics_CreateLooseDDSTexture(void* target, bool a, bool b);

// Reasoned: an interface method that forwards to a free function; the owner and the third argument are not used.
struct Renderer
{
    void BSGraphics_Renderer_CreateTextureFromStream(BSResourceNiBinaryStream* target, void*, bool a, bool b);
};

void Renderer::BSGraphics_Renderer_CreateTextureFromStream(BSResourceNiBinaryStream* apStream, void*, bool abIsSRGB, bool aAllowDegrade)
{
    BSGraphics_CreateLooseDDSTexture(apStream, abIsSRGB, aAllowDegrade);
}
}   // namespace ns_BSGraphics_Renderer_CreateTextureFromStream

// @f4 0x141d0ec90  bsgraphics/win32/BSGraphicsRenderer.cpp:5037
namespace ns_BSGraphics_Renderer_CreateStreamingTexture {
struct Texture
{
    uint8_t pad0[0x18];
    void* link;
    uint8_t pad1[0x3f - 0x20];
    uint8_t flags;
};

struct Src
{
    uint8_t pad[0xc];
    uint8_t b;
    uint8_t c;
};

struct TextureStreamData
{
    uint8_t pad[6];
    uint16_t word;
};

struct Renderer
{
    Texture* BSGraphics_Renderer_CreateStreamingTexture(Src* src, void* unused, bool d, void** p, bool e);
};

bool BSGraphics_CreateStreamingDDSTexture(Src* src, Texture** out, uint8_t d, void** p, uint8_t e);
void* BSTextureStreamer_TextureDescHeader_QChunkA(Src* src);
TextureStreamData* BSGraphics_Renderer_CreateTextureStreamData(Renderer* self, void* a, void* b, uint32_t c, uint32_t d);

Texture* Renderer::BSGraphics_Renderer_CreateStreamingTexture(Src* arInDesc, void* abIsDDX, bool abIsSRGB, void** arOutDesc, bool aAllowDegrade)
{
    Texture* ptex = 0;
    if (BSGraphics_CreateStreamingDDSTexture(arInDesc, &ptex, abIsSRGB, arOutDesc, aAllowDegrade))
    {
        if (ptex->flags & 1)
        {
            uint32_t b = arInDesc->b;
            uint32_t c = arInDesc->c;
            TextureStreamData* made = BSGraphics_Renderer_CreateTextureStreamData(this, BSTextureStreamer_TextureDescHeader_QChunkA(arInDesc), *arOutDesc, c, b);
            ptex->link = made;
            made->word = ((uint8_t*)ptex)[0x3c];
        }
        else
        {
            ptex->link = 0;
        }
    }
    return ptex;
}
}   // namespace ns_BSGraphics_Renderer_CreateStreamingTexture

// @f4 0x141d0ed50  bsgraphics/win32/BSGraphicsRenderer.cpp:5055
// Does nothing (an empty override or callback).
void BSGraphics_Renderer_FinishStreamingTexture()
{
}

// @f4 0x141d0ed60  bsgraphics/win32/BSGraphicsRenderer.cpp:5062
namespace ns_BSGraphics_Renderer_CreateTextureFromRenderTarget {
class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
    template <int Size, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

class BSEventFlag;
extern unsigned int BSGraphics_gState_uiFrameCount;
namespace BSGraphics { struct ResourceCacheAllocator; }
class BSD3DResourceCreator
{
public:
    unsigned char unk00[0x90];
    BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* texturePool;
};
namespace BSGraphics
{
    struct TextureHeader
    {
        TextureHeader() : height(0), width(0), mipCount(0), format(0), flags(0), tileMode(0) {}
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData;
    struct RendererShadowState;
    class Texture
    {
    public:
        Texture() : pSRView(0), pTexture2D(0), pUAView(0), pStreamData(0), pRequestEventToWait(0),
                    Header(), PendingRequests(0), uiRefCount(0), uiCreationFrame(BSGraphics_gState_uiFrameCount),
                    uiMinLOD(0), uiDegradeLevel(0), usDesiredDegradeLevel(0), usFlags(0) {}

        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
    };


    class Renderer
    {
    public:
        Texture* CreateTextureFromRenderTarget(unsigned int aiRenderTarget);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

extern ID3D11Device* BSGraphics_pDevice;

// src: PC_PDB_2019 0x141d0ed60
BSGraphics::Texture* BSGraphics::Renderer::CreateTextureFromRenderTarget(unsigned int aiRenderTarget)
{
    Texture* texture = new (Data.resourceCreator->texturePool->Allocate()) Texture;
    RenderTarget& target = Data.renderTargets[aiRenderTarget];
    BSGraphics_pDevice->CreateShaderResourceView(target.texture, 0, &texture->pSRView);
    if (target.uaView)
        BSGraphics_pDevice->CreateUnorderedAccessView(target.texture, 0, &texture->pUAView);
    texture->uiRefCount = 1;
    return texture;
}
}   // namespace ns_BSGraphics_Renderer_CreateTextureFromRenderTarget

// @f4 0x141d0ee30  bsgraphics/win32/BSGraphicsRenderer.cpp:5081
namespace ns_BSGraphics_Renderer_CreateTextureFromBuffer {
class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
    template <int Size, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

class BSEventFlag;
extern unsigned int BSGraphics_gState_uiFrameCount;

namespace DirectX
{
    DXGI_FORMAT MakeSRGB(DXGI_FORMAT format);
}

namespace BSGraphics
{
    enum Usage
    {
        USAGE_DEFAULT = 0,
        USAGE_IMMUTABLE = 1,
        USAGE_DYNAMIC = 2,
        USAGE_STAGING = 3
    };

    enum Format {};

    unsigned int GetFormatBPP(Format aeFormat);
    void RegisterD3DTexture(ID3D11Texture2D*);
    struct ResourceCacheAllocator;
}

class BSD3DResourceCreator
{
public:
    unsigned char unk00[0x90];
    BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* texturePool;
};

namespace BSGraphics
{
    struct TextureHeader
    {
        TextureHeader() : height(0), width(0), mipCount(0), format(0), flags(0), tileMode(0) {}
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData;
    struct RendererShadowState;
    class Texture
    {
    public:
        Texture() : pSRView(0), pTexture2D(0), pUAView(0), pStreamData(0), pRequestEventToWait(0),
                    Header(), PendingRequests(0), uiRefCount(0), uiCreationFrame(BSGraphics_gState_uiFrameCount),
                    uiMinLOD(0), uiDegradeLevel(0), usDesiredDegradeLevel(0), usFlags(0) {}

        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };

    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
    };

    class Renderer
    {
    public:
        Texture* CreateTextureFromBuffer(
            unsigned int auiWidth,
            unsigned int auiHeight,
            char* apBuffer,
            bool abSRGB,
            bool abUAV,
            Usage aeUsage,
            Format aeFormat,
            bool abMipMaps);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

extern ID3D11Device* BSGraphics_pDevice;

static inline void InitTexHeader(BSGraphics::TextureHeader& h, unsigned int w, unsigned int ht, DXGI_FORMAT f)
{
    h.width = static_cast<unsigned short>(w);
    h.height = static_cast<unsigned short>(ht);
    h.mipCount = 1;
    h.flags = 0;
    h.tileMode = 0;
    h.format = static_cast<unsigned char>(f);
}

// src: PC_PDB_2019 0x141d0ee30
BSGraphics::Texture* BSGraphics::Renderer::CreateTextureFromBuffer(
    unsigned int auiWidth,
    unsigned int auiHeight,
    char* apBuffer,
    bool abSRGB,
    bool abSupportUnorderedAccess,
    Usage aeUsage,
    Format aeFormat,
    bool abMipMaps)
{
    Texture* texture = 0;
    D3D11_SUBRESOURCE_DATA tbsd;
    tbsd.pSysMem = apBuffer;
    tbsd.SysMemPitch = (GetFormatBPP(aeFormat) >> 3) * auiWidth;

    D3D11_TEXTURE2D_DESC tdesc;
    tdesc.Width = auiWidth;
    tdesc.Height = auiHeight;
    tdesc.MipLevels = abMipMaps ? 0 : 1;
    tdesc.ArraySize = 1;
    tdesc.SampleDesc.Count = 1;
    tdesc.SampleDesc.Quality = 0;
    tdesc.Usage = static_cast<D3D11_USAGE>(aeUsage);
    tdesc.Format = static_cast<DXGI_FORMAT>(aeFormat);
    tdesc.BindFlags = (aeUsage == USAGE_STAGING) ? 0 : D3D11_BIND_SHADER_RESOURCE;

    if (abSRGB) {
        tdesc.Format = DirectX::MakeSRGB(static_cast<DXGI_FORMAT>(aeFormat));
    }
    if (abSupportUnorderedAccess) {
        tdesc.BindFlags |= D3D11_BIND_UNORDERED_ACCESS;
    }

    switch (aeUsage) {
    case USAGE_DEFAULT:
        tdesc.CPUAccessFlags = 0;
        break;
    case USAGE_DYNAMIC:
        tdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        break;
    case USAGE_STAGING:
        tdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE | D3D11_CPU_ACCESS_READ;
        break;
    }
    tdesc.MiscFlags = 0;

    ID3D11Texture2D* resource;
    HRESULT hr;
    if (apBuffer) {
        hr = BSGraphics_pDevice->CreateTexture2D(&tdesc, &tbsd, &resource);
    } else {
        hr = BSGraphics_pDevice->CreateTexture2D(&tdesc, 0, &resource);
    }
    if (SUCCEEDED(hr) && resource) {
        RegisterD3DTexture(resource);
        texture = new (Data.resourceCreator->texturePool->Allocate()) Texture;
        InitTexHeader(texture->Header, auiWidth, auiHeight, tdesc.Format);
        texture->uiRefCount = 1;
        texture->pTexture2D = resource;
        texture->uiMinLOD = 0;

        if (aeUsage == USAGE_STAGING) {
            texture->pSRView = 0;
        } else {
            D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc = {};
            SRVDesc.Format = tdesc.Format;
            SRVDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
            SRVDesc.Texture2D.MipLevels = abMipMaps ? -1 : tdesc.MipLevels;
            BSGraphics_pDevice->CreateShaderResourceView(resource, &SRVDesc, &texture->pSRView);

            if (abSupportUnorderedAccess) {
                BSGraphics_pDevice->CreateUnorderedAccessView(resource, 0, &texture->pUAView);
            } else {
                texture->pUAView = 0;
            }
        }
    }
    return texture;
}
}   // namespace ns_BSGraphics_Renderer_CreateTextureFromBuffer

// @f4 0x141d0f050  bsgraphics/win32/BSGraphicsRenderer.cpp:5327
namespace ns_BSGraphics_Renderer_CreateTextureFromFile {
struct ID3D11Device;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;
struct ID3D11Texture2D;

namespace DirectX
{
    struct TexMetadata { uint64_t data[7]; };
    struct Image { uint64_t data[10]; };
    class ScratchImage
    {
    public:
        uint64_t data[12];
        ScratchImage() { data[0]=0; data[1]=0; data[9]=0; data[10]=0; }
        ~ScratchImage() { Release(); }
        void Release();
    };
    long LoadFromDDSFile(const wchar_t*, unsigned long, TexMetadata*, ScratchImage&);
    long LoadFromTGAFile(const wchar_t*, TexMetadata*, ScratchImage&);
    long LoadFromWICFile(const wchar_t*, unsigned long, TexMetadata*, ScratchImage&);
    long CreateShaderResourceView(ID3D11Device*, const Image*, size_t, const TexMetadata&, ID3D11ShaderResourceView**);
}

namespace BSGraphics
{
    enum class TextureFileFormat { Unknown = -1, Other = 0, PNG = 1, TGA = 2, WIC = 3, DDS = 4 };

    struct Texture
    {
        void* fields[6];
        unsigned int pendingRequests;
        unsigned int uiRefCount;
        unsigned int uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    struct RendererData
    {
        void* poolHolder;
        uint8_t pad[0x40];
        void* device;
    };

    struct Renderer
    {
        bool bSkipNextPresent;
        uint8_t pad01[7];
        void* ResetRenderTargets;
        RendererData Data;
        Texture* CreateTextureFromFile(char const*, TextureFileFormat, bool);
    };
}

extern unsigned int BSGraphics_gState_uiFrameCount;
extern void* BSGraphics_pDevice;
extern "C" __declspec(dllimport) size_t __stdcall mbstowcs(wchar_t*, const char*, size_t);
extern "C" void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_64_BSGraphics(void*);

// src: PC_PDB_2019 0x141d0f050
BSGraphics::Texture* BSGraphics::Renderer::CreateTextureFromFile(char const* apFilename, BSGraphics::TextureFileFormat eFormat, bool abSupportUnorderedAccess)
{
    wchar_t pfilenameW[0x104];
    mbstowcs(pfilenameW, apFilename, 0x104);
    DirectX::ScratchImage image;
    DirectX::TexMetadata data;
    memset(&data, 0, sizeof(data));

    switch (eFormat)
    {
    case TextureFileFormat::DDS: DirectX::LoadFromDDSFile(pfilenameW, 0, &data, image); break;
    case TextureFileFormat::TGA: DirectX::LoadFromTGAFile(pfilenameW, &data, image); break;
    case TextureFileFormat::WIC:
    case TextureFileFormat::PNG:
    case TextureFileFormat::Other: DirectX::LoadFromWICFile(pfilenameW, 0, &data, image); break;
    default: break;
    }

    ID3D11ShaderResourceView* pview = 0;
    BSGraphics::Texture* presource = 0;
    ID3D11Device* dev = *(ID3D11Device**)((char*)this + 0x58);
    if (DirectX::CreateShaderResourceView(dev, (const DirectX::Image*)image.data[9], image.data[0], data, &pview) >= 0)
    {
        void* pool = *(void**)((char*)this + 0x18);
        void* raw = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_64_BSGraphics(*(void**)((char*)pool + 0x90));
        if (raw)
        {
            ((unsigned long long*)raw)[0] = 0;
            ((unsigned long long*)raw)[1] = 0;
            ((unsigned long long*)raw)[2] = 0;
            ((unsigned long long*)raw)[3] = 0;
            ((unsigned long long*)raw)[4] = 0;
            ((unsigned long long*)raw)[5] = 0;
            ((unsigned long long*)raw)[6] = 0;
            Texture* tex = (Texture*)raw;
            tex->uiCreationFrame = BSGraphics_gState_uiFrameCount;
            tex->uiMinLOD = 0; tex->uiDegradeLevel = 0; tex->usDesiredDegradeLevel = 0; tex->usFlags = 0;
            presource = (BSGraphics::Texture*)raw;
        }
        *(unsigned int*)((char*)presource + 0x34) = 1;
        *(void**)presource = pview;
        if (abSupportUnorderedAccess)
        {
            void* deviceChild;
            void** manager;
            ((void(__fastcall**)(ID3D11ShaderResourceView*, void**))*(void**)pview)[7](pview, &deviceChild);
            manager = (void**)BSGraphics_pDevice;
            ((void(__fastcall**)(void*, void*, void*, void*))*manager)[8](manager, deviceChild, 0, (char*)presource + 0x10);
            ((void(__fastcall**)(void*))*(void**)deviceChild)[2](deviceChild);
        }
    }
    return presource;
}
}   // namespace ns_BSGraphics_Renderer_CreateTextureFromFile

// @f4 0x141d0f210  bsgraphics/win32/BSGraphicsRenderer.cpp:5614
namespace ns_BSGraphics_Renderer_GetTextureInfoFromFile {
// BSGraphics::Renderer::GetTextureInfoFromFile  // src: PDB 1.10.155
// Reads a texture file's metadata (DDS, TGA or WIC) into arInfo_out.

namespace DirectX {
struct TexMetadata {
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    uint32_t miscFlags2;
    uint32_t format;
    uint32_t dimension;
};
}

struct TextureInfo {  // src: PDB 1.10.155
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiMipmapLevels;
};

extern "C" int DirectX_GetMetadataFromDDSFile(const wchar_t* filename, int flags, DirectX::TexMetadata* metadata);   // DirectX::GetMetadataFromDDSFile
extern "C" int DirectX_GetMetadataFromTGAFile(const wchar_t* filename, DirectX::TexMetadata* metadata);               // DirectX::GetMetadataFromTGAFile
extern "C" int DirectX_GetMetadataFromWICFile(const wchar_t* filename, int flags, DirectX::TexMetadata* metadata);   // DirectX::GetMetadataFromWICFile

extern "C" char BSGraphics_Renderer_GetTextureInfoFromFile(void* renderer, const char* apFilename, int aeFormat, TextureInfo* arInfo_out)
{
    wchar_t pfilenameW[264];
    mbstowcs(pfilenameW, apFilename, 0x104);

    DirectX::TexMetadata data = { 0 };

    size_t width = 0;
    size_t height = 0;
    size_t mipLevels = 0;

    int result = 0;
    switch (aeFormat) {
    case BSGraphics::TEXTURE_FILE_FORMAT_BMP:
    case BSGraphics::TEXTURE_FILE_FORMAT_JPG:
    case BSGraphics::TEXTURE_FILE_FORMAT_PNG:
        result = DirectX_GetMetadataFromWICFile(pfilenameW, 0, &data);
        break;
    case BSGraphics::TEXTURE_FILE_FORMAT_TGA:
        result = DirectX_GetMetadataFromTGAFile(pfilenameW, &data);
        break;
    case BSGraphics::TEXTURE_FILE_FORMAT_DDS:
        result = DirectX_GetMetadataFromDDSFile(pfilenameW, 0, &data);
        break;
    }
    if (result >= 0) {
        mipLevels = data.mipLevels;
        height = data.height;
        width = data.width;
    } else {
        return 0;
    }

    arInfo_out->uiHeight = (uint32_t)height;
    arInfo_out->uiWidth = (uint32_t)width;
    arInfo_out->uiMipmapLevels = (uint32_t)mipLevels;
    return 1;
}
}   // namespace ns_BSGraphics_Renderer_GetTextureInfoFromFile

// @f4 0x141d0f2f0  bsgraphics/win32/BSGraphicsRenderer.cpp:5158
namespace ns_BSGraphics_Renderer_MapTexture {
struct Arg1;
class ID3D11DeviceContext;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

class ID3D11DeviceContext
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual unsigned int V14(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned __int64);
};

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

unsigned char BSGraphics_Renderer_MapTexture(void*, Arg1* apTexture, unsigned int aeMap, unsigned __int64 arTextureAccess)
{
	if (apTexture)
	{
	unsigned int r0 = BSGraphics_pContext->V14(apTexture->u8, 0, (unsigned int)aeMap, 0, arTextureAccess);
	return !(unsigned int)r0;
	}
	return 0;
}
}   // namespace ns_BSGraphics_Renderer_MapTexture

// @f4 0x141d0f350  bsgraphics/win32/BSGraphicsRenderer.cpp:5169
namespace ns_BSGraphics_Renderer_UnmapTexture {
class ID3D11DeviceContext {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

extern __declspec(thread) uint64_t BSGraphics_pContext;

void BSGraphics_Renderer_UnmapTexture(uint64_t self, uint64_t apTexture)
{
    if (!(apTexture == 0)) {
        const uint64_t value201 = *reinterpret_cast<const uint64_t*>(apTexture + 0x8);
        const uint64_t value341 = BSGraphics_pContext;
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value341);
        reinterpret_cast<ID3D11DeviceContext*>(value341)->Invoke(value201, 0);
    }
}
}   // namespace ns_BSGraphics_Renderer_UnmapTexture

// @f4 0x141d0f390  bsgraphics/win32/BSGraphicsRenderer.cpp:5183
namespace ns_BSGraphics_Renderer_CopyTexture {
struct Node
{
    int minX;
    int minY;
    int unused;
    int maxX;
    int maxY;
    int flag;
};

struct Texture
{
    void* vtable;
    void* handle;
};

class ID3D11DeviceContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

class ID3D11DeviceContext
{
public:
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual void slot24() = 0;
    virtual void slot25() = 0;
    virtual void slot26() = 0;
    virtual void slot27() = 0;
    virtual void slot28() = 0;
    virtual void slot29() = 0;
    virtual void slot30() = 0;
    virtual void slot31() = 0;
    virtual void slot32() = 0;
    virtual void slot33() = 0;
    virtual void slot34() = 0;
    virtual void slot35() = 0;
    virtual void slot36() = 0;
    virtual void slot37() = 0;
    virtual void slot38() = 0;
    virtual void slot39() = 0;
    virtual void slot40() = 0;
    virtual void slot41() = 0;
    virtual void slot42() = 0;
    virtual void slot43() = 0;
    virtual void slot44() = 0;
    virtual void slot45() = 0;
    virtual void dispatch(void* a, int b, int c, int d, int e, void* f, int g, Node* h) = 0;
};

void BSGraphics_Renderer_CopyTexture(void* self, Texture* apSourceTexture, Texture* apDestTexture, unsigned int auiX, unsigned int auiY, unsigned int auiWidth, unsigned int auiHeight)
{
    Node box;
    box.minX = auiX;
    box.minY = auiY;
    box.unused = 0;
    box.maxX = auiWidth + auiX;
    box.maxY = auiHeight + auiY;
    box.flag = 1;

    BSGraphics_pContext->dispatch(apDestTexture->handle, 0, auiX, auiY, 0, apSourceTexture->handle, 0, &box);
}
}   // namespace ns_BSGraphics_Renderer_CopyTexture

// @f4 0x141d0f440  bsgraphics/win32/BSGraphicsRenderer.cpp:5734
namespace ns_BSGraphics_Renderer_SaveTextureToFile {
// Asks the source for an object (virtual slot 7 hands it back through an out pointer), passes it on with the
// caller's arguments to BSGraphics_SaveD3D11TextureToFile, then lets it go (virtual slot 2).
struct IUnknown
{
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct ID3D11View
{
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
	virtual void GetDevice();
	virtual void GetPrivateData();
	virtual void SetPrivateData();
	virtual void SetPrivateDataInterface();
	virtual void Acquire(IUnknown** a_out);
};

void BSGraphics_SaveD3D11TextureToFile(IUnknown* a_handle, void* a_data, uint32_t a_index, bool a_flag1, bool a_flag2);

struct Renderer
{
	void BSGraphics_Renderer_SaveTextureToFile(ID3D11View** a_source, void* a_data, uint32_t a_index, bool a_flag1, bool a_flag2);
};

void Renderer::BSGraphics_Renderer_SaveTextureToFile(ID3D11View** a_source, void* apFilename, uint32_t eFormat, bool abSaveAlphaChannel, bool abNoConversion)
{
	IUnknown* handle;
	(*a_source)->Acquire(&handle);
	BSGraphics_SaveD3D11TextureToFile(handle, apFilename, eFormat, abSaveAlphaChannel, abNoConversion);
	handle->Release();
}
}   // namespace ns_BSGraphics_Renderer_SaveTextureToFile

// @f4 0x141d0f4a0  bsgraphics/win32/BSGraphicsRenderer.cpp:4049
namespace ns_BSGraphics_Renderer_IncRef_Texture {
// A reference-counted object. The 32-bit reference count sits at offset 0x34; the
// state that precedes it is unknown.
struct Texture {
    const void* vtable;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    volatile long refCount; // 0x34
};

static_assert(offsetof(Texture, refCount) == 0x34, "refCount is at 0x34");

// Windows atomic increment; the compiler lowers a call to it to a locked increment.
extern "C" long __cdecl _InterlockedIncrement(volatile long* Addend);

// BSGraphics_Renderer_IncRef_Texture: 5 bytes. Adds one reference to the object.
void BSGraphics_Renderer_IncRef_Texture(void* owner, Texture* apTexture) {
    _InterlockedIncrement(&apTexture->refCount);
}
}   // namespace ns_BSGraphics_Renderer_IncRef_Texture

// @f4 0x141d0f4b0  bsgraphics/win32/BSGraphicsRenderer.cpp:4156
uint64_t BSD3DResourceCreator_AddTextureToRelease(uint64_t);

void BSGraphics_Renderer_DecRef_Texture(uint64_t self, uint64_t apTexture)
{
    const uint32_t atomicValue1 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(apTexture + 0x34)->fetch_sub(1) - 1);
    if (atomicValue1 != 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    BSD3DResourceCreator_AddTextureToRelease(value2);
    return;
}

// @f4 0x141d0f4d0  bsgraphics/win32/BSGraphicsRenderer.cpp:5200
namespace ns_BSGraphics_Renderer_GetTextureDimensions_BSGraphicsRenderer {
// ID3D11Texture2D::GetDesc writes 44 bytes, including the final MiscFlags.
struct Pair { uint32_t first; uint32_t second; char pad[0x24]; };
static_assert(sizeof(Pair) == 44, "D3D11_TEXTURE2D_DESC size");

struct ID3D11Texture2D
{
	virtual void QueryInterface(); virtual void AddRef();
	virtual void Release();                         // +0x10 (slot 2)
	virtual void GetDevice(); virtual void GetPrivateData(); virtual void SetPrivateData(); virtual void SetPrivateDataInterface(); virtual void GetType();
	virtual void SetEvictionPriority(); virtual void GetEvictionPriority();
	virtual void GetSize(Pair* out);      // +0x50 (slot 10)... fixed below
};

struct ID3D11View
{
	virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); virtual void GetDevice(); virtual void GetPrivateData();
	virtual void SetPrivateData(); virtual void SetPrivateDataInterface();
	virtual void GetInner(ID3D11Texture2D** out);   // +0x38 (slot 7)
};

void BSGraphics_Renderer_GetTextureDimensions_BSGraphicsRenderer(void* unused, ID3D11View** holder, uint32_t* arWidth, uint32_t* arHeight)
{
	ID3D11View* outer = *holder;
	if (outer) {
		ID3D11Texture2D* inner;
		outer->GetInner(&inner);
		Pair desc;
		inner->GetSize(&desc);
		*arWidth = desc.first;
		*arHeight = desc.second;
		inner->Release();
	}
}
}   // namespace ns_BSGraphics_Renderer_GetTextureDimensions_BSGraphicsRenderer

// @f4 0x141d0f530  bsgraphics/win32/BSGraphicsRenderer.cpp:5219
namespace ns_BSGraphics_Renderer_GetTextureDimensions_BSGraphicsRenderer_2 {
class BSEventFlag;
namespace BSGraphics
{
    struct TextureHeader
    {
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData;
    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    class Renderer
    {
    public:
        void GetTextureDimensions(Texture* apTexture, unsigned int& arWidth, unsigned int& arHeight, unsigned int& arMipCount);
    };
}

// src: PC_PDB_2019 0x141d0f530
void BSGraphics::Renderer::GetTextureDimensions(Texture* apTexture, unsigned int& arWidth,
                                               unsigned int& arHeight, unsigned int& arMipCount)
{
    if (apTexture->pSRView) {
        ID3D11Resource* presource;
        apTexture->pSRView->GetResource(&presource);
        D3D11_TEXTURE2D_DESC desc;
        static_cast<ID3D11Texture2D*>(presource)->GetDesc(&desc);
        arWidth = desc.Width;
        arHeight = desc.Height;
        arMipCount = desc.MipLevels;
        presource->Release();
    }
}
}   // namespace ns_BSGraphics_Renderer_GetTextureDimensions_BSGraphicsRenderer_2

// @f4 0x141d0f5a0  bsgraphics/win32/BSGraphicsRenderer.cpp:5241
namespace ns_BSGraphics_Renderer_GetTextureDimensions_BSGraphicsRenderer_3 {
// D3D11 type declarations // src: reasoned

struct ID3D11Resource
{
    void **vtable;
};

struct ID3D11ShaderResourceView
{
    void **vtable;
};

struct D3D11_TEXTURE2D_DESC
{
    unsigned int Width;
    unsigned int Height;
    unsigned int MipLevels;
    unsigned int ArraySize;
    unsigned int Format;
    unsigned short Count;
    unsigned short Quality;
    unsigned int Usage;
    unsigned int BindFlags;
    unsigned int CPUAccessFlags;
    unsigned int MiscFlags;
};

struct Texture // src: PDB 1.10.155
{
    ID3D11ShaderResourceView *pSRView;
};

// BSGraphics::Renderer::GetTextureDimensions // src: PDB 1.10.155
void __fastcall BSGraphics_Renderer_GetTextureDimensions_BSGraphicsRenderer_3(
    void *thisPtr,
    Texture *apTexture,
    unsigned int *arWidth,
    unsigned int *arHeight,
    unsigned int *arMipCount,
    unsigned int *arArrayCount)
{
    D3D11_TEXTURE2D_DESC desc;
    ID3D11Resource *presource;
    if (apTexture->pSRView != nullptr)
    {
        ((void(__fastcall *)(ID3D11ShaderResourceView *, ID3D11Resource **))apTexture->pSRView->vtable[7])(
            apTexture->pSRView, &presource);
        ((void(__fastcall *)(ID3D11Resource *, D3D11_TEXTURE2D_DESC *))presource->vtable[10])(
            presource, &desc);
        *arWidth = desc.Width;
        *arHeight = desc.Height;
        *arMipCount = desc.MipLevels;
        *arArrayCount = desc.ArraySize;
        ((void(__fastcall *)(ID3D11Resource *))presource->vtable[2])(presource);
    }
}
}   // namespace ns_BSGraphics_Renderer_GetTextureDimensions_BSGraphicsRenderer_3

// @f4 0x141d0f620  bsgraphics/win32/BSGraphicsRenderer.cpp:5311
namespace ns_BSGraphics_Renderer_GetTextureFormat {
class BSEventFlag;
namespace BSGraphics
{
    struct TextureHeader
    {
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData;
    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    enum Format : int { FORMAT_UNKNOWN = 0 };

    class Renderer
    {
    public:
        Format GetTextureFormat(Texture* apTexture);
    };
}

// src: PC_PDB_2019 0x141d0f620
BSGraphics::Format BSGraphics::Renderer::GetTextureFormat(Texture* apTexture)
{
    Format format = FORMAT_UNKNOWN;
    if (apTexture->pSRView) {
        ID3D11Resource* presource;
        apTexture->pSRView->GetResource(&presource);
        D3D11_TEXTURE2D_DESC desc;
        static_cast<ID3D11Texture2D*>(presource)->GetDesc(&desc);
        format = static_cast<Format>(desc.Format);
        presource->Release();

    }
    return format;
}
}   // namespace ns_BSGraphics_Renderer_GetTextureFormat

// @f4 0x141d0f680  bsgraphics/win32/BSGraphicsRenderer.cpp:5271
namespace ns_BSGraphics_Renderer_GetTextureDataSize {
class BSEventFlag;
namespace BSGraphics
{
    struct TextureHeader
    {
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData
    {
        struct MipRecord { unsigned char data[24]; };
        unsigned char unk00[5];
        unsigned char mipCount;
        unsigned char unk06[2];
        MipRecord mips[1];

        const unsigned int* MipSizes() const
        {
            return reinterpret_cast<const unsigned int*>(mips + mipCount);
        }
    };

    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    void GetMipSizes(unsigned int*, const TextureHeader&);
    class Renderer
    {
    public:
        unsigned int GetTextureDataSize(const Texture* apTexture);
    };
}

// src: PC_PDB_2019 0x141d0f680
unsigned int BSGraphics::Renderer::GetTextureDataSize(const Texture* apTexture)
{
    unsigned int total = 0;
    if (apTexture) {
        if (apTexture->pStreamData) {
            const unsigned int* sizes = apTexture->pStreamData->MipSizes();
            for (unsigned int mip = apTexture->uiDegradeLevel; mip < apTexture->pStreamData->mipCount; ++mip)
                total += sizes[mip];
        } else {
            unsigned int uimipsizes[16];
            GetMipSizes(uimipsizes, apTexture->Header);
            for (unsigned int mip = 0; mip < apTexture->Header.mipCount; ++mip)
                total += uimipsizes[mip];
            if (apTexture->pTexture2D) {
                D3D11_TEXTURE2D_DESC desc;
                apTexture->pTexture2D->GetDesc(&desc);
                total *= desc.ArraySize;
            }
        }
    }
    return total;
}
}   // namespace ns_BSGraphics_Renderer_GetTextureDataSize

// @f4 0x141d0f7e0  bsgraphics/win32/BSGraphicsRenderer.cpp:5306
void BSGraphics_Renderer_GetTextureDataSize();

void BSGraphics_Renderer_GetTextureTotalSize(void)
{
    BSGraphics_Renderer_GetTextureDataSize();
    return;
}

// @f4 0x141d0f7f0  bsgraphics/win32/BSGraphicsRenderer.cpp:5261
// movzx eax, byte ptr [rdx + 0x3c]. // src: reasoned name

unsigned char BSGraphics_Renderer_GetTextureMinLOD(void* self, void* apTexture)
{
    return *(unsigned char*)((char*)apTexture + 0x3c);
}

// @f4 0x141d0fd70  bsgraphics/win32/BSGraphicsRenderer.cpp:5548
namespace ns_BSGraphics_Renderer_CreateTextureArrayEmpty_Texture_BSGraphicsRenderer {
// src: PC_PDB_2019 0x141d0fd70
struct D3D11_TEXTURE2D_DESC
{
    unsigned int Width;
    unsigned int Height;
    unsigned int MipLevels;
    unsigned int ArraySize;
    unsigned int Format;
    unsigned int SampleCount;
    unsigned int SampleQuality;
    unsigned int Usage;
    unsigned int BindFlags;
    unsigned int CPUAccessFlags;
    unsigned int MiscFlags;
};

struct ID3D11Texture2D
{
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void GetDevice() = 0;
    virtual void GetPrivateData() = 0;
    virtual void SetPrivateData() = 0;
    virtual void SetPrivateDataInterface() = 0;
    virtual void GetType() = 0;
    virtual void SetEvictionPriority() = 0;
    virtual void GetEvictionPriority() = 0;
    virtual void GetDesc(D3D11_TEXTURE2D_DESC* pDesc) = 0;
};

namespace BSGraphics
{
    struct TextureHeader
    {
        unsigned short uiHeight;
        unsigned short uiWidth;
        unsigned char ucMipCount;
        unsigned char ucFormat;
        unsigned short usFlags;
    };

    class Texture
    {
    public:
        void* pTexture00;
        ID3D11Texture2D* pTexture;
        void* pResource10;
        void* pResource18;
        void* pResource20;
        TextureHeader Header;
    };

    Texture* CreateTextureArrayHelper(D3D11_TEXTURE2D_DESC& arDesc, const TextureHeader& arHeader);

    class Renderer
    {
    public:
        Texture* CreateTextureArrayEmpty(Texture* apTexture, unsigned int auiCount, unsigned int auiMipCount);
    };

    Texture* Renderer::CreateTextureArrayEmpty(Texture* apTexture, unsigned int auiCount, unsigned int auiMipCount)
    {
        if (auiCount)
        {
            D3D11_TEXTURE2D_DESC desc;
            apTexture->pTexture->GetDesc(&desc);
            desc.ArraySize *= auiCount;
            TextureHeader hdr = apTexture->Header;
            desc.MipLevels = auiMipCount;
            hdr.ucMipCount = static_cast<unsigned char>(auiMipCount);
            return CreateTextureArrayHelper(desc, hdr);
        }
        return 0;
    }
}
}   // namespace ns_BSGraphics_Renderer_CreateTextureArrayEmpty_Texture_BSGraphicsRenderer

// @f4 0x141d0fdf0  bsgraphics/win32/BSGraphicsRenderer.cpp:5533
namespace ns_BSGraphics_Renderer_CreateTextureArrayEmpty_Texture_BSGraphicsRenderer_2 {
struct Arg1;
struct Localm38;
class ID3D11Texture2D;

struct Member28_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	ID3D11Texture2D* p8;
	char pad10[0x18];
	Member28_Arg1 k28;
};

struct Localm38
{
	char pad00[0xc];
	unsigned int uc;
	char pad10[0x20];
};

class ID3D11Texture2D
{

public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
	virtual void GetDevice();
	virtual void GetPrivateData();
	virtual void SetPrivateData();
	virtual void SetPrivateDataInterface();
	virtual void GetType();
	virtual void SetEvictionPriority();
	virtual void GetEvictionPriority();
	virtual void GetDesc(void*);
};

#ifdef __clang__
// CopyPendingTexturesToArray passes this result directly to IncRef(Texture*).
class Texture;
Texture* BSGraphics_CreateTextureArrayHelper(void*, void*)
    __asm__("?BSGraphics_CreateTextureArrayHelper@ns_BSGraphics_Renderer_CreateTextureArrayEmpty_Texture_BSGraphicsRenderer_2@@YAIPEAX0@Z");

Texture* BSGraphics_Renderer_CreateTextureArrayEmpty_Texture(void*, Arg1*, unsigned int)
    __asm__("?BSGraphics_Renderer_CreateTextureArrayEmpty_Texture@ns_BSGraphics_Renderer_CreateTextureArrayEmpty_Texture_BSGraphicsRenderer_2@@YAIPEAXPEAUArg1@1@I@Z");

Texture* BSGraphics_Renderer_CreateTextureArrayEmpty_Texture(void*, Arg1* apTexture, unsigned int auiCount)
#else
unsigned int BSGraphics_CreateTextureArrayHelper(void*, void*);

unsigned int BSGraphics_Renderer_CreateTextureArrayEmpty_Texture(void*, Arg1* apTexture, unsigned int auiCount)
#endif
{
	Localm38 desc;
	if ((unsigned int)auiCount)
	{
	apTexture->p8->GetDesc(&desc);
	desc.uc = desc.uc * (unsigned int)auiCount;
	return BSGraphics_CreateTextureArrayHelper(&desc, &apTexture->k28);
	}
	return 0;
}
}   // namespace ns_BSGraphics_Renderer_CreateTextureArrayEmpty_Texture_BSGraphicsRenderer_2

// @f4 0x141d0fe50  bsgraphics/win32/BSGraphicsRenderer.cpp:5504
namespace ns_BSGraphics_Renderer_CreateTextureArrayEmpty_TextureHeader_BSGraphicsRenderer {
struct DXGI_SAMPLE_DESC
{
    uint32_t Count;
    uint32_t Quality;
};

struct D3D11_TEXTURE2D_DESC
{
    uint32_t Width;
    uint32_t Height;
    uint32_t MipLevels;
    uint32_t ArraySize;
    uint32_t Format;
    DXGI_SAMPLE_DESC SampleDesc;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
};

namespace BSGraphics
{
    class Texture;

    struct TextureHeader
    {
        uint16_t uiHeight;      // 0
        uint16_t uiWidth;       // 2
        uint8_t uiMipCount;     // 4
        uint8_t uiFormat;       // 5
        uint8_t uiFlags;        // 6
        uint8_t uiTilemode;     // 7
    };

    Texture* CreateTextureArrayHelper(D3D11_TEXTURE2D_DESC& arDesc, const TextureHeader& arHeader);

    class Renderer
    {
    public:
        Texture* CreateTextureArrayEmpty(const TextureHeader& arHeader, unsigned int auiSliceCount, unsigned int auiMipCount);
    };

    // src: PC_PDB_2019 0x141d0fe50
    Texture* Renderer::CreateTextureArrayEmpty(const TextureHeader& arHeader, unsigned int auiSliceCount, unsigned int auiMipCount)
    {
        Texture* result = 0;
        if (auiSliceCount)
        {
            D3D11_TEXTURE2D_DESC desc;
            desc.Width = arHeader.uiWidth;
            desc.Height = arHeader.uiHeight;
            desc.MipLevels = auiMipCount;
            desc.ArraySize = ((arHeader.uiFlags & 1) ? 6 : 1) * auiSliceCount;
            desc.Format = arHeader.uiFormat;
            desc.SampleDesc.Count = 1;
            desc.SampleDesc.Quality = 0;
            desc.Usage = 0;
            desc.BindFlags = 8;
            desc.CPUAccessFlags = 0;
            desc.MiscFlags = (arHeader.uiFlags & 1) << 2;
            result = CreateTextureArrayHelper(desc, arHeader);
        }
        return result;
    }
}
}   // namespace ns_BSGraphics_Renderer_CreateTextureArrayEmpty_TextureHeader_BSGraphicsRenderer

// @f4 0x141d0fee0  bsgraphics/win32/BSGraphicsRenderer.cpp:5529
namespace ns_BSGraphics_Renderer_CreateTextureArrayEmpty_TextureHeader_BSGraphicsRenderer_2 {
struct TextureHeader;

struct TextureHeader
{
	char pad00[0x4];
	unsigned char u4;
};

void BSGraphics_Renderer_CreateTextureArrayEmpty_TextureHeader_BSGraphicsRenderer(unsigned __int64, TextureHeader*, unsigned __int64, unsigned int);

void BSGraphics_Renderer_CreateTextureArrayEmpty_TextureHeader_BSGraphicsRenderer_2(unsigned __int64 auiArg0, TextureHeader* arHeader, unsigned __int64 auiSliceCount)
{
	BSGraphics_Renderer_CreateTextureArrayEmpty_TextureHeader_BSGraphicsRenderer(auiArg0, arHeader, auiSliceCount, arHeader->u4);
}
}   // namespace ns_BSGraphics_Renderer_CreateTextureArrayEmpty_TextureHeader_BSGraphicsRenderer_2

// @f4 0x141d0fef0  bsgraphics/win32/BSGraphicsRenderer.cpp:5583
namespace ns_BSGraphics_Renderer_CreateStreamingTextureArraySlice {
namespace BSTextureStreamer
{
struct ChunkDesc
{
    unsigned char pad0[0x12];
    unsigned short usMipLevel;   // 0x12
    unsigned char pad14[4];
};

struct TextureDescHeader
{
    unsigned char pad0[0xc];
    unsigned char ucDataFileIndex;  // 0x0c
    unsigned char ucChunkCount;     // 0x0d
    unsigned char pad0e[2];

    ChunkDesc* QChunkA();     // QChunkA
};

struct ChunkReadDesc
{
    unsigned int* puiUncompressedSizesA;
    void* pDestinationBase;
    unsigned short usChunkCount;
    unsigned short usDataFileIndex;
    unsigned short usFirstDesiredChunk;
    unsigned short usLastDesiredChunk;
};
}

namespace BSGraphics
{
struct TextureHeader
{
    unsigned char pad0[4];
    unsigned char ucMipCount;
    unsigned char pad5[3];
};

struct Texture
{
    void* pSRView;
    void* pTexture2D;
    void* pUAView;
    void* pStreamData;
    void* pRequestEventToWait;
    TextureHeader Header;
};

void GetChunkSizes(unsigned int* apuiSizes, const BSTextureStreamer::ChunkDesc* apChunks, unsigned int auiCount);

struct Renderer
{
    bool CreateStreamingTextureArraySlice(Texture* apTexture, const BSTextureStreamer::TextureDescHeader& arInDesc, BSTextureStreamer::ChunkReadDesc& arOutDesc, unsigned int auiSlice);
};

// src: PC_PDB_2019 0x141d0fef0
bool Renderer::CreateStreamingTextureArraySlice(Texture* apTexture, const BSTextureStreamer::TextureDescHeader& arInDesc, BSTextureStreamer::ChunkReadDesc& arOutDesc, unsigned int auiSlice)
{
    GetChunkSizes(arOutDesc.puiUncompressedSizesA, const_cast<BSTextureStreamer::TextureDescHeader&>(arInDesc).QChunkA(), arInDesc.ucChunkCount);
    arOutDesc.pDestinationBase = 0;
    arOutDesc.usChunkCount = arInDesc.ucChunkCount;
    arOutDesc.usDataFileIndex = arInDesc.ucDataFileIndex;
    unsigned int last = arInDesc.ucChunkCount - 1;
    unsigned int mips = apTexture->Header.ucMipCount - 1;
    unsigned int level = const_cast<BSTextureStreamer::TextureDescHeader&>(arInDesc).QChunkA()[last].usMipLevel;
    if (level < mips)
        mips = level;
    while (last != 0)
    {
        if (const_cast<BSTextureStreamer::TextureDescHeader&>(arInDesc).QChunkA()[last - 1].usMipLevel < mips)
            break;
        --last;
    }
    arOutDesc.usLastDesiredChunk = (unsigned short)last;
    arOutDesc.usFirstDesiredChunk = 0;
    return true;
}
}
}   // namespace ns_BSGraphics_Renderer_CreateStreamingTextureArraySlice

// @f4 0x141d0ffc0  bsgraphics/win32/BSGraphicsRenderer.cpp:5566
namespace ns_BSGraphics_Renderer_AddTextureToArray {
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* a_section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* a_section);

struct D3D11_TEXTURE2D_DESC
{
    uint32_t Width;
    uint32_t Height;
    uint32_t MipLevels;
    uint32_t ArraySize;
    uint32_t Format;
    uint32_t SampleCount;
    uint32_t SampleQuality;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
};

struct D3D11_BOX;

struct ID3D11Resource
{
    virtual long __stdcall QueryInterface(const void* a_iid, void** a_object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void __stdcall GetDevice(void** a_device) = 0;
    virtual long __stdcall GetPrivateData(const void* a_guid, uint32_t* a_size, void* a_data) = 0;
    virtual long __stdcall SetPrivateData(const void* a_guid, uint32_t a_size, const void* a_data) = 0;
    virtual long __stdcall SetPrivateDataInterface(const void* a_guid, const void* a_data) = 0;
    virtual void __stdcall GetType(uint32_t* a_type) = 0;
    virtual void __stdcall SetEvictionPriority(uint32_t a_priority) = 0;
    virtual uint32_t __stdcall GetEvictionPriority() = 0;
};

struct ID3D11Texture2D : ID3D11Resource
{
    virtual void __stdcall GetDesc(D3D11_TEXTURE2D_DESC* a_desc) = 0;
};

struct ID3D11DeviceContext
{
    virtual long __stdcall QueryInterface(const void* a_iid, void** a_object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void __stdcall GetDevice(void** a_device) = 0;
    virtual long __stdcall GetPrivateData(const void* a_guid, uint32_t* a_size, void* a_data) = 0;
    virtual long __stdcall SetPrivateData(const void* a_guid, uint32_t a_size, const void* a_data) = 0;
    virtual long __stdcall SetPrivateDataInterface(const void* a_guid, const void* a_data) = 0;
    virtual void __stdcall VSSetConstantBuffers() = 0;
    virtual void __stdcall PSSetShaderResources() = 0;
    virtual void __stdcall PSSetShader() = 0;
    virtual void __stdcall PSSetSamplers() = 0;
    virtual void __stdcall VSSetShader() = 0;
    virtual void __stdcall DrawIndexed() = 0;
    virtual void __stdcall Draw() = 0;
    virtual void __stdcall Map() = 0;
    virtual void __stdcall Unmap() = 0;
    virtual void __stdcall PSSetConstantBuffers() = 0;
    virtual void __stdcall IASetInputLayout() = 0;
    virtual void __stdcall IASetVertexBuffers() = 0;
    virtual void __stdcall IASetIndexBuffer() = 0;
    virtual void __stdcall DrawIndexedInstanced() = 0;
    virtual void __stdcall DrawInstanced() = 0;
    virtual void __stdcall GSSetConstantBuffers() = 0;
    virtual void __stdcall GSSetShader() = 0;
    virtual void __stdcall IASetPrimitiveTopology() = 0;
    virtual void __stdcall VSSetShaderResources() = 0;
    virtual void __stdcall VSSetSamplers() = 0;
    virtual void __stdcall Begin() = 0;
    virtual void __stdcall End() = 0;
    virtual void __stdcall GetData() = 0;
    virtual void __stdcall SetPredication() = 0;
    virtual void __stdcall GSSetShaderResources() = 0;
    virtual void __stdcall GSSetSamplers() = 0;
    virtual void __stdcall OMSetRenderTargets() = 0;
    virtual void __stdcall OMSetRenderTargetsAndUnorderedAccessViews() = 0;
    virtual void __stdcall OMSetBlendState() = 0;
    virtual void __stdcall OMSetDepthStencilState() = 0;
    virtual void __stdcall SOSetTargets() = 0;
    virtual void __stdcall DrawAuto() = 0;
    virtual void __stdcall DrawIndexedInstancedIndirect() = 0;
    virtual void __stdcall DrawInstancedIndirect() = 0;
    virtual void __stdcall Dispatch() = 0;
    virtual void __stdcall DispatchIndirect() = 0;
    virtual void __stdcall RSSetState() = 0;
    virtual void __stdcall RSSetViewports() = 0;
    virtual void __stdcall RSSetScissorRects() = 0;
    virtual void __stdcall CopySubresourceRegion(ID3D11Resource* a_dst, uint32_t a_dstSubresource, uint32_t a_dstX,
        uint32_t a_dstY, uint32_t a_dstZ, ID3D11Resource* a_src, uint32_t a_srcSubresource, const D3D11_BOX* a_srcBox) = 0;
};

struct RendererThreadContext
{
    ID3D11DeviceContext* context;
};

extern __declspec(thread) RendererThreadContext BSGraphics_pContext;

struct Texture
{
    void* unk00;
    ID3D11Texture2D* texture;
};

struct Renderer
{
    uint64_t unk0000;
    uint64_t unk0008;
    uint64_t unk0010;
    uint64_t unk0018;
    uint64_t unk0020;
    uint64_t unk0028;
    uint64_t unk0030;
    uint64_t unk0038;
    uint64_t unk0040;
    uint64_t unk0048;
    uint64_t unk0050;
    uint64_t unk0058;
    uint64_t unk0060;
    uint64_t unk0068;
    uint64_t unk0070;
    uint64_t unk0078;
    uint64_t unk0080;
    uint64_t unk0088;
    uint64_t unk0090;
    uint64_t unk0098;
    uint64_t unk00A0;
    uint64_t unk00A8;
    uint64_t unk00B0;
    uint64_t unk00B8;
    uint64_t unk00C0;
    uint64_t unk00C8;
    uint64_t unk00D0;
    uint64_t unk00D8;
    uint64_t unk00E0;
    uint64_t unk00E8;
    uint64_t unk00F0;
    uint64_t unk00F8;
    uint64_t unk0100;
    uint64_t unk0108;
    uint64_t unk0110;
    uint64_t unk0118;
    uint64_t unk0120;
    uint64_t unk0128;
    uint64_t unk0130;
    uint64_t unk0138;
    uint64_t unk0140;
    uint64_t unk0148;
    uint64_t unk0150;
    uint64_t unk0158;
    uint64_t unk0160;
    uint64_t unk0168;
    uint64_t unk0170;
    uint64_t unk0178;
    uint64_t unk0180;
    uint64_t unk0188;
    uint64_t unk0190;
    uint64_t unk0198;
    uint64_t unk01A0;
    uint64_t unk01A8;
    uint64_t unk01B0;
    uint64_t unk01B8;
    uint64_t unk01C0;
    uint64_t unk01C8;
    uint64_t unk01D0;
    uint64_t unk01D8;
    uint64_t unk01E0;
    uint64_t unk01E8;
    uint64_t unk01F0;
    uint64_t unk01F8;
    uint64_t unk0200;
    uint64_t unk0208;
    uint64_t unk0210;
    uint64_t unk0218;
    uint64_t unk0220;
    uint64_t unk0228;
    uint64_t unk0230;
    uint64_t unk0238;
    uint64_t unk0240;
    uint64_t unk0248;
    uint64_t unk0250;
    uint64_t unk0258;
    uint64_t unk0260;
    uint64_t unk0268;
    uint64_t unk0270;
    uint64_t unk0278;
    uint64_t unk0280;
    uint64_t unk0288;
    uint64_t unk0290;
    uint64_t unk0298;
    uint64_t unk02A0;
    uint64_t unk02A8;
    uint64_t unk02B0;
    uint64_t unk02B8;
    uint64_t unk02C0;
    uint64_t unk02C8;
    uint64_t unk02D0;
    uint64_t unk02D8;
    uint64_t unk02E0;
    uint64_t unk02E8;
    uint64_t unk02F0;
    uint64_t unk02F8;
    uint64_t unk0300;
    uint64_t unk0308;
    uint64_t unk0310;
    uint64_t unk0318;
    uint64_t unk0320;
    uint64_t unk0328;
    uint64_t unk0330;
    uint64_t unk0338;
    uint64_t unk0340;
    uint64_t unk0348;
    uint64_t unk0350;
    uint64_t unk0358;
    uint64_t unk0360;
    uint64_t unk0368;
    uint64_t unk0370;
    uint64_t unk0378;
    uint64_t unk0380;
    uint64_t unk0388;
    uint64_t unk0390;
    uint64_t unk0398;
    uint64_t unk03A0;
    uint64_t unk03A8;
    uint64_t unk03B0;
    uint64_t unk03B8;
    uint64_t unk03C0;
    uint64_t unk03C8;
    uint64_t unk03D0;
    uint64_t unk03D8;
    uint64_t unk03E0;
    uint64_t unk03E8;
    uint64_t unk03F0;
    uint64_t unk03F8;
    uint64_t unk0400;
    uint64_t unk0408;
    uint64_t unk0410;
    uint64_t unk0418;
    uint64_t unk0420;
    uint64_t unk0428;
    uint64_t unk0430;
    uint64_t unk0438;
    uint64_t unk0440;
    uint64_t unk0448;
    uint64_t unk0450;
    uint64_t unk0458;
    uint64_t unk0460;
    uint64_t unk0468;
    uint64_t unk0470;
    uint64_t unk0478;
    uint64_t unk0480;
    uint64_t unk0488;
    uint64_t unk0490;
    uint64_t unk0498;
    uint64_t unk04A0;
    uint64_t unk04A8;
    uint64_t unk04B0;
    uint64_t unk04B8;
    uint64_t unk04C0;
    uint64_t unk04C8;
    uint64_t unk04D0;
    uint64_t unk04D8;
    uint64_t unk04E0;
    uint64_t unk04E8;
    uint64_t unk04F0;
    uint64_t unk04F8;
    uint64_t unk0500;
    uint64_t unk0508;
    uint64_t unk0510;
    uint64_t unk0518;
    uint64_t unk0520;
    uint64_t unk0528;
    uint64_t unk0530;
    uint64_t unk0538;
    uint64_t unk0540;
    uint64_t unk0548;
    uint64_t unk0550;
    uint64_t unk0558;
    uint64_t unk0560;
    uint64_t unk0568;
    uint64_t unk0570;
    uint64_t unk0578;
    uint64_t unk0580;
    uint64_t unk0588;
    uint64_t unk0590;
    uint64_t unk0598;
    uint64_t unk05A0;
    uint64_t unk05A8;
    uint64_t unk05B0;
    uint64_t unk05B8;
    uint64_t unk05C0;
    uint64_t unk05C8;
    uint64_t unk05D0;
    uint64_t unk05D8;
    uint64_t unk05E0;
    uint64_t unk05E8;
    uint64_t unk05F0;
    uint64_t unk05F8;
    uint64_t unk0600;
    uint64_t unk0608;
    uint64_t unk0610;
    uint64_t unk0618;
    uint64_t unk0620;
    uint64_t unk0628;
    uint64_t unk0630;
    uint64_t unk0638;
    uint64_t unk0640;
    uint64_t unk0648;
    uint64_t unk0650;
    uint64_t unk0658;
    uint64_t unk0660;
    uint64_t unk0668;
    uint64_t unk0670;
    uint64_t unk0678;
    uint64_t unk0680;
    uint64_t unk0688;
    uint64_t unk0690;
    uint64_t unk0698;
    uint64_t unk06A0;
    uint64_t unk06A8;
    uint64_t unk06B0;
    uint64_t unk06B8;
    uint64_t unk06C0;
    uint64_t unk06C8;
    uint64_t unk06D0;
    uint64_t unk06D8;
    uint64_t unk06E0;
    uint64_t unk06E8;
    uint64_t unk06F0;
    uint64_t unk06F8;
    uint64_t unk0700;
    uint64_t unk0708;
    uint64_t unk0710;
    uint64_t unk0718;
    uint64_t unk0720;
    uint64_t unk0728;
    uint64_t unk0730;
    uint64_t unk0738;
    uint64_t unk0740;
    uint64_t unk0748;
    uint64_t unk0750;
    uint64_t unk0758;
    uint64_t unk0760;
    uint64_t unk0768;
    uint64_t unk0770;
    uint64_t unk0778;
    uint64_t unk0780;
    uint64_t unk0788;
    uint64_t unk0790;
    uint64_t unk0798;
    uint64_t unk07A0;
    uint64_t unk07A8;
    uint64_t unk07B0;
    uint64_t unk07B8;
    uint64_t unk07C0;
    uint64_t unk07C8;
    uint64_t unk07D0;
    uint64_t unk07D8;
    uint64_t unk07E0;
    uint64_t unk07E8;
    uint64_t unk07F0;
    uint64_t unk07F8;
    uint64_t unk0800;
    uint64_t unk0808;
    uint64_t unk0810;
    uint64_t unk0818;
    uint64_t unk0820;
    uint64_t unk0828;
    uint64_t unk0830;
    uint64_t unk0838;
    uint64_t unk0840;
    uint64_t unk0848;
    uint64_t unk0850;
    uint64_t unk0858;
    uint64_t unk0860;
    uint64_t unk0868;
    uint64_t unk0870;
    uint64_t unk0878;
    uint64_t unk0880;
    uint64_t unk0888;
    uint64_t unk0890;
    uint64_t unk0898;
    uint64_t unk08A0;
    uint64_t unk08A8;
    uint64_t unk08B0;
    uint64_t unk08B8;
    uint64_t unk08C0;
    uint64_t unk08C8;
    uint64_t unk08D0;
    uint64_t unk08D8;
    uint64_t unk08E0;
    uint64_t unk08E8;
    uint64_t unk08F0;
    uint64_t unk08F8;
    uint64_t unk0900;
    uint64_t unk0908;
    uint64_t unk0910;
    uint64_t unk0918;
    uint64_t unk0920;
    uint64_t unk0928;
    uint64_t unk0930;
    uint64_t unk0938;
    uint64_t unk0940;
    uint64_t unk0948;
    uint64_t unk0950;
    uint64_t unk0958;
    uint64_t unk0960;
    uint64_t unk0968;
    uint64_t unk0970;
    uint64_t unk0978;
    uint64_t unk0980;
    uint64_t unk0988;
    uint64_t unk0990;
    uint64_t unk0998;
    uint64_t unk09A0;
    uint64_t unk09A8;
    uint64_t unk09B0;
    uint64_t unk09B8;
    uint64_t unk09C0;
    uint64_t unk09C8;
    uint64_t unk09D0;
    uint64_t unk09D8;
    uint64_t unk09E0;
    uint64_t unk09E8;
    uint64_t unk09F0;
    uint64_t unk09F8;
    uint64_t unk0A00;
    uint64_t unk0A08;
    uint64_t unk0A10;
    uint64_t unk0A18;
    uint64_t unk0A20;
    uint64_t unk0A28;
    uint64_t unk0A30;
    uint64_t unk0A38;
    uint64_t unk0A40;
    uint64_t unk0A48;
    uint64_t unk0A50;
    uint64_t unk0A58;
    uint64_t unk0A60;
    uint64_t unk0A68;
    uint64_t unk0A70;
    uint64_t unk0A78;
    uint64_t unk0A80;
    uint64_t unk0A88;
    uint64_t unk0A90;
    uint64_t unk0A98;
    uint64_t unk0AA0;
    uint64_t unk0AA8;
    uint64_t unk0AB0;
    uint64_t unk0AB8;
    uint64_t unk0AC0;
    uint64_t unk0AC8;
    uint64_t unk0AD0;
    uint64_t unk0AD8;
    uint64_t unk0AE0;
    uint64_t unk0AE8;
    uint64_t unk0AF0;
    uint64_t unk0AF8;
    uint64_t unk0B00;
    uint64_t unk0B08;
    uint64_t unk0B10;
    uint64_t unk0B18;
    uint64_t unk0B20;
    uint64_t unk0B28;
    uint64_t unk0B30;
    uint64_t unk0B38;
    uint64_t unk0B40;
    uint64_t unk0B48;
    uint64_t unk0B50;
    uint64_t unk0B58;
    uint64_t unk0B60;
    uint64_t unk0B68;
    uint64_t unk0B70;
    uint64_t unk0B78;
    uint64_t unk0B80;
    uint64_t unk0B88;
    uint64_t unk0B90;
    uint64_t unk0B98;
    uint64_t unk0BA0;
    uint64_t unk0BA8;
    uint64_t unk0BB0;
    uint64_t unk0BB8;
    uint64_t unk0BC0;
    uint64_t unk0BC8;
    uint64_t unk0BD0;
    uint64_t unk0BD8;
    uint64_t unk0BE0;
    uint64_t unk0BE8;
    uint64_t unk0BF0;
    uint64_t unk0BF8;
    uint64_t unk0C00;
    uint64_t unk0C08;
    uint64_t unk0C10;
    uint64_t unk0C18;
    uint64_t unk0C20;
    uint64_t unk0C28;
    uint64_t unk0C30;
    uint64_t unk0C38;
    uint64_t unk0C40;
    uint64_t unk0C48;
    uint64_t unk0C50;
    uint64_t unk0C58;
    uint64_t unk0C60;
    uint64_t unk0C68;
    uint64_t unk0C70;
    uint64_t unk0C78;
    uint64_t unk0C80;
    uint64_t unk0C88;
    uint64_t unk0C90;
    uint64_t unk0C98;
    uint64_t unk0CA0;
    uint64_t unk0CA8;
    uint64_t unk0CB0;
    uint64_t unk0CB8;
    uint64_t unk0CC0;
    uint64_t unk0CC8;
    uint64_t unk0CD0;
    uint64_t unk0CD8;
    uint64_t unk0CE0;
    uint64_t unk0CE8;
    uint64_t unk0CF0;
    uint64_t unk0CF8;
    uint64_t unk0D00;
    uint64_t unk0D08;
    uint64_t unk0D10;
    uint64_t unk0D18;
    uint64_t unk0D20;
    uint64_t unk0D28;
    uint64_t unk0D30;
    uint64_t unk0D38;
    uint64_t unk0D40;
    uint64_t unk0D48;
    uint64_t unk0D50;
    uint64_t unk0D58;
    uint64_t unk0D60;
    uint64_t unk0D68;
    uint64_t unk0D70;
    uint64_t unk0D78;
    uint64_t unk0D80;
    uint64_t unk0D88;
    uint64_t unk0D90;
    uint64_t unk0D98;
    uint64_t unk0DA0;
    uint64_t unk0DA8;
    uint64_t unk0DB0;
    uint64_t unk0DB8;
    uint64_t unk0DC0;
    uint64_t unk0DC8;
    uint64_t unk0DD0;
    uint64_t unk0DD8;
    uint64_t unk0DE0;
    uint64_t unk0DE8;
    uint64_t unk0DF0;
    uint64_t unk0DF8;
    uint64_t unk0E00;
    uint64_t unk0E08;
    uint64_t unk0E10;
    uint64_t unk0E18;
    uint64_t unk0E20;
    uint64_t unk0E28;
    uint64_t unk0E30;
    uint64_t unk0E38;
    uint64_t unk0E40;
    uint64_t unk0E48;
    uint64_t unk0E50;
    uint64_t unk0E58;
    uint64_t unk0E60;
    uint64_t unk0E68;
    uint64_t unk0E70;
    uint64_t unk0E78;
    uint64_t unk0E80;
    uint64_t unk0E88;
    uint64_t unk0E90;
    uint64_t unk0E98;
    uint64_t unk0EA0;
    uint64_t unk0EA8;
    uint64_t unk0EB0;
    uint64_t unk0EB8;
    uint64_t unk0EC0;
    uint64_t unk0EC8;
    uint64_t unk0ED0;
    uint64_t unk0ED8;
    uint64_t unk0EE0;
    uint64_t unk0EE8;
    uint64_t unk0EF0;
    uint64_t unk0EF8;
    uint64_t unk0F00;
    uint64_t unk0F08;
    uint64_t unk0F10;
    uint64_t unk0F18;
    uint64_t unk0F20;
    uint64_t unk0F28;
    uint64_t unk0F30;
    uint64_t unk0F38;
    uint64_t unk0F40;
    uint64_t unk0F48;
    uint64_t unk0F50;
    uint64_t unk0F58;
    uint64_t unk0F60;
    uint64_t unk0F68;
    uint64_t unk0F70;
    uint64_t unk0F78;
    uint64_t unk0F80;
    uint64_t unk0F88;
    uint64_t unk0F90;
    uint64_t unk0F98;
    uint64_t unk0FA0;
    uint64_t unk0FA8;
    uint64_t unk0FB0;
    uint64_t unk0FB8;
    uint64_t unk0FC0;
    uint64_t unk0FC8;
    uint64_t unk0FD0;
    uint64_t unk0FD8;
    uint64_t unk0FE0;
    uint64_t unk0FE8;
    uint64_t unk0FF0;
    uint64_t unk0FF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    uint64_t unk1B70;
    uint64_t unk1B78;
    uint64_t unk1B80;
    uint64_t unk1B88;
    uint64_t unk1B90;
    uint64_t unk1B98;
    uint64_t unk1BA0;
    uint64_t unk1BA8;
    uint64_t unk1BB0;
    uint64_t unk1BB8;
    uint64_t unk1BC0;
    uint64_t unk1BC8;
    uint64_t unk1BD0;
    uint64_t unk1BD8;
    uint64_t unk1BE0;
    uint64_t unk1BE8;
    uint64_t unk1BF0;
    uint64_t unk1BF8;
    uint64_t unk1C00;
    uint64_t unk1C08;
    uint64_t unk1C10;
    uint64_t unk1C18;
    uint64_t unk1C20;
    uint64_t unk1C28;
    uint64_t unk1C30;
    uint64_t unk1C38;
    uint64_t unk1C40;
    uint64_t unk1C48;
    uint64_t unk1C50;
    uint64_t unk1C58;
    uint64_t unk1C60;
    uint64_t unk1C68;
    uint64_t unk1C70;
    uint64_t unk1C78;
    uint64_t unk1C80;
    uint64_t unk1C88;
    uint64_t unk1C90;
    uint64_t unk1C98;
    uint64_t unk1CA0;
    uint64_t unk1CA8;
    uint64_t unk1CB0;
    uint64_t unk1CB8;
    uint64_t unk1CC0;
    uint64_t unk1CC8;
    uint64_t unk1CD0;
    uint64_t unk1CD8;
    uint64_t unk1CE0;
    uint64_t unk1CE8;
    uint64_t unk1CF0;
    uint64_t unk1CF8;
    uint64_t unk1D00;
    uint64_t unk1D08;
    uint64_t unk1D10;
    uint64_t unk1D18;
    uint64_t unk1D20;
    uint64_t unk1D28;
    uint64_t unk1D30;
    uint64_t unk1D38;
    uint64_t unk1D40;
    uint64_t unk1D48;
    uint64_t unk1D50;
    uint64_t unk1D58;
    uint64_t unk1D60;
    uint64_t unk1D68;
    uint64_t unk1D70;
    uint64_t unk1D78;
    uint64_t unk1D80;
    uint64_t unk1D88;
    uint64_t unk1D90;
    uint64_t unk1D98;
    uint64_t unk1DA0;
    uint64_t unk1DA8;
    uint64_t unk1DB0;
    uint64_t unk1DB8;
    uint64_t unk1DC0;
    uint64_t unk1DC8;
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    uint64_t unk1DE0;
    uint64_t unk1DE8;
    uint64_t unk1DF0;
    uint64_t unk1DF8;
    uint64_t unk1E00;
    uint64_t unk1E08;
    uint64_t unk1E10;
    uint64_t unk1E18;
    uint64_t unk1E20;
    uint64_t unk1E28;
    uint64_t unk1E30;
    uint64_t unk1E38;
    uint64_t unk1E40;
    uint64_t unk1E48;
    uint64_t unk1E50;
    uint64_t unk1E58;
    uint64_t unk1E60;
    uint64_t unk1E68;
    uint64_t unk1E70;
    uint64_t unk1E78;
    uint64_t unk1E80;
    uint64_t unk1E88;
    uint64_t unk1E90;
    uint64_t unk1E98;
    uint64_t unk1EA0;
    uint64_t unk1EA8;
    uint64_t unk1EB0;
    uint64_t unk1EB8;
    uint64_t unk1EC0;
    uint64_t unk1EC8;
    uint64_t unk1ED0;
    uint64_t unk1ED8;
    uint64_t unk1EE0;
    uint64_t unk1EE8;
    uint64_t unk1EF0;
    uint64_t unk1EF8;
    uint64_t unk1F00;
    uint64_t unk1F08;
    uint64_t unk1F10;
    uint64_t unk1F18;
    uint64_t unk1F20;
    uint64_t unk1F28;
    uint64_t unk1F30;
    uint64_t unk1F38;
    uint64_t unk1F40;
    uint64_t unk1F48;
    uint64_t unk1F50;
    uint64_t unk1F58;
    uint64_t unk1F60;
    uint64_t unk1F68;
    uint64_t unk1F70;
    uint64_t unk1F78;
    uint64_t unk1F80;
    uint64_t unk1F88;
    uint64_t unk1F90;
    uint64_t unk1F98;
    uint64_t unk1FA0;
    uint64_t unk1FA8;
    uint64_t unk1FB0;
    uint64_t unk1FB8;
    uint64_t unk1FC0;
    uint64_t unk1FC8;
    uint64_t unk1FD0;
    uint64_t unk1FD8;
    uint64_t unk1FE0;
    uint64_t unk1FE8;
    uint64_t unk1FF0;
    uint64_t unk1FF8;
    uint64_t unk2000;
    uint64_t unk2008;
    uint64_t unk2010;
    uint64_t unk2018;
    uint64_t unk2020;
    uint64_t unk2028;
    uint64_t unk2030;
    uint64_t unk2038;
    uint64_t unk2040;
    uint64_t unk2048;
    uint64_t unk2050;
    uint64_t unk2058;
    uint64_t unk2060;
    uint64_t unk2068;
    uint64_t unk2070;
    uint64_t unk2078;
    uint64_t unk2080;
    uint64_t unk2088;
    uint64_t unk2090;
    uint64_t unk2098;
    uint64_t unk20A0;
    uint64_t unk20A8;
    uint64_t unk20B0;
    uint64_t unk20B8;
    uint64_t unk20C0;
    uint64_t unk20C8;
    uint64_t unk20D0;
    uint64_t unk20D8;
    uint64_t unk20E0;
    uint64_t unk20E8;
    uint64_t unk20F0;
    uint64_t unk20F8;
    uint64_t unk2100;
    uint64_t unk2108;
    uint64_t unk2110;
    uint64_t unk2118;
    uint64_t unk2120;
    uint64_t unk2128;
    uint64_t unk2130;
    uint64_t unk2138;
    uint64_t unk2140;
    uint64_t unk2148;
    uint64_t unk2150;
    uint64_t unk2158;
    uint64_t unk2160;
    uint64_t unk2168;
    uint64_t unk2170;
    uint64_t unk2178;
    uint64_t unk2180;
    uint64_t unk2188;
    uint64_t unk2190;
    uint64_t unk2198;
    uint64_t unk21A0;
    uint64_t unk21A8;
    uint64_t unk21B0;
    uint64_t unk21B8;
    uint64_t unk21C0;
    uint64_t unk21C8;
    uint64_t unk21D0;
    uint64_t unk21D8;
    uint64_t unk21E0;
    uint64_t unk21E8;
    uint64_t unk21F0;
    uint64_t unk21F8;
    uint64_t unk2200;
    uint64_t unk2208;
    uint64_t unk2210;
    uint64_t unk2218;
    uint64_t unk2220;
    uint64_t unk2228;
    uint64_t unk2230;
    uint64_t unk2238;
    uint64_t unk2240;
    uint64_t unk2248;
    uint64_t unk2250;
    uint64_t unk2258;
    uint64_t unk2260;
    uint64_t unk2268;
    uint64_t unk2270;
    uint64_t unk2278;
    uint64_t unk2280;
    uint64_t unk2288;
    uint64_t unk2290;
    uint64_t unk2298;
    uint64_t unk22A0;
    uint64_t unk22A8;
    uint64_t unk22B0;
    uint64_t unk22B8;
    uint64_t unk22C0;
    uint64_t unk22C8;
    uint64_t unk22D0;
    uint64_t unk22D8;
    uint64_t unk22E0;
    uint64_t unk22E8;
    uint64_t unk22F0;
    uint64_t unk22F8;
    uint64_t unk2300;
    uint64_t unk2308;
    uint64_t unk2310;
    uint64_t unk2318;
    uint64_t unk2320;
    uint64_t unk2328;
    uint64_t unk2330;
    uint64_t unk2338;
    uint64_t unk2340;
    uint64_t unk2348;
    uint64_t unk2350;
    uint64_t unk2358;
    uint64_t unk2360;
    uint64_t unk2368;
    uint64_t unk2370;
    uint64_t unk2378;
    uint64_t unk2380;
    uint64_t unk2388;
    uint64_t unk2390;
    uint64_t unk2398;
    uint64_t unk23A0;
    uint64_t unk23A8;
    uint64_t unk23B0;
    uint64_t unk23B8;
    uint64_t unk23C0;
    uint64_t unk23C8;
    uint64_t unk23D0;
    uint64_t unk23D8;
    uint64_t unk23E0;
    uint64_t unk23E8;
    uint64_t unk23F0;
    uint64_t unk23F8;
    uint64_t unk2400;
    uint64_t unk2408;
    uint64_t unk2410;
    uint64_t unk2418;
    uint64_t unk2420;
    uint64_t unk2428;
    uint64_t unk2430;
    uint64_t unk2438;
    uint64_t unk2440;
    uint64_t unk2448;
    uint64_t unk2450;
    uint64_t unk2458;
    uint64_t unk2460;
    uint64_t unk2468;
    uint64_t unk2470;
    uint64_t unk2478;
    uint64_t unk2480;
    uint64_t unk2488;
    uint64_t unk2490;
    uint64_t unk2498;
    uint64_t unk24A0;
    uint64_t unk24A8;
    uint64_t unk24B0;
    uint64_t unk24B8;
    uint64_t unk24C0;
    uint64_t unk24C8;
    uint64_t unk24D0;
    uint64_t unk24D8;
    uint64_t unk24E0;
    uint64_t unk24E8;
    uint64_t unk24F0;
    uint64_t unk24F8;
    uint64_t unk2500;
    uint64_t unk2508;
    uint64_t unk2510;
    uint64_t unk2518;
    uint64_t unk2520;
    uint64_t unk2528;
    uint64_t unk2530;
    uint64_t unk2538;
    uint64_t unk2540;
    uint64_t unk2548;
    uint64_t unk2550;
    uint64_t unk2558;
    uint64_t unk2560;
    uint64_t unk2568;
    uint64_t unk2570;
    uint64_t unk2578;
    uint64_t unk2580;
    uint64_t unk2588;
    _RTL_CRITICAL_SECTION textureLock;

    void BSGraphics_Renderer_AddTextureToArray(Texture* a_source, Texture* a_destination, uint32_t a_slice);
};

void Renderer::BSGraphics_Renderer_AddTextureToArray(Texture* apSrcTexture, Texture* apDestTexture, uint32_t auiSlice)
{
    ID3D11Texture2D* destination = apDestTexture->texture;
    ID3D11Texture2D* source = apSrcTexture->texture;

    D3D11_TEXTURE2D_DESC tdesc;
    destination->GetDesc(&tdesc);

    uint32_t count = tdesc.MipLevels;
    uint32_t subresource = count * auiSlice;
    if (tdesc.MiscFlags & 4) {
        count *= 6;
    }

    EnterCriticalSection(&textureLock);
    for (uint32_t i = 0; i < count; ++i) {
        BSGraphics_pContext.context->CopySubresourceRegion(destination, subresource, 0, 0, 0, source, i, 0);
        ++subresource;
    }
    LeaveCriticalSection(&textureLock);
}
}   // namespace ns_BSGraphics_Renderer_AddTextureToArray

// @f4 0x141d100d0  bsgraphics/win32/BSGraphicsRenderer.cpp:5603
// Does nothing (an empty override or callback).
void BSGraphics_Renderer_RemoveTextureArraySlice()
{
}

// @f4 0x141d100e0  bsgraphics/win32/BSGraphicsRenderer.cpp:7643
namespace ns_BSGraphics_Renderer_RunComputeShader {
struct Arg1;
class ID3D11DeviceContext;
struct LocalType;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

class ID3D11DeviceContext
{

public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
	virtual void GetDevice();
	virtual void GetPrivateData();
	virtual void SetPrivateData();
	virtual void SetPrivateDataInterface();
	virtual void VSSetConstantBuffers();
	virtual void PSSetShaderResources();
	virtual void PSSetShader();
	virtual void PSSetSamplers();
	virtual void VSSetShader();
	virtual void DrawIndexed();
	virtual void Draw();
	virtual void Map();
	virtual void Unmap();
	virtual void PSSetConstantBuffers();
	virtual void IASetInputLayout();
	virtual void IASetVertexBuffers();
	virtual void IASetIndexBuffer();
	virtual void DrawIndexedInstanced();
	virtual void DrawInstanced();
	virtual void GSSetConstantBuffers();
	virtual void GSSetShader();
	virtual void IASetPrimitiveTopology();
	virtual void VSSetShaderResources();
	virtual void VSSetSamplers();
	virtual void Begin();
	virtual void End();
	virtual void GetData();
	virtual void SetPredication();
	virtual void GSSetShaderResources();
	virtual void GSSetSamplers();
	virtual void OMSetRenderTargets();
	virtual void OMSetRenderTargetsAndUnorderedAccessViews();
	virtual void OMSetBlendState();
	virtual void OMSetDepthStencilState();
	virtual void SOSetTargets();
	virtual void DrawAuto();
	virtual void DrawIndexedInstancedIndirect();
	virtual void DrawInstancedIndirect();
	virtual void Dispatch(unsigned int, unsigned int, unsigned int);
	virtual void DispatchIndirect();
	virtual void RSSetState();
	virtual void RSSetViewports();
	virtual void RSSetScissorRects();
	virtual void CopySubresourceRegion();
	virtual void CopyResource();
	virtual void UpdateSubresource();
	virtual void CopyStructureCount();
	virtual void ClearRenderTargetView();
	virtual void ClearUnorderedAccessViewUint();
	virtual void ClearUnorderedAccessViewFloat();
	virtual void ClearDepthStencilView();
	virtual void GenerateMips();
	virtual void SetResourceMinLOD();
	virtual void GetResourceMinLOD();
	virtual void ResolveSubresource();
	virtual void ExecuteCommandList();
	virtual void HSSetShaderResources();
	virtual void HSSetShader();
	virtual void HSSetSamplers();
	virtual void HSSetConstantBuffers();
	virtual void DSSetShaderResources();
	virtual void DSSetShader();
	virtual void DSSetSamplers();
	virtual void DSSetConstantBuffers();
	virtual void CSSetShaderResources();
	virtual void CSSetUnorderedAccessViews();
	virtual void CSSetShader(unsigned __int64, unsigned int, unsigned int);
	virtual void V70();
	virtual void V71(unsigned int, unsigned int, void*);
};

struct Member1b40_Type
{
	char data[0x8];
};

struct LocalType
{
	char pad00[0x1b40];
	Member1b40_Type k1b40;
};

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern __declspec(thread) LocalType* BSGraphics_pCurContext;
void BSGraphics_SetDirtyStates(unsigned int, unsigned char);

void BSGraphics_Renderer_RunComputeShader(void*, Arg1* apShader, unsigned int auiThreadGroupsX, unsigned int auiThreadGroupsY, unsigned int auiThreadGroupsZ)
{
	BSGraphics_SetDirtyStates(0, 1);
	BSGraphics_pContext->CSSetShader(apShader->u8, 0, 0);
	BSGraphics_pContext->V71(0, 1, &BSGraphics_pCurContext->k1b40);
	BSGraphics_pContext->Dispatch((unsigned int)auiThreadGroupsX, (unsigned int)auiThreadGroupsY, (unsigned int)auiThreadGroupsZ);
}
}   // namespace ns_BSGraphics_Renderer_RunComputeShader

// @f4 0x141d101a0  bsgraphics/win32/BSGraphicsRenderer.cpp:5880
namespace ns_BSGraphics_Renderer_CopyTexturesOffline {
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0, DXGI_FORMAT_R8G8B8A8_UNORM = 28 };
enum D3D11_SRV_DIMENSION {
  D3D11_SRV_DIMENSION_UNKNOWN = 0,
  D3D11_SRV_DIMENSION_TEXTURE2D = 4
};
struct D3D11_TEXTURE2D_DESC {
  unsigned Width, Height, MipLevels, ArraySize;
  DXGI_FORMAT Format;
  struct {
    unsigned Count, Quality;
  } SampleDesc;
  unsigned Usage, BindFlags, CPUAccessFlags, MiscFlags;
};
struct D3D11_TEX2D_SRV {
  unsigned MostDetailedMip, MipLevels;
};
struct D3D11_SHADER_RESOURCE_VIEW_DESC {
  DXGI_FORMAT Format;
  D3D11_SRV_DIMENSION ViewDimension;
  union {
    D3D11_TEX2D_SRV Texture2D;
    struct {
      unsigned MostDetailedMip, MipLevels, FirstArraySlice, ArraySize;
    } Texture2DArray;
  };
};
struct _GUID;
struct IUnknown {
  virtual long QueryInterface(const _GUID &, void **) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct ID3D11Device;
struct ID3D11Buffer;
struct ID3D11Texture1D;
struct ID3D11Texture2D;
struct ID3D11Texture3D;
struct D3D11_BUFFER_DESC;
struct D3D11_TEXTURE1D_DESC;
struct D3D11_TEXTURE3D_DESC;
struct D3D11_SUBRESOURCE_DATA;
enum D3D11_RESOURCE_DIMENSION : unsigned;
struct ID3D11DeviceChild : IUnknown {
  virtual void GetDevice(ID3D11Device **) = 0;
  virtual long GetPrivateData(const _GUID &, unsigned *, void *) = 0;
  virtual long SetPrivateData(const _GUID &, unsigned, const void *) = 0;
  virtual long SetPrivateDataInterface(const _GUID &, const IUnknown *) = 0;
};
struct ID3D11Resource : ID3D11DeviceChild {
  virtual void GetType(D3D11_RESOURCE_DIMENSION *) = 0;
  virtual void SetEvictionPriority(unsigned) = 0;
  virtual unsigned GetEvictionPriority() = 0;
};
struct ID3D11Texture2D : ID3D11Resource {
  virtual void GetDesc(D3D11_TEXTURE2D_DESC *) = 0;
};
struct ID3D11ShaderResourceView : ID3D11DeviceChild {
  virtual void GetResource(ID3D11Resource **) = 0;
};
struct ID3D11Device : IUnknown {
  virtual long CreateBuffer(const D3D11_BUFFER_DESC *,
                            const D3D11_SUBRESOURCE_DATA *,
                            ID3D11Buffer **) = 0;
  virtual long CreateTexture1D(const D3D11_TEXTURE1D_DESC *,
                               const D3D11_SUBRESOURCE_DATA *,
                               ID3D11Texture1D **) = 0;
  virtual long CreateTexture2D(const D3D11_TEXTURE2D_DESC *,
                               const D3D11_SUBRESOURCE_DATA *,
                               ID3D11Texture2D **) = 0;
  virtual long CreateTexture3D(const D3D11_TEXTURE3D_DESC *,
                               const D3D11_SUBRESOURCE_DATA *,
                               ID3D11Texture3D **) = 0;
  virtual long CreateShaderResourceView(ID3D11Resource *,
                                        const D3D11_SHADER_RESOURCE_VIEW_DESC *,
                                        ID3D11ShaderResourceView **) = 0;
};
struct ID3D11DeviceContext;

namespace DirectX {
struct Image;
struct TexMetadata {
  size_t width, height, depth, arraySize, mipLevels;
  unsigned miscFlags;
  DXGI_FORMAT format;
  unsigned dimension;
};
struct Rect {
  size_t x, y, w, h;
  Rect(size_t left, size_t top, size_t width, size_t height)
      : x(left), y(top), w(width), h(height) {}
};
class ScratchImage {
public:
  size_t imageCount, allocationSize;
  TexMetadata metadata;
  Image *images;
  unsigned char *pixels;
  ScratchImage() : imageCount(0), allocationSize(0), images(0), pixels(0) {}
  const Image *GetImage(size_t, size_t, size_t) const;
  void Release();
  ~ScratchImage() { Release(); }
};
} // namespace DirectX

namespace DirectX {
long CaptureTexture(ID3D11Device *, ID3D11DeviceContext *, ID3D11Resource *,
                    ScratchImage &);
long CopyRectangle(const Image &, const Rect &, const Image &, unsigned long,
                   size_t, size_t);
long CreateTexture(ID3D11Device *, const Image *, size_t, const TexMetadata &,
                   ID3D11Resource **);
} // namespace DirectX
namespace BSGraphics {
class Texture {
public:
  ID3D11ShaderResourceView *view;
};
struct RendererData {
  char deviceState[0x48];
  ID3D11Device *device;
  ID3D11DeviceContext *context;
};
class Renderer {
public:
  bool bSkipNextPresent;
  void (*ResetRenderTargets)();
  RendererData Data;
  void GetTextureDimensions(Texture *texture, unsigned &width,
                            unsigned &height) {
    if (texture->view) {
      ID3D11Resource *resource;
      texture->view->GetResource(&resource);
      D3D11_TEXTURE2D_DESC desc;
      static_cast<ID3D11Texture2D *>(resource)->GetDesc(&desc);
      width = desc.Width;
      height = desc.Height;
      resource->Release();
    }
  }
  void CopyTexturesOffline(Texture *, unsigned, Texture **, const int *,
                           const int *);
};
} // namespace BSGraphics
extern ID3D11Device *BSGraphics_pDevice;

// src: PC_PDB_2019 0x141d101a0
void BSGraphics::Renderer::CopyTexturesOffline(Texture *apDst,
                                               unsigned auiTextureCount,
                                               Texture **apSrc,
                                               const int *aiDstX,
                                               const int *aiDstY) {
  ID3D11Resource *pdst;
  apDst->view->GetResource(&pdst);
  DirectX::ScratchImage dst;
  DirectX::CaptureTexture(Data.device, Data.context, pdst, dst);
  const DirectX::Image *destination = dst.GetImage(0, 0, 0);
  unsigned src_w, src_h;
  for (unsigned i = 0; i < auiTextureCount; ++i) {
    ID3D11Resource *psrc;
    apSrc[i]->view->GetResource(&psrc);
    DirectX::ScratchImage src;
    DirectX::CaptureTexture(Data.device, Data.context, psrc, src);
    const DirectX::Image *image = src.GetImage(0, 0, 0);
    GetTextureDimensions(apSrc[i], src_w, src_h);
    DirectX::Rect rect(0, 0, src_w, src_h);
    DirectX::CopyRectangle(*image, rect, *destination, 0x100000, aiDstX[i],
                           aiDstY[i]);
    psrc->Release();
  }
  ID3D11Resource *pnewTex = 0;
  DirectX::CreateTexture(Data.device, destination, 1, dst.metadata, &pnewTex);
  D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc;
  memset(static_cast<void *>(&SRVDesc), 0, sizeof(SRVDesc));
  SRVDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
  SRVDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
  SRVDesc.Texture2D.MipLevels = 1;
  BSGraphics_pDevice->CreateShaderResourceView(pnewTex, &SRVDesc, &apDst->view);
  pnewTex->Release();
  pdst->Release();
}
}   // namespace ns_BSGraphics_Renderer_CopyTexturesOffline

// @f4 0x141d10400  bsgraphics/win32/BSGraphicsRenderer.cpp:7587
namespace ns_BSGraphics_Renderer_SetShaders {
namespace BSGraphics {
class DomainShader;
class HullShader;
class PixelShader;
class Renderer;
class VertexShader;
}
namespace BSGraphics {
class Renderer {
public:
    void SetShaders(BSGraphics::VertexShader * apVShader, BSGraphics::HullShader * apHShader, BSGraphics::DomainShader * apDShader, BSGraphics::PixelShader * apPShader);
};
}

extern int64_t BSGraphics_pDefaultContext;
extern __declspec(thread) int64_t * BSGraphics_pContext;
extern __declspec(thread) int64_t BSGraphics_pCurContext;

// src: PC_PDB_2019 0x141d10400
void BSGraphics::Renderer::SetShaders(BSGraphics::VertexShader * apVShader, BSGraphics::HullShader * apHShader, BSGraphics::DomainShader * apDShader, BSGraphics::PixelShader * apPShader)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apVShader;
    uint8_t * a2 = (uint8_t *)apHShader;
    uint8_t * a3 = (uint8_t *)apDShader;
    uint8_t * a4 = (uint8_t *)apPShader;
    uint64_t v2;
    uint32_t *v3;
    uint64_t v5;
    int64_t v4;

        v4 = (BSGraphics_pCurContext != 0) ? BSGraphics_pCurContext + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70;
    v3 = (uint32_t *)(v4);
    v5 = 0;
    if (a1 != *(uint8_t **)(v4 + 0x688)) {
        v2 = v5;
        (*(void (**)(int64_t *, uint64_t, uint64_t, uint64_t))(*BSGraphics_pContext + 0x58))(BSGraphics_pContext,(a1 != (uint8_t *)0x0 ? *(uint64_t *)(a1 + 8) : v2),0,0);
        *v3 = *v3 | 0x20;
        *(uint8_t **)(v4 + 0x688) = a1;
    }
    if (a2 != *(uint8_t **)(v4 + 0x698)) {
        v2 = v5;
        (*(void (**)(int64_t *, uint64_t, uint64_t, uint64_t))(*BSGraphics_pContext + 0x1e0))(BSGraphics_pContext,(a2 != (uint8_t *)0x0 ? *(uint64_t *)(a2 + 8) : v2),0,0);
        *(uint8_t **)(v4 + 0x698) = a2;
    }
    if (a3 != *(uint8_t **)(v4 + 0x690)) {
        v2 = v5;
        (*(void (**)(int64_t *, uint64_t, uint64_t, uint64_t))(*BSGraphics_pContext + 0x200))(BSGraphics_pContext,(a3 != (uint8_t *)0x0 ? *(uint64_t *)(a3 + 8) : v2),0,0);
        *(uint8_t **)(v4 + 0x690) = a3;
    }
    if (a4 != *(uint8_t **)(v4 + 0x6a0)) {
        if (a4 != (uint8_t *)0x0) {
            v5 = *(uint64_t *)(a4 + 8);
        }
        (*(void (**)(int64_t *, uint64_t, uint64_t, uint64_t))(*BSGraphics_pContext + 0x48))(BSGraphics_pContext,v5,0,0);
        *(uint8_t **)(v4 + 0x6a0) = a4;
    }
    if ((a2 == (uint8_t *)0x0) && (a3 == (uint8_t *)0x0)) {
        if (*(int *)(v4 + 0x6a8) == 4) {
            return;
        }
        *(uint32_t *)(v4 + 0x6a8) = 4;
    }
    else {
        if (*(int *)(v4 + 0x6a8) == 0x23) {
            return;
        }
        *(uint32_t *)(v4 + 0x6a8) = 0x23;
    }
    *v3 = *v3 | 0x40;
    return;
}
}   // namespace ns_BSGraphics_Renderer_SetShaders

// @f4 0x141d10580  bsgraphics/win32/BSGraphicsRenderer.cpp:6444
namespace ns_BSGraphics_Renderer_CreateVertexShaderFromStream {
struct LocalBSIStream {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct D3DDevice {
    void** vtbl;
};

extern "C" {
    extern void* VS_CB_SCRATCH[];
    extern D3DDevice* BSGraphics_pDevice;
    uint32_t BSIOStreamTraits_Read(void* traits, void* dst, uint32_t bytes);
    Shader* BSGraphics_AllocateUCodeBuffer(uint32_t bytes);
}

struct Renderer {
    // Reads compiled shader bytecode from a BSIStream and creates the D3D11 shader object.
    // src: PC_PDB_2019 0x141d10580
    Shader* CreateShaderFromStream(LocalBSIStream* stream);
};

Shader* Renderer::CreateShaderFromStream(LocalBSIStream* stream) {
    Shader* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t uicheck;
        BSIOStreamTraits_Read(traits, &uicheck, 4);
        if (uicheck == 0x11223344) {
            uint32_t size;
            BSIOStreamTraits_Read(traits, &size, 4);
            s = BSGraphics_AllocateUCodeBuffer(size + 0x88);
            s->size = size;
            BSIOStreamTraits_Read(traits, s, 4);
            BSIOStreamTraits_Read(traits, &s->f60, 8);
            BSIOStreamTraits_Read(traits, s->f68, 0x20);
            uint8_t constantBuffers[4];
            BSIOStreamTraits_Read(traits, constantBuffers, 4);
            BSIOStreamTraits_Read(traits, s->bytecode, size);
            if (constantBuffers[0]) {
                s->f18 = constantBuffers[0];
            } else {
                s->f18 = 0;
                s->f20 = VS_CB_SCRATCH;
            }
            if (constantBuffers[1]) {
                s->f30 = constantBuffers[1];
            } else {
                s->f30 = 0;
                s->f38 = VS_CB_SCRATCH;
            }
            if (constantBuffers[2]) {
                s->f48 = constantBuffers[2];
            } else {
                s->f48 = 0;
                s->f50 = VS_CB_SCRATCH;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(BSGraphics_pDevice->vtbl[12]))(BSGraphics_pDevice, s->bytecode, size, 0, &s->dxShader);
        }
    }
    return s;
}
}   // namespace ns_BSGraphics_Renderer_CreateVertexShaderFromStream

// @f4 0x141d10700  bsgraphics/win32/BSGraphicsRenderer.cpp:6366
namespace ns_BSGraphics_Renderer_CreateVertexShaderFromBuffer {
// src: PC_PDB_2019 0x141d10700
//
// Creates a vertex shader object from a compiled byte-code buffer. The object and
// its copy of the byte code are one allocation; the constant groups fall back to
// the scratch buffer when the constant-buffer description does not ask for one.

namespace BSGraphics {
    struct ConstantGroup {
        unsigned __int64 uiData;   // +0x00
        void* pBuffer;             // +0x08
        unsigned __int64 uiUnused; // +0x10
    };

    struct VertexShader {
        unsigned int uiID;                    // +0x00
        void* pShader;                        // +0x08
        unsigned int uiByteCodeSize;          // +0x10
        ConstantGroup ConstantBuffers[3];     // +0x18
        unsigned __int64 uiShaderDesc;        // +0x60
        unsigned char ConstantTable[32];      // +0x68
    };

    class Renderer {
    public:
        VertexShader* CreateVertexShaderFromBuffer(void const* apBuffer, unsigned __int64 auiBufferSize,
                                                   unsigned int auiID, unsigned __int64 auiShaderDesc,
                                                   unsigned char* apConstantBuffer, unsigned char* apConstantTable);
    };

    void* AllocateUCodeBuffer(unsigned int auiSize);
}

extern char VS_CB_SCRATCH;
extern void* BSGraphics_pDevice;

typedef long (*CreateVertexShaderProc)(void* apDevice, void const* apBuffer, unsigned __int64 auiBufferSize,
                                       void* apClassLinkage, void** appShader);

BSGraphics::VertexShader* BSGraphics::Renderer::CreateVertexShaderFromBuffer(void const* apBuffer, unsigned __int64 auiBufferSize,
                                                                            unsigned int auiID, unsigned __int64 auiShaderDesc,
                                                                            unsigned char* apConstantBuffer, unsigned char* apConstantTable)
{
    BSGraphics::VertexShader* pShader = nullptr;
    if (apBuffer && auiBufferSize) {
        pShader = (BSGraphics::VertexShader*)BSGraphics::AllocateUCodeBuffer(
            (unsigned int)(auiBufferSize + sizeof(BSGraphics::VertexShader)));
        pShader->uiByteCodeSize = (unsigned int)auiBufferSize;
        memcpy_s(pShader + 1, auiBufferSize, apBuffer, auiBufferSize);

        pShader->uiID = auiID;
        pShader->uiShaderDesc = auiShaderDesc;
        if (apConstantTable) {
            memcpy_s(pShader->ConstantTable, sizeof(pShader->ConstantTable), apConstantTable, sizeof(pShader->ConstantTable));
        } else {
            memset(pShader->ConstantTable, 0, sizeof(pShader->ConstantTable));
        }

        if (apConstantBuffer) {
            for (int i = 0; i < 3; ++i) {
                if (apConstantBuffer[i]) {
                    pShader->ConstantBuffers[i].uiData = apConstantBuffer[i];
                } else {
                    pShader->ConstantBuffers[i].uiData = 0;
                    pShader->ConstantBuffers[i].pBuffer = &VS_CB_SCRATCH;
                }
            }
        } else {
            for (int i = 0; i < 3; ++i) {
                pShader->ConstantBuffers[i].uiData = 0;
                pShader->ConstantBuffers[i].pBuffer = &VS_CB_SCRATCH;
            }
        }

        void** ppVtbl = *(void***)BSGraphics_pDevice;
        ((CreateVertexShaderProc)ppVtbl[12])(BSGraphics_pDevice, apBuffer, auiBufferSize, nullptr, &pShader->pShader);
    }

    return pShader;
}
}   // namespace ns_BSGraphics_Renderer_CreateVertexShaderFromBuffer

// @f4 0x141d10860  bsgraphics/win32/BSGraphicsRenderer.cpp:7542
namespace ns_BSGraphics_Renderer_DestroyShader_VertexShader {
struct ID3D11VertexShader {
    virtual void OnAttach();
    virtual void OnDetach();
    virtual void Notify();
};
struct VertexShader {
    const void* owner;
    ID3D11VertexShader* listener;
};
struct Renderer {
    void BSGraphics_Renderer_DestroyShader_VertexShader(const VertexShader& entry);
};

void Renderer::BSGraphics_Renderer_DestroyShader_VertexShader(const VertexShader& apShader)
{
    if (apShader.listener)
        apShader.listener->Notify();
}
}   // namespace ns_BSGraphics_Renderer_DestroyShader_VertexShader

// @f4 0x141d10880  bsgraphics/win32/BSGraphicsRenderer.cpp:6782
namespace ns_BSGraphics_Renderer_CreateHullShaderFromStream {
struct LocalBSIStream {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct D3DDevice {
    void** vtbl;
};

extern "C" {
    extern void* SCRATCH_BSGraphicsRenderer[];
    extern D3DDevice* BSGraphics_pDevice;
    uint32_t BSIOStreamTraits_Read(void* traits, void* dst, uint32_t bytes);
    Shader* BSGraphics_AllocateUCodeBuffer(uint32_t bytes);
}

struct Renderer {
    // Reads compiled shader bytecode from a BSIStream and creates the D3D11 shader object.
    // src: PC_PDB_2019 0x141d10880
    Shader* CreateShaderFromStream(LocalBSIStream* stream);
};

Shader* Renderer::CreateShaderFromStream(LocalBSIStream* stream) {
    Shader* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t uicheck;
        BSIOStreamTraits_Read(traits, &uicheck, 4);
        if (uicheck == 0x11223344) {
            uint32_t size;
            BSIOStreamTraits_Read(traits, &size, 4);
            s = BSGraphics_AllocateUCodeBuffer(size + 0x88);
            s->size = size;
            BSIOStreamTraits_Read(traits, s, 4);
            BSIOStreamTraits_Read(traits, &s->f60, 8);
            BSIOStreamTraits_Read(traits, s->f68, 0x20);
            uint8_t constantBuffers[4];
            BSIOStreamTraits_Read(traits, constantBuffers, 4);
            BSIOStreamTraits_Read(traits, s->bytecode, size);
            if (constantBuffers[0]) {
                s->f18 = constantBuffers[0];
            } else {
                s->f18 = 0;
                s->f20 = SCRATCH_BSGraphicsRenderer;
            }
            if (constantBuffers[1]) {
                s->f30 = constantBuffers[1];
            } else {
                s->f30 = 0;
                s->f38 = SCRATCH_BSGraphicsRenderer;
            }
            if (constantBuffers[2]) {
                s->f48 = constantBuffers[2];
            } else {
                s->f48 = 0;
                s->f50 = SCRATCH_BSGraphicsRenderer;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(BSGraphics_pDevice->vtbl[16]))(BSGraphics_pDevice, s->bytecode, size, 0, &s->dxShader);
        }
    }
    return s;
}
}   // namespace ns_BSGraphics_Renderer_CreateHullShaderFromStream

// @f4 0x141d10a10  bsgraphics/win32/BSGraphicsRenderer.cpp:7551
namespace ns_BSGraphics_Renderer_DestroyShader_HullShader {

struct HullShader
{
    uint8_t unknown000[8];
    VirtualObject* pShader;
};

void BSGraphics_Renderer_DestroyShader_HullShader(void* context, HullShader* apShader)
{
    VirtualObject* object = apShader->pShader;
    if (object != NULL)
        object->unknown010();
}
}   // namespace ns_BSGraphics_Renderer_DestroyShader_HullShader

// @f4 0x141d10a30  bsgraphics/win32/BSGraphicsRenderer.cpp:7121
namespace ns_BSGraphics_Renderer_CreateDomainShaderFromStream {
struct LocalBSIStream {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct D3DDevice {
    void** vtbl;
};

extern "C" {
    extern void* SCRATCH_BSGraphicsRenderer_2[];
    extern D3DDevice* BSGraphics_pDevice;
    uint32_t BSIOStreamTraits_Read(void* traits, void* dst, uint32_t bytes);
    Shader* BSGraphics_AllocateUCodeBuffer(uint32_t bytes);
}

struct Renderer {
    // Reads compiled shader bytecode from a BSIStream and creates the D3D11 shader object.
    // src: PC_PDB_2019 0x141d10a30
    Shader* CreateShaderFromStream(LocalBSIStream* stream);
};

Shader* Renderer::CreateShaderFromStream(LocalBSIStream* stream) {
    Shader* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t uicheck;
        BSIOStreamTraits_Read(traits, &uicheck, 4);
        if (uicheck == 0x11223344) {
            uint32_t size;
            BSIOStreamTraits_Read(traits, &size, 4);
            s = BSGraphics_AllocateUCodeBuffer(size + 0x88);
            s->size = size;
            BSIOStreamTraits_Read(traits, s, 4);
            BSIOStreamTraits_Read(traits, &s->f60, 8);
            BSIOStreamTraits_Read(traits, s->f68, 0x20);
            uint8_t constantBuffers[4];
            BSIOStreamTraits_Read(traits, constantBuffers, 4);
            BSIOStreamTraits_Read(traits, s->bytecode, size);
            if (constantBuffers[0]) {
                s->f18 = constantBuffers[0];
            } else {
                s->f18 = 0;
                s->f20 = SCRATCH_BSGraphicsRenderer_2;
            }
            if (constantBuffers[1]) {
                s->f30 = constantBuffers[1];
            } else {
                s->f30 = 0;
                s->f38 = SCRATCH_BSGraphicsRenderer_2;
            }
            if (constantBuffers[2]) {
                s->f48 = constantBuffers[2];
            } else {
                s->f48 = 0;
                s->f50 = SCRATCH_BSGraphicsRenderer_2;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(BSGraphics_pDevice->vtbl[17]))(BSGraphics_pDevice, s->bytecode, size, 0, &s->dxShader);
        }
    }
    return s;
}
}   // namespace ns_BSGraphics_Renderer_CreateDomainShaderFromStream

// @f4 0x141d10bc0  bsgraphics/win32/BSGraphicsRenderer.cpp:7560
namespace ns_BSGraphics_Renderer_DestroyShader_DomainShader {
// Forwards to the held object's third virtual when one is attached.
struct ID3D11DomainShader
{
    virtual ~ID3D11DomainShader();
    virtual void AddRef();
    virtual void Release();
};

struct DomainShader
{
    void* unk00;
    ID3D11DomainShader* object;
};

void BSGraphics_Renderer_DestroyShader_DomainShader(void* context, DomainShader* apShader)
{
    if (apShader->object)
        apShader->object->Release();
}
}   // namespace ns_BSGraphics_Renderer_DestroyShader_DomainShader

// @f4 0x141d10be0  bsgraphics/win32/BSGraphicsRenderer.cpp:8037
namespace ns_BSGraphics_Renderer_CreatePixelShaderFromBuffer {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern ID3D11Device* BSGraphics_pDevice;
extern float PS_CB_SCRATCH[];

namespace BSGraphics {
class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};

class PixelShader {
public:
    unsigned int uiID;
    ID3D11PixelShader* pShader;
    ConstantGroup ConstantBuffers[3];
    unsigned char ConstantTable[32]; // Shader constant lookup table.
};

class Renderer {
public:
    PixelShader* CreatePixelShaderFromBuffer(const void* apBuffer, size_t auiBufferSize,
        unsigned int auiID, unsigned char* apConstantBuffers, unsigned char* apConstantTable);
};

// src: PC_PDB_2019 0x141d10be0
PixelShader* Renderer::CreatePixelShaderFromBuffer(const void* apBuffer, size_t auiBufferSize,
    unsigned int auiID, unsigned char* apConstantBuffers, unsigned char* apConstantTable)
{
    PixelShader* shader = 0;
    if (apBuffer && auiBufferSize) {
        shader = static_cast<PixelShader*>(
            MemoryManager::GetSingleton().Allocate(sizeof(PixelShader), 0, false));
        shader->uiID = auiID;
        if (apConstantTable)
            memcpy_s(shader->ConstantTable, sizeof(shader->ConstantTable), apConstantTable, sizeof(shader->ConstantTable));
        else
            memset(shader->ConstantTable, 0, sizeof(shader->ConstantTable));

        if (apConstantBuffers) {
            for (unsigned int i = 0; i < 3; ++i) {
                if (apConstantBuffers[i]) {
                    shader->ConstantBuffers[i].pBuffer = reinterpret_cast<ID3D11Buffer*>(static_cast<uintptr_t>(apConstantBuffers[i]));
                } else {
                    shader->ConstantBuffers[i].pBuffer = 0;
                    shader->ConstantBuffers[i].pData = PS_CB_SCRATCH;
                }
            }
        } else {
            for (unsigned int i = 0; i < 3; ++i) {
                shader->ConstantBuffers[i].pBuffer = 0;
                shader->ConstantBuffers[i].pData = PS_CB_SCRATCH;
            }
        }

        BSGraphics_pDevice->CreatePixelShader(apBuffer, auiBufferSize, 0, &shader->pShader);
    }
    return shader;
}
}
}   // namespace ns_BSGraphics_Renderer_CreatePixelShaderFromBuffer

// @f4 0x141d10d40  bsgraphics/win32/BSGraphicsRenderer.cpp:8113
namespace ns_BSGraphics_Renderer_CreatePixelShaderFromStream {
struct BSIStream {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct PixelShader {
    uint32_t header;
    uint32_t pad04;
    void* dxShader;
    uint64_t f10;
    void* f18;
    uint64_t pad20;
    uint64_t f28;
    void* f30;
    uint64_t pad38;
    uint64_t f40;
    void* f48;
    uint64_t pad50;
    uint8_t f58[0x20];
};

struct D3DDevice {
    void** vtbl;
};

extern "C" {
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern void* PS_CB_SCRATCH[];
    extern D3DDevice* BSGraphics_pDevice;
    uint32_t BSIOStreamTraits_Read(void* traits, void* dst, uint32_t bytes);
    PixelShader* BSGraphics_CreatePixelShader();
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* MemoryManager_GetThreadScrapHeap(void* mgr);
    void* ScrapHeap_Allocate(void* heap, size_t size, size_t align);
    void ScrapHeap_Deallocate(void* heap, void* ptr);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct Renderer {
    // src: PC_PDB_2019 0x141d10d40
    PixelShader* CreatePixelShaderFromStream(BSIStream* stream);
};

PixelShader* Renderer::CreatePixelShaderFromStream(BSIStream* stream) {
    PixelShader* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t uicheck;
        BSIOStreamTraits_Read(traits, &uicheck, 4);
        if (uicheck == 0x11223344) {
            s = BSGraphics_CreatePixelShader();
            uint32_t uibcSize;
            BSIOStreamTraits_Read(traits, &uibcSize, 4);
            BSIOStreamTraits_Read(traits, s, 4);
            BSIOStreamTraits_Read(traits, s->f58, 0x20);
            uint8_t flags[4];
            BSIOStreamTraits_Read(traits, flags, 4);
            void* bc = ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(GetMemMgr()), uibcSize, 8);
            BSIOStreamTraits_Read(traits, bc, uibcSize);
            if (flags[0]) {
                s->f10 = flags[0];
            } else {
                s->f10 = 0;
                s->f18 = PS_CB_SCRATCH;
            }
            if (flags[1]) {
                s->f28 = flags[1];
            } else {
                s->f28 = 0;
                s->f30 = PS_CB_SCRATCH;
            }
            if (flags[2]) {
                s->f40 = flags[2];
            } else {
                s->f40 = 0;
                s->f48 = PS_CB_SCRATCH;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(BSGraphics_pDevice->vtbl[15]))(BSGraphics_pDevice, bc, uibcSize, 0, &s->dxShader);
            ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(GetMemMgr()), bc);
        }
    }
    return s;
}
}   // namespace ns_BSGraphics_Renderer_CreatePixelShaderFromStream

// @f4 0x141d10f10  bsgraphics/win32/BSGraphicsRenderer.cpp:7569
namespace ns_BSGraphics_Renderer_DestroyShader_PixelShader {

struct PixelShader
{
    uint8_t unknown000[8];
    VirtualObject* pShader;
};

void BSGraphics_Renderer_DestroyShader_PixelShader(void* context, PixelShader* apShader)
{
    VirtualObject* object = apShader->pShader;
    if (object != NULL)
        object->unknown010();
}
}   // namespace ns_BSGraphics_Renderer_DestroyShader_PixelShader

// @f4 0x141d10f30  bsgraphics/win32/BSGraphicsRenderer.cpp:7632
namespace ns_BSGraphics_Renderer_ClearPixelShader {
struct ThreadLocalObject
{
    void** vtable;
};

extern __declspec(thread) ThreadLocalObject* BSGraphics_pContext;

void BSGraphics_Renderer_ClearPixelShader()
{
    ((void (*)(ThreadLocalObject*, uint64_t, uint64_t, uint32_t))BSGraphics_pContext->vtable[9])(BSGraphics_pContext, 0, 0, 0);
}
}   // namespace ns_BSGraphics_Renderer_ClearPixelShader

// @f4 0x141d10f70  bsgraphics/win32/BSGraphicsRenderer.cpp:7636
namespace ns_BSGraphics_Renderer_ClearComputeShader {
class ID3D11DeviceContext;

class ID3D11DeviceContext
{

public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
	virtual void GetDevice();
	virtual void GetPrivateData();
	virtual void SetPrivateData();
	virtual void SetPrivateDataInterface();
	virtual void VSSetConstantBuffers();
	virtual void PSSetShaderResources();
	virtual void PSSetShader();
	virtual void PSSetSamplers();
	virtual void VSSetShader();
	virtual void DrawIndexed();
	virtual void Draw();
	virtual void Map();
	virtual void Unmap();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69(unsigned int, unsigned int, unsigned int);
};

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

void BSGraphics_Renderer_ClearComputeShader()
{
	BSGraphics_pContext->V69(0, 0, 0);
}
}   // namespace ns_BSGraphics_Renderer_ClearComputeShader

// @f4 0x141d10fb0  bsgraphics/win32/BSGraphicsRenderer.cpp:7465
namespace ns_BSGraphics_Renderer_CreateComputeShaderFromStream {
struct LocalBSIStream {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct D3DDevice {
    void** vtbl;
};

extern "C" {
    extern void* SCRATCH_BSGraphicsRenderer_3[];
    extern D3DDevice* BSGraphics_pDevice;
    uint32_t BSIOStreamTraits_Read(void* traits, void* dst, uint32_t bytes);
    Shader* BSGraphics_AllocateUCodeBuffer(uint32_t bytes);
}

struct Renderer {
    // Reads compiled shader bytecode from a BSIStream and creates the D3D11 shader object.
    // src: PC_PDB_2019 0x141d10fb0
    Shader* CreateShaderFromStream(LocalBSIStream* stream);
};

Shader* Renderer::CreateShaderFromStream(LocalBSIStream* stream) {
    Shader* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t uicheck;
        BSIOStreamTraits_Read(traits, &uicheck, 4);
        if (uicheck == 0x11223344) {
            uint32_t size;
            BSIOStreamTraits_Read(traits, &size, 4);
            s = BSGraphics_AllocateUCodeBuffer(size + 0x88);
            s->size = size;
            BSIOStreamTraits_Read(traits, s, 4);
            BSIOStreamTraits_Read(traits, &s->f60, 8);
            BSIOStreamTraits_Read(traits, s->f68, 0x20);
            uint8_t constantBuffers[4];
            BSIOStreamTraits_Read(traits, constantBuffers, 4);
            BSIOStreamTraits_Read(traits, s->bytecode, size);
            if (constantBuffers[0]) {
                s->f18 = constantBuffers[0];
            } else {
                s->f18 = 0;
                s->f20 = SCRATCH_BSGraphicsRenderer_3;
            }
            if (constantBuffers[1]) {
                s->f30 = constantBuffers[1];
            } else {
                s->f30 = 0;
                s->f38 = SCRATCH_BSGraphicsRenderer_3;
            }
            if (constantBuffers[2]) {
                s->f48 = constantBuffers[2];
            } else {
                s->f48 = 0;
                s->f50 = SCRATCH_BSGraphicsRenderer_3;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(BSGraphics_pDevice->vtbl[18]))(BSGraphics_pDevice, s->bytecode, size, 0, &s->dxShader);
        }
    }
    return s;
}
}   // namespace ns_BSGraphics_Renderer_CreateComputeShaderFromStream

// @f4 0x141d11140  bsgraphics/win32/BSGraphicsRenderer.cpp:7578
namespace ns_BSGraphics_Renderer_DestroyShader_ComputeShader {

struct ComputeShader
{
    uint8_t unknown000[8];
    VirtualObject* pShader;
};

void BSGraphics_Renderer_DestroyShader_ComputeShader(void* context, ComputeShader* apShader)
{
    VirtualObject* object = apShader->pShader;
    if (object != NULL)
        object->unknown010();
}
}   // namespace ns_BSGraphics_Renderer_DestroyShader_ComputeShader

// @f4 0x141d11a40  bsgraphics/win32/BSGraphicsRenderer.cpp:8639
namespace ns_BSGraphics_Renderer_SetComputeConstants {
struct MappedSubresource
{
    void* pData;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct Buffer;

struct Context
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d();
    virtual void Map(Buffer* resource, uint32_t subresource, uint32_t mapType, uint32_t flags, MappedSubresource* mapped);
    virtual void Unmap(Buffer* resource, uint32_t subresource);
};

struct RenderThread
{
    char pad[0x1b40];
    Buffer* buffer;   // 0x1b40
};

extern __declspec(thread) Context* BSGraphics_pContext;
extern __declspec(thread) RenderThread* BSGraphics_pCurContext;

void BSGraphics_Renderer_SetComputeConstants(void* unused, const void* apData, uint32_t auiBytes)
{
    if (apData)
    {
        MappedSubresource mappedData;
        BSGraphics_pContext->Map(BSGraphics_pCurContext->buffer, 0, 4, 0, &mappedData);
        memcpy_s(mappedData.pData, 0x240, apData, auiBytes);
        BSGraphics_pContext->Unmap(BSGraphics_pCurContext->buffer, 0);
    }
}
}   // namespace ns_BSGraphics_Renderer_SetComputeConstants

// @f4 0x141d11b00  bsgraphics/win32/BSGraphicsRenderer.cpp:8651
namespace ns_BSGraphics_Renderer_SetInstanceTransformConstants {
struct Localm18;
class ID3D11DeviceContext;
struct LocalType;

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

class ID3D11DeviceContext
{

public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
	virtual void GetDevice();
	virtual void GetPrivateData();
	virtual void SetPrivateData();
	virtual void SetPrivateDataInterface();
	virtual void VSSetConstantBuffers();
	virtual void PSSetShaderResources();
	virtual void PSSetShader();
	virtual void PSSetSamplers();
	virtual void VSSetShader();
	virtual void DrawIndexed();
	virtual void Draw();
	virtual void Map(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
	virtual void Unmap(unsigned __int64, unsigned int);
};

struct LocalType
{
	char pad00[0x1b48];
	unsigned __int64 u1b48;
};

extern unsigned char BSGraphics_gState_bInsideFrame;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern __declspec(thread) LocalType* BSGraphics_pCurContext;
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void BSGraphics_Renderer_SetInstanceTransformConstants(void*, unsigned __int64 apData, unsigned int auiBytes)
{
	Localm18 mappedData;
	if (BSGraphics_gState_bInsideFrame)
	{
	if (apData)
	{
	BSGraphics_pContext->Map(BSGraphics_pCurContext->u1b48, 0, 4, 0, &mappedData);
	memcpy_s((void*)mappedData.u0, 0xfff0, (const void*)apData, (unsigned int)auiBytes);
	BSGraphics_pContext->Unmap(BSGraphics_pCurContext->u1b48, 0);
	}
	}
}
}   // namespace ns_BSGraphics_Renderer_SetInstanceTransformConstants

// @f4 0x141d11bd0  bsgraphics/win32/BSGraphicsRenderer.cpp:8184
namespace ns_BSGraphics_Renderer_RasterStateSetScissorRect_uint {
struct Localm18;
class ID3D11DeviceContext;

struct Localm18
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

class ID3D11DeviceContext
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned int, void*);
};

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

void BSGraphics_Renderer_RasterStateSetScissorRect_uint(void*, unsigned int auiLeft, unsigned int auiTop, unsigned int auiWidth, unsigned int auiHeight)
{
	Localm18 rect;
	rect.u0 = (unsigned int)auiLeft;
	rect.u8 = (unsigned int)auiLeft + (unsigned int)auiWidth;
	rect.uc = (unsigned int)auiHeight + (unsigned int)auiTop;
	rect.u4 = (unsigned int)auiTop;
	BSGraphics_pContext->V45(1, &rect);
}
}   // namespace ns_BSGraphics_Renderer_RasterStateSetScissorRect_uint

// @f4 0x141d11c30  bsgraphics/win32/BSGraphicsRenderer.cpp:8224
namespace ns_BSGraphics_Renderer_CreateOcclusionQuery {
extern uint8_t BSGraphics_OcclusionQueryPool;
void* BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Next(void*);

void* BSGraphics_Renderer_CreateOcclusionQuery(void) {
    return BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Next(&BSGraphics_OcclusionQueryPool);
}
}   // namespace ns_BSGraphics_Renderer_CreateOcclusionQuery

// @f4 0x141d11c50  bsgraphics/win32/BSGraphicsRenderer.cpp:8231
namespace ns_BSGraphics_Renderer_DestroyOcclusionQuery {
extern unsigned char BSGraphics_OcclusionQueryPool[];

void BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Add(void*);

void BSGraphics_Renderer_DestroyOcclusionQuery(void*, void* apQuery)
{
    if (apQuery != 0) {
        BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Add(BSGraphics_OcclusionQueryPool);
    }
}
}   // namespace ns_BSGraphics_Renderer_DestroyOcclusionQuery

// @f4 0x141d11c70  bsgraphics/win32/BSGraphicsRenderer.cpp:8240
namespace ns_BSGraphics_Renderer_BeginOcclusionQuery {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern __declspec(thread) uint32_t BSGraphics_pContext;

void BSGraphics_Renderer_BeginOcclusionQuery(uint64_t self,uint64_t *apQuery)
{
  int64_t *value1;

  value1 = *(int64_t **)
            &BSGraphics_pContext;
                     ((Callback2V)(*(uint64_t *)(*value1 + 0xd8)))((uint64_t)(value1), (uint64_t)(*apQuery));
  return;
}
}   // namespace ns_BSGraphics_Renderer_BeginOcclusionQuery

// @f4 0x141d11ca0  bsgraphics/win32/BSGraphicsRenderer.cpp:8246
namespace ns_BSGraphics_Renderer_EndOcclusionQuery {
struct Context
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void Handle(void* value);
};

extern __declspec(thread) Context* BSGraphics_pContext;

void BSGraphics_Renderer_EndOcclusionQuery(void* unused, void** apQuery)
{
    BSGraphics_pContext->Handle(*apQuery);
}
}   // namespace ns_BSGraphics_Renderer_EndOcclusionQuery

// @f4 0x141d11cd0  bsgraphics/win32/BSGraphicsRenderer.cpp:8259
namespace ns_BSGraphics_Renderer_GetOcclusionQueryResults {
extern "C" __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

namespace BSGraphics {
    class OcclusionQuery {
    public:
        ID3D11Query* pOcclusionQuery;
        unsigned int uiInUse;
    };

    class Renderer {
    public:
        unsigned int GetOcclusionQueryResults(OcclusionQuery* apQuery, bool abWait, bool abFlush);
    };
}

// src: PC_PDB_2019 0x141d11cd0
unsigned int BSGraphics::Renderer::GetOcclusionQueryResults(
    OcclusionQuery* apQuery, bool abWait, bool abFlush)
{
    if (abWait)
        abFlush = true;
    const unsigned int flags = abFlush ? 0 : D3D11_ASYNC_GETDATA_DONOTFLUSH;
    UINT64 uiqueryData;
    HRESULT result = BSGraphics_pContext->GetData(apQuery->pOcclusionQuery, &uiqueryData, sizeof(uiqueryData), flags);
    while (abWait && result != S_OK) {
        Sleep(0);
        result = BSGraphics_pContext->GetData(apQuery->pOcclusionQuery, &uiqueryData, sizeof(uiqueryData), flags);
    }
    if (result == S_OK)
        return static_cast<unsigned int>(uiqueryData);
    return ~0u;
}
}   // namespace ns_BSGraphics_Renderer_GetOcclusionQueryResults

// @f4 0x141d11da0  bsgraphics/win32/BSGraphicsRenderer.cpp:8281
namespace ns_BSGraphics_Renderer_ResetState {
struct Buffer;
struct DeviceContext;
typedef void (*SetConstantBuffers)(DeviceContext*, uint32_t startSlot, uint32_t count, Buffer* const* buffers);

// ID3D11DeviceContext methods used here, in Windows SDK vtable order.
struct DeviceContextMethods {
    void* inheritedMethods[7];
    SetConstantBuffers vsSetConstantBuffers;
    void* beforePS[8];
    SetConstantBuffers psSetConstantBuffers;
    void* beforeDS[49];
    SetConstantBuffers dsSetConstantBuffers;
    void* beforeCS[4];
    SetConstantBuffers csSetConstantBuffers;
};
struct DeviceContext {
    const DeviceContextMethods* methods;
};

struct RendererShadowState {
    uint32_t dirty;
    uint8_t unknown04[0x24];
    bool state28, state29, state2a;
    uint8_t unknown2b[0x7d];
    uint32_t depthMode, stencilMode, unknownB0, stencilRef;
    uint32_t rasterOption0, rasterOption1, rasterOption2, rasterOption3;
    uint32_t blendMode, alphaToCoverage, writeMode;
    uint8_t remaining[0x910 - 0xd4];

    void Set(uint32_t& field, uint32_t value, uint32_t mask)
    {
        if (field != value) {
            dirty |= mask;
            field = value;
        }
    }
};
struct RenderContext {
    uint8_t unknown00[0x1b38];
    Buffer* perFrame;
    Buffer* compute;
    Buffer* instanceTransforms;
    uint8_t miscConstants[0x20];
    RendererShadowState shadowState, lastDrawCallShadowState;
};
static_assert(sizeof(RendererShadowState) == 0x910, "render state layout");

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern __declspec(thread) DeviceContext* BSGraphics_pContext;
extern RenderContext* BSGraphics_pDefaultContext;
void BSGraphics_RendererShadowState_Invalidate(RendererShadowState* state);

static inline RendererShadowState* CurrentState()
{
    return BSGraphics_pCurContext ? &BSGraphics_pCurContext->shadowState : &BSGraphics_pDefaultContext->shadowState;
}

static inline RendererShadowState* PreviousState()
{
    return BSGraphics_pCurContext ? &BSGraphics_pCurContext->lastDrawCallShadowState : &BSGraphics_pDefaultContext->lastDrawCallShadowState;
}
// src: CommonLibF4 BSGraphics::Context layout and Direct3D 11 shader constant-buffer methods.
void ResetRenderContextState()
{
    RendererShadowState* state = CurrentState();
    BSGraphics_RendererShadowState_Invalidate(state);
    BSGraphics_RendererShadowState_Invalidate(PreviousState());
    state->state28 = false;
    state->state2a = true;
    BSGraphics_pContext->methods->vsSetConstantBuffers(BSGraphics_pContext, 12, 1, &BSGraphics_pCurContext->perFrame);
    BSGraphics_pContext->methods->vsSetConstantBuffers(BSGraphics_pContext, 13, 1, &BSGraphics_pCurContext->instanceTransforms);
    BSGraphics_pContext->methods->psSetConstantBuffers(BSGraphics_pContext, 12, 1, &BSGraphics_pCurContext->perFrame);
    BSGraphics_pContext->methods->psSetConstantBuffers(BSGraphics_pContext, 13, 1, &BSGraphics_pCurContext->instanceTransforms);
    BSGraphics_pContext->methods->dsSetConstantBuffers(BSGraphics_pContext, 12, 1, &BSGraphics_pCurContext->perFrame);
    BSGraphics_pContext->methods->csSetConstantBuffers(BSGraphics_pContext, 0, 1, &BSGraphics_pCurContext->compute);
    BSGraphics_pContext->methods->csSetConstantBuffers(BSGraphics_pContext, 12, 1, &BSGraphics_pCurContext->perFrame);

    state = CurrentState();
    state->Set(state->blendMode, 0, 16);
    state = CurrentState();
    state->Set(state->alphaToCoverage, 0, 16);
    state = CurrentState();
    state->Set(state->writeMode, 1, 16);
    state = CurrentState();
    state->Set(state->depthMode, 3, 4);
    state = CurrentState();
    if (state->stencilMode != 0 || state->stencilRef != 255) {
        state->dirty |= 4;
        state->stencilMode = 0;
        state->stencilRef = 255;
    }
    state = CurrentState();
    state->Set(state->rasterOption0, 0, 8);
    state = CurrentState();
    state->Set(state->rasterOption1, 1, 8);
    state = CurrentState();
    state->Set(state->rasterOption2, 0, 8);
    state = CurrentState();
    state->Set(state->rasterOption3, 0, 8);
}
}   // namespace ns_BSGraphics_Renderer_ResetState

// @f4 0x141d120f0  bsgraphics/win32/BSGraphicsRenderer.cpp:9825
namespace ns_BSGraphics_Renderer_LoadZPrePassShader {
struct BinaryStream { void* implementation; };
struct ShaderFile { void* owner; BinaryStream stream; };
struct ShaderManager;
struct Shader;
struct Buffer;
struct BufferDescription {
    unsigned byteWidth, usage, bindFlags, cpuAccess, miscFlags, stride;
};
struct ID3D11Device {
    virtual long QueryInterface(const void*, void**) = 0;
    virtual unsigned AddRef() = 0;
    virtual unsigned Release() = 0;
    virtual long CreateBuffer(const BufferDescription*, const void*, Buffer**) = 0;
};

extern ID3D11Device* BSGraphics_pDevice;
extern ShaderManager BSGraphics_gRenderer;
extern Shader *BSGraphics_pZPrePassShader, *BSGraphics_pAlphaTestZPrePassShader, *BSGraphics_pAlphaTestZPrePassShaderPS, *BSGraphics_pInstancedZPrePassShader, *BSGraphics_pInstancedAlphaTestZPrePassShader, *BSGraphics_pInstancedAlphaTestZPrePassShaderPS, *BSGraphics_pZMergeInstancedZPrePassShader, *BSGraphics_pAlphaTestMergeInstancedZPrePassShader, *BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS;
extern Buffer *BSGraphics_pZPrePassConstantBuffer, *BSGraphics_pAlphaTestZPrePassConstantBufferPS, *BSGraphics_pMergeInstancedZPrePassConstantBuffer;
extern void BSIOStreamTraits_Read(BinaryStream*, void*, unsigned);
extern Shader* BSGraphics_Renderer_CreateVertexShaderFromStream(ShaderManager*, ShaderFile*);
extern Shader* BSGraphics_Renderer_CreatePixelShaderFromStream(ShaderManager*, ShaderFile*);


static inline void CreateConstants(unsigned byteWidth, Buffer** result)
{
    BufferDescription desc;
    desc.usage = 2;
    desc.bindFlags = 4;
    desc.cpuAccess = 0x10000;
    desc.miscFlags = 0;
    desc.stride = 0;
    desc.byteWidth = byteWidth;
    BSGraphics_pDevice->CreateBuffer(&desc, 0, result);
}

void BSGraphics_Renderer_LoadZPrePassShader(ShaderManager*, ShaderFile* file)
{
    unsigned version = 0, uinumhs = 0, uinumds = 0, uinumps = 0, uinumcs = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &uinumhs, sizeof(uinumhs));
    BSIOStreamTraits_Read(&file->stream, &uinumds, sizeof(uinumds));
    BSIOStreamTraits_Read(&file->stream, &uinumps, sizeof(uinumps));
    BSIOStreamTraits_Read(&file->stream, &uinumcs, sizeof(uinumcs));
    if (version == 1 && uinumhs == 0 && uinumds == 0 && uinumps == 0) {
        BSGraphics_pZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
    } else {
        BSGraphics_pZPrePassShader = 0;
    }
    CreateConstants(80, &BSGraphics_pZPrePassConstantBuffer);

    version = 0;
    uinumhs = 0;
    uinumds = 0;
    uinumps = 0;
    uinumcs = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &uinumhs, sizeof(uinumhs));
    BSIOStreamTraits_Read(&file->stream, &uinumds, sizeof(uinumds));
    BSIOStreamTraits_Read(&file->stream, &uinumps, sizeof(uinumps));
    BSIOStreamTraits_Read(&file->stream, &uinumcs, sizeof(uinumcs));
    if (version == 1 && uinumhs == 0 && uinumds == 0 && uinumps == 1) {
        BSGraphics_pAlphaTestZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
        BSGraphics_pAlphaTestZPrePassShaderPS = BSGraphics_Renderer_CreatePixelShaderFromStream(&BSGraphics_gRenderer, file);
    } else {
        BSGraphics_pAlphaTestZPrePassShader = 0;
    }
    CreateConstants(16, &BSGraphics_pAlphaTestZPrePassConstantBufferPS);

    version = 0;
    uinumhs = 0;
    uinumds = 0;
    uinumps = 0;
    uinumcs = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &uinumhs, sizeof(uinumhs));
    BSIOStreamTraits_Read(&file->stream, &uinumds, sizeof(uinumds));
    BSIOStreamTraits_Read(&file->stream, &uinumps, sizeof(uinumps));
    BSIOStreamTraits_Read(&file->stream, &uinumcs, sizeof(uinumcs));
    if (version == 1 && uinumhs == 0 && uinumds == 0 && uinumps == 0) {
        BSGraphics_pInstancedZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
    } else {
        BSGraphics_pInstancedZPrePassShader = 0;
    }

    version = 0;
    uinumhs = 0;
    uinumds = 0;
    uinumps = 0;
    uinumcs = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &uinumhs, sizeof(uinumhs));
    BSIOStreamTraits_Read(&file->stream, &uinumds, sizeof(uinumds));
    BSIOStreamTraits_Read(&file->stream, &uinumps, sizeof(uinumps));
    BSIOStreamTraits_Read(&file->stream, &uinumcs, sizeof(uinumcs));
    if (version == 1 && uinumhs == 0 && uinumds == 0 && uinumps == 1) {
        BSGraphics_pInstancedAlphaTestZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
        BSGraphics_pInstancedAlphaTestZPrePassShaderPS = BSGraphics_Renderer_CreatePixelShaderFromStream(&BSGraphics_gRenderer, file);
    } else {
        BSGraphics_pInstancedAlphaTestZPrePassShader = 0;
        BSGraphics_pInstancedAlphaTestZPrePassShaderPS = 0;
    }

    version = 0;
    uinumhs = 0;
    uinumds = 0;
    uinumps = 0;
    uinumcs = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &uinumhs, sizeof(uinumhs));
    BSIOStreamTraits_Read(&file->stream, &uinumds, sizeof(uinumds));
    BSIOStreamTraits_Read(&file->stream, &uinumps, sizeof(uinumps));
    BSIOStreamTraits_Read(&file->stream, &uinumcs, sizeof(uinumcs));
    if (version == 1 && uinumhs == 0 && uinumds == 0 && uinumps == 0) {
        BSGraphics_pZMergeInstancedZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
    }
    CreateConstants(112, &BSGraphics_pMergeInstancedZPrePassConstantBuffer);

    version = 0;
    uinumhs = 0;
    uinumds = 0;
    uinumps = 0;
    uinumcs = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &uinumhs, sizeof(uinumhs));
    BSIOStreamTraits_Read(&file->stream, &uinumds, sizeof(uinumds));
    BSIOStreamTraits_Read(&file->stream, &uinumps, sizeof(uinumps));
    BSIOStreamTraits_Read(&file->stream, &uinumcs, sizeof(uinumcs));
    if (version == 1 && uinumhs == 0 && uinumds == 0 && uinumps == 1) {
        BSGraphics_pAlphaTestMergeInstancedZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
        BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS = BSGraphics_Renderer_CreatePixelShaderFromStream(&BSGraphics_gRenderer, file);
    } else {
        BSGraphics_pAlphaTestMergeInstancedZPrePassShader = 0;
        BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS = 0;
    }

}
}   // namespace ns_BSGraphics_Renderer_LoadZPrePassShader

// @f4 0x141d125e0  bsgraphics/win32/BSGraphicsRenderer.cpp:9566
namespace ns_BSGraphics_Renderer_ResetZPrePass {
extern int BSGraphics_ZPrePassDrawDataCount;
extern int BSGraphics_FPZPrePassDrawDataCount;
extern int BSGraphics_AlphaTestZPrePassDrawDataCount;
extern int BSGraphics_FPAlphaTestZPrePassDrawDataCount;
extern int BSGraphics_MergeInstancedZPrePassDrawDataCount;
extern int BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount;

int BSGraphics_Renderer_ResetZPrePass()
{
    BSGraphics_ZPrePassDrawDataCount = 0;
    BSGraphics_FPZPrePassDrawDataCount = 0;
    BSGraphics_AlphaTestZPrePassDrawDataCount = 0;
    BSGraphics_FPAlphaTestZPrePassDrawDataCount = 0;
    BSGraphics_MergeInstancedZPrePassDrawDataCount = 0;
    BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount = 0;
    return 0;
}
}   // namespace ns_BSGraphics_Renderer_ResetZPrePass

// @f4 0x141d12610  bsgraphics/win32/BSGraphicsRenderer.cpp:10031
namespace ns_BSGraphics_Renderer_RegisterForZPrePass {
extern std::atomic<uint32_t> BSGraphics_ZPrePassDrawDataCount;
extern unsigned char lambda_1472f570_operator_call_helper[];
extern std::atomic<uint32_t> BSGraphics_FPZPrePassDrawDataCount;

void BSGraphics_Renderer_RegisterForZPrePass(uint64_t self, uint64_t abFirstPerson, uint64_t apTriShape, uint64_t auiNumIndices, uint64_t apTransform, uint64_t aCullMode, uint64_t apSegmentData, uint64_t aDepthBiasMode)
{
    if (!(static_cast<uint8_t>(abFirstPerson) == 0)) {
        const uint32_t atomicValue1 = static_cast<uint32_t>((&BSGraphics_FPZPrePassDrawDataCount)->fetch_add(1));
        if (!(atomicValue1 >= 0x4000)) {
            *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x611dbf8) = apTransform;
            *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x611dbf0) = apTriShape;
            *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x611dc0c) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(aCullMode)));
            *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x611dc08) = static_cast<uint32_t>(auiNumIndices);
            *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x611dc00) = apSegmentData;
            *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x611dc0e) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(aDepthBiasMode)));
            return;
        }
        return;
    }
    const uint32_t atomicValue1 = static_cast<uint32_t>((&BSGraphics_ZPrePassDrawDataCount)->fetch_add(1));
    if (!(atomicValue1 >= 0x4000)) {
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x609dbf8) = apTransform;
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x609dbf0) = apTriShape;
        *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x609dc0c) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(aCullMode)));
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x609dc08) = static_cast<uint32_t>(auiNumIndices);
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x609dc00) = apSegmentData;
        *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x609dc0e) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(aDepthBiasMode)));
        return;
    }
    return;
}
}   // namespace ns_BSGraphics_Renderer_RegisterForZPrePass

// @f4 0x141d126f0  bsgraphics/win32/BSGraphicsRenderer.cpp:10084
namespace ns_BSGraphics_Renderer_RegisterForAlphaTestZPrePass {
// rewrite: sign (insights R1780)

// src: PC_PDB_2019 0x141d126f0 (declaration types; members are read and written at byte offsets)

extern uint8_t lambda_1472f570_operator_call_helper[];
extern uint8_t BSGraphics_AlphaTestZPrePassDrawDataCount[];
extern uint8_t BSGraphics_FPAlphaTestZPrePassDrawDataCount[];

void BSGraphics_Renderer_RegisterForAlphaTestZPrePass(uint8_t* self, bool abFirstPerson, uint8_t* apTriShape, uint32_t auiNumIndices, uint8_t* apTransform, uint16_t aCullMode, uint8_t* apSegmentData, uint8_t* apTexture, uint8_t* apAlpha, uint32_t aClampMode, uint16_t aDepthBiasMode, uint8_t* arTexCoordTransform)
{
    uint32_t v0;
    uint32_t interlockedExchangeAdd;
    uint32_t interlockedExchangeAdd2;
    if (((uint8_t)abFirstPerson != (uint8_t)0x0)) {
        interlockedExchangeAdd = _InterlockedExchangeAdd((long*)BSGraphics_FPAlphaTestZPrePassDrawDataCount, 1);
        if (((uint32_t)interlockedExchangeAdd < 0x4000)) {
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd + ((uint64_t)interlockedExchangeAdd * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305308) = (uint64_t)apTransform;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd + ((uint64_t)interlockedExchangeAdd * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305300) = (uint64_t)apTriShape;
            *(uint16_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd + ((uint64_t)interlockedExchangeAdd * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x630531c) = (uint16_t)aCullMode;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd + ((uint64_t)interlockedExchangeAdd * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305318) = auiNumIndices;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd + ((uint64_t)interlockedExchangeAdd * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305310) = (uint64_t)apSegmentData;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd + ((uint64_t)interlockedExchangeAdd * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305320) = (uint64_t)apTexture;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd + ((uint64_t)interlockedExchangeAdd * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305330) = *(uint32_t*)((uint8_t*)(uint8_t*)arTexCoordTransform);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd + ((uint64_t)interlockedExchangeAdd * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305334) = *(uint32_t*)((uint8_t*)(uint8_t*)arTexCoordTransform + 0x4);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd + ((uint64_t)interlockedExchangeAdd * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305338) = *(uint32_t*)((uint8_t*)(uint8_t*)arTexCoordTransform + 0x8);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd + ((uint64_t)interlockedExchangeAdd * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x630533c) = *(uint32_t*)((uint8_t*)(uint8_t*)arTexCoordTransform + 0xc);
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd + ((uint64_t)interlockedExchangeAdd * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305328) = (uint64_t)apAlpha;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd + ((uint64_t)interlockedExchangeAdd * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305340) = aClampMode;
            *(uint16_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd + ((uint64_t)interlockedExchangeAdd * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x630531e) = (uint16_t)aDepthBiasMode;
            return;
        } else {
            return;
        }
    } else {
        interlockedExchangeAdd2 = _InterlockedExchangeAdd((long*)BSGraphics_AlphaTestZPrePassDrawDataCount, 1);
        if (((uint32_t)interlockedExchangeAdd2 < 0x4000)) {
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd2 + ((uint64_t)interlockedExchangeAdd2 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5308) = (uint64_t)apTransform;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd2 + ((uint64_t)interlockedExchangeAdd2 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5300) = (uint64_t)apTriShape;
            *(uint16_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd2 + ((uint64_t)interlockedExchangeAdd2 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e531c) = (uint16_t)aCullMode;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd2 + ((uint64_t)interlockedExchangeAdd2 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5318) = auiNumIndices;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd2 + ((uint64_t)interlockedExchangeAdd2 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5310) = (uint64_t)apSegmentData;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd2 + ((uint64_t)interlockedExchangeAdd2 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5320) = (uint64_t)apTexture;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd2 + ((uint64_t)interlockedExchangeAdd2 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5330) = *(uint32_t*)((uint8_t*)(uint8_t*)arTexCoordTransform);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd2 + ((uint64_t)interlockedExchangeAdd2 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5334) = *(uint32_t*)((uint8_t*)(uint8_t*)arTexCoordTransform + 0x4);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd2 + ((uint64_t)interlockedExchangeAdd2 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5338) = *(uint32_t*)((uint8_t*)(uint8_t*)arTexCoordTransform + 0x8);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd2 + ((uint64_t)interlockedExchangeAdd2 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e533c) = *(uint32_t*)((uint8_t*)(uint8_t*)arTexCoordTransform + 0xc);
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd2 + ((uint64_t)interlockedExchangeAdd2 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5328) = (uint64_t)apAlpha;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd2 + ((uint64_t)interlockedExchangeAdd2 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5340) = aClampMode;
            *(uint16_t*)(((uint8_t*)(uint8_t*)(((uint64_t)interlockedExchangeAdd2 + ((uint64_t)interlockedExchangeAdd2 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e531e) = (uint16_t)aDepthBiasMode;
            v0 = (uint32_t)aDepthBiasMode;
        } else {
            v0 = (uint32_t)interlockedExchangeAdd2;
        }
        return;
    }
}
}   // namespace ns_BSGraphics_Renderer_RegisterForAlphaTestZPrePass

// @f4 0x141d128a0  bsgraphics/win32/BSGraphicsRenderer.cpp:9977
namespace ns_BSGraphics_Renderer_RegisterForMergeInstancedZPrePass {
extern std::atomic<uint32_t> BSGraphics_MergeInstancedZPrePassDrawDataCount;
extern unsigned char BSGraphics_pMergeInstancedZPrePassDrawDataA[];

void BSGraphics_Renderer_RegisterForMergeInstancedZPrePass(uint64_t self, uint64_t apMergeInstancedTriShape, uint64_t aNumIndices, uint64_t aCullMode, uint64_t aDepthBiasMode)
{
    const uint32_t atomicValue1 = static_cast<uint32_t>((&BSGraphics_MergeInstancedZPrePassDrawDataCount)->fetch_add(1));
    if (atomicValue1 >= 0x4000) {
        return;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uintptr_t>(BSGraphics_pMergeInstancedZPrePassDrawDataA) + ((static_cast<uint64_t>(atomicValue1) + static_cast<uint64_t>(atomicValue1)) * 8)) = apMergeInstancedTriShape;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uintptr_t>(BSGraphics_pMergeInstancedZPrePassDrawDataA) + ((static_cast<uint64_t>(atomicValue1) + static_cast<uint64_t>(atomicValue1)) * 8) + 0xc) = static_cast<uint16_t>(aCullMode);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uintptr_t>(BSGraphics_pMergeInstancedZPrePassDrawDataA) + ((static_cast<uint64_t>(atomicValue1) + static_cast<uint64_t>(atomicValue1)) * 8) + 0xe) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(aDepthBiasMode)));
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(BSGraphics_pMergeInstancedZPrePassDrawDataA) + ((static_cast<uint64_t>(atomicValue1) + static_cast<uint64_t>(atomicValue1)) * 8) + 0x8) = static_cast<uint32_t>(aNumIndices);
    return;
}
}   // namespace ns_BSGraphics_Renderer_RegisterForMergeInstancedZPrePass

// @f4 0x141d128f0  bsgraphics/win32/BSGraphicsRenderer.cpp:10002
namespace ns_BSGraphics_Renderer_RegisterForAlphaTestMergeInstancedZPrePass {
extern std::atomic<uint32_t> BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount;
extern unsigned char BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[];

void BSGraphics_Renderer_RegisterForAlphaTestMergeInstancedZPrePass(uint64_t self, uint64_t apMergeInstancedTriShape, uint64_t aNumIndices, uint64_t apTexture, uint64_t apAlpha, uint64_t aCullMode, uint64_t aClampMode, uint64_t aDepthBiasMode, uint64_t arTexCoordTransform)
{
    const uint32_t atomicValue1 = static_cast<uint32_t>((&BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount)->fetch_add(1));
    if (atomicValue1 >= 0x4000) {
        return;
    }
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA)) = apMergeInstancedTriShape;
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x18) = apAlpha;
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x10) = apTexture;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arTexCoordTransform);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x20) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arTexCoordTransform + 0x4);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x24) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arTexCoordTransform + 0x8);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x28) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arTexCoordTransform + 0xc);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x8) = static_cast<uint32_t>(aNumIndices);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x2c) = value11;
    *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0xc) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(aCullMode)));
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x30) = static_cast<uint32_t>(aClampMode);
    *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0xe) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(aDepthBiasMode)));
    return;
}
}   // namespace ns_BSGraphics_Renderer_RegisterForAlphaTestMergeInstancedZPrePass

// @f4 0x141d12980  bsgraphics/win32/BSGraphicsRenderer.cpp:10332
namespace ns_BSGraphics_Renderer_DoZPrePass {
// Direct3D 11 layouts (public API facts: vtable slot order and struct fields).
struct BufferDesc
{
    uint32_t byteWidth;
    uint32_t usage;
    uint32_t bindFlags;
    uint32_t cpuAccessFlags;
    uint32_t miscFlags;
    uint32_t structureByteStride;
};

struct MappedSubresource
{
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

class ID3D11Buffer
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void GetType();
    virtual void SetEvictionPriority();
    virtual void GetEvictionPriority();
    virtual void GetDesc(BufferDesc* desc);
};

class ID3D11DeviceContext
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void VSSetConstantBuffers(uint32_t slot, uint32_t count, ID3D11Buffer* const* buffers);
    virtual void PSSetShaderResources(uint32_t slot, uint32_t count, void* const* views);
    virtual void PSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void PSSetSamplers(uint32_t slot, uint32_t count, void* const* samplers);
    virtual void VSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void DrawIndexed();
    virtual void Draw(uint32_t vertexCount, uint32_t startVertex);
    virtual void Map(ID3D11Buffer* resource, uint32_t subresource, uint32_t mapType, uint32_t mapFlags, MappedSubresource* mapped);
    virtual void Unmap(ID3D11Buffer* resource, uint32_t subresource);
    virtual void PSSetConstantBuffers(uint32_t slot, uint32_t count, ID3D11Buffer* const* buffers);
    virtual void IASetInputLayout(void* layout);
    virtual void IASetVertexBuffers(uint32_t slot, uint32_t count, void* const* buffers, const uint32_t* strides, const uint32_t* offsets);
    virtual void IASetIndexBuffer(void* buffer, uint32_t format, uint32_t offset);
    virtual void DrawIndexedInstanced();
    virtual void DrawInstanced();
    virtual void GSSetConstantBuffers();
    virtual void GSSetShader();
    virtual void IASetPrimitiveTopology(uint32_t topology);
    virtual void VSSetShaderResources(uint32_t slot, uint32_t count, void* const* views);
    virtual void VSSetSamplers();
    virtual void Begin();
    virtual void End();
    virtual void GetData();
    virtual void SetPredication();
    virtual void GSSetShaderResources();
    virtual void GSSetSamplers();
    virtual void OMSetRenderTargets();
    virtual void OMSetRenderTargetsAndUnorderedAccessViews();
    virtual void OMSetBlendState();
    virtual void OMSetDepthStencilState();
    virtual void SOSetTargets();
    virtual void DrawAuto();
    virtual void DrawIndexedInstancedIndirect();
    virtual void DrawInstancedIndirect();
    virtual void Dispatch();
    virtual void DispatchIndirect();
    virtual void RSSetState(void* state);
};

struct ShaderObject
{
    void* unk00;
    void* shader;
};

struct ShadowState
{
    uint32_t flags;          // 000
    uint32_t unk004;         // 004
    uint32_t unk008[3];      // 008
    uint32_t unk014;         // 014
    uint32_t unk018;         // 018
    uint32_t unk01C[39];     // 01C
    int32_t unk0B8;          // 0B8
    uint32_t unk0BC[2];      // 0BC
    int32_t unk0C4;          // 0C4
    uint32_t unk0C8[346];    // 0C8
    ID3D11Buffer* vertexConstants2;   // 630
    void* unk638[2];         // 638
    ID3D11Buffer* pixelConstants2;    // 648
    void* unk650[6];         // 650
    int64_t unk680;          // 680
    ShaderObject* vertexShader;   // 688
    void* unk690[2];         // 690
    ShaderObject* pixelShader;    // 6A0
    uint32_t topology;       // 6A8
};

struct RenderContext
{
    uint8_t unk0000[0x1B70];
    ShadowState state;       // 1B70
};

struct StreamedTexture
{
    void* unk00[3];          // 00
    void* view;              // 18
    void* unk20;             // 20
    void** event;            // 28
    uint32_t unk30[5];       // 30
    uint32_t pending;        // 44
    uint8_t unk48[6];        // 48
    volatile uint8_t busy;   // 4E
};

struct StreamedBuffer
{
    void* unk00;             // 00
    void* view;              // 08
    void* unk10[3];          // 10
    void** event;            // 28
    uint32_t pending;        // 30
};

struct TexturePair
{
    void* unk00;             // 00
    StreamedTexture* first;  // 08
    StreamedTexture* second; // 10
};

struct DrawObject
{
    uint8_t unk000[0x70];
    __m128 rotate[3];        // 070
    __m128 translate;        // 0A0
    uint8_t unk0B0[0x98];
    TexturePair* textures;   // 148
    uint8_t unk150[0x20];
    StreamedBuffer* buffer;  // 170
    StreamedTexture* texture;// 178
    uint32_t unk180[8];      // 180
};

struct BatchA { uint64_t unk00[4]; };
struct BatchB { uint64_t unk00[9]; };

struct BatchC
{
    DrawObject* object;      // 00
    uint32_t vertexCount;    // 08
    uint16_t fill;           // 0C
    uint16_t cull;           // 0E
};

struct SurfaceInfo
{
    void* view;              // 00
    uint8_t unk08[0x34];
    uint8_t samplerMode;     // 3C
};

struct LayerInfo
{
    uint8_t unk00[0x2A];
    uint8_t level;           // 2A
};

struct BatchD
{
    DrawObject* object;      // 00
    uint32_t vertexCount;    // 08
    uint16_t fill;           // 0C
    uint16_t cull;           // 0E
    SurfaceInfo* surface;    // 10
    LayerInfo* layer;        // 18
    uint32_t color[4];       // 20
    uint32_t sampler;        // 30
};

struct ConstantsC
{
    __m128 world[4];         // 00
    uint32_t extra[8];       // 40
};

struct ConstantsD
{
    __m128 world[4];         // 00
    uint32_t color[4];       // 40
    uint32_t extra[8];       // 50
};

struct PixelConstantsD
{
    float level;
    float range;
};

struct LoaderOwner
{
    void* unk00;
    void* loader;
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long ms, int alertable);

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

extern uint32_t BSGraphics_ZPrePassDrawDataCount;
extern uint32_t BSGraphics_FPZPrePassDrawDataCount;
extern uint32_t BSGraphics_AlphaTestZPrePassDrawDataCount;
extern uint32_t BSGraphics_FPAlphaTestZPrePassDrawDataCount;
extern uint32_t BSGraphics_MergeInstancedZPrePassDrawDataCount;
extern uint32_t BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount;

extern ShaderObject* BSGraphics_pZPrePassShader;
extern ShaderObject* BSGraphics_pAlphaTestZPrePassShader;
extern ShaderObject* BSGraphics_pAlphaTestZPrePassShaderPS;
extern ShaderObject* BSGraphics_pZMergeInstancedZPrePassShader;
extern ShaderObject* BSGraphics_pAlphaTestMergeInstancedZPrePassShader;
extern ShaderObject* BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS;
extern ID3D11Buffer* BSGraphics_pZPrePassConstantBuffer;
extern ID3D11Buffer* BSGraphics_pAlphaTestZPrePassConstantBufferPS;
extern ID3D11Buffer* BSGraphics_pMergeInstancedZPrePassConstantBuffer;

extern BatchA BSGraphics_pZPrePassDrawDataA[];
extern BatchA BSGraphics_pFPZPrePassDrawDataA[];
extern BatchC BSGraphics_pMergeInstancedZPrePassDrawDataA[];
extern BatchB BSGraphics_pAlphaTestZPrePassDrawDataA[];
extern BatchB BSGraphics_pFPAlphaTestZPrePassDrawDataA[];
extern BatchD BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[];

extern void* BSGraphics_RasterStateObject[][3][9][2];
extern void* BSGraphics_SamplerStateObject_0_3_0[][80];
extern LoaderOwner* BSGraphics_pData;
extern uint8_t BSGraphics_gState;
extern const __m128 DirectX_g_XMMask3;
extern const __m128i DirectX_g_XMIdentityR3;

void BSGraphics_SetDirtyStates(int a, int b);
void BSGraphics_State_SetCameraData(void* target, void* source, bool flag, float a, float b);
__declspec(noalias) void BSGraphics_RenderZPrePass(ShadowState* state, BatchA* batch, uint64_t* last, uint16_t* fill, uint16_t* cull);
__declspec(noalias) void BSGraphics_RenderAlphaTestZPrePass(ShadowState* state, BatchB* batch, uint64_t* last, uint16_t* fill, uint16_t* cull, uint64_t* lastTexture);
void BSD3DResourceCreator_EscalatePriorityForResource(void* loader, void* resource, int flag);
void BSD3DResourceCreator_Flush(void* loader, ID3D11DeviceContext* context);

static inline void WaitForTexture(StreamedTexture* texture, ID3D11DeviceContext* context)
{
    if (texture)
    {
        if (texture->pending > 0)
            BSD3DResourceCreator_EscalatePriorityForResource(BSGraphics_pData->loader, texture, 0);
        while (texture->busy)
            BSD3DResourceCreator_Flush(BSGraphics_pData->loader, context);
        if (texture->pending > 0)
            WaitForSingleObjectEx(*texture->event, 0xFFFFFFFF, 0);
    }
}

static inline void WaitForBuffer(StreamedBuffer* buffer)
{
    if (buffer->pending > 0)
    {
        BSD3DResourceCreator_EscalatePriorityForResource(BSGraphics_pData->loader, buffer, 1);
        if (buffer->pending > 0)
            WaitForSingleObjectEx(*buffer->event, 0xFFFFFFFF, 0);
    }
}

struct Matrix
{
    __m128 r[4];
};

static inline Matrix Transpose(const Matrix& m)
{
    __m128 t1 = _mm_shuffle_ps(m.r[0], m.r[1], 0x44);
    __m128 t3 = _mm_shuffle_ps(m.r[0], m.r[1], 0xEE);
    __m128 t2 = _mm_shuffle_ps(m.r[2], m.r[3], 0x44);
    __m128 t4 = _mm_shuffle_ps(m.r[2], m.r[3], 0xEE);
    Matrix result;
    result.r[0] = _mm_shuffle_ps(t1, t2, 0x88);
    result.r[1] = _mm_shuffle_ps(t1, t2, 0xDD);
    result.r[2] = _mm_shuffle_ps(t3, t4, 0x88);
    result.r[3] = _mm_shuffle_ps(t3, t4, 0xDD);
    return result;
}

static inline void StoreWorld(__m128* out, const DrawObject* object)
{
    __m128 t = object->translate;
    Matrix m;
    m.r[3] = DirectX_g_XMMask3;
    __m128 scale = _mm_shuffle_ps(t, t, 0xFF);
    m.r[3] = _mm_and_ps(m.r[3], t);
    m.r[3] = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(m.r[3]), DirectX_g_XMIdentityR3));
    m.r[0] = _mm_mul_ps(object->rotate[0], scale);
    m.r[2] = _mm_mul_ps(object->rotate[2], scale);
    m.r[1] = _mm_mul_ps(object->rotate[1], scale);
    *(Matrix*)out = Transpose(m);
}

static inline ShadowState* GetState()
{
    RenderContext* rc = BSGraphics_pCurContext;
    return rc ? &rc->state : &BSGraphics_pDefaultContext->state;
}

void BSGraphics_Renderer_DoZPrePass(void* unused, NiCamera* apFirstPersonCamera, NiCamera* apWorldCamera, float afFPNear, float afFPFar, float afNear, float afFar)
{
    uint64_t last1, last2, lastTexture2, last3, last4, lastTexture4;
    BufferDesc desc5, desc6;
    MappedSubresource mapped5, mapped6;
    void* views5[4];
    void* views6[4];
    if (BSGraphics_ZPrePassDrawDataCount + BSGraphics_FPZPrePassDrawDataCount + BSGraphics_AlphaTestZPrePassDrawDataCount + BSGraphics_FPAlphaTestZPrePassDrawDataCount + BSGraphics_MergeInstancedZPrePassDrawDataCount + BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount == 0)
        return;

    ShadowState* state = GetState();
    state->flags &= ~0x20;
    BSGraphics_SetDirtyStates(0, 0);
    if (state->topology != 4)
    {
        state->topology = 4;
        BSGraphics_pContext->IASetPrimitiveTopology(4);
    }

    uint16_t uicullmode = 0xFFFF;
    uint16_t uidepthbiasmode = 0xFFFF;

    if (BSGraphics_FPAlphaTestZPrePassDrawDataCount + BSGraphics_FPZPrePassDrawDataCount != 0)
    {
        if (apFirstPersonCamera)
        {
            BSGraphics_State_SetCameraData(&BSGraphics_gState, apFirstPersonCamera, true, afFPNear, afFPFar);
            BSGraphics_SetDirtyStates(0, 0);
        }
        if (BSGraphics_pAlphaTestZPrePassShader)
        {
            if (BSGraphics_FPZPrePassDrawDataCount)
            {
                BSGraphics_pContext->VSSetShader(BSGraphics_pZPrePassShader->shader, 0, 0);
                state->vertexShader = BSGraphics_pZPrePassShader;
                BSGraphics_pContext->PSSetShader(0, 0, 0);
                state->pixelShader = 0;
                BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pZPrePassConstantBuffer);
                state->vertexConstants2 = BSGraphics_pZPrePassConstantBuffer;
                last1 = 0;
                uint32_t count = BSGraphics_FPZPrePassDrawDataCount < 0x4000 ? BSGraphics_FPZPrePassDrawDataCount : 0x4000;
                for (uint32_t i = 0; i < count; ++i)
                    BSGraphics_RenderZPrePass(state, &BSGraphics_pFPZPrePassDrawDataA[i], &last1, &uicullmode, &uidepthbiasmode);
            }
            if (BSGraphics_pAlphaTestZPrePassShader && BSGraphics_pAlphaTestZPrePassShaderPS && BSGraphics_FPAlphaTestZPrePassDrawDataCount > 0)
            {
                BSGraphics_pContext->VSSetShader(BSGraphics_pAlphaTestZPrePassShader->shader, 0, 0);
                state->vertexShader = BSGraphics_pAlphaTestZPrePassShader;
                BSGraphics_pContext->PSSetShader(BSGraphics_pAlphaTestZPrePassShaderPS->shader, 0, 0);
                state->pixelShader = BSGraphics_pAlphaTestZPrePassShaderPS;
                BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pZPrePassConstantBuffer);
                state->vertexConstants2 = BSGraphics_pZPrePassConstantBuffer;
                BSGraphics_pContext->PSSetConstantBuffers(2, 1, &BSGraphics_pAlphaTestZPrePassConstantBufferPS);
                state->pixelConstants2 = BSGraphics_pAlphaTestZPrePassConstantBufferPS;
                last2 = 0;
                lastTexture2 = 0;
                uint32_t count = BSGraphics_FPAlphaTestZPrePassDrawDataCount < 0x4000 ? BSGraphics_FPAlphaTestZPrePassDrawDataCount : 0x4000;
                for (uint32_t i = 0; i < count; ++i)
                    BSGraphics_RenderAlphaTestZPrePass(state, &BSGraphics_pFPAlphaTestZPrePassDrawDataA[i], &last2, &uicullmode, &uidepthbiasmode, &lastTexture2);
                state->unk018 |= 1;
                state->unk014 |= 1;
            }
        }
    }

    if (apWorldCamera)
    {
        BSGraphics_State_SetCameraData(&BSGraphics_gState, apWorldCamera, true, afNear, afFar);
        BSGraphics_SetDirtyStates(0, 0);
    }

    if (BSGraphics_pZPrePassShader && BSGraphics_ZPrePassDrawDataCount > 0)
    {
        BSGraphics_pContext->VSSetShader(BSGraphics_pZPrePassShader->shader, 0, 0);
        state->vertexShader = BSGraphics_pZPrePassShader;
        BSGraphics_pContext->PSSetShader(0, 0, 0);
        state->pixelShader = 0;
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pZPrePassConstantBuffer);
        state->vertexConstants2 = BSGraphics_pZPrePassConstantBuffer;
        last3 = 0;
        uint32_t count = BSGraphics_ZPrePassDrawDataCount < 0x4000 ? BSGraphics_ZPrePassDrawDataCount : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
            BSGraphics_RenderZPrePass(state, &BSGraphics_pZPrePassDrawDataA[i], &last3, &uicullmode, &uidepthbiasmode);
    }

    if (BSGraphics_pAlphaTestZPrePassShader && BSGraphics_pAlphaTestZPrePassShaderPS && BSGraphics_AlphaTestZPrePassDrawDataCount > 0)
    {
        BSGraphics_pContext->VSSetShader(BSGraphics_pAlphaTestZPrePassShader->shader, 0, 0);
        state->vertexShader = BSGraphics_pAlphaTestZPrePassShader;
        BSGraphics_pContext->PSSetShader(BSGraphics_pAlphaTestZPrePassShaderPS->shader, 0, 0);
        state->pixelShader = BSGraphics_pAlphaTestZPrePassShaderPS;
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pZPrePassConstantBuffer);
        state->vertexConstants2 = BSGraphics_pZPrePassConstantBuffer;
        BSGraphics_pContext->PSSetConstantBuffers(2, 1, &BSGraphics_pAlphaTestZPrePassConstantBufferPS);
        state->pixelConstants2 = BSGraphics_pAlphaTestZPrePassConstantBufferPS;
        last4 = 0;
        lastTexture4 = 0;
        uint32_t count = BSGraphics_AlphaTestZPrePassDrawDataCount < 0x4000 ? BSGraphics_AlphaTestZPrePassDrawDataCount : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
            BSGraphics_RenderAlphaTestZPrePass(state, &BSGraphics_pAlphaTestZPrePassDrawDataA[i], &last4, &uicullmode, &uidepthbiasmode, &lastTexture4);
        state->unk018 |= 1;
        state->unk014 |= 1;
    }

    if (BSGraphics_pZMergeInstancedZPrePassShader && BSGraphics_MergeInstancedZPrePassDrawDataCount > 0)
    {
        BSGraphics_pMergeInstancedZPrePassConstantBuffer->GetDesc(&desc5);
        BSGraphics_pContext->VSSetShader(BSGraphics_pZMergeInstancedZPrePassShader->shader, 0, 0);
        state->vertexShader = BSGraphics_pZMergeInstancedZPrePassShader;
        BSGraphics_pContext->PSSetShader(0, 0, 0);
        state->pixelShader = 0;
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pMergeInstancedZPrePassConstantBuffer);
        state->vertexConstants2 = BSGraphics_pMergeInstancedZPrePassConstantBuffer;
        BSGraphics_pContext->IASetInputLayout(0);
        BSGraphics_pContext->IASetIndexBuffer(0, 0, 0);
        BSGraphics_pContext->IASetVertexBuffers(0, 0, 0, 0, 0);
        uint32_t count = BSGraphics_MergeInstancedZPrePassDrawDataCount < 0x4000 ? BSGraphics_MergeInstancedZPrePassDrawDataCount : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
        {
            DrawObject* object = BSGraphics_pMergeInstancedZPrePassDrawDataA[i].object;
            BSGraphics_pContext->Map(BSGraphics_pMergeInstancedZPrePassConstantBuffer, 0, 4, 0, &mapped5);
            ConstantsC* constants = static_cast<ConstantsC*>(mapped5.data);
            StoreWorld(constants->world, object);
            memcpy_s(static_cast<ConstantsC*>(mapped5.data)->extra, desc5.byteWidth, object->unk180, 0x20);
            BSGraphics_pContext->Unmap(BSGraphics_pMergeInstancedZPrePassConstantBuffer, 0);
            TexturePair* pair = object->textures;
            WaitForTexture(pair->first, BSGraphics_pContext);
            views5[0] = pair->first->view;
            WaitForTexture(pair->second, BSGraphics_pContext);
            views5[1] = pair->second->view;
            WaitForTexture(object->texture, BSGraphics_pContext);
            views5[2] = object->texture->view;
            WaitForBuffer(object->buffer);
            views5[3] = object->buffer->view;
            BSGraphics_pContext->VSSetShaderResources(4, 4, views5);
            if (uicullmode != BSGraphics_pMergeInstancedZPrePassDrawDataA[i].fill || uidepthbiasmode != BSGraphics_pMergeInstancedZPrePassDrawDataA[i].cull)
            {
                uicullmode = BSGraphics_pMergeInstancedZPrePassDrawDataA[i].fill;
                uidepthbiasmode = BSGraphics_pMergeInstancedZPrePassDrawDataA[i].cull;
                BSGraphics_pContext->RSSetState(BSGraphics_RasterStateObject[state->unk0B8][uicullmode][uidepthbiasmode][state->unk0C4]);
            }
            BSGraphics_pContext->Draw(BSGraphics_pMergeInstancedZPrePassDrawDataA[i].vertexCount, 0);
        }
        state->unk004 &= 0xFFFFFF0F;
    }

    if (BSGraphics_pAlphaTestMergeInstancedZPrePassShader && BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS && BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount > 0)
    {
        BSGraphics_pContext->VSSetShader(BSGraphics_pAlphaTestMergeInstancedZPrePassShader->shader, 0, 0);
        state->vertexShader = BSGraphics_pAlphaTestMergeInstancedZPrePassShader;
        BSGraphics_pContext->PSSetShader(BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS->shader, 0, 0);
        state->pixelShader = BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS;
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pMergeInstancedZPrePassConstantBuffer);
        state->vertexConstants2 = BSGraphics_pMergeInstancedZPrePassConstantBuffer;
        BSGraphics_pContext->PSSetConstantBuffers(2, 1, &BSGraphics_pAlphaTestZPrePassConstantBufferPS);
        state->pixelConstants2 = BSGraphics_pAlphaTestZPrePassConstantBufferPS;
        BSGraphics_pMergeInstancedZPrePassConstantBuffer->GetDesc(&desc6);
        void* lastSampler = 0;
        uint32_t count = BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount < 0x4000 ? BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
        {
            DrawObject* object = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].object;
            LayerInfo* layer = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].layer;
            SurfaceInfo* surface = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].surface;
            BSGraphics_pContext->Map(BSGraphics_pMergeInstancedZPrePassConstantBuffer, 0, 4, 0, &mapped6);
            StoreWorld(static_cast<ConstantsD*>(mapped6.data)->world, object);
            ConstantsD* constants = static_cast<ConstantsD*>(mapped6.data);
            constants->color[0] = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].color[0];
            constants->color[1] = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].color[1];
            constants->color[2] = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].color[2];
            constants->color[3] = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].color[3];
            memcpy_s(static_cast<ConstantsD*>(mapped6.data)->extra, desc6.byteWidth, object->unk180, 0x20);
            BSGraphics_pContext->Unmap(BSGraphics_pMergeInstancedZPrePassConstantBuffer, 0);
            TexturePair* pair = object->textures;
            WaitForTexture(pair->first, BSGraphics_pContext);
            views6[0] = pair->first->view;
            WaitForTexture(pair->second, BSGraphics_pContext);
            views6[1] = pair->second->view;
            WaitForTexture(object->texture, BSGraphics_pContext);
            views6[2] = object->texture->view;
            WaitForBuffer(object->buffer);
            views6[3] = object->buffer->view;
            BSGraphics_pContext->VSSetShaderResources(4, 4, views6);
            bool fixed = object->unk180[3] != 0;
            BSGraphics_pContext->Map(BSGraphics_pAlphaTestZPrePassConstantBufferPS, 0, 4, 0, &mapped6);
            static_cast<PixelConstantsD*>(mapped6.data)->level = (float)layer->level * 0.00392156886f + 0.00392152928f;
            static_cast<PixelConstantsD*>(mapped6.data)->range = fixed ? 0.0f : 10000.0f;
            BSGraphics_pContext->Unmap(BSGraphics_pAlphaTestZPrePassConstantBufferPS, 0);
            BSGraphics_pContext->PSSetShaderResources(0, 1, &surface->view);
            void* sso = BSGraphics_SamplerStateObject_0_3_0[BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].sampler][surface->samplerMode];
            if (lastSampler != sso)
            {
                lastSampler = sso;
                BSGraphics_pContext->PSSetSamplers(0, 1, &sso);
            }
            if (uicullmode != BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].fill || uidepthbiasmode != BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].cull)
            {
                uicullmode = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].fill;
                uidepthbiasmode = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].cull;
                BSGraphics_pContext->RSSetState(BSGraphics_RasterStateObject[state->unk0B8][uicullmode][uidepthbiasmode][state->unk0C4]);
            }
            BSGraphics_pContext->Draw(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].vertexCount, 0);
        }
        state->unk018 |= 1;
        state->unk014 |= 1;
    }

    state->flags |= 8;
    state->unk680 = -1;
}
}   // namespace ns_BSGraphics_Renderer_DoZPrePass

// @f4 0x141d13960  bsgraphics/win32/BSGraphicsRenderer.cpp:8319
namespace ns_BSGraphics_Renderer_GetScaleformTextureType {
class ID3D11View {
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void GetResource(void** result);
};

// src: reasoned; asks the source the argument points to for a value (slot 7) and returns it. Name unknown.
void* BSGraphics_Renderer_GetScaleformTextureType(void* unused, ID3D11View* const* source)
{
    void* result;
    (*source)->GetResource(&result);
    return result;
}
}   // namespace ns_BSGraphics_Renderer_GetScaleformTextureType

// @f4 0x141d13990  bsgraphics/win32/BSGraphicsRenderer.cpp:8326
namespace ns_BSGraphics_Renderer_GetScaleformTextureTypeFromRenderTarget {
struct ID3D11Texture2D;
struct RenderTarget {
    void* value;     // 00
    void* unk08[5];
};

struct Renderer {
    char unk000[0xa68];
    RenderTarget entries[1];  // a68
    void* GetScaleformTextureTypeFromRenderTarget(unsigned int i) const;
};

// src: reasoned; the first pointer of 48-byte entry i. Name unknown.
void* Renderer::GetScaleformTextureTypeFromRenderTarget(unsigned int auiTarget) const
{
    return entries[auiTarget].value;
}
}   // namespace ns_BSGraphics_Renderer_GetScaleformTextureTypeFromRenderTarget

// @f4 0x141d139b0  bsgraphics/win32/BSGraphicsRenderer.cpp:8336
namespace ns_BSGraphics_Renderer_GetScaleformSurfaceType {
struct ID3D11View;
struct RenderTarget {
    void* unk00;     // 00
    void* unk08;     // 08
    void* value;     // 10
    void* unk18[3];
};

struct Renderer {
    char unk000[0xa68];
    RenderTarget entries[1];  // a68
    void* GetScaleformSurfaceType(unsigned int i) const;
};

// src: reasoned; the third pointer of 48-byte entry i. Name unknown.
void* Renderer::GetScaleformSurfaceType(unsigned int auiTarget) const
{
    return entries[auiTarget].value;
}
}   // namespace ns_BSGraphics_Renderer_GetScaleformSurfaceType

// @f4 0x141d139d0  bsgraphics/win32/BSGraphicsRenderer.cpp:8331
namespace ns_BSGraphics_Renderer_GetScaleformDepthSurfaceType {
struct ID3D11View;
struct Entry {
    void* value;          // 00
    char unk08[0x90];
};

struct Renderer {
    char unk0000[0x1d60];
    Entry entries[1];  // 1d60
    void* GetScaleformDepthSurfaceType(unsigned int i) const;
};

// src: reasoned; the first pointer of 0x98-byte entry i. Name unknown.
void* Renderer::GetScaleformDepthSurfaceType(unsigned int auiTarget) const
{
    return entries[auiTarget].value;
}
}   // namespace ns_BSGraphics_Renderer_GetScaleformDepthSurfaceType

// @f4 0x141d139f0  bsgraphics/win32/BSGraphicsRenderer.cpp:8341
// src: REASONED copies the observed fields in order.
void CopyQword58To0And60To8(const uint64_t* src, uint64_t* dest) {
    dest[0] = src[11];
    dest[1] = src[12];
}

// @f4 0x141d13a10  bsgraphics/win32/BSGraphicsRenderer.cpp:9181
namespace ns_BSGraphics_Renderer_ProcessCommandBuffer {
// src: PC_PDB_2019 0x141d13a10

// Private stand-ins until include/ has the renderer types. Member names are descriptive; bytes whose
// meaning is unknown are named by their offset.


class BSD3DResourceCreator
{
public:
    enum EscalationResourceId
    {
        ESCALATE_VERTEX_INDEX = 0,
        ESCALATE_SHADER_RESOURCE = 1
    };

    void EscalatePriorityForResource(const void* apResource, EscalationResourceId aeId);
    void Flush(ID3D11DeviceContext* apContext);
};

class BSDynamicTriShape;

template <class T>
struct BSTAtomicValue
{
    T Value;
};

namespace BSGraphics
{
    void SetDirtyStates(bool abCompute, bool abForce);

    // a vertex, index or raw buffer streamed in by the resource creator
    struct Buffer
    {
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize;
        unsigned int uiDataSize;
        unsigned int uiRefCount;
        unsigned int SRAcquire;
        unsigned int UAVAcquire;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int DataOffset;
        bool InvalidCpuData;
        bool HeapAllocated;
        volatile bool PendingCopy;  // declared volatile in the game's PDB
    };

    // a structured buffer streamed in by the resource creator
    struct StructuredBuffer
    {
        ID3D11Buffer* pBuffer;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        ID3D11Buffer* pReadBackBuffer;
        ID3D11Query* pQuery;
        BSEventFlag* pRequestEventToWait;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int uiElements;
        unsigned int uiRefCount;
    };

    // a constant buffer that may still be uploading
    struct ConstantBuffer
    {
        ID3D11Buffer* pBuffer;
        uint64_t unk008;
        BSEventFlag* pRequestEvent;
        unsigned int uiPending;
    };

    class DynamicTriShape
    {
    public:
        uint64_t uiVertexDesc;
        Buffer* pVertexBuffer;
    };

    class DynamicTriShapeDrawData
    {
    public:
        ID3D11Buffer* pBuffer;
        unsigned int uiOffset;
    };

    struct Texture
    {
        ID3D11ShaderResourceView* pShaderResourceView;
uint64_t unk008, unk010, unk018, unk020, unk028, unk030;
uint32_t unk038;
        uint8_t ucSamplerIndex;
    };

    struct SamplerSource
    {
uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
uint64_t unk040;
        unsigned int uiConstantCount;
    };

    struct RendererShadowState
    {
        unsigned int uiStateUpdateFlags;
uint32_t unk004;
uint64_t unk008;
uint32_t unk010;
        unsigned int uiVertexShaderState;
        unsigned int uiPixelShaderState;
uint32_t unk01c;
uint64_t unk020;
uint8_t unk028, unk029;
        bool bIndexedDraw;
uint8_t unk02b;
uint32_t unk02c;
uint64_t unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068;
uint64_t unk070, unk078, unk080, unk088, unk090, unk098, unk0a0;
        int iDepthStencilMode;
        int iDepthStencilState;
        unsigned int unk0b0;
        unsigned int uiStencilRef;
        int iRasterCullMode;
        int iRasterState;
        int iRasterFillMode;
        int iRasterDepthBias;
        unsigned int uiBlendState;
uint32_t unk0cc;
uint64_t unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108;
uint64_t unk110, unk118, unk120, unk128, unk130, unk138, spSkinInstance_m_pObject, unk148;
uint64_t unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
uint64_t unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8;
uint64_t unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208;
uint64_t unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248;
uint64_t unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288;
uint64_t unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8;
uint64_t unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308;
uint64_t unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348;
uint64_t unk350, unk358, unk360, unk368, unk370, unk378, unk380, unk388;
uint64_t unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8;
uint64_t unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408;
uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448;
uint64_t unk450, unk458, unk460, unk468, unk470, unk478, unk480, unk488;
uint64_t unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8;
uint64_t unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508;
uint64_t unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588;
uint64_t unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8;
uint64_t unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608;
uint64_t unk610, unk618;
        ID3D11Buffer* pVertexConstantBuffer[3];
        ID3D11Buffer* pPixelConstantBuffer[3];
uint64_t unk650, unk658, unk660, unk668, unk670, unk678;
        uint64_t uiVertexDesc;
        SamplerSource* pSamplerSource;
uint64_t unk690, unk698, unk6a0;
        unsigned int uiTopology;
        unsigned int unk6ac;
    };

    struct Context
    {
        uint64_t unk000;
        ID3D11Buffer* pConstantBufferPool[540];
        ID3D11Buffer* pPixelConstantBuffer;
uint64_t unk10f0, unk10f8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168;
uint64_t unk1170, unk1178, unk1180, unk1188, unk1190, unk1198, unk11a0, unk11a8;
uint64_t unk11b0, unk11b8, unk11c0, unk11c8, unk11d0, unk11d8;
        ID3D11Buffer* pVertexConstantBufferPool[302];
        ID3D11Buffer* pCurrentPixelConstantBuffer;
uint64_t unk1b58, unk1b60, unk1b68;
        RendererShadowState ShadowState;
uint64_t unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298;
uint64_t unk22a0, unk22a8, unk22b0, unk22b8, unk22c0, unk22c8, unk22d0, unk22d8;
uint64_t unk22e0, unk22e8, unk22f0, unk22f8, unk2300, unk2308, unk2310, unk2318;
uint64_t unk2320, unk2328, unk2330, unk2338, unk2340, unk2348, unk2350, unk2358;
uint64_t unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
uint64_t unk23a0, unk23a8, unk23b0, unk23b8, unk23c0, unk23c8, unk23d0, unk23d8;
uint64_t unk23e0, unk23e8, unk23f0, unk23f8, unk2400, unk2408, unk2410, unk2418;
uint64_t unk2420, unk2428, unk2430, unk2438, unk2440, unk2448, unk2450, unk2458;
uint64_t unk2460, unk2468, unk2470, unk2478, unk2480, unk2488, unk2490, unk2498;
uint64_t unk24a0, unk24a8, unk24b0, unk24b8, unk24c0, unk24c8, unk24d0, unk24d8;
uint64_t unk24e0, unk24e8, unk24f0, unk24f8, unk2500, unk2508, unk2510, unk2518;
uint64_t unk2520, unk2528, unk2530, unk2538, unk2540, unk2548, unk2550, unk2558;
uint64_t unk2560, unk2568, unk2570, unk2578, unk2580, unk2588, unk2590, unk2598;
uint64_t unk25a0, unk25a8, unk25b0, unk25b8, unk25c0, unk25c8, unk25d0, unk25d8;
uint64_t unk25e0, unk25e8, unk25f0, unk25f8, unk2600, unk2608, unk2610, unk2618;
uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658;
uint64_t unk2660, unk2668, unk2670, unk2678, unk2680, unk2688, unk2690, unk2698;
uint64_t unk26a0, unk26a8, unk26b0, unk26b8, unk26c0, unk26c8, unk26d0, unk26d8;
uint64_t unk26e0, unk26e8, unk26f0, unk26f8, unk2700, unk2708, unk2710, unk2718;
uint64_t unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798;
uint64_t unk27a0, unk27a8, unk27b0, unk27b8, unk27c0, unk27c8, unk27d0, unk27d8;
uint64_t unk27e0, unk27e8, unk27f0, unk27f8, unk2800, unk2808, unk2810, unk2818;
uint64_t unk2820, unk2828, unk2830, unk2838, unk2840, unk2848, unk2850, unk2858;
uint64_t unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
uint64_t unk28a0, unk28a8, unk28b0, unk28b8, unk28c0, unk28c8, unk28d0, unk28d8;
uint64_t unk28e0, unk28e8, unk28f0, unk28f8, unk2900, unk2908, unk2910, unk2918;
uint64_t unk2920, unk2928, unk2930, unk2938, unk2940, unk2948, unk2950, unk2958;
uint64_t unk2960, unk2968, unk2970, unk2978, unk2980, unk2988, unk2990, unk2998;
uint64_t unk29a0, unk29a8, unk29b0, unk29b8, unk29c0, unk29c8, unk29d0, unk29d8;
uint64_t unk29e0, unk29e8, unk29f0, unk29f8, unk2a00, unk2a08, unk2a10, unk2a18;
uint64_t unk2a20, unk2a28, unk2a30, unk2a38, unk2a40, unk2a48, unk2a50, unk2a58;
uint64_t unk2a60, unk2a68, unk2a70, unk2a78, unk2a80, unk2a88, unk2a90, unk2a98;
uint64_t unk2aa0, unk2aa8, unk2ab0, unk2ab8, unk2ac0, unk2ac8, unk2ad0, unk2ad8;
uint64_t unk2ae0, unk2ae8, unk2af0, unk2af8, unk2b00, unk2b08, unk2b10, unk2b18;
uint64_t unk2b20, unk2b28, unk2b30, unk2b38, unk2b40, unk2b48, unk2b50, unk2b58;
uint64_t unk2b60, unk2b68, unk2b70, unk2b78, unk2b80, unk2b88, unk2b90, unk2b98;
uint64_t unk2ba0, unk2ba8, unk2bb0, unk2bb8, unk2bc0, unk2bc8, unk2bd0, unk2bd8;
uint64_t unk2be0, unk2be8, unk2bf0, unk2bf8, unk2c00, unk2c08, unk2c10, unk2c18;
uint64_t unk2c20, unk2c28, unk2c30, unk2c38, unk2c40, unk2c48, unk2c50, unk2c58;
uint64_t unk2c60, unk2c68, unk2c70, unk2c78, unk2c80, unk2c88, unk2c90, unk2c98;
uint64_t unk2ca0, unk2ca8, unk2cb0, unk2cb8, unk2cc0, unk2cc8, unk2cd0, unk2cd8;
uint64_t unk2ce0, unk2ce8, unk2cf0, unk2cf8, unk2d00, unk2d08, unk2d10, unk2d18;
uint64_t unk2d20, unk2d28, unk2d30, unk2d38, unk2d40, unk2d48, unk2d50, unk2d58;
uint64_t unk2d60, unk2d68, unk2d70, unk2d78, unk2d80, unk2d88, unk2d90, unk2d98;
uint64_t unk2da0, unk2da8, unk2db0, unk2db8, unk2dc0, unk2dc8, unk2dd0, unk2dd8;
uint64_t unk2de0, unk2de8, unk2df0, unk2df8, unk2e00, unk2e08, unk2e10, unk2e18;
uint64_t unk2e20, unk2e28, unk2e30, unk2e38, unk2e40, unk2e48, unk2e50, unk2e58;
uint64_t unk2e60, unk2e68, unk2e70;
        ID3D11Buffer* pCurrentVertexConstantBuffer;
        void* pCurrentVertexConstantData;
    };

    struct RendererData
    {
        RendererShadowState* pShadowState;
        BSD3DResourceCreator* D3DResourceCreator;
    };

    class Renderer
    {
    public:
        void ProcessCommandBuffer(char** apBuffer);
        void* MapDynamicTriShapeDynamicData(BSDynamicTriShape* apShape, DynamicTriShape* apDynamicTriShape, DynamicTriShapeDrawData& arDrawData, unsigned int auiSize);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)(void);
        RendererData Data;
    };

    extern Renderer gRenderer;

    // one texture slot: the texture and its sampler states
    struct TextureCommand
    {
        unsigned int uiSlot;
        Texture** ppTexture;
        ID3D11SamplerState** ppSamplerStates;
    };

    // one buffer bound as a shader resource
    struct BufferCommand
    {
        union
        {
            StructuredBuffer* pStructuredBuffer;
            Buffer* pBuffer;
        };
        uint8_t ucSlot;
        uint8_t ucStage;
        uint8_t ucView;
    };

    // the state shared by all draws of one command
    struct CommandState
    {
        ID3D11InputLayout* pInputLayout;
        Buffer* pVertexBuffer;
        Buffer* pIndexBuffer;
        ConstantBuffer* pPixelConstants;
        ID3D11BlendState* pBlendState;
        unsigned int uiVertexStride;
    };

    // a command header, followed by constant data, texture commands, buffer commands and the state
    struct Command
    {
        unsigned int uiVertexConstantSize;
        uint8_t ucDrawCount;
        uint8_t ucTextureCount;
        uint8_t ucBufferCount;
        uint8_t ucStencilRef;
        unsigned int uiConstantSize;
        int iRasterState;
        int iDepthStencilState;
        unsigned int uiStartIndex[10];
        unsigned int uiIndexCount[10];
        unsigned int unk064;
        BSDynamicTriShape* pDynamicTriShape;
        Buffer* pIndexBuffer;
        uint64_t unk078;
        uint64_t unk080;
        char Data[1];
    };
}

class BSDynamicTriShape
{
public:
    void UnlockDynamicData();

uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
uint64_t spSkinInstance_m_pObject;
    BSGraphics::DynamicTriShape* pDynamicTriShape;
uint64_t unk150, unk158, unk160, unk168;
    unsigned int uiDynamicDataSize;
    unsigned int uiFrameCount;
uint64_t unk178, unk180, unk188, unk190, unk198;
    BSGraphics::DynamicTriShapeDrawData DynamicDrawData;
};

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;   // this thread's device context
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;   // this thread's renderer context
extern BSGraphics::Context* BSGraphics_pDefaultContext;                      // the default renderer context
extern __declspec(thread) uint64_t fscratchS_BSGraphicsRenderer;
extern BSGraphics::RendererData* BSGraphics_pData;                 // the renderer data
extern const float BlendFactor_BSGraphicsRenderer[4];                         // the blend factor
const void* BSDynamicTriShape_LockDynamicDataForRead(BSDynamicTriShape* apShape);                // locks the dynamic data for reading
extern unsigned int BSGraphics_gState_uiFrameCount;                              // the frame counter
extern ID3D11DepthStencilState* BSGraphics_DepthStencilStateObject[][39];
extern ID3D11RasterizerState* BSGraphics_RasterStateObject[][3][9][2];

namespace BSGraphics
{
    // Q14: stand-in for the inline shadow-state accessor
    inline RendererShadowState* GetRendererShadowState()
    {
        Context* pcontext = BSGraphics_pCurContext;
        return pcontext ? &pcontext->ShadowState : &BSGraphics_pDefaultContext->ShadowState;
    }

    void WaitBufferUntilReady(Buffer* apBuffer, ID3D11DeviceContext* apContext);
    void WaitStructuredBufferUntilReady(StructuredBuffer* apBuffer, bool aShouldEscalateRequest);
}

// @f4-second-body 0x141d09810
void BSGraphics::WaitBufferUntilReady(Buffer* apBuffer, ID3D11DeviceContext* apContext)
{
    if (apBuffer)
    {
        if (apBuffer->PendingRequests.Value > 0)
            BSGraphics_pData->D3DResourceCreator->EscalatePriorityForResource(apBuffer, BSD3DResourceCreator::ESCALATE_VERTEX_INDEX);
        while (apBuffer->PendingCopy)
            BSGraphics_pData->D3DResourceCreator->Flush(apContext);
        if (apBuffer->PendingRequests.Value > 0)
            WaitForSingleObjectEx(apBuffer->pRequestEventToWait->hEvent, INFINITE, FALSE);
    }
}

// @f4-second-body 0x141d098d0
void BSGraphics::WaitStructuredBufferUntilReady(StructuredBuffer* apBuffer, bool aShouldEscalateRequest)
{
    if (aShouldEscalateRequest && apBuffer->PendingRequests.Value > 0)
        BSGraphics_pData->D3DResourceCreator->EscalatePriorityForResource(apBuffer, BSD3DResourceCreator::ESCALATE_SHADER_RESOURCE);
    if (apBuffer && apBuffer->PendingRequests.Value > 0)
        WaitForSingleObjectEx(apBuffer->pRequestEventToWait->hEvent, INFINITE, FALSE);
}

void BSGraphics::Renderer::ProcessCommandBuffer(char** apBuffer)
{
    RendererShadowState* pstate = GetRendererShadowState();
    pstate->uiStateUpdateFlags &= ~0x20u;
    SetDirtyStates(false, false);
    if (pstate->uiTopology != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST)
    {
        pstate->uiTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
        BSGraphics_pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    }

    ID3D11Buffer* pbconstants = 0;
    Context* pcontext = BSGraphics_pCurContext;
    unsigned int uiConstantCount = pstate->pSamplerSource->uiConstantCount;
    if (uiConstantCount)
    {
        pcontext->pCurrentVertexConstantBuffer = pcontext->pVertexConstantBufferPool[uiConstantCount];
    }
    else
    {
        pcontext->pCurrentVertexConstantBuffer = 0;
        pcontext->pCurrentVertexConstantData = &fscratchS_BSGraphicsRenderer;
    }
    ID3D11Buffer* pvconstants = pcontext->pCurrentVertexConstantBuffer;

    Command* pcommand = (Command*)*apBuffer;
    if (pcommand->uiConstantSize)
    {
        pbconstants = BSGraphics_pCurContext->pPixelConstantBuffer;
        BSGraphics_pContext->VSSetConstantBuffers(10, 1, &pbconstants);
    }
    BSGraphics_pContext->VSSetConstantBuffers(2, 1, &pvconstants);
    pstate->pVertexConstantBuffer[2] = pvconstants;

    D3D11_MAPPED_SUBRESOURCE mappedData;
    ID3D11SamplerState* plastsampler[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    ID3D11InputLayout* plastlayout = 0;
    ID3D11BlendState* plastblend = 0;
    int iDepthStencilState = pstate->iDepthStencilState;
    int iRasterState = pstate->iRasterState;
    unsigned int uiStencilRef = pstate->uiStencilRef;

    do
    {
        ++apBuffer;
        _mm_prefetch(*apBuffer, _MM_HINT_T0);

        int iCommandRasterState = pcommand->iRasterState;
        unsigned int uiDrawCount = pcommand->ucDrawCount;
        unsigned int uiVertexConstantSize = pcommand->uiVertexConstantSize;
        unsigned int uiTextureCount = pcommand->ucTextureCount;
        unsigned int uiBufferCount = pcommand->ucBufferCount;
        unsigned int uiCommandStencilRef = pcommand->ucStencilRef;
        int iCommandDepthStencilState = pcommand->iDepthStencilState;
        BSDynamicTriShape* pdynamic = pcommand->pDynamicTriShape;

        if (uiDrawCount)
        {
            bool bdraw = false;
            for (unsigned int i = 0; i < uiDrawCount && !bdraw; ++i)
            {
                if (pcommand->uiIndexCount[i] > 0)
                    bdraw = true;
            }
            if (bdraw)
        {
            unsigned int uiConstantSize = pcommand->uiConstantSize;
            char* pconstants = pcommand->Data;
            char* pvertexconstants = pconstants + uiConstantSize;
            // The texture commands are only read here; the device calls below never write the command stream.
            TextureCommand* __restrict ptexture = (TextureCommand*)(pvertexconstants + uiVertexConstantSize);
            BufferCommand* pbuffercommand = (BufferCommand*)(ptexture + uiTextureCount);
            CommandState* pcommandstate = (CommandState*)(pbuffercommand + uiBufferCount);

            if (pbconstants)
            {
                {
                    Context* pcurrent = BSGraphics_pCurContext;
                    pcurrent->pCurrentPixelConstantBuffer = pcurrent->pConstantBufferPool[uiConstantSize >> 5];
                    D3D11_MAPPED_SUBRESOURCE mappedPixel;
                    BSGraphics_pContext->Map(pcurrent->pCurrentPixelConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedPixel);
                    memcpy_s(mappedPixel.pData, uiConstantSize >> 1, pconstants + (uiConstantSize >> 1), uiConstantSize >> 1);
                    if (pcurrent->pCurrentPixelConstantBuffer)
                        BSGraphics_pContext->Unmap(pcurrent->pCurrentPixelConstantBuffer, 0);
                    BSGraphics_pContext->VSSetConstantBuffers(9, 1, &pcurrent->pCurrentPixelConstantBuffer);
                }
                BSGraphics_pContext->Map(pbconstants, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
                memcpy(mappedData.pData, pconstants, uiConstantSize >> 1);
                BSGraphics_pContext->Unmap(pbconstants, 0);
            }

            if (pvconstants)
            {
                BSGraphics_pContext->Map(pvconstants, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
                memcpy(mappedData.pData, pvertexconstants, uiVertexConstantSize);
                BSGraphics_pContext->Unmap(pvconstants, 0);
            }

            ConstantBuffer* ppixelconstants = pcommandstate->pPixelConstants;
            if (ppixelconstants)
            {
                if (ppixelconstants->uiPending > 0)
                    WaitForSingleObjectEx(ppixelconstants->pRequestEvent->hEvent, INFINITE, FALSE);
                BSGraphics_pContext->PSSetConstantBuffers(2, 1, &ppixelconstants->pBuffer);
            }

            for (; ptexture != (TextureCommand*)pbuffercommand; ++ptexture)
            {
                BSGraphics_pContext->PSSetShaderResources(ptexture->uiSlot, 1, &(*ptexture->ppTexture)->pShaderResourceView);
                ID3D11SamplerState* pss = ptexture->ppSamplerStates[(*ptexture->ppTexture)->ucSamplerIndex];
                if (plastsampler[ptexture->uiSlot] != pss)
                {
                    plastsampler[ptexture->uiSlot] = pss;
                    BSGraphics_pContext->PSSetSamplers(ptexture->uiSlot, 1, &pss);
                }
            }

            for (; pbuffercommand != (BufferCommand*)pcommandstate; ++pbuffercommand)
            {
                ID3D11ShaderResourceView** ppview = 0;
                switch (pbuffercommand->ucView)
                {
                case 0:
                {
                    StructuredBuffer* pbuffer = pbuffercommand->pStructuredBuffer;
                    WaitStructuredBufferUntilReady(pbuffer, true);
                    ppview = &pbuffer->pShaderResource;
                    break;
                }
                case 1:
                {
                    Buffer* pbuffer = pbuffercommand->pBuffer;
                    WaitBufferUntilReady(pbuffercommand->pBuffer, BSGraphics_pContext);
                    ppview = &pbuffer->pShaderResource;
                    break;
                }
                }
                switch (pbuffercommand->ucStage)
                {
                case 0:
                    BSGraphics_pContext->VSSetShaderResources(pbuffercommand->ucSlot, 1, ppview);
                    break;
                case 1:
                    BSGraphics_pContext->PSSetShaderResources(pbuffercommand->ucSlot, 1, ppview);
                    break;
                }
            }

            ID3D11BlendState* pblend = pcommandstate->pBlendState;
            if (pblend != plastblend)
            {
                BSGraphics_pContext->OMSetBlendState(pblend, BlendFactor_BSGraphicsRenderer, 0xFFFFFFFF);
                plastblend = pblend;
            }

            if (iCommandRasterState != iRasterState)
            {
                iRasterState = iCommandRasterState;
                BSGraphics_pContext->RSSetState(BSGraphics_RasterStateObject[pstate->iRasterCullMode][iCommandRasterState][pstate->iRasterFillMode][pstate->iRasterDepthBias]);
            }

            if (iCommandDepthStencilState != iDepthStencilState || uiCommandStencilRef != uiStencilRef)
            {
                iDepthStencilState = iCommandDepthStencilState;
                uiStencilRef = uiCommandStencilRef;
                BSGraphics_pContext->OMSetDepthStencilState(BSGraphics_DepthStencilStateObject[pstate->iDepthStencilMode][iCommandDepthStencilState], uiCommandStencilRef);
            }

            if (pdynamic)
            {
                pdynamic->uiFrameCount = BSGraphics_gState_uiFrameCount;
                DynamicTriShape* pshape = pdynamic->pDynamicTriShape;
                DynamicTriShapeDrawData& rdrawdata = pdynamic->DynamicDrawData;
                void* pmapped = gRenderer.MapDynamicTriShapeDynamicData(pdynamic, pshape, rdrawdata, 0);
                unsigned int uiSize = pdynamic->uiDynamicDataSize;
                memcpy_s(pmapped, uiSize, BSDynamicTriShape_LockDynamicDataForRead(pdynamic), uiSize);
                pdynamic->UnlockDynamicData();
                ID3D11Buffer* pdynamicbuffer = rdrawdata.pBuffer;
                BSGraphics_pContext->Unmap(pdynamicbuffer, 0);

                unsigned int uioffsetA[2];
                unsigned int uistride[2];
                ID3D11Buffer* pbuffers[2];
                uistride[0] = (unsigned int)(pshape->uiVertexDesc << 2) & 0x3C;
                uistride[1] = (unsigned int)(pshape->uiVertexDesc >> 2) & 0x3C;
                uioffsetA[0] = pshape->pVertexBuffer->DataOffset;
                uioffsetA[1] = rdrawdata.uiOffset;
                WaitBufferUntilReady(pshape->pVertexBuffer, BSGraphics_pContext);
                pbuffers[0] = pshape->pVertexBuffer->pBuffer;
                pbuffers[1] = pdynamicbuffer;
                BSGraphics_pContext->IASetVertexBuffers(0, 2, pbuffers, uistride, uioffsetA);
            }
            else if (pstate->bIndexedDraw)
            {
                Buffer* pvertexbuffer = pcommandstate->pVertexBuffer;
                WaitBufferUntilReady(pvertexbuffer, BSGraphics_pContext);
                BSGraphics_pContext->IASetVertexBuffers(0, 1, &pvertexbuffer->pBuffer, &pcommandstate->uiVertexStride, &pvertexbuffer->DataOffset);
            }
            else
            {
                BSGraphics_pContext->IASetVertexBuffers(0, 0, 0, 0, 0);
            }

            if (pstate->bIndexedDraw)
            {
                ID3D11InputLayout* playout = pcommandstate->pInputLayout;
                if (playout != plastlayout)
                {
                    plastlayout = playout;
                    BSGraphics_pContext->IASetInputLayout(playout);
                }
                Buffer* pindexbuffer = pcommand->pIndexBuffer;
                if (pindexbuffer)
                {
                    BSGraphics_pContext->IASetIndexBuffer(pindexbuffer->pBuffer, DXGI_FORMAT_R16_UINT, pindexbuffer->DataOffset);
                }
                else
                {
                    pindexbuffer = pcommandstate->pIndexBuffer;
                    WaitBufferUntilReady(pindexbuffer, BSGraphics_pContext);
                    BSGraphics_pContext->IASetIndexBuffer(pindexbuffer->pBuffer, DXGI_FORMAT_R16_UINT, pindexbuffer->DataOffset);
                }
                for (unsigned int i = 0; i < pcommand->ucDrawCount; ++i)
                {
                    if (pcommand->uiIndexCount[i])
                        BSGraphics_pContext->DrawIndexed(pcommand->uiIndexCount[i], pcommand->uiStartIndex[i], 0);
                }
            }
            else
            {
                plastlayout = 0;
                BSGraphics_pContext->IASetIndexBuffer(0, DXGI_FORMAT_UNKNOWN, 0);
                BSGraphics_pContext->IASetInputLayout(0);
                for (unsigned int i = 0; i < pcommand->ucDrawCount; ++i)
                {
                    if (pcommand->uiIndexCount[i])
                        BSGraphics_pContext->Draw(pcommand->uiIndexCount[i], 0);
                }
            }
        }

        }
        pcommand = (Command*)*apBuffer;
    } while (pcommand);

    pstate->uiVertexShaderState = 0xFFFF;
    pstate->uiPixelShaderState = 0xFFFF;
    pstate->uiVertexDesc = 0xFFFFFFFFFFFFFFFFull;
    pstate->pPixelConstantBuffer[2] = 0;
    pstate->uiStateUpdateFlags |= 0x10;
    pstate->iRasterState = iRasterState;
    pstate->iDepthStencilState = iDepthStencilState;
    pstate->uiBlendState = 0;
    pstate->uiStencilRef = uiStencilRef;
}
}   // namespace ns_BSGraphics_Renderer_ProcessCommandBuffer

// @f4 0x141d14410  bsgraphics/win32/BSGraphicsRenderer.cpp:9011
namespace ns_BSGraphics_Renderer_BuildTextureCommandBuffer {
namespace BSGraphics
{
enum TextureAddressMode
{
    TAM_CLAMP = 0
};

enum TextureFilterMode
{
    TFM_POINT = 0
};

struct SamplerState
{
    unsigned char data[0x80];
};

class Texture
{
public:
    Texture();

    void* pRendererData;
    void* pTexture;
    __m128i qField10;
    void* pField20;
    void* pField28;
    void* pField30;
    unsigned int uiField38;
    unsigned int uiField3c;
};

struct CommandBufferTexture
{
    unsigned int uiSlot;
    Texture** ppTexture;
    SamplerState* pSampler;
};

class Renderer_d14410
{
public:
    void BuildTextureCommandBuffer(unsigned int auiSlot, Texture** apTexture, TextureAddressMode aeAddressMode, TextureFilterMode aeFilterMode, CommandBufferTexture* apBuffer);
};
}

extern unsigned int S24_BSGraphicsRenderer;
extern unsigned int BSGraphics_gState_uiFrameCount;
extern BSGraphics::Texture Tex;
extern BSGraphics::Texture* pTex;
extern BSGraphics::SamplerState BSGraphics_SamplerStateObject[][5];

// src: PC_PDB_2019 0x141d14410
void BSGraphics::Renderer_d14410::BuildTextureCommandBuffer(unsigned int auiSlot, Texture** apTexture, TextureAddressMode aeAddressMode, TextureFilterMode aeFilterMode, CommandBufferTexture* apBuffer)
{
    unsigned int guard = S24_BSGraphicsRenderer;
    if (!(guard & 1))
    {
        Tex.pTexture = nullptr;
        S24_BSGraphicsRenderer = guard | 1;
        unsigned int value = BSGraphics_gState_uiFrameCount;
        Tex.pField20 = nullptr;
        Tex.qField10 = _mm_setzero_si128();
        Tex.pField28 = nullptr;
        Tex.pField30 = nullptr;
        Tex.uiField3c = 0;
        Tex.uiField38 = value;
    }
    Tex.pRendererData = nullptr;
    apBuffer->uiSlot = auiSlot;
    if (!apTexture || !*apTexture)
        apTexture = &pTex;
    apBuffer->ppTexture = apTexture;
    apBuffer->pSampler = &BSGraphics_SamplerStateObject[aeAddressMode][aeFilterMode];
}
}   // namespace ns_BSGraphics_Renderer_BuildTextureCommandBuffer

// @f4 0x141d144b0  bsgraphics/win32/BSGraphicsRenderer.cpp:9051
namespace ns_BSGraphics_Renderer_BuildVSStructuredBufferSRCommandBuffer {
struct CommandBufferShaderResource {
    void* pStructuredBuffer;          // 00
    unsigned char Slot;   // 08
    unsigned char Stage;  // 09
    unsigned char BufferType;  // 0a
};

// src: reasoned; fills the result with the kind and value, both flags clear. Name unknown.
void BSGraphics_Renderer_BuildVSStructuredBufferSRCommandBuffer(void* unused, unsigned char aSlot, void* apStructuredBuffer, CommandBufferShaderResource* apBufferSR)
{
    apBufferSR->Slot = aSlot;
    apBufferSR->Stage = 0;
    apBufferSR->BufferType = 0;
    apBufferSR->pStructuredBuffer = apStructuredBuffer;
}
}   // namespace ns_BSGraphics_Renderer_BuildVSStructuredBufferSRCommandBuffer

// @f4 0x141d144d0  bsgraphics/win32/BSGraphicsRenderer.cpp:9062
namespace ns_BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_ByteBuffer {
struct CommandBufferShaderResource {
    void* value;          // 00
    unsigned char kind;   // 08
    unsigned char flagA;  // 09
    unsigned char flagB;  // 0a
};

// src: reasoned; fills the result with the kind and value, the second flag set. Name unknown.
void BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_ByteBuffer(void* unused, unsigned char aSlot, void* apBuffer, CommandBufferShaderResource* apBufferSR)
{
    apBufferSR->kind = aSlot;
    apBufferSR->flagA = 0;
    apBufferSR->flagB = 1;
    apBufferSR->value = apBuffer;
}
}   // namespace ns_BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_ByteBuffer

// @f4 0x141d144f0  bsgraphics/win32/BSGraphicsRenderer.cpp:9072
namespace ns_BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_VertexBuffer {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct VertexBuffer
{
    char pad00[0x28];
    void** event;               // 0x28
    char pad30[0x44 - 0x30];
    uint32_t pending;           // 0x44
};

struct CommandBufferShaderResource
{
    VertexBuffer* source; // 0x00
    uint8_t mode;               // 0x08
    uint8_t flag9;              // 0x09
    uint8_t ready;              // 0x0A
};

// Waits for the source's event while it has pending work, then fills the result.
void BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_VertexBuffer(void* self, uint32_t aSlot, VertexBuffer* apBuffer, CommandBufferShaderResource* apBufferSR)
{
    if (apBuffer && apBuffer->pending > 0)
        WaitForSingleObjectEx(*apBuffer->event, 0xffffffff, 0);
    apBufferSR->mode = (uint8_t)aSlot;
    apBufferSR->flag9 = 0;
    apBufferSR->ready = 1;
    apBufferSR->source = apBuffer;
}
}   // namespace ns_BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_VertexBuffer

// @f4 0x141d14550  bsgraphics/win32/BSGraphicsRenderer.cpp:9084
namespace ns_BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_IndexBuffer {
typedef uint32_t (__stdcall *FUN_WaitForSingleObjectEx_t)(void* handle, uint32_t milliseconds, int alertable);
extern "C" FUN_WaitForSingleObjectEx_t imp_WaitForSingleObjectEx;

struct IndexBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void** unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
};

struct CommandBufferShaderResource {
    IndexBuffer* handle;
    uint8_t unk08;
    uint8_t unk0a;
    uint8_t unk09;
};

extern "C" void BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_IndexBuffer(uint32_t flags, uint32_t aSlot, IndexBuffer* apBuffer, CommandBufferShaderResource* apBufferSR)
{
    if (apBuffer != nullptr && apBuffer->unk44 > 0) {
        void* h = *apBuffer->unk28;
        imp_WaitForSingleObjectEx(h, 0xFFFFFFFF, 0);
    }
    apBufferSR->unk08 = (uint8_t)aSlot;
    apBufferSR->unk09 = 1;
    apBufferSR->unk0a = 0;
    apBufferSR->handle = apBuffer;
}
}   // namespace ns_BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_IndexBuffer

// @f4 0x141d145f0  bsgraphics/win32/BSGraphicsRenderer.cpp:9116
namespace ns_BSGraphics_Renderer_BuildPSBufferSRCommandBuffer_VertexBuffer {
struct VertexBuffer
{
    uint8_t unknown000[0x28];
    void** handle;
    uint8_t unknown030[0x14];
    uint32_t count;
};

struct CommandBufferShaderResource
{
    void* pStructuredBuffer;
    uint8_t Slot;
    uint8_t Stage;
    uint8_t BufferType;
};

void BSGraphics_Renderer_BuildPSBufferSRCommandBuffer_VertexBuffer(uint32_t value, uint32_t aSlot, VertexBuffer* apBuffer, CommandBufferShaderResource* apBufferSR)
{
    if (apBuffer != NULL && apBuffer->count > 0)
    {
        HANDLE handle = *apBuffer->handle;
        WaitForSingleObjectEx(handle, INFINITE, FALSE);
    }
    apBufferSR->Slot = aSlot;
    apBufferSR->Stage = 1;
    apBufferSR->BufferType = 1;
    apBufferSR->pStructuredBuffer = apBuffer;
}
}   // namespace ns_BSGraphics_Renderer_BuildPSBufferSRCommandBuffer_VertexBuffer

// @f4 0x141d14650  bsgraphics/win32/BSGraphicsRenderer.cpp:9128
namespace ns_BSGraphics_Renderer_BuildPSBufferSRCommandBuffer_IndexBuffer {
struct IndexBuffer
{
    uint8_t unknown000[0x28];
    void** handle;
    uint8_t unknown030[0x14];
    uint32_t count;
};

struct CommandBufferShaderResource
{
    void* thread;
    uint8_t flag;
    uint8_t unknown009;
    uint8_t unknown00a;
};

void BSGraphics_Renderer_BuildPSBufferSRCommandBuffer_IndexBuffer(uint32_t value, uint32_t aSlot, IndexBuffer* apBuffer, CommandBufferShaderResource* apBufferSR)
{
    if (apBuffer != NULL && apBuffer->count > 0)
    {
        HANDLE handle = *apBuffer->handle;
        WaitForSingleObjectEx(handle, INFINITE, FALSE);
    }
    apBufferSR->flag = aSlot;
    apBufferSR->unknown009 = 1;
    apBufferSR->unknown00a = 1;
    apBufferSR->thread = apBuffer;
}
}   // namespace ns_BSGraphics_Renderer_BuildPSBufferSRCommandBuffer_IndexBuffer

// @f4 0x141d146b0  bsgraphics/win32/BSGraphicsRenderer.cpp:9136
namespace ns_BSGraphics_Renderer_BuildDrawCommandBuffer {
// src: PC_PDB_2019 0x141d146b0

// Private stand-ins until include/ has the types. Layouts are from the
// 1.10.155 PDB records quoted in the row pack where given; the scatter
// table, context and request layouts below cover only the members this
// function touches and are unproven.

struct ID3D11BlendState;
struct ID3D11InputLayout;

namespace BSCRC32
{
void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int aSeed);
}

template <typename TScatterKeyType, typename TScatterValueType, typename TScatterStorageType>
struct BSTScatterTableEntry
{
    TScatterKeyType key;
    TScatterValueType value;
    BSTScatterTableEntry* pNext;
};

template <typename TScatterKeyType>
struct BSTScatterTableDefaultHashPolicy
{
    static unsigned int Hash(const TScatterKeyType& aKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }
};


template <typename TScatterKeyType, typename TScatterValueType, typename TScatterStorageType, typename TScatterHashPolicyType, typename TScatterHeapAllocatorType, int TScatterTableParam>
struct BSTScatterTableTraits
{
    typedef TScatterKeyType KeyType;
    typedef TScatterValueType ValueType;
    typedef BSTScatterTableEntry<TScatterKeyType, TScatterValueType, TScatterStorageType> EntryType;
};

template <typename TScatterTraitsType>
class BSTScatterTableBase
{
public:
    typedef typename TScatterTraitsType::EntryType EntryType;
    typedef typename TScatterTraitsType::KeyType KeyType;
    typedef typename TScatterTraitsType::ValueType ValueType;

public:
    void Insert(KeyType aHashKey, const KeyType& aKey, const ValueType& aValue);

private:
    void Rehash();

protected:
    uint32_t unknown000;
    uint32_t uiBucketCount;
    uint32_t unknown008;
    uint32_t unknown00c;
    EntryType* pSentinelEntry;
    uint8_t unknown018[8];
    EntryType* pEntries;
};

template <typename TScatterTraitsType>
class BSTScatterTableKernel : public BSTScatterTableBase<TScatterTraitsType>
{
public:
    struct NoOpPreviousValueFunctor
    {
    };

    template <typename TScatterFunctorType>
    bool SetAt(EntryType* apEntries, unsigned int aHash, const KeyType& aKey, const ValueType& aValue, TScatterFunctorType& aFunctor);

    bool GetAt(KeyType aKey, ValueType& aValue)
    {
        const unsigned int uiHash = BSTScatterTableDefaultHashPolicy<KeyType>::Hash(aKey);
        EntryType* pEntry = 0;
        if (this->pEntries)
        {
            EntryType* pBucket = &this->pEntries[(this->uiBucketCount - 1) & uiHash];
            if (pBucket && pBucket->pNext)
            {
                do
                {
                    if (pBucket->key == aKey)
                    {
                        pEntry = pBucket;
                        break;
                    }
                    pBucket = pBucket->pNext;
                } while (pBucket && pBucket != this->pSentinelEntry);
            }
        }
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->value;
        return bFound;
    }

};

template <typename TScatterTraitsType>
inline void BSTScatterTableBase<TScatterTraitsType>::Insert(KeyType aHashKey, const KeyType& aKey, const ValueType& aValue)
{
    typedef BSTScatterTableKernel<TScatterTraitsType> KernelType;
    KernelType* pKernel = static_cast<KernelType*>(this);
    const unsigned int uiHash = BSTScatterTableDefaultHashPolicy<KeyType>::Hash(aHashKey);
    typename KernelType::NoOpPreviousValueFunctor functor;
    bool bInserted = pKernel->SetAt<typename KernelType::NoOpPreviousValueFunctor>(pEntries, uiHash, aKey, aValue, functor);
    while (!bInserted)
    {
        Rehash();
        bInserted = pKernel->SetAt<typename KernelType::NoOpPreviousValueFunctor>(pEntries, uiHash, aKey, aValue, functor);
    }
}

namespace BSGraphics
{
struct ImmutableConstantBuffer;
}

class BSD3DResourceCreator
{
public:
    struct BufferCreationRequest
    {
        uint8_t unknown000[8];
        uint32_t unknown008;
        uint32_t unknown00c;
        uint8_t unknown010[8];
    };

    BSGraphics::ImmutableConstantBuffer* AddImmutableConstantBufferToCreate(const BufferCreationRequest& aRequest, const void* apData);
};

namespace BSGraphics
{
struct ImmutableConstantBuffer;

class VertexBuffer
{
public:
    uint8_t unknown000[0x38];
    long unknown038;
};

class IndexBuffer
{
public:
    uint8_t unknown000[0x38];
    long unknown038;
};

// src: PDB 1.10.155 (member offsets)
class TriShape
{
public:
    unsigned __int64 uiVertexDesc;
    VertexBuffer* pVB;
    IndexBuffer* pIB;
    uint8_t unknown018[8];
};

// src: PDB 1.10.155 (member offset)
class VertexShader
{
public:
    uint8_t unknown000[0x60];
    unsigned __int64 uiShaderDesc;
    uint8_t unknown068[0x20];
};

enum AlphaBlendMode
{
};

enum AlphaBlendWriteMode
{
};

// src: PDB 1.10.155 (member offsets)
struct CommandBufferPlatform
{
    ID3D11InputLayout* pIl;
    VertexBuffer* pVb;
    IndexBuffer* pIb;
    ImmutableConstantBuffer* pPSPerGeometryConstants;
    ID3D11BlendState* pBlend;
    unsigned int uiStride;
    uint32_t unknown02c;
};

struct RendererShadowState
{
    uint8_t unknown000[0x688];
    VertexShader* pVertexShader;
};

typedef BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout*, BSTScatterTableDefaultKVStorage> >, 8> InputLayoutScatterTraits;
typedef BSTScatterTableKernel<InputLayoutScatterTraits> InputLayoutScatterTable;

// src: PDB 1.10.155 (the shadow state member at this offset)
class Context
{
public:
    uint8_t unknown0000[0x1B70];
    RendererShadowState ShadowState;
    uint8_t unknown2200[0xDB8];
    InputLayoutScatterTable InputLayoutCache;
};

struct RendererData
{
    uint8_t unknown000[8];
    BSD3DResourceCreator* D3DResourceCreator;
    uint8_t unknown010[0x25b0];
};

// src: PDB 1.10.155 (members and size)
class Renderer
{
public:
    void BuildDrawCommandBuffer(TriShape* apTrishape, CommandBufferPlatform* apBuffer, VertexShader* apVShader, AlphaBlendMode aeAlphaBlendMode, AlphaBlendWriteMode aeWriteMode, const char* apVertexConstantBuffer, unsigned int aVertexConstantBufferSize, const char* apPixelConstantBuffer, unsigned int aPixelConstantBufferSize, unsigned int aBoneSize);

    bool bSkipNextPresent;
    uint8_t unknown001[0x7];
    void (*ResetRenderTargets)(void);
    RendererData Data;
};

ID3D11InputLayout* CreateInputLayout(unsigned __int64 aVertexDesc);

}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext; // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)
extern CRITICAL_SECTION BSGraphics_InputLayoutLock;
extern ID3D11BlendState* BSGraphics_AlphaBlendStateObject[];

namespace BSGraphics
{

// The renderer state of this thread's context, else of the default context.
inline RendererShadowState& GetRendererShadowState()
{
    Context* pcontext = BSGraphics_pCurContext;
    return pcontext ? pcontext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
}
}

namespace BSGraphics
{

// src: PC_PDB_2019 0x141d146b0
void Renderer::BuildDrawCommandBuffer(TriShape* apTrishape, CommandBufferPlatform* apBuffer, VertexShader* apVShader, AlphaBlendMode aeAlphaBlendMode, AlphaBlendWriteMode aeWriteMode, const char* apVertexConstantBuffer, unsigned int aVertexConstantBufferSize, const char* apPixelConstantBuffer, unsigned int aPixelConstantBufferSize, unsigned int aBoneSize)
{
    Context* pContext = BSGraphics_pCurContext;
    ID3D11InputLayout* pinputlayout;
    // Q14: register copy of the masked vertex descriptor used across the lock, while uivertexdesc backs SetAt's const-ref key
    unsigned __int64 uiKey = apTrishape->uiVertexDesc & apVShader->uiShaderDesc;
    unsigned __int64 uivertexdesc = uiKey;
    BSD3DResourceCreator::BufferCreationRequest request;
    ID3D11InputLayout* pLayout;

    EnterCriticalSection(&BSGraphics_InputLayoutLock);

    InputLayoutScatterTable& inputLayoutCache = pContext->InputLayoutCache;

    if (inputLayoutCache.GetAt(uiKey, pinputlayout))
    {
        pLayout = pinputlayout;
    }
    else
    {
        RendererShadowState& shadowState = GetRendererShadowState();
        VertexShader* pPreviousVertexShader = shadowState.pVertexShader; // Q14: the shadow state's previous vertex shader, restored after the insertion (the PDB lists no such local)
        shadowState.pVertexShader = apVShader;
        pLayout = CreateInputLayout(uiKey);
        pinputlayout = pLayout;
        inputLayoutCache.Insert(uiKey, uivertexdesc, pinputlayout);
        shadowState.pVertexShader = pPreviousVertexShader;
    }

    LeaveCriticalSection(&BSGraphics_InputLayoutLock);

    ID3D11BlendState* pBlend = BSGraphics_AlphaBlendStateObject[aeAlphaBlendMode * 26 + aeWriteMode];
    apBuffer->pIl = pLayout;
    apBuffer->pBlend = pBlend;
    apBuffer->pVb = apTrishape->pVB;
    apBuffer->pIb = apTrishape->pIB;
    InterlockedIncrement(&apTrishape->pIB->unknown038);
    InterlockedIncrement(&apTrishape->pVB->unknown038);
    apBuffer->uiStride = (unsigned int)((uivertexdesc << 2) & 0x3Cui64);

    if (apPixelConstantBuffer && aPixelConstantBufferSize)
    {
        request.unknown00c = aPixelConstantBufferSize;
        request.unknown008 = 3;
        apBuffer->pPSPerGeometryConstants = Data.D3DResourceCreator->AddImmutableConstantBufferToCreate(request, apPixelConstantBuffer);
    }
    else
    {
        apBuffer->pPSPerGeometryConstants = 0;
    }
}
}
}   // namespace ns_BSGraphics_Renderer_BuildDrawCommandBuffer

// @f4 0x141d14910  bsgraphics/win32/BSGraphicsRenderer.cpp:9455
namespace ns_BSGraphics_Renderer_CleanupCommandBuffer {
class BSEventFlag;

namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize;
        LONG uiRefCount;
        unsigned int SRAcquire, UAVAcquire, PendingRequests, DataOffset;
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    struct ImmutableConstantBuffer
    {
        char unk00[0x1c];
        LONG uiRefCount;
    };

    struct CommandBufferPlatform
    {
        void* inputLayout;
        VertexBuffer* vertexBuffer;
        IndexBuffer* indexBuffer;
        ImmutableConstantBuffer* constantBuffer;
    };

    struct CommandHeader
    {
        unsigned int dataSize;
        unsigned char unk04, textureCount, shaderResourceCount, unk07;
        unsigned int dataOffset;
        char unk0C[0x88 - 0xc];
    };

    struct CommandBufferTexture { char data[24]; };
    struct CommandBufferShaderResource { char data[16]; };
}

class BSD3DResourceCreator
{
public:
    void AddBufferToRelease(BSGraphics::Buffer* __restrict);
    void AddImmutableConstantBufferToRelease(BSGraphics::ImmutableConstantBuffer* __restrict);
};

namespace BSGraphics
{
    class Renderer
    {
    public:
        void CleanupCommandBuffer(char* apBuffer);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        struct {
            void* shadowState;
            BSD3DResourceCreator* resourceCreator;
        } Data;
    };
}

// src: PC_PDB_2019 0x141d14910
void BSGraphics::Renderer::CleanupCommandBuffer(char* apBuffer)
{
    CommandHeader* header = reinterpret_cast<CommandHeader*>(apBuffer);
    const size_t resourcesSize = sizeof(CommandBufferTexture) * header->textureCount +
                                 sizeof(CommandBufferShaderResource) * header->shaderResourceCount;
    CommandBufferPlatform* platform = reinterpret_cast<CommandBufferPlatform*>(
        apBuffer + header->dataOffset + resourcesSize + header->dataSize + sizeof(CommandHeader));
    Buffer* vertices = platform->vertexBuffer;
    if (vertices && !InterlockedDecrement(&vertices->uiRefCount))
        Data.resourceCreator->AddBufferToRelease(vertices);
    Buffer* indices = platform->indexBuffer;
    if (indices && !InterlockedDecrement(&indices->uiRefCount))
        Data.resourceCreator->AddBufferToRelease(indices);
    if (platform->constantBuffer && !InterlockedDecrement(&platform->constantBuffer->uiRefCount))
        Data.resourceCreator->AddImmutableConstantBufferToRelease(platform->constantBuffer);
}
}   // namespace ns_BSGraphics_Renderer_CleanupCommandBuffer

// @f4 0x141d149c0  bsgraphics/win32/BSGraphicsRenderer.cpp:10863
namespace ns_BSGraphics_Renderer_BuildDynamicTriShapeData {
extern __declspec(thread) unsigned int etMemContextS;
extern __declspec(thread) unsigned char BSD3DResourceCreator_bCreateBypassHeap;

// Sets the thread's memory context and puts the old one back.
class MemoryContextScope
{
public:
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

struct BufferCreationRequest
{
    unsigned char pad[8];
    unsigned int TypeToCreate;
    unsigned int DataSize;
    unsigned char bBypassHeap;
};

void* BSD3DResourceCreator_AddBufferToCreate(void* creator, const BufferCreationRequest& request, void* data);

namespace BSGraphics
{
    struct DynamicTriShapeData { void* pVB; unsigned int DataStride; };
    class Renderer {};
}

// src: PC_PDB_2019 0x141d149c0
void BSGraphics_Renderer_BuildDynamicTriShapeData(BSGraphics::Renderer* self, BSGraphics::DynamicTriShapeData& arDynTriShapeData, unsigned int aDynamicDataSize)
{
    MemoryContextScope tempMemContext27(0x28);

    unsigned int stride = (aDynamicDataSize + 15) & ~15u;
    arDynTriShapeData.DataStride = stride;

    unsigned int scaled = stride * 5;
    BufferCreationRequest bufferCreationRequest;
    bufferCreationRequest.TypeToCreate = 4;
    bufferCreationRequest.DataSize = scaled;
    bufferCreationRequest.bBypassHeap = BSD3DResourceCreator_bCreateBypassHeap;

    arDynTriShapeData.pVB = BSD3DResourceCreator_AddBufferToCreate(*(void**)(self + 0x18), bufferCreationRequest, nullptr);

}
}   // namespace ns_BSGraphics_Renderer_BuildDynamicTriShapeData

// @f4 0x141d14a60  bsgraphics/win32/BSGraphicsRenderer.cpp:10884
namespace ns_BSGraphics_Renderer_CleanupDynamicTriShapeData {
// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSGraphics
{
    class Buffer
    {
    public:
        char unk00[0x38];
        volatile long uiRefCount;  // 38
    };

    struct DynamicTriShapeData
    {
        Buffer* pVertexBuffer;
    };

    class Renderer
    {
    public:
        void CleanupDynamicTriShapeData(DynamicTriShapeData& arDynTriShapeData);
    };
}

class BSD3DResourceCreator
{
public:
    void AddBufferToRelease(BSGraphics::Buffer* __restrict apBuffer);
};

extern BSD3DResourceCreator* BSGraphics_gRenderer_Data_D3DResourceCreator;

// src: function signature from the pack
void BSGraphics::Renderer::CleanupDynamicTriShapeData(DynamicTriShapeData& arDynTriShapeData)
{
    MemoryContextScope tempMemContext28(0x28);
    Buffer* pBuffer = arDynTriShapeData.pVertexBuffer;
    if (pBuffer)
    {
        if (_InterlockedDecrement(&pBuffer->uiRefCount) == 0)
            BSGraphics_gRenderer_Data_D3DResourceCreator->AddBufferToRelease(pBuffer);
        arDynTriShapeData.pVertexBuffer = 0;
    }
}
}   // namespace ns_BSGraphics_Renderer_CleanupDynamicTriShapeData

// @f4 0x141d14ae0  bsgraphics/win32/BSGraphicsRenderer.cpp:8817
namespace ns_BSGraphics_Renderer_CreateContext {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern char MemoryManager_Instance_cbuffer[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
}

struct ID3D11DeviceContext;

struct ID3D11Device {
    virtual void vfn00() = 0;
    virtual void vfn01() = 0;
    virtual void vfn02() = 0;
    virtual void vfn03() = 0;
    virtual void vfn04() = 0;
    virtual void vfn05() = 0;
    virtual void vfn06() = 0;
    virtual void vfn07() = 0;
    virtual void vfn08() = 0;
    virtual void vfn09() = 0;
    virtual void vfn10() = 0;
    virtual void vfn11() = 0;
    virtual void vfn12() = 0;
    virtual void vfn13() = 0;
    virtual void vfn14() = 0;
    virtual void vfn15() = 0;
    virtual void vfn16() = 0;
    virtual void vfn17() = 0;
    virtual void vfn18() = 0;
    virtual void vfn19() = 0;
    virtual void vfn20() = 0;
    virtual void vfn21() = 0;
    virtual void vfn22() = 0;
    virtual void vfn23() = 0;
    virtual void vfn24() = 0;
    virtual void vfn25() = 0;
    virtual void vfn26() = 0;
    virtual int32_t CreateDeferredContext(uint32_t aContextFlags, ID3D11DeviceContext** ppDeferredContext) = 0;
};

extern ID3D11Device* BSGraphics_pDevice;

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apInitFence);
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t aSize, uint32_t aAlignment, bool aAligned);
};

struct ScopedContextGuard {
    uint32_t uiPrevContext;

    ScopedContextGuard(uint32_t aNewContext) {
        uiPrevContext = etMemContextS;
        etMemContextS = aNewContext;
    }

    ~ScopedContextGuard() {
        etMemContextS = uiPrevContext;
    }
};

namespace BSGraphics {
    class Context {
    public:
        Context() throw();

        static void* operator new(size_t aSize) {
            return MemoryManager::GetSingleton()->Allocate(aSize, 0, false);
        }

        ID3D11DeviceContext* pDeferredContext;
        uint8_t pad08[12272 - 8];
    };

    void CreateDynamicGeometryBuffer(Context* apContext);
    void CreateConstantBuffers(Context* apContext);

    class Renderer {
    public:
        Context* CreateContext(bool aCreateDeferredContext, bool aCreateComputeContext, bool aCreateAsyncComputeDeviceContext, unsigned __int64 aDynamicBufferHeapSize, bool aUseFastSemantics);
    };
}

// src: PC_PDB_2019 0x141d14ae0
BSGraphics::Context* BSGraphics::Renderer::CreateContext(bool aCreateDeferredContext, bool aCreateComputeContext, bool aCreateAsyncComputeDeviceContext, unsigned __int64 aDynamicBufferHeapSize, bool aUseFastSemantics) {
    (void)aCreateComputeContext;
    (void)aCreateAsyncComputeDeviceContext;
    (void)aDynamicBufferHeapSize;
    (void)aUseFastSemantics;

    ScopedContextGuard tempMemContext26(0x18);

    BSGraphics::Context* pContext = new BSGraphics::Context();

    if (aCreateDeferredContext) {
        BSGraphics_pDevice->CreateDeferredContext(0, &pContext->pDeferredContext);
    }

    BSGraphics::CreateDynamicGeometryBuffer(pContext);
    BSGraphics::CreateConstantBuffers(pContext);
    return pContext;
}
}   // namespace ns_BSGraphics_Renderer_CreateContext

// @f4 0x141d14bc0  bsgraphics/win32/BSGraphicsRenderer.cpp:8850
namespace ns_BSGraphics_Renderer_DestroyContext {
// src: PC_PDB_2019 0x141d14bc0
namespace BSGraphics
{
    // Reference-counted device object: the interface method at vtable slot 2 drops one reference.
    struct IRefCounted
    {
        virtual void QueryInterface() = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
    };

    struct ID3D11DeviceContext : IRefCounted
    {
    };

    struct ID3D11Buffer : IRefCounted
    {
    };

    struct ID3D11Query : IRefCounted
    {
    };

    struct ConstantGroup
    {
        ID3D11Buffer* pBuffers[4];
    };

    struct RendererShadowState
    {
        ID3D11Buffer* pUnk00[290];
    };

    // One bucket of the input-layout scatter table.
    struct InputLayoutEntry
    {
        unsigned int uiCRC;
        unsigned int uiUnk04;
        IRefCounted* pLayout;
        void* pInUse;
    };

    struct InputLayoutMap
    {
        unsigned int uiUnk00;
        unsigned int uiUnk04;
        unsigned int uiUnk08;
        unsigned int uiSize;
        unsigned int uiUnk10;
        unsigned int uiUnk14;
        unsigned int uiUnk18;
        unsigned int uiUnk1C;
        unsigned int uiUnk20;
        unsigned int uiUnk24;
        InputLayoutEntry* pEntries;
    };

    class Context
    {
    public:
        ID3D11DeviceContext* pDeferredContext;
        ID3D11Buffer* ShaderConstantBuffer[541];
        ID3D11Buffer* VertexShaderConstantBufferTechnique[20];
        ID3D11Buffer* VertexShaderConstantBufferMaterial[10];
        ID3D11Buffer* VertexShaderConstantBufferGeometry[28];
        ID3D11Buffer* HullShaderConstantBufferTechnique[20];
        ID3D11Buffer* HullShaderConstantBufferMaterial[10];
        ID3D11Buffer* HullShaderConstantBufferGeometry[20];
        ID3D11Buffer* DomainShaderConstantBufferTechnique[20];
        ID3D11Buffer* DomainShaderConstantBufferMaterial[10];
        ID3D11Buffer* DomainShaderConstantBufferGeometry[20];
        ID3D11Buffer* PixelShaderConstantBufferTechnique[36];
        ID3D11Buffer* PixelShaderConstantBufferMaterial[20];
        ID3D11Buffer* PixelShaderConstantBufferGeometry[40];
        ID3D11Buffer* ComputeShaderConstantBufferTechnique[20];
        ID3D11Buffer* ComputeShaderConstantBufferMaterial[20];
        ID3D11Buffer* ComputeShaderConstantBufferGeometry[34];
        ID3D11Buffer* AlphaTestConstantBuffer;
        ID3D11Buffer* PerFrameConstantBuffer;
        ID3D11Buffer* ComputeConstantBuffer;
        ID3D11Buffer* InstanceTransformConstantBuffer;
        ConstantGroup MiscConstantGroup;
        RendererShadowState ShadowState;
        RendererShadowState LastDrawCallShadowState;
        ID3D11Buffer* pDynamicVertexBuffer[8];
        ID3D11Query* pDynamicVertexBufferAvailQuery[8];
        int bDynamicVertexBufferAvail[8];
        unsigned int uiCurrentDynamicVertexBuffer;
        unsigned int uiCurrentDynamicVertexBufferOffset;
        ID3D11Buffer* pSharedParticleIndexBuffer;
        ID3D11Buffer* pSharedParticleStaticBuffer;
        ID3D11Buffer* VertexConstantBuffersA[9];
        ID3D11Buffer* PixelConstantBuffersA[9];
        ID3D11Buffer* DomainConstantBuffersA[9];
        ID3D11Buffer* HullConstantBuffersA[9];
        ID3D11Buffer* ComputeConstantBuffersA[9];
        InputLayoutMap InputLayoutMap;
        ID3D11Buffer* pParticleShaderInputLayout;
    };

    extern "C" void BSGraphics_DestroyConstantBuffers(Context* apContext);

    class Renderer
    {
    public:
        void DestroyContext(Context* apContext);
    };
}

void BSGraphics::Renderer::DestroyContext(BSGraphics::Context* apContext)
{
    if (apContext->pDeferredContext)
    {
        apContext->pDeferredContext->Release();
        apContext->pDeferredContext = 0;
    }

    BSGraphics_DestroyConstantBuffers(apContext);

    for (unsigned int i = 0; i < 8; i++)
        apContext->pDynamicVertexBuffer[i]->Release();

    apContext->pSharedParticleIndexBuffer->Release();
    apContext->pSharedParticleStaticBuffer->Release();

    BSGraphics::InputLayoutMap* pMap = &apContext->InputLayoutMap;
    BSGraphics::InputLayoutEntry* pEntries = pMap->pEntries;

    if (pEntries)
    {
        unsigned int uiCount = pMap->uiSize;

        while (uiCount--)
        {
            if (pEntries->pInUse)
            {
                pEntries->pLayout->Release();
                pEntries->pInUse = 0;
            }

            pEntries++;
        }
    }
    else
    {
        pMap->uiSize = 0;
    }

    pMap->uiUnk10 = pMap->uiSize;
    pMap->uiUnk14 = pMap->uiSize;

    if (apContext->pParticleShaderInputLayout)
        apContext->pParticleShaderInputLayout->Release();
}
}   // namespace ns_BSGraphics_Renderer_DestroyContext

// @f4 0x141d14cb0  bsgraphics/win32/BSGraphicsRenderer.cpp:8882
namespace ns_BSGraphics_Renderer_SetContext {
struct ID3D11DeviceContext;

namespace BSGraphics {
	class Context {
	public:
		ID3D11DeviceContext* pDeferredContext;   // 0x00
	};

	class Renderer {
	public:
		void SetContext(Context* apContext);
	};
}

extern BSGraphics::Context* BSGraphics_pDefaultContext;           // default context
extern ID3D11DeviceContext* BSGraphics_pMainContext;           // immediate device context
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d14cb0
void BSGraphics::Renderer::SetContext(Context* apContext)
{
	Context* ctx = apContext ? apContext : BSGraphics_pDefaultContext;
	BSGraphics_pCurContext = ctx;
	BSGraphics_pContext = ctx->pDeferredContext ? ctx->pDeferredContext : BSGraphics_pMainContext;
}
}   // namespace ns_BSGraphics_Renderer_SetContext

// @f4 0x141d14d00  bsgraphics/win32/BSGraphicsRenderer.cpp:7858
extern "C" {
    unsigned int BSGraphics_MakeSRGB(unsigned int fmt);
}

struct FormatDesc {
    char unk00[5];
    unsigned char fmt;
};

// src: PC_PDB_2019 0x141d14d00
void LocalFn(FormatDesc* desc, bool srgb) {
    int f = desc->fmt;
    if (srgb) {
        f = (int)BSGraphics_MakeSRGB((unsigned int)f);
    } else {
        switch (f) {
        case 0x1d: f = 0x1c; break;
        case 0x48: f = 0x47; break;
        case 0x4b: f = 0x4a; break;
        case 0x4e: f = 0x4d; break;
        case 0x5b: f = 0x57; break;
        case 0x5d: f = 0x58; break;
        case 0x63: f = 0x62; break;
        default: break;
        }
    }
    desc->fmt = (unsigned char)f;
}

// @f4 0x141d14e40  bsgraphics/win32/BSGraphicsRenderer.cpp:4824
namespace ns_BSGraphics_Renderer_IsBufferWritePending {
// An object with a pointer at +0x20.
struct StructuredBuffer
{
	void* pBuffer;      // 00
	void* pShaderResource;      // 08
	void* pUnorderedAccess;      // 10
	void* pReadBackBuffer;      // 18
	void* pQuery;  // 20
};

// True when the object holds a pointer at +0x20. The first argument is not read.
bool BSGraphics_Renderer_IsBufferWritePending(void* a_unused, const StructuredBuffer* arStructuredBuffer)
{
	return arStructuredBuffer->pQuery != 0;
}
}   // namespace ns_BSGraphics_Renderer_IsBufferWritePending

// @f4 0x141d14e50  bsgraphics/win32/BSGraphicsRenderer.cpp:3049
namespace ns_BSGraphics_Renderer_CreateRenderTarget {
// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

namespace BSTLocklessQueue
{
    template <class T, unsigned int SIZE, unsigned int FLAGS>
    class PtrMultiProdCons
    {
    public:
        void Add(T* apItem);
        T* Next();
    private:
        char cData[0xa00];
    };
}

extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0> FreeRenderTargets_Queued_QueueA_0;   // the render target indices given back
extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0> FreeRenderTargets_Free_QueueA_0;   // the emptied index holders
extern long RenderTargetCount;                           // the next new render target index
extern ID3D11Device* BSGraphics_pDevice;                  // the device

namespace BSGraphics
{
    // src: PC_PDB_2019 (RenderTargetProperties: size, format, the copy/unordered-access/mip flags, the mip level and
    // the render target whose texture a mip view uses)
    struct RenderTargetProperties
    {
        unsigned int uiWidth;              // 0x00
        unsigned int uiHeight;             // 0x04
        DXGI_FORMAT eFormat;               // 0x08
        unsigned int uiClearColor;         // 0x0c
        bool bCopyable;                    // 0x10
        bool bSupportUnorderedAccess;      // 0x11
        bool bAllowMipGeneration;          // 0x12
        int iMipLevel;                     // 0x14
        unsigned int uiTextureTarget;      // 0x18
    };

    // src: PC_PDB_2019 (RenderTarget, 0x30 bytes: its texture and copy, and their views)
    struct RenderTarget
    {
        ID3D11Texture2D* pTexture;                 // 0x00
        ID3D11Texture2D* pCopyTexture;             // 0x08
        ID3D11RenderTargetView* pRTView;           // 0x10
        ID3D11ShaderResourceView* pSRView;         // 0x18
        ID3D11ShaderResourceView* pCopySRView;     // 0x20
        ID3D11UnorderedAccessView* pUAView;        // 0x28
    };

    class Renderer
    {
    protected:
        unsigned int CreateRenderTarget(int aId, const wchar_t* apName, const RenderTargetProperties& aProperties);

    public:
        char cData[0xa68];
        RenderTarget pRenderTargets[1];   // 0xa68
    };
}

// Creates a render target: a new texture with its views, or views on one mip level of another target's texture.
// Returns the index the target was given.
// src: PC_PDB_2019 0x141d14e50
unsigned int BSGraphics::Renderer::CreateRenderTarget(int aId, const wchar_t* apName, const RenderTargetProperties& aProperties)
{
    ScopedMemoryContext tempMemContext23(0x25);
    unsigned int uiIndex;
    unsigned int* pFreeIndex = FreeRenderTargets_Queued_QueueA_0.Next();
    if (pFreeIndex)
    {
        uiIndex = *pFreeIndex;
        FreeRenderTargets_Free_QueueA_0.Add(pFreeIndex);
    }
    else
    {
        uiIndex = _InterlockedIncrement(&RenderTargetCount) - 1;
    }

    if (aProperties.iMipLevel == -1)
    {
        D3D11_TEXTURE2D_DESC desc;
        desc.Width = aProperties.uiWidth;
        desc.Height = aProperties.uiHeight;
        desc.MipLevels = !aProperties.bAllowMipGeneration;
        desc.ArraySize = 1;
        desc.Format = aProperties.eFormat;
        desc.SampleDesc.Count = 1;
        desc.SampleDesc.Quality = 0;
        desc.Usage = D3D11_USAGE_DEFAULT;
        desc.BindFlags = aProperties.bSupportUnorderedAccess
            ? D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET | D3D11_BIND_UNORDERED_ACCESS
            : D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = 0;
        if (aProperties.bAllowMipGeneration)
            desc.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
        BSGraphics_pDevice->CreateTexture2D(&desc, 0, &pRenderTargets[uiIndex].pTexture);
        BSGraphics_pDevice->CreateRenderTargetView(pRenderTargets[uiIndex].pTexture, 0, &pRenderTargets[uiIndex].pRTView);
        BSGraphics_pDevice->CreateShaderResourceView(pRenderTargets[uiIndex].pTexture, 0, &pRenderTargets[uiIndex].pSRView);
        if (aProperties.bSupportUnorderedAccess)
            BSGraphics_pDevice->CreateUnorderedAccessView(pRenderTargets[uiIndex].pTexture, 0, &pRenderTargets[uiIndex].pUAView);
        if (aProperties.bCopyable)
        {
            desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
            BSGraphics_pDevice->CreateTexture2D(&desc, 0, &pRenderTargets[uiIndex].pCopyTexture);
            BSGraphics_pDevice->CreateShaderResourceView(pRenderTargets[uiIndex].pCopyTexture, 0, &pRenderTargets[uiIndex].pCopySRView);
        }
    }
    else
    {
        D3D11_RENDER_TARGET_VIEW_DESC rtvDesc = {};
        rtvDesc.Format = aProperties.eFormat;
        rtvDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
        rtvDesc.Texture2D.MipSlice = aProperties.iMipLevel;
        BSGraphics_pDevice->CreateRenderTargetView(pRenderTargets[aProperties.uiTextureTarget].pTexture, &rtvDesc, &pRenderTargets[uiIndex].pRTView);

        D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
        srvDesc.Format = aProperties.eFormat;
        srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
        srvDesc.Texture2D.MipLevels = 1;
        srvDesc.Texture2D.MostDetailedMip = aProperties.iMipLevel;
        BSGraphics_pDevice->CreateShaderResourceView(pRenderTargets[aProperties.uiTextureTarget].pTexture, &srvDesc, &pRenderTargets[uiIndex].pSRView);

        if (aProperties.bSupportUnorderedAccess)
        {
            D3D11_UNORDERED_ACCESS_VIEW_DESC uavDesc = {};
            uavDesc.Format = aProperties.eFormat;
            uavDesc.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE2D;
            uavDesc.Texture2D.MipSlice = aProperties.iMipLevel;
            BSGraphics_pDevice->CreateUnorderedAccessView(pRenderTargets[aProperties.uiTextureTarget].pTexture, &uavDesc, &pRenderTargets[uiIndex].pUAView);
        }
    }
    return uiIndex;
}
}   // namespace ns_BSGraphics_Renderer_CreateRenderTarget

// @f4 0x141d15160  bsgraphics/win32/BSGraphicsRenderer.cpp:3181
namespace ns_BSGraphics_Renderer_CreateDepthStencilTarget {
class BSD3DResourceCreator;
namespace BSTLocklessQueue
{
    template <class T, int Capacity, int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
    };
}
extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 32, 0> FreeDepthStencilTargets_Queued_QueueA_0, FreeDepthStencilTargets_Free_QueueA_0;
extern volatile long DepthStencilTargetCount;
extern __declspec(thread) unsigned int etMemContextS;
extern ID3D11Device* BSGraphics_pDevice;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
private:
    unsigned int previous;
};
namespace BSGraphics
{
    struct RendererShadowState;
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    struct DepthStencilTargetProperties
    {
        unsigned int uiWidth, uiHeight, uiArraySize, uiMultiSample;
        int iAlias;
        bool bSampleable, bHTILE, Stencil, Use16BitsDepth;
    };
    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
    };


    class Renderer
    {
    public:
    protected:
        unsigned int CreateDepthStencilTarget(int aId, const wchar_t* apName, const DepthStencilTargetProperties& aProperties);
    public:
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d15160
unsigned int BSGraphics::Renderer::CreateDepthStencilTarget(int aId, const wchar_t* apName,
                                                           const DepthStencilTargetProperties& aProperties)
{
    MemoryContextScope tempMemContext24(0x25);
    unsigned int index;
    unsigned int* entry = FreeDepthStencilTargets_Queued_QueueA_0.Next();
    if (entry) {
        index = *entry;
        FreeDepthStencilTargets_Free_QueueA_0.Add(entry);
    } else {
        index = InterlockedExchangeAdd(&DepthStencilTargetCount, 1);
    }

    DXGI_FORMAT textureFormat, viewFormat, sampleFormat;
    if (aProperties.Use16BitsDepth) {
        textureFormat = aProperties.Stencil ? DXGI_FORMAT_R24G8_TYPELESS : DXGI_FORMAT_R16_TYPELESS;
        viewFormat = aProperties.Stencil ? DXGI_FORMAT_D24_UNORM_S8_UINT : DXGI_FORMAT_D16_UNORM;
        sampleFormat = aProperties.Stencil ? DXGI_FORMAT_R24_UNORM_X8_TYPELESS : DXGI_FORMAT_R16_UNORM;
    } else {
        textureFormat = aProperties.Stencil ? DXGI_FORMAT_R24G8_TYPELESS : DXGI_FORMAT_R32_TYPELESS;
        viewFormat = aProperties.Stencil ? DXGI_FORMAT_D24_UNORM_S8_UINT : DXGI_FORMAT_D32_FLOAT;
        sampleFormat = aProperties.Stencil ? DXGI_FORMAT_R24_UNORM_X8_TYPELESS : DXGI_FORMAT_R32_FLOAT;
    }

    D3D11_TEXTURE2D_DESC desc;
    desc.Width = aProperties.uiWidth;
    desc.Height = aProperties.uiHeight;
    desc.MipLevels = 1;
    desc.ArraySize = aProperties.uiArraySize;
    desc.Format = textureFormat;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_DEPTH_STENCIL;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    Data.device->CreateTexture2D(&desc, 0, &Data.depthStencilTargets[index].texture);

    D3D11_DEPTH_STENCIL_VIEW_DESC dsvd = {viewFormat, D3D11_DSV_DIMENSION_TEXTURE2D, 0};
    D3D11_DEPTH_STENCIL_VIEW_DESC dsvrod = {viewFormat, D3D11_DSV_DIMENSION_TEXTURE2D, D3D11_DSV_READ_ONLY_DEPTH};
    D3D11_DEPTH_STENCIL_VIEW_DESC dsvros = {viewFormat, D3D11_DSV_DIMENSION_TEXTURE2D, D3D11_DSV_READ_ONLY_STENCIL};
    D3D11_DEPTH_STENCIL_VIEW_DESC dsvrods = {viewFormat, D3D11_DSV_DIMENSION_TEXTURE2D, D3D11_DSV_READ_ONLY_DEPTH};
    if (aProperties.Stencil)
        dsvrods.Flags |= D3D11_DSV_READ_ONLY_STENCIL;

    for (unsigned int slice = 0; slice < aProperties.uiArraySize; ++slice) {
        if (aProperties.uiArraySize > 1) {
            dsvd.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
            dsvd.Texture2DArray.MipSlice = 0;
            dsvd.Texture2DArray.ArraySize = 1;
            dsvd.Texture2DArray.FirstArraySlice = slice;
            dsvrod.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
            dsvrod.Texture2DArray.MipSlice = 0;
            dsvrod.Texture2DArray.ArraySize = 1;
            dsvrod.Texture2DArray.FirstArraySlice = slice;
        }
        BSGraphics_pDevice->CreateDepthStencilView(Data.depthStencilTargets[index].texture, &dsvd, &Data.depthStencilTargets[index].dsView[slice]);
        BSGraphics_pDevice->CreateDepthStencilView(Data.depthStencilTargets[index].texture, &dsvrod, &Data.depthStencilTargets[index].dsViewReadOnlyDepth[slice]);
        if (aProperties.Stencil)
            BSGraphics_pDevice->CreateDepthStencilView(Data.depthStencilTargets[index].texture, &dsvros, &Data.depthStencilTargets[index].dsViewReadOnlyStencil[slice]);
        BSGraphics_pDevice->CreateDepthStencilView(Data.depthStencilTargets[index].texture, &dsvrods, &Data.depthStencilTargets[index].dsViewReadOnlyDepthStencil[slice]);
    }

    D3D11_SHADER_RESOURCE_VIEW_DESC dsrvd = {sampleFormat, D3D11_SRV_DIMENSION_TEXTURE2D, {0, 1}};
    if (aProperties.uiArraySize > 1) {
        dsrvd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
        dsrvd.Texture2DArray.MostDetailedMip = 0;
        dsrvd.Texture2DArray.MipLevels = 1;
        dsrvd.Texture2DArray.FirstArraySlice = 0;
        dsrvd.Texture2DArray.ArraySize = aProperties.uiArraySize;
    } else {
        dsrvd.Texture2D.MipLevels = 1;
    }
    BSGraphics_pDevice->CreateShaderResourceView(Data.depthStencilTargets[index].texture, &dsrvd, &Data.depthStencilTargets[index].srViewDepth);
    if (aProperties.Stencil) {
        dsrvd.Format = DXGI_FORMAT_X24_TYPELESS_G8_UINT;
        BSGraphics_pDevice->CreateShaderResourceView(Data.depthStencilTargets[index].texture, &dsrvd, &Data.depthStencilTargets[index].srViewStencil);
    }
    return index;
}

}   // namespace ns_BSGraphics_Renderer_CreateDepthStencilTarget

// @f4 0x141d154c0  bsgraphics/win32/BSGraphicsRenderer.cpp:3364
namespace ns_BSGraphics_Renderer_CreateCubeMapRenderTarget {
class BSD3DResourceCreator;
namespace BSTLocklessQueue
{
    template <class T, int Capacity, int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
    };
}
extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 4, 0> FreeCubeMapRenderTargets_Queued_QueueA_0, FreeCubeMapRenderTargets_Free_QueueA_0;
extern volatile long CubeMapRenderTargetCount;
extern __declspec(thread) unsigned int etMemContextS;
extern ID3D11Device* BSGraphics_pDevice;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
private:
    unsigned int previous;
};
namespace BSGraphics
{
    struct RendererShadowState;
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    enum Format : int;
    struct CubeMapRenderTargetProperties
    {
        unsigned int uiWidth, uiHeight;
        Format eFormat;
        unsigned int uiMultiSample;
        bool bSampleable;
        int iAlias, i360Alias, i360Group, i360TileHeight;
    };

    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
    };


    class Renderer
    {
    public:
    protected:
        unsigned int CreateCubeMapRenderTarget(int aId, const wchar_t* apName, const CubeMapRenderTargetProperties& aProperties);
    public:
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d154c0
unsigned int BSGraphics::Renderer::CreateCubeMapRenderTarget(int aId, const wchar_t* apName,
                                                           const CubeMapRenderTargetProperties& aProperties)
{
    MemoryContextScope tempMemContext25(0x25);
    unsigned int index;
    unsigned int* entry = FreeCubeMapRenderTargets_Queued_QueueA_0.Next();
    if (entry) {
        index = *entry;
        FreeCubeMapRenderTargets_Free_QueueA_0.Add(entry);
    } else {
        index = InterlockedExchangeAdd(&CubeMapRenderTargetCount, 1);
    }
    D3D11_TEXTURE2D_DESC desc;
    desc.Width = aProperties.uiWidth;
    desc.Height = aProperties.uiHeight;
    desc.MipLevels = 1;
    desc.ArraySize = 6;
    desc.Format = static_cast<DXGI_FORMAT>(aProperties.eFormat);
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = D3D11_RESOURCE_MISC_TEXTURECUBE;
    Data.device->CreateTexture2D(&desc, 0, &Data.cubeMapRenderTargets[index].texture);

    D3D11_RENDER_TARGET_VIEW_DESC descRT;
    descRT.Format = desc.Format;
    descRT.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DARRAY;
    descRT.Texture2DArray.MipSlice = 0;
    descRT.Texture2DArray.ArraySize = 1;
    for (int face = 0; face < 6; ++face) {
        descRT.Texture2DArray.FirstArraySlice = face;
        BSGraphics_pDevice->CreateRenderTargetView(Data.cubeMapRenderTargets[index].texture, &descRT,
                                              &Data.cubeMapRenderTargets[index].rtView[face]);
    }

    D3D11_SHADER_RESOURCE_VIEW_DESC dsrvd = {};
    dsrvd.Format = desc.Format;
    dsrvd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURECUBE;
    dsrvd.TextureCube.MostDetailedMip = 0;
    dsrvd.TextureCube.MipLevels = 1;
    BSGraphics_pDevice->CreateShaderResourceView(Data.cubeMapRenderTargets[index].texture, &dsrvd,
                                            &Data.cubeMapRenderTargets[index].srView);
    return index;
}
}   // namespace ns_BSGraphics_Renderer_CreateCubeMapRenderTarget

// @f4 0x141d15680  bsgraphics/win32/BSGraphicsRenderer.cpp:3133
namespace ns_BSGraphics_Renderer_DestroyRenderTarget {
class BSD3DResourceCreator;
namespace BSTLocklessQueue
{
    template <class T, int Capacity, int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
    };
}
extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0> FreeRenderTargets_Free_QueueA_0, FreeRenderTargets_Queued_QueueA_0;
namespace BSGraphics
{
    struct RendererShadowState;
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
    };


    class Renderer
    {
    public:
    protected:
        void DestroyRenderTarget(unsigned int aTarget);
    public:
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

template <class T>
static void ReleaseView(T*& view)
{
    if (view) {
        view->Release();
        view = 0;
    }
}

// src: PC_PDB_2019 0x141d15680
void BSGraphics::Renderer::DestroyRenderTarget(unsigned int aTarget)
{
    ReleaseView(Data.renderTargets[aTarget].rtView);
    ReleaseView(Data.renderTargets[aTarget].srView);
    ReleaseView(Data.renderTargets[aTarget].uaView);
    ReleaseView(Data.renderTargets[aTarget].copySRView);
    ReleaseView(Data.renderTargets[aTarget].copyTexture);
    ReleaseView(Data.renderTargets[aTarget].texture);
    unsigned int* index = FreeRenderTargets_Free_QueueA_0.Next();
    if (index) {
        *index = aTarget;
        FreeRenderTargets_Queued_QueueA_0.Add(index);
    }
}
}   // namespace ns_BSGraphics_Renderer_DestroyRenderTarget

// @f4 0x141d157a0  bsgraphics/win32/BSGraphicsRenderer.cpp:3311
namespace ns_BSGraphics_Renderer_DestroyDepthStencilTarget {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct IUnknown;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;

struct Object
{
    uint8_t pad0[0x1d58];
    Object9* m1d58; // +0x1d58
    uint8_t pad1d60[0x20];
    unsigned char m1d80; // +0x1d80
    uint8_t pad1d81[0x5f];
    Object7* m1de0; // +0x1de0
    Object8* m1de8; // +0x1de8
};

struct Object2
{
    IUnknown* m0; // +0x0
    uint8_t pad8[0x18];
    Object4* m20; // +0x20
    uint8_t pad28[0x18];
    Object5* m40; // +0x40
    uint8_t pad48[0x18];
    Object6* m60; // +0x60
};

struct IUnknown
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void* Release();
};

struct Object4
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void* Release();
};

struct Object5
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void* Release();
};

struct Object6
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void* Release();
};

struct Object7
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void* Release();
};

struct Object8
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void* Release();
};

struct Object9
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void* Release();
};

struct Object10
{
    int m0; // +0x0
};

extern unsigned char FreeDepthStencilTargets_Queued_QueueA_0[];
extern unsigned char FreeDepthStencilTargets_Free_QueueA_0[];
void* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(void*, Object10*);
Object10* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next(void*);

struct Renderer
{
    void DestroyDepthStencilTarget(unsigned int aTarget);
};

// src: PC_PDB_2019 0x141d157a0
void Renderer::DestroyDepthStencilTarget(unsigned int aTarget)
{
    Object* sub = (Object*)(this + (((unsigned __int64)(unsigned int)aTarget) * 0x98));
    Object2* cur = (Object2*)&sub->m1d80;
    __int64 cur2 = 4;
    do
    {
        if ((((Object2*)((uint8_t*)cur - 0x20))->m0) != 0)
        {
            (((Object2*)((uint8_t*)cur - 0x20))->m0)->Release();
            ((Object2*)((uint8_t*)cur - 0x20))->m0 = 0;
        }
        if ((((Object2*)((uint8_t*)cur - 0x20))->m20) != 0)
        {
            (((Object2*)((uint8_t*)cur - 0x20))->m20)->Release();
            ((Object2*)((uint8_t*)cur - 0x20))->m20 = 0;
        }
        if ((((Object2*)((uint8_t*)cur - 0x20))->m40) != 0)
        {
            (((Object2*)((uint8_t*)cur - 0x20))->m40)->Release();
            ((Object2*)((uint8_t*)cur - 0x20))->m40 = 0;
        }
        if ((((Object2*)((uint8_t*)cur - 0x20))->m60) != 0)
        {
            (((Object2*)((uint8_t*)cur - 0x20))->m60)->Release();
            ((Object2*)((uint8_t*)cur - 0x20))->m60 = 0;
        }
        cur = (Object2*)((uint8_t*)cur + 0x8);
        cur2 = cur2 - 1;
    } while ((cur2) != 0);
    if (sub->m1de0 != 0)
    {
        sub->m1de0->Release();
        sub->m1de0 = 0;
    }
    if (sub->m1de8 != 0)
    {
        sub->m1de8->Release();
        sub->m1de8 = 0;
    }
    if (sub->m1d58 != 0)
    {
        sub->m1d58->Release();
        sub->m1d58 = 0;
    }
    Object10* result8 = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next(FreeDepthStencilTargets_Free_QueueA_0);
    if (result8 != 0)
    {
        result8->m0 = aTarget;
        BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(FreeDepthStencilTargets_Queued_QueueA_0, result8);
    }
}
}   // namespace ns_BSGraphics_Renderer_DestroyDepthStencilTarget

// @f4 0x141d158c0  bsgraphics/win32/BSGraphicsRenderer.cpp:3413
namespace ns_BSGraphics_Renderer_DestroyCubeMapRenderTarget {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Next(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(void* self, void* ptr);
extern "C" uint8_t FreeCubeMapRenderTargets_Free_QueueA_0[];
extern "C" uint8_t FreeCubeMapRenderTargets_Queued_QueueA_0[];

struct Renderer {
    uint8_t unk00[0x2510];
    void* unk2510;
    uint8_t unk2518[0x30];
};

extern "C" void BSGraphics_Renderer_DestroyCubeMapRenderTarget(Renderer* self, uint32_t aTarget)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + (static_cast<uint64_t>(aTarget) << 6);
    void* p2548 = *reinterpret_cast<void**>(base + 0x2548);
    void** vtbl = *reinterpret_cast<void***>(p2548);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(p2548);

    uint8_t* slot = base + 0x2518;
    uint64_t i = 6;
    do {
        void* p = *reinterpret_cast<void**>(slot);
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vt[2])(p);
        *reinterpret_cast<void**>(slot) = nullptr;
        slot += 8;
        --i;
    } while (i != 0);

    void* p2510 = *reinterpret_cast<void**>(base + 0x2510);
    if (p2510 != nullptr) {
        void** vt = *reinterpret_cast<void***>(p2510);
        reinterpret_cast<void(*)(void*)>(vt[2])(p2510);
        *reinterpret_cast<void**>(base + 0x2510) = nullptr;
    }

    void* r = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Next(FreeCubeMapRenderTargets_Free_QueueA_0);
    if (r != nullptr) {
        *reinterpret_cast<uint32_t*>(r) = aTarget;
        BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(FreeCubeMapRenderTargets_Queued_QueueA_0, r);
    }
}
}   // namespace ns_BSGraphics_Renderer_DestroyCubeMapRenderTarget

// @f4 0x141d15980  bsgraphics/win32/BSGraphicsRenderer.cpp:5723
namespace ns_BSGraphics_Renderer_SaveRenderTargetToFile {
// Windows CRITICAL_SECTION (winnt.h layout; the SDK headers are not part of this build).
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

struct Channel;

// One channel slot: the channel and its bookkeeping.
struct RenderTarget
{
    Channel* channel;
    uint8_t slotData[0x28];
};

// Owner of the channel slots, guarded by one critical section.
struct Renderer
{
    uint8_t headerData[0xa68];
    RenderTarget slots[0x2a];      // 0xa68
    uint8_t pad1288[0x2590 - 0xa68 - 0x2a * 0x30];
    _RTL_CRITICAL_SECTION lock;   // 0x2590
    void SaveRenderTargetToFile(uint32_t index, void* data, uint32_t size, bool flag);
};

void BSGraphics_SaveD3D11TextureToFile(Channel* channel, void* data, uint32_t size, bool flag, bool immediate);

// Forwards the data to the indexed channel while holding the set's lock.
void Renderer::SaveRenderTargetToFile(uint32_t auiTarget, void* apFilename, uint32_t eFormat, bool abSaveAlphaChannel)
{
    Channel* channel = slots[auiTarget].channel;
    EnterCriticalSection(&lock);
    BSGraphics_SaveD3D11TextureToFile(channel, apFilename, eFormat, abSaveAlphaChannel, false);
    LeaveCriticalSection(&lock);
}
}   // namespace ns_BSGraphics_Renderer_SaveRenderTargetToFile

// @f4 0x141d15a00  bsgraphics/win32/BSGraphicsRenderer.cpp:5808
namespace ns_BSGraphics_Renderer_SaveRenderTargetToTexture {
class BSEventFlag;
class BSD3DResourceCreator;
namespace BSGraphics
{
    struct TextureHeader
    {
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData;
    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    struct RendererShadowState;
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    enum Format : int;
    enum Usage : int { Staging = 3 };
    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
        CRITICAL_SECTION rendererLock;
    };


    class Renderer
    {
    public:
        Texture* CreateTextureFromBuffer(unsigned int, unsigned int, char*, bool, bool, Usage, Format, bool);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;

    protected:
        Texture* SaveRenderTargetToTexture(unsigned int auiTarget, bool abForceSRGB, bool abMipMaps, Usage aeUsage);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d15a00
BSGraphics::Texture* BSGraphics::Renderer::SaveRenderTargetToTexture(unsigned int auiTarget, bool abForceSRGB,
                                                                     bool abMipMaps, Usage aeUsage)
{
    if (!Data.renderTargets[auiTarget].texture)
        return 0;

    D3D11_TEXTURE2D_DESC desc;
    Data.renderTargets[auiTarget].texture->GetDesc(&desc);
    Texture* texture = BSGraphics_gRenderer.CreateTextureFromBuffer(desc.Width, desc.Height, 0, abForceSRGB, false,
                                                            aeUsage, static_cast<Format>(desc.Format), abMipMaps);
    if (aeUsage != Staging) {
        ID3D11Resource* presource;
        texture->pSRView->GetResource(&presource);
        EnterCriticalSection(&Data.rendererLock);
        BSGraphics_pContext->CopyResource(presource, Data.renderTargets[auiTarget].texture);
        LeaveCriticalSection(&Data.rendererLock);
        presource->Release();
    } else {
        EnterCriticalSection(&Data.rendererLock);
        BSGraphics_pContext->CopyResource(texture->pTexture2D, Data.renderTargets[auiTarget].texture);
        LeaveCriticalSection(&Data.rendererLock);
    }
    return texture;
}
}   // namespace ns_BSGraphics_Renderer_SaveRenderTargetToTexture

// @f4 0x141d15b70  bsgraphics/win32/BSGraphicsRenderer.cpp:5838
namespace ns_BSGraphics_Renderer_CopyRenderTargetToRenderTargetCopy {
// Thread-local slot holding the active graphics device context.
extern __declspec(thread) struct DeviceContext* BSGraphics_pContext; // src: reasoned

struct ID3D11Resource;
struct ID3D11Texture2D;

struct ShaderResourceView
{
    void* vtable;
    // virtual slot 7: GetResource
};

struct RenderTarget
{
    ID3D11Texture2D* pTexture;   // +0x00
    char pad08[0x10];
    ShaderResourceView* pSRView; // +0x18
    char pad20[0x10];
};

struct DeviceContext
{
    void* vtable;
    // virtual slot 47: CopyResource
};

struct Renderer
{
    char pad0[0xa68];
    RenderTarget pRenderTargetsA[1]; // src: PDB 1.10.155
    void CopyRenderTargetToRenderTargetCopy(unsigned int auiTarget, unsigned int auiTargetCopy);
};

// GetResource is virtual slot 7 on the shader-resource view.
typedef void (*GetResourceFn)(ShaderResourceView*, ID3D11Resource**);
// CopyResource is virtual slot 47 on the device context.
typedef void (*CopyResourceFn)(DeviceContext*, ID3D11Resource*, ID3D11Texture2D*);

void Renderer::CopyRenderTargetToRenderTargetCopy(unsigned int auiTarget, unsigned int auiTargetCopy) // src: PDB 1.10.155
{
    ID3D11Resource* presource;
    ShaderResourceView* pSRView = pRenderTargetsA[auiTargetCopy].pSRView;
    ((GetResourceFn)((void**)pSRView->vtable)[7])(pSRView, &presource);

    DeviceContext* pContext = BSGraphics_pContext;
    ((CopyResourceFn)((void**)pContext->vtable)[47])(pContext, presource,
                                                     pRenderTargetsA[auiTarget].pTexture);
}
}   // namespace ns_BSGraphics_Renderer_CopyRenderTargetToRenderTargetCopy

// @f4 0x141d15bf0  bsgraphics/win32/BSGraphicsRenderer.cpp:5850
// Does nothing (an empty override or callback).
void BSGraphics_Renderer_AliasRenderTarget()
{
}

// @f4 0x141d15c00  bsgraphics/win32/BSGraphicsRenderer.cpp:5864
namespace ns_BSGraphics_Renderer_CopyRenderTargetToTexture {
struct RenderResource;
struct RenderView;
struct RenderContext;
struct ResourceProvider;

struct ResourceProviderMethods
{
    void (*precedingMethods[7])(ResourceProvider*);
    void (*GetResource)(ResourceProvider*, RenderResource**);
};

struct ResourceProvider
{
    ResourceProviderMethods* methods;
};

struct RenderContextMethods
{
    void (*precedingMethods[46])(RenderContext*);
    void (*SetResourceRange)(RenderContext*, RenderResource*, uint32_t, uint32_t,
                             uint32_t, uint32_t, RenderView*, uint32_t, void*);
    void (*SetResource)(RenderContext*, RenderResource*, RenderView*);
};

struct RenderContext
{
    RenderContextMethods* methods;
};

struct RenderTarget
{
    RenderView* view;
    void* resource;
    void* state;
    uint32_t width;
    uint32_t height;
    uint32_t format;
    uint32_t flags;
    void* owner;
};

struct Renderer
{
    uint8_t bindingState[0xa68];
    RenderTarget slots[1];
    void CopyRenderTargetToTexture(uint32_t slot, ResourceProvider* const* provider, bool immediate);
};

extern __declspec(thread) RenderContext* BSGraphics_pContext;

void Renderer::CopyRenderTargetToTexture(uint32_t auiTarget, ResourceProvider* const* provider, bool abMipMaps)
{
    RenderResource* resource;
    ResourceProvider* source = *provider;
    source->methods->GetResource(source, &resource);
    if (abMipMaps)
    {
        RenderContext* context = BSGraphics_pContext;
        context->methods->SetResource(context, resource, slots[auiTarget].view);
    }
    else
    {
        RenderContext* context = BSGraphics_pContext;
        context->methods->SetResourceRange(context, resource, 0, 0, 0, 0, slots[auiTarget].view, 0, 0);
    }
}
}   // namespace ns_BSGraphics_Renderer_CopyRenderTargetToTexture

// @f4 0x141d15ce0  bsgraphics/win32/BSGraphicsRenderer.cpp:5782
namespace ns_BSGraphics_Renderer_CopyRenderTargetToClipboard {
struct Renderer;

struct Renderer
{
    uint8_t pad0[0x2590];
    unsigned char m2590; // +0x2590
    void CopyRenderTargetToClipboard(unsigned int apArg2);
};

extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char*, unsigned int, int, int, int, int, __int64);
extern "C" __declspec(dllimport) void* __stdcall DeleteFileA(const char*);
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
void* BSGraphics_SaveD3D11TextureToFile(void*, const char*, int, unsigned char, unsigned char);
void* BSGraphics_DebugPrintLastComError();
unsigned char BSGraphics_CopyBitmapToClipboard(void*, int);
extern "C" __declspec(dllimport) int __stdcall GetFileSize(void*, int);
extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern "C" __declspec(dllimport) void* __stdcall HeapAlloc(void*, int, int);
extern "C" __declspec(dllimport) void* __stdcall HeapFree(void*, int, void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void*, void*, int, void*, __int64);

void Renderer::CopyRenderTargetToClipboard(unsigned int apArg2)
{
    int tmp;
    void* value = ((void**)this)[(((unsigned __int64)(unsigned int)apArg2) * 3) + (((unsigned __int64)(unsigned int)apArg2) * 3) + 333];
    EnterCriticalSection(&m2590);
    BSGraphics_SaveD3D11TextureToFile(value, "clip.bmp", BSGraphics::TEXTURE_FILE_FORMAT_BMP, 1, 0);
    LeaveCriticalSection(&m2590);
    void* result4 = CreateFileA("clip.bmp", 0x80000000, 0, 0, 3, 0x80, 0);
    int result5 = GetFileSize(result4, 0);
    void* result6 = GetProcessHeap();
    void* result7 = HeapAlloc(result6, 0, result5);
    int result8 = ReadFile(result4, result7, result5, &tmp, 0);
    if (result8 != 0)
    {
        CloseHandle(result4);
    }
    unsigned char result10 = BSGraphics_CopyBitmapToClipboard(result7, result5);
    if (result10 == 0)
    {
        BSGraphics_DebugPrintLastComError();
    }
    void* result12 = GetProcessHeap();
    HeapFree(result12, 0, result7);
    DeleteFileA("clip.bmp");
}
}   // namespace ns_BSGraphics_Renderer_CopyRenderTargetToClipboard

// @f4 0x141d15e00  bsgraphics/win32/BSGraphicsRenderer.cpp:5929
namespace ns_BSGraphics_Renderer_GenerateMipsForRenderTarget {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern __declspec(thread) uint32_t BSGraphics_pContext;

void BSGraphics_Renderer_GenerateMipsForRenderTarget(int64_t self,uint64_t auiTarget)
{
  int64_t *value1;

  value1 = *(int64_t **)
            &BSGraphics_pContext;
                     ((Callback2V)(*(uint64_t *)(*value1 + 0x1b0)))((uint64_t)(value1), (uint64_t)(*(uint64_t *)(self + ((auiTarget & 0xffffffff) + 0x38) * 0x30)));
  return;
}
}   // namespace ns_BSGraphics_Renderer_GenerateMipsForRenderTarget

// @f4 0x141d15e50  bsgraphics/win32/BSGraphicsRenderer.cpp:8215
namespace ns_BSGraphics_ShutdownOcclusionQueries {
extern "C" uint8_t BSGraphics_OcclusionQueryA[];

extern "C" void BSGraphics_ShutdownOcclusionQueries()
{
    uint8_t* entry = BSGraphics_OcclusionQueryA;
    uint64_t count = 0x100;
    do {
        void* obj = *reinterpret_cast<void**>(entry);
        if (obj != nullptr) {
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtable[2])(obj);
        }
        entry += 0x10;
    } while (--count);
}
}   // namespace ns_BSGraphics_ShutdownOcclusionQueries

// @f4 0x141d15e90  bsgraphics/win32/BSGraphicsRenderer.cpp:8351
namespace ns_BSGraphics_CreateInputLayout {
struct ID3D11InputLayout;
struct ID3D11Device;

enum DXGI_FORMAT {
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
    DXGI_FORMAT_R16G16B16A16_FLOAT = 10,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R16G16_FLOAT = 34,
    DXGI_FORMAT_R32_FLOAT = 41
};

enum D3D11_INPUT_CLASSIFICATION {
    D3D11_INPUT_PER_VERTEX_DATA,
    D3D11_INPUT_PER_INSTANCE_DATA
};

struct D3D11_INPUT_ELEMENT_DESC {
    const char* SemanticName;
    unsigned int SemanticIndex;
    DXGI_FORMAT Format;
    unsigned int InputSlot;
    unsigned int AlignedByteOffset;
    D3D11_INPUT_CLASSIFICATION InputSlotClass;
    unsigned int InstanceDataStepRate;
};

struct DeviceMethods {
    void* earlierMethods[11];
    long (*CreateInputLayout)(ID3D11Device*, const D3D11_INPUT_ELEMENT_DESC*, unsigned int,
        const void*, unsigned __int64, ID3D11InputLayout**);
};

struct ID3D11Device {
    const DeviceMethods* methods;
};

typedef unsigned __int64 VertexDescriptor;

struct VertexShaderRecord {
    unsigned char header[0x10];
    unsigned int bytecodeLength;
    unsigned char shaderData[0x74];
    unsigned char bytecode[1];
};

struct PipelineState {
    unsigned char state[0x688];
    VertexShaderRecord* vertexShader;
};

struct RenderContext {
    unsigned char contextData[0x1b70];
    PipelineState pipeline;
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;
extern ID3D11Device* BSGraphics_pDevice;

ID3D11InputLayout* BSGraphics_CreateInputLayout(VertexDescriptor descriptor)
{
    D3D11_INPUT_ELEMENT_DESC elements[16];

    const VertexDescriptor positionMask = (1ULL << 44) | (1ULL << 54);
    D3D11_INPUT_ELEMENT_DESC& position = elements[0];
    position.SemanticName = "POSITION";
    position.SemanticIndex = 0;
    const VertexDescriptor positionFlags = descriptor & positionMask;
    const unsigned int fullPosition = positionFlags == positionMask || positionFlags == 0;
    position.Format = fullPosition ? DXGI_FORMAT_R32G32B32A32_FLOAT : DXGI_FORMAT_R16G16B16A16_FLOAT;
    position.InputSlot = (descriptor & (1ULL << 44)) ? 0 : 1;
    position.AlignedByteOffset = 0;
    position.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
    position.InstanceDataStepRate = 0;
    unsigned int count = 1;

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 45))
            slot = 0;
        else if (descriptor & (1ULL << 55))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 6) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R16G16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 46))
            slot = 0;
        else if (descriptor & (1ULL << 56))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 10) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 1;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 47))
            slot = 0;
        else if (descriptor & (1ULL << 57))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 14) & 0x3c;
        elements[count].SemanticName = "NORMAL";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 48))
            slot = 0;
        else if (descriptor & (1ULL << 58))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 18) & 0x3c;
        elements[count].SemanticName = "BINORMAL";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 49))
            slot = 0;
        else if (descriptor & (1ULL << 59))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 22) & 0x3c;
        elements[count].SemanticName = "COLOR";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 50))
            slot = 0;
        else if (descriptor & (1ULL << 60))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 26) & 0x3c;
        elements[count].SemanticName = "BLENDWEIGHT";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
        elements[count].SemanticName = "BLENDINDICES";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset + 8;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 51))
            slot = 0;
        else if (descriptor & (1ULL << 61))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 30) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 3;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 52))
            slot = 0;
        else if (descriptor & (1ULL << 62))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 34) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 2;
        elements[count].Format = DXGI_FORMAT_R32_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 53))
            slot = 0;
        else if (descriptor & (1ULL << 63))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 38) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 4;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[count].InstanceDataStepRate = 1;
        ++count;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 5;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset + 8;
        elements[count].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[count].InstanceDataStepRate = 1;
        ++count;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 6;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset + 16;
        elements[count].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[count].InstanceDataStepRate = 1;
        ++count;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 7;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset + 24;
        elements[count].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[count].InstanceDataStepRate = 1;
        ++count;
    } while (false);

    PipelineState* pipeline = BSGraphics_pCurContext ? &BSGraphics_pCurContext->pipeline : &BSGraphics_pDefaultContext->pipeline;
    VertexShaderRecord* shader = pipeline->vertexShader;
    ID3D11InputLayout* layout;
    BSGraphics_pDevice->methods->CreateInputLayout(BSGraphics_pDevice, elements, count, shader->bytecode, shader->bytecodeLength, &layout);
    return layout;
}
}   // namespace ns_BSGraphics_CreateInputLayout

// @f4 0x141d16400  bsgraphics/win32/BSGraphicsRenderer.cpp:393
namespace ns_BSGraphics_AllocateAndMapDynamicVertexBuffer {
namespace BSGraphics
{
	// Per-thread render context. Real class name from the symbol map (Context::Context at 0x141d09960, which
	// zeroes uiCurrentBuffer and uiCurrentOffset with one qword store). Only the fields this function uses.
	struct Context
	{
		char                 unknown[0x2D90];   // a qword at 0, two RendererShadowState at 0x1B70 and 0x2480 (see ctor); not used here
		ID3D11Buffer*        pBuffers[8];
		ID3D11Query*         pQueries[8];
		unsigned int         uiQueryDone[8];
		unsigned int         uiCurrentBuffer;
		unsigned int         uiCurrentOffset;
	};
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;

namespace BSGraphics
{
	// src: PC_PDB_2019 0x141d16400
	void* AllocateAndMapDynamicVertexBuffer(ID3D11DeviceContext* apContext, unsigned int aSize, unsigned int& aOutOffset, unsigned int& aOutBufferIndex)
	{
		unsigned int uiOffset = BSGraphics_pCurContext->uiCurrentOffset;
		unsigned int uiIndex = BSGraphics_pCurContext->uiCurrentBuffer;
		unsigned int uiEnd = uiOffset + aSize;

		if (uiEnd > 0x100000) {
			uiOffset = 0;
			uiEnd = aSize;
			BSGraphics_pCurContext->uiQueryDone[uiIndex] = 0;
			apContext->End(BSGraphics_pCurContext->pQueries[uiIndex]);
			uiIndex++;
			if (uiIndex >= 8)
				uiIndex = 0;
		}

		unsigned int* pQueryDone = &BSGraphics_pCurContext->uiQueryDone[uiIndex];
		if (!*pQueryDone) {
			ID3D11Query* pQuery = BSGraphics_pCurContext->pQueries[uiIndex];
			unsigned int uiFlags = D3D11_ASYNC_GETDATA_DONOTFLUSH;
			HRESULT hr = apContext->GetData(pQuery, pQueryDone, sizeof(unsigned int), uiFlags);
			while (FAILED(hr) || !*pQueryDone) {
				Sleep(1);
				uiFlags = 0;
				hr = apContext->GetData(pQuery, pQueryDone, sizeof(unsigned int), uiFlags);
			}
		}
		D3D11_MAPPED_SUBRESOURCE mappedData;
		apContext->Map(BSGraphics_pCurContext->pBuffers[uiIndex], 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &mappedData);
		BSGraphics_pCurContext->uiCurrentBuffer = uiIndex;
		aOutOffset = uiOffset;
		aOutBufferIndex = uiIndex;
		BSGraphics_pCurContext->uiCurrentOffset = uiEnd;
		return (char*)mappedData.pData + uiOffset;
	}
}
}   // namespace ns_BSGraphics_AllocateAndMapDynamicVertexBuffer

// @f4 0x141d16570  bsgraphics/win32/BSGraphicsRenderer.cpp:438
namespace ns_BSGraphics_AllocateEventQuery {
struct ID3D11Query;

struct D3D11_QUERY_DESC { uint32_t Query; uint32_t MiscFlags; };

struct ID3D11Device
{
    virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); virtual void CreateBuffer();
    virtual void CreateTexture1D(); virtual void CreateTexture2D(); virtual void CreateTexture3D(); virtual void CreateShaderResourceView();
    virtual void CreateUnorderedAccessView(); virtual void CreateRenderTargetView(); virtual void CreateDepthStencilView(); virtual void CreateInputLayout();
    virtual void CreateVertexShader(); virtual void CreateGeometryShader(); virtual void CreateGeometryShaderWithStreamOutput(); virtual void CreatePixelShader();
    virtual void CreateHullShader(); virtual void CreateDomainShader(); virtual void CreateComputeShader(); virtual void CreateClassLinkage();
    virtual void CreateBlendState(); virtual void CreateDepthStencilState(); virtual void CreateRasterizerState(); virtual void CreateSamplerState();
    virtual long CreateQuery(const D3D11_QUERY_DESC* pQueryDesc, ID3D11Query** ppQuery);    // 0xc0
};

namespace BSTLocklessQueue {
template <class T, unsigned N, unsigned M>
struct PtrMultiProdCons { T* Next(); };
}

extern BSTLocklessQueue::PtrMultiProdCons<ID3D11Query, 256, 0> EventQueryPool;
extern ID3D11Device* BSGraphics_pDevice;

inline ID3D11Device& GetDevice() { return *BSGraphics_pDevice; }

namespace BSGraphics {
// src: PC_PDB_2019 0x141d16570
ID3D11Query* AllocateEventQuery()
{
    ID3D11Query* presult = EventQueryPool.Next();
    if (!presult)
    {
        D3D11_QUERY_DESC queryDesc = {};
        GetDevice().CreateQuery(&queryDesc, &presult);
    }
    return presult;
}
}
}   // namespace ns_BSGraphics_AllocateEventQuery

// @f4 0x141d165c0  bsgraphics/win32/BSGraphicsRenderer.cpp:454
namespace ns_BSGraphics_ReleaseEventQuery {
struct ID3D11Query;
extern "C" uint8_t BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_TryAdd(void* self, void* arg);
extern "C" void* EventQueryPool;

extern "C" void BSGraphics_ReleaseEventQuery(ID3D11Query* apQuery)
{
    if (BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_TryAdd(&EventQueryPool, apQuery) == 0) {
        void** vtable = *reinterpret_cast<void***>(apQuery);
        typedef void (*Func)(void*);
        Func fn = reinterpret_cast<Func>(vtable[2]);
        fn(apQuery);
    }
}
}   // namespace ns_BSGraphics_ReleaseEventQuery

// @f4 0x141d16600  bsgraphics/win32/BSGraphicsRenderer.cpp:462
namespace ns_BSGraphics_InitEventQueries {
extern "C" ID3D11Device* BSGraphics_pDevice;
struct EventQueryQueue {
    ID3D11Query* entries[256];
    volatile long start;
    char padding0[124];
    volatile long fetched;
    char padding1[124];
    volatile long published;
    char padding2[124];
    volatile long allocated;
};
extern "C" EventQueryQueue EventQueryPool;  // EventQueryPool

namespace BSGraphics {
    static inline void AddEventQuery(ID3D11Query* query)
    {
        unsigned int ticket = EventQueryPool.allocated;
        for (;;) {
            const unsigned int next = ticket + 1;
            if (((next ^ EventQueryPool.fetched) & 255u) == 0) {
                Sleep(0);
            } else if (_InterlockedCompareExchange(&EventQueryPool.allocated, next, ticket) == ticket) {
                break;
            }
            ticket = EventQueryPool.allocated;
        }
        EventQueryPool.entries[ticket & 255u] = query;

        unsigned int ready = EventQueryPool.published;
        while (EventQueryPool.entries[ready & 255u] && EventQueryPool.published != EventQueryPool.allocated &&
               _InterlockedCompareExchange(&EventQueryPool.published, ready + 1, ready) == ready) {
            ready = EventQueryPool.published;
        }
    }

    // src: PC_PDB_2019 0x141d16600
    void InitEventQueries()
    {
        for (size_t i = 0; i < 128; ++i) {
            D3D11_QUERY_DESC queryDesc = { D3D11_QUERY_EVENT, 0 };
            ID3D11Query* pquery = 0;
            BSGraphics_pDevice->CreateQuery(&queryDesc, &pquery);
            AddEventQuery(pquery);
        }
    }
}
}   // namespace ns_BSGraphics_InitEventQueries

// @f4 0x141d166e0  bsgraphics/win32/BSGraphicsRenderer.cpp:475
namespace ns_BSGraphics_ShutdownEventQueries {
namespace BSTLocklessQueue {
template <class T, unsigned Capacity, unsigned Flags> class PtrMultiProdCons {
public:
    T* Next();
    T* Pop();

    __declspec(align(128)) T* slots[Capacity];
    __declspec(align(128)) volatile long readClaim;
    __declspec(align(128)) volatile long readCommit;
    __declspec(align(128)) volatile long writeCommit;
};
}

typedef BSTLocklessQueue::PtrMultiProdCons<ID3D11Query, 256, 0> EventQueryQueue;
extern "C" EventQueryQueue EventQueryPool;

template <class T, unsigned Capacity, unsigned Flags>
inline T* BSTLocklessQueue::PtrMultiProdCons<T, Capacity, Flags>::Pop()
{
    long claim = readClaim;
    while (claim != writeCommit) {
        const long nextClaim = static_cast<long>(static_cast<unsigned long>(claim) + 1);
        if (_InterlockedCompareExchange(&readClaim, nextClaim, claim) == claim) {
            const size_t slot = static_cast<size_t>(claim) & (Capacity - 1);
            T* query = slots[slot];
            slots[slot] = nullptr;

            long commit = readCommit;
            while (!slots[static_cast<size_t>(readCommit) & (Capacity - 1)] &&
                   readCommit != readClaim &&
                   _InterlockedCompareExchange(
                       &readCommit, static_cast<long>(static_cast<unsigned long>(commit) + 1), commit) == commit)
                commit = readCommit;
            return query;
        }
        claim = readClaim;
    }
    return nullptr;
}

namespace BSGraphics {
// src: PC_PDB_2019 0x141d166e0
void ShutdownEventQueries()
{
    EventQueryQueue& queries = EventQueryPool;
    for (ID3D11Query* query = queries.Next(); query; query = queries.Pop())
        query->Release();
}
}
}   // namespace ns_BSGraphics_ShutdownEventQueries

// @f4 0x141d167e0  bsgraphics/win32/BSGraphicsRenderer.cpp:484
namespace ns_BSGraphics_GetFormatBPP {
namespace BSGraphics
{
    // Texture/render-target format; values follow DXGI_FORMAT.
    enum Format
    {
        FORMAT_UNKNOWN = 0
    };

    unsigned int GetFormatBPP(Format aeFormat);
}

// src: PC_PDB_2019 0x141d167e0
unsigned int BSGraphics::GetFormatBPP(BSGraphics::Format aeFormat)
{
    unsigned int uiBPP = 0;
    switch (aeFormat)
    {
    case ::BSGraphics::FORMAT_R32G32B32A32_TYPELESS:
    case ::BSGraphics::FORMAT_R32G32B32A32_FLOAT:
    case ::BSGraphics::FORMAT_R32G32B32A32_UINT:
    case ::BSGraphics::FORMAT_R32G32B32A32_SINT:
        uiBPP = 128;
        break;
    case ::BSGraphics::FORMAT_R32G32B32_TYPELESS:
    case ::BSGraphics::FORMAT_R32G32B32_FLOAT:
    case ::BSGraphics::FORMAT_R32G32B32_UINT:
    case ::BSGraphics::FORMAT_R32G32B32_SINT:
        uiBPP = 96;
        break;
    case ::BSGraphics::FORMAT_R16G16B16A16_TYPELESS:
    case ::BSGraphics::FORMAT_R16G16B16A16_FLOAT:
    case ::BSGraphics::FORMAT_R16G16B16A16_UNORM:
    case ::BSGraphics::FORMAT_R16G16B16A16_UINT:
    case ::BSGraphics::FORMAT_R16G16B16A16_SNORM:
    case ::BSGraphics::FORMAT_R16G16B16A16_SINT:
    case ::BSGraphics::FORMAT_R32G32_TYPELESS:
    case ::BSGraphics::FORMAT_R32G32_FLOAT:
    case ::BSGraphics::FORMAT_R32G32_UINT:
    case ::BSGraphics::FORMAT_R32G32_SINT:
    case ::BSGraphics::FORMAT_R32G8X24_TYPELESS:
    case ::BSGraphics::FORMAT_D32_FLOAT_S8X24_UINT:
    case ::BSGraphics::FORMAT_R32_FLOAT_X8X24_TYPELESS:
    case ::BSGraphics::FORMAT_X32_TYPELESS_G8X24_UINT:
        uiBPP = 64;
        break;
    case ::BSGraphics::FORMAT_R10G10B10A2_TYPELESS:
    case ::BSGraphics::FORMAT_R10G10B10A2_UNORM:
    case ::BSGraphics::FORMAT_R10G10B10A2_UINT:
    case ::BSGraphics::FORMAT_R11G11B10_FLOAT:
    case ::BSGraphics::FORMAT_R8G8B8A8_TYPELESS:
    case ::BSGraphics::FORMAT_R8G8B8A8_UNORM:
    case ::BSGraphics::FORMAT_R8G8B8A8_UNORM_SRGB:
    case ::BSGraphics::FORMAT_R8G8B8A8_UINT:
    case ::BSGraphics::FORMAT_R8G8B8A8_SNORM:
    case ::BSGraphics::FORMAT_R8G8B8A8_SINT:
    case ::BSGraphics::FORMAT_R16G16_TYPELESS:
    case ::BSGraphics::FORMAT_R16G16_FLOAT:
    case ::BSGraphics::FORMAT_R16G16_UNORM:
    case ::BSGraphics::FORMAT_R16G16_UINT:
    case ::BSGraphics::FORMAT_R16G16_SNORM:
    case ::BSGraphics::FORMAT_R16G16_SINT:
    case ::BSGraphics::FORMAT_R32_TYPELESS:
    case ::BSGraphics::FORMAT_D32_FLOAT:
    case ::BSGraphics::FORMAT_R32_FLOAT:
    case ::BSGraphics::FORMAT_R32_UINT:
    case ::BSGraphics::FORMAT_R32_SINT:
    case ::BSGraphics::FORMAT_R24G8_TYPELESS:
    case ::BSGraphics::FORMAT_D24_UNORM_S8_UINT:
        uiBPP = 32;
        break;
    case ::BSGraphics::FORMAT_R8G8_TYPELESS:
    case ::BSGraphics::FORMAT_R8G8_UNORM:
    case ::BSGraphics::FORMAT_R8G8_UINT:
    case ::BSGraphics::FORMAT_R8G8_SNORM:
    case ::BSGraphics::FORMAT_R8G8_SINT:
    case ::BSGraphics::FORMAT_R16_TYPELESS:
    case ::BSGraphics::FORMAT_R16_FLOAT:
    case ::BSGraphics::FORMAT_D16_UNORM:
    case ::BSGraphics::FORMAT_R16_UNORM:
    case ::BSGraphics::FORMAT_R16_UINT:
    case ::BSGraphics::FORMAT_R16_SNORM:
    case ::BSGraphics::FORMAT_R16_SINT:
        uiBPP = 16;
        break;
    case ::BSGraphics::FORMAT_R8_TYPELESS:
    case ::BSGraphics::FORMAT_R8_UNORM:
    case ::BSGraphics::FORMAT_R8_UINT:
    case ::BSGraphics::FORMAT_R8_SNORM:
    case ::BSGraphics::FORMAT_R8_SINT:
    case ::BSGraphics::FORMAT_A8_UNORM:
        uiBPP = 8;
        break;
    }
    return uiBPP;
}
}   // namespace ns_BSGraphics_GetFormatBPP

// @f4 0x141d168a0  bsgraphics/win32/BSGraphicsRenderer.cpp:574
namespace ns_BSGraphics_AllocateUCodeBuffer {
// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

    static char MemoryManager_Instance_cbuffer;            // the singleton's storage (cbuffer)
    static unsigned int MemoryManager_Instance_uiinitFence;    // its init fence

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

extern char* BSGraphics_pUCodeBuffer;           // the preallocated microcode buffer
extern unsigned int uiOffset_BSGraphicsRenderer;    // uiOffset: bytes handed out so far

namespace BSGraphics
{
    void* AllocateUCodeBuffer(unsigned int auiSize);

    // src: PC_PDB_2019 0x141d168a0
    // Hands out microcode space from the preallocated buffer, or from the heap once the buffer is used up.
    void* AllocateUCodeBuffer(unsigned int auiSize)
    {
        void* pResult;
        if (uiOffset_BSGraphicsRenderer + auiSize < 0x408800)
            pResult = BSGraphics_pUCodeBuffer + uiOffset_BSGraphicsRenderer;
        else
            pResult = MemoryManager::GetSingleton().Allocate(auiSize, 0, false);
        uiOffset_BSGraphicsRenderer += auiSize;
        return pResult;
    }
}
}   // namespace ns_BSGraphics_AllocateUCodeBuffer

// @f4 0x141d16920  bsgraphics/win32/BSGraphicsRenderer.cpp:996
namespace ns_BSGraphics_SetDirtyRenderTargets {
namespace BSGraphics
{
    // src: PC_PDB_2019 enum BSGraphics::SetRenderTargetMode (enumerator names reasoned from their use here)
    enum SetRenderTargetMode
    {
        SRTM_CLEAR = 0,
        SRTM_CLEAR_DEPTH = 1,
        SRTM_CLEAR_STENCIL = 2,
        SRTM_RESTORE = 3,
        SRTM_NO_CLEAR = 4,
        SRTM_FORCE_COPY_RESTORE = 5,
    };

    // src: PC_PDB_2019 struct BSGraphics::RendererShadowState (2320 bytes; gaps for the members not used here)
    struct RendererShadowState
    {
        int uiDirty;                                              // 0x000
        int uiVSTextureDirty;                                     // 0x004
        int uiVSTextureStateDirty;                                // 0x008
        int uiDSTextureDirty;                                     // 0x00c
        int uiDSTextureStateDirty;                                // 0x010
        int uiPSTextureDirty;                                     // 0x014
        int uiPSTextureStateDirty;                                // 0x018
        int uiCSTextureDirty;                                     // 0x01c
        int uiCSTextureStateDirty;                                // 0x020
        int uiCSUAVDirty;                                         // 0x024
        bool bReadOnlyDepth;                                      // 0x028
        bool bReadOnlyStencil;                                    // 0x029
        bool UsesVertexIndexBuffer;                               // 0x02a
        int iRenderTargets[8];                                    // 0x02c
        int iDepthStencil;                                        // 0x04c
        int iDepthStencilSlice;                                   // 0x050
        int iCubeMapRenderTarget;                                 // 0x054
        int iCubeMapRenderTargetView;                             // 0x058
        SetRenderTargetMode eSetRenderTargetMode[8];              // 0x05c
        SetRenderTargetMode eSetDepthStencilMode;                 // 0x07c
        SetRenderTargetMode eSetCubeMapRenderTargetMode;          // 0x080
        unsigned char ucUnknown084[0x8e0 - 0x84];                 // 0x084: viewport, depth, raster, blend and texture states
        float ClearColor[4];                                      // 0x8e0
        float PreviousClearColor[4];                              // 0x8f0
        unsigned char ClearStencil;                               // 0x900
        unsigned char ucUnknown901[0x910 - 0x901];                // 0x901: the members after the clear values
    };

    // src: reasoned layout (the per-thread renderer context: its shadow state and the state saved for a restore)
    struct RendererContext
    {
        unsigned char ucUnknown0000[0x1b70];                      // 0x0000: constant buffers and the rest of the context
        RendererShadowState kShadowState;                         // 0x1b70
        RendererShadowState kSavedShadowState;                    // 0x2480
    };

    // src: reasoned layout (render target views by target index, from the access offsets)
    struct RenderTargetData
    {
        ID3D11Texture2D* pTexture;                                // 0x00
        ID3D11Texture2D* pTextureCopy;                            // 0x08
        ID3D11RenderTargetView* pRTV;                             // 0x10
        ID3D11ShaderResourceView* pSRV;                           // 0x18
        ID3D11ShaderResourceView* pSRVCopy;                       // 0x20
        ID3D11UnorderedAccessView* pUAV;                          // 0x28
    };

    // src: reasoned layout (one depth view per slice for each read-only combination)
    struct DepthStencilData
    {
        ID3D11Texture2D* pTexture;                                // 0x00
        ID3D11DepthStencilView* pViews[4];                        // 0x08
        ID3D11DepthStencilView* pReadOnlyDepthViews[4];           // 0x28
        ID3D11DepthStencilView* pReadOnlyStencilViews[4];         // 0x48
        ID3D11DepthStencilView* pReadOnlyViews[4];                // 0x68
        ID3D11ShaderResourceView* pDepthSRV;                      // 0x88
        ID3D11ShaderResourceView* pStencilSRV;                    // 0x90
    };

    // src: reasoned layout (one render target view per cube face)
    struct CubeMapRenderTargetData
    {
        ID3D11Texture2D* pTexture;                                // 0x00
        ID3D11RenderTargetView* pCubeSideRTV[6];                  // 0x08
        ID3D11ShaderResourceView* pSRV;                           // 0x38
    };

    // src: reasoned layout (the renderer's target tables, from the access offsets)
    struct RendererData
    {
        unsigned char ucUnknown000[0xa58];                        // 0x000: device, swap chains, windows
        RenderTargetData pRenderTargets[101];                     // 0xa58
        DepthStencilData pDepthStencils[13];                      // 0x1ee8
        CubeMapRenderTargetData pCubeMapRenderTargets[2];         // 0x26b0
    };

    void SetDirtyRenderTargets();
}

extern __declspec(thread) BSGraphics::RendererContext* BSGraphics_pCurContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern BSGraphics::RendererContext* BSGraphics_pDefaultContext;
extern BSGraphics::RendererData* BSGraphics_pData;
extern bool BSGraphics_Renderer_bContextRollOptimEnabledS;

// src: PC_PDB_2019 0x141d16920
void BSGraphics::SetDirtyRenderTargets()
{
    RendererShadowState& kState = BSGraphics_pCurContext ? BSGraphics_pCurContext->kShadowState : BSGraphics_pDefaultContext->kShadowState;
    if (kState.uiDirty & 1)
    {
        ID3D11RenderTargetView* prt[8];
        unsigned int uiCount;
        if (kState.iCubeMapRenderTarget != -1)
        {
            uiCount = 1;
            prt[0] = BSGraphics_pData->pCubeMapRenderTargets[kState.iCubeMapRenderTarget].pCubeSideRTV[kState.iCubeMapRenderTargetView];
            if (kState.eSetCubeMapRenderTargetMode == SRTM_CLEAR)
            {
                BSGraphics_pContext->ClearRenderTargetView(prt[0], kState.ClearColor);
                kState.eSetCubeMapRenderTargetMode = SRTM_RESTORE;
            }
        }
        else
        {
            for (uiCount = 0; uiCount < 8 && kState.iRenderTargets[uiCount] != -1; ++uiCount)
            {
                prt[uiCount] = BSGraphics_pData->pRenderTargets[kState.iRenderTargets[uiCount]].pRTV;
                if (kState.eSetRenderTargetMode[uiCount] == SRTM_CLEAR)
                {
                    BSGraphics_pContext->ClearRenderTargetView(prt[uiCount], kState.ClearColor);
                    kState.eSetRenderTargetMode[uiCount] = SRTM_RESTORE;
                }
            }
        }

        if (kState.eSetDepthStencilMode == SRTM_CLEAR || kState.eSetDepthStencilMode == SRTM_FORCE_COPY_RESTORE)
        {
            kState.bReadOnlyDepth = false;
            kState.bReadOnlyStencil = false;
        }
        else if (kState.eSetDepthStencilMode == SRTM_CLEAR_DEPTH)
        {
            kState.bReadOnlyDepth = false;
        }
        else if (kState.eSetDepthStencilMode == SRTM_CLEAR_STENCIL)
        {
            kState.bReadOnlyStencil = false;
        }
        ID3D11DepthStencilView** ppDepthViews;
        if (kState.bReadOnlyDepth && kState.bReadOnlyStencil)
            ppDepthViews = BSGraphics_pData->pDepthStencils[kState.iDepthStencil].pReadOnlyViews;
        else if (kState.bReadOnlyDepth)
            ppDepthViews = BSGraphics_pData->pDepthStencils[kState.iDepthStencil].pReadOnlyDepthViews;
        else if (kState.bReadOnlyStencil)
            ppDepthViews = BSGraphics_pData->pDepthStencils[kState.iDepthStencil].pReadOnlyStencilViews;
        else
            ppDepthViews = BSGraphics_pData->pDepthStencils[kState.iDepthStencil].pViews;

        const int iSlice = kState.iDepthStencilSlice;
        if (ppDepthViews[iSlice])
        {
            unsigned int uiClearFlags = 0;
            if (kState.eSetDepthStencilMode == SRTM_CLEAR || kState.eSetDepthStencilMode == SRTM_FORCE_COPY_RESTORE)
                uiClearFlags = D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL;
            else if (kState.eSetDepthStencilMode == SRTM_CLEAR_STENCIL)
                uiClearFlags = D3D11_CLEAR_STENCIL;
            else if (kState.eSetDepthStencilMode == SRTM_CLEAR_DEPTH)
                uiClearFlags = D3D11_CLEAR_DEPTH;
            if (uiClearFlags)
            {
                BSGraphics_pContext->ClearDepthStencilView(ppDepthViews[iSlice], uiClearFlags, 1.0f, 0);
                kState.eSetDepthStencilMode = SRTM_RESTORE;
            }
        }
        if (uiCount)
        {
            BSGraphics_pContext->OMSetRenderTargets(uiCount, prt, ppDepthViews[iSlice]);
        }
        else
        {
            ID3D11RenderTargetView* pnullView = 0;
            BSGraphics_pContext->OMSetRenderTargets(1, &pnullView, ppDepthViews[iSlice]);
        }
        if (BSGraphics_Renderer_bContextRollOptimEnabledS)
        {
            RendererShadowState& kSaved = BSGraphics_pCurContext ? BSGraphics_pCurContext->kSavedShadowState : BSGraphics_pDefaultContext->kSavedShadowState;
            kSaved.bReadOnlyDepth = kState.bReadOnlyDepth;
            memcpy_s(kSaved.iRenderTargets, sizeof(kSaved.iRenderTargets), kState.iRenderTargets, sizeof(kState.iRenderTargets));
            kSaved.iDepthStencil = kState.iDepthStencil;
            kSaved.iDepthStencilSlice = kState.iDepthStencilSlice;
            kSaved.iCubeMapRenderTarget = kState.iCubeMapRenderTarget;
            kSaved.iCubeMapRenderTargetView = kState.iCubeMapRenderTargetView;
            memcpy_s(kSaved.eSetRenderTargetMode, sizeof(kSaved.eSetRenderTargetMode), kState.eSetRenderTargetMode,
                     sizeof(kState.eSetRenderTargetMode));
            kSaved.eSetDepthStencilMode = kState.eSetDepthStencilMode;
            kSaved.eSetCubeMapRenderTargetMode = kState.eSetCubeMapRenderTargetMode;
        }
    }
}
}   // namespace ns_BSGraphics_SetDirtyRenderTargets

// @f4 0x141d16c00  bsgraphics/win32/BSGraphicsRenderer.cpp:1099
namespace ns_BSGraphics_SetDirtyStates {
// Flushes the dirty parts of the cached render state to the device context.

struct D3D11_VIEWPORT
{
    float x, y, w, h, minZ, maxZ;
};

class ID3D11DeviceContext
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void VSSetConstantBuffers();
    virtual void PSSetShaderResources(uint32_t start, uint32_t count, void* const* views); // 0x40
    virtual void PSSetShader();
    virtual void PSSetSamplers(uint32_t start, uint32_t count, void* const* samplers); // 0x50
    virtual void VSSetShader();
    virtual void DrawIndexed();
    virtual void Draw();
    virtual void Map();
    virtual void Unmap();
    virtual void PSSetConstantBuffers();
    virtual void IASetInputLayout(void* layout); // 0x88
    virtual void IASetVertexBuffers();
    virtual void IASetIndexBuffer();
    virtual void DrawIndexedInstanced();
    virtual void DrawInstanced();
    virtual void GSSetConstantBuffers();
    virtual void GSSetShader();
    virtual void IASetPrimitiveTopology(uint32_t topology); // 0xc0
    virtual void VSSetShaderResources(uint32_t start, uint32_t count, void* const* views); // 0xc8
    virtual void VSSetSamplers(uint32_t start, uint32_t count, void* const* samplers); // 0xd0
    virtual void Begin();
    virtual void End();
    virtual void GetData();
    virtual void SetPredication();
    virtual void GSSetShaderResources();
    virtual void GSSetSamplers();
    virtual void OMSetRenderTargets();
    virtual void OMSetRenderTargetsAndUnorderedAccessViews();
    virtual void OMSetBlendState(void* state, const float* factor, uint32_t mask); // 0x118
    virtual void OMSetDepthStencilState(void* state, uint32_t ref); // 0x120
    virtual void SOSetTargets();
    virtual void DrawAuto();
    virtual void DrawIndexedInstancedIndirect();
    virtual void DrawInstancedIndirect();
    virtual void Dispatch();
    virtual void DispatchIndirect();
    virtual void RSSetState(void* state); // 0x158
    virtual void RSSetViewports(uint32_t count, const D3D11_VIEWPORT* viewports); // 0x160
    virtual void RSSetScissorRects();
    virtual void CopySubresourceRegion();
    virtual void CopyResource();
    virtual void UpdateSubresource();
    virtual void CopyStructureCount();
    virtual void ClearRenderTargetView();
    virtual void ClearUnorderedAccessViewUint();
    virtual void ClearUnorderedAccessViewFloat();
    virtual void ClearDepthStencilView();
    virtual void GenerateMips();
    virtual void SetResourceMinLOD();
    virtual void GetResourceMinLOD();
    virtual void ResolveSubresource();
    virtual void ExecuteCommandList();
    virtual void HSSetShaderResources();
    virtual void HSSetShader();
    virtual void HSSetSamplers();
    virtual void HSSetConstantBuffers();
    virtual void DSSetShaderResources(uint32_t start, uint32_t count, void* const* views); // 0x1f8
    virtual void DSSetShader();
    virtual void DSSetSamplers(uint32_t start, uint32_t count, void* const* samplers); // 0x208
    virtual void DSSetConstantBuffers();
    virtual void CSSetShaderResources(uint32_t start, uint32_t count, void* const* views); // 0x218
    virtual void CSSetUnorderedAccessViews(uint32_t start, uint32_t count, void* const* views, const uint32_t* counts); // 0x220
    virtual void CSSetShader();
    virtual void CSSetSamplers(uint32_t start, uint32_t count, void* const* samplers); // 0x230
};

struct VertexShader
{
    uint8_t  pad00[0x60];
    uint64_t inputMask; // 0x60
};

struct RendererShadowState
{
    uint32_t      dirty;            // 0x000
    uint32_t      vsViewDirty;      // 0x004
    uint32_t      vsSamplerDirty;   // 0x008
    uint32_t      dsViewDirty;      // 0x00c
    uint32_t      dsSamplerDirty;   // 0x010
    uint32_t      psViewDirty;      // 0x014
    uint32_t      psSamplerDirty;   // 0x018
    uint32_t      csViewDirty;      // 0x01c
    uint32_t      csSamplerDirty;   // 0x020
    uint32_t      csAccessDirty;    // 0x024
    uint8_t       pad028[2];
    uint8_t       useLayout;        // 0x02a
    uint8_t       pad02b[0x65];
    D3D11_VIEWPORT      viewport;         // 0x090
    int32_t       depthMode;        // 0x0a8
    int32_t       stencilMode;      // 0x0ac
    int32_t       depthOverride;    // 0x0b0
    uint32_t      stencilRef;       // 0x0b4
    int32_t       fillMode;         // 0x0b8
    int32_t       cullMode;         // 0x0bc
    int32_t       depthBias;        // 0x0c0
    int32_t       scissor;          // 0x0c4
    int32_t       blendMode;        // 0x0c8
    int32_t       blendAlpha;       // 0x0cc
    int32_t       blendWrite;       // 0x0d0
    uint8_t       blendFlag;        // 0x0d4
    uint32_t      blendExtra;       // 0x0d8
    int32_t       vsAddress[16];    // 0x0dc
    int32_t       vsFilter[16];     // 0x11c
    void*         vsViews[16];      // 0x160
    uint32_t      vsLevel[16];      // 0x1e0
    int32_t       dsAddress[16];    // 0x220
    int32_t       dsFilter[16];     // 0x260
    void*         dsViews[16];      // 0x2a0
    uint32_t      dsLevel[16];      // 0x320
    int32_t       psAddress[16];    // 0x360
    int32_t       psFilter[16];     // 0x3a0
    void*         psViews[16];      // 0x3e0
    uint32_t      psLevel[16];      // 0x460
    int32_t       csAddress[16];    // 0x4a0
    int32_t       csFilter[16];     // 0x4e0
    void*         csViews[16];      // 0x520
    uint32_t      csLevel[16];      // 0x5a0
    void*         csAccess[20];     // 0x5e0
    uint64_t      vertexDesc;       // 0x680
    VertexShader* vertexShader;     // 0x688
    uint8_t       pad690[0x18];
    uint32_t      topology;         // 0x6a8
    uint8_t       pad6ac[0x264];
};

bool BSTScatterTableKernel_SetAt_uint64_ID3D11InputLayout_NoOpPreviousValueFunctor(struct LayoutMap* map, struct LayoutEntry* entries, uint32_t hash, uint64_t* key, void** value, uint32_t* slot);
void BSTScatterTableBase_Rehash_ID3D11InputLayout(struct LayoutMap* map);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct LayoutEntry
{
    uint64_t     key;
    void*        value;
    LayoutEntry* next;
};

struct LayoutMap
{
    uint32_t     pad00;
    uint32_t     capacity;  // 0x04
    uint32_t     freeCount;
    uint32_t     lastFree;
    LayoutEntry* sentinel;  // 0x10
    void*        pad18;
    LayoutEntry* entries;   // 0x20

    LayoutEntry* Find(LayoutEntry* table, uint32_t hash, uint64_t key) const
    {
        LayoutEntry* result = 0;
        if (table) {
            LayoutEntry* e = &table[size_t(hash) & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }

    bool Lookup(uint64_t key, void*& value, uint32_t& hash) const
    {
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        LayoutEntry* e = Find(entries, hash, key);
        bool ok = e != 0;
        if (ok)
            value = e->value;
        return ok;
    }

    void Insert(uint32_t hash, const uint64_t& key, void* const& value, uint32_t& slot)
    {
        while (!BSTScatterTableKernel_SetAt_uint64_ID3D11InputLayout_NoOpPreviousValueFunctor(this, entries, hash, const_cast<uint64_t*>(&key), const_cast<void**>(&value), &slot))
            BSTScatterTableBase_Rehash_ID3D11InputLayout(this);
    }
};

struct RendererData
{
    uint8_t     pad0000[0x1b70];
    RendererShadowState state;         // 0x1b70
    RendererShadowState shadow;        // 0x2480
    uint8_t     pad2d90[0x228];
    LayoutMap   layouts;       // 0x2fb8
};

struct RendererOwner
{
    void* unk00;
    void* unk08;
};

extern __declspec(thread) RendererData* BSGraphics_pCurContext;
extern RendererData* BSGraphics_pDefaultContext;
extern RendererOwner* BSGraphics_pData;
extern uint8_t BSGraphics_Renderer_bContextRollOptimEnabledS;
extern void* BSGraphics_DepthStencilStateObject[][39];
extern void* BSGraphics_DepthStencilExStateObject[];
extern void* BSGraphics_RasterStateObject[][3][9][2];
extern void* BSGraphics_AlphaBlendStateObject[][2][13];
extern void* BSGraphics_SamplerStateObject[][5][16];
extern const float BlendFactor_BSGraphicsRenderer_2[4];

void BSD3DResourceCreator_Flush(void* a, ID3D11DeviceContext* context);
bool BSGraphics_RendererShadowState_QSameStates(RendererShadowState* state, RendererShadowState* shadow);
void BSGraphics_SetDirtyRenderTargets();
void* BSGraphics_CreateInputLayout(uint64_t desc);

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

static inline RendererShadowState* GetState()
{
    RendererData* d = BSGraphics_pCurContext;
    if (d)
        return &d->state;
    return &BSGraphics_pDefaultContext->state;
}

static inline RendererShadowState* GetShadow()
{
    RendererData* d = BSGraphics_pCurContext;
    if (d)
        return &d->shadow;
    return &BSGraphics_pDefaultContext->shadow;
}

static inline void* GetDepthState(int32_t depth, int32_t stencil)
{
    return BSGraphics_DepthStencilStateObject[depth][stencil];
}

void BSGraphics_SetDirtyStates(bool shadersOnly, bool abIsComputeShader)
{
    RendererShadowState* __restrict state = GetState();
    BSD3DResourceCreator_Flush(BSGraphics_pData->unk08, BSGraphics_pContext);
    if (state->dirty) {
        RendererShadowState* shadow = GetShadow();
        bool targets = (state->dirty & 1) != 0;
        if (BSGraphics_Renderer_bContextRollOptimEnabledS && shadow->dirty != 0xffffffff && BSGraphics_RendererShadowState_QSameStates(state, shadow))
            state->dirty = 0;
        shadow->dirty = 0;
        if ((shadersOnly && targets) || (state->dirty & 1))
            BSGraphics_SetDirtyRenderTargets();
        if (state->dirty & 2) {
            D3D11_VIEWPORT* vp = &state->viewport;
            BSGraphics_pContext->RSSetViewports(1, vp);
            shadow->viewport.x = vp->x;
            shadow->viewport.y = vp->y;
            shadow->viewport.w = vp->w;
            shadow->viewport.h = vp->h;
            shadow->viewport.minZ = vp->minZ;
            shadow->viewport.maxZ = vp->maxZ;
        }
        uint32_t flags = state->dirty;
        if (flags & 4) {
            int32_t over = state->depthOverride;
            if (over == 0)
                BSGraphics_pContext->OMSetDepthStencilState(GetDepthState(state->depthMode, state->stencilMode), state->stencilRef);
            else
                BSGraphics_pContext->OMSetDepthStencilState(BSGraphics_DepthStencilExStateObject[over], 0xff);
            shadow->depthMode = state->depthMode;
            shadow->depthOverride = over;
            shadow->stencilMode = state->stencilMode;
            shadow->stencilRef = state->stencilRef;
        }
        if (flags & 8) {
            ID3D11DeviceContext* context = BSGraphics_pContext;
            int32_t fill = state->fillMode;
            int32_t cull = state->cullMode;
            int32_t bias = state->depthBias;
            int32_t scissor = state->scissor;
            context->RSSetState(BSGraphics_RasterStateObject[fill][cull][bias][scissor]);
            shadow->fillMode = fill;
            shadow->cullMode = cull;
            shadow->depthBias = bias;
            shadow->scissor = scissor;
        }
        if (flags & 0x10) {
            ID3D11DeviceContext* context = BSGraphics_pContext;
            int32_t mode = state->blendMode;
            int32_t alpha = state->blendAlpha;
            int32_t write = state->blendWrite;
            context->OMSetBlendState(BSGraphics_AlphaBlendStateObject[mode][alpha][write], BlendFactor_BSGraphicsRenderer_2, 0xffffffff);
            shadow->blendFlag = state->blendFlag;
            shadow->blendMode = mode;
            shadow->blendExtra = state->blendExtra;
            shadow->blendAlpha = alpha;
            shadow->blendWrite = write;
        }
        if (!shadersOnly) {
            if (!abIsComputeShader && (flags & 0x20)) {
                VertexShader* shader = state->vertexShader;
                if (shader) {
                    if (state->useLayout) {
                        uint64_t desc = shader->inputMask & state->vertexDesc;
                        uint64_t uivertexdesc = desc;
                        RendererData* data = BSGraphics_pCurContext;
                        void* layout;
                        uint32_t slot;
                        if (!data->layouts.Lookup(desc, layout, slot)) {
                            layout = BSGraphics_CreateInputLayout(desc);
                            void* pinputlayout = layout;
                            uint32_t hash;
                            BSCRC32_GenerateCRC_uint64(&hash, desc, 0);
                            data->layouts.Insert(hash, uivertexdesc, pinputlayout, slot);
                        }
                        BSGraphics_pContext->IASetInputLayout(layout);
                        shadow->vertexDesc = state->vertexDesc;
                        shadow->vertexShader = shader;
                    } else {
                        BSGraphics_pContext->IASetInputLayout(0);
                    }
                }
            }
            if (flags & 0x40) {
                uint32_t topology = state->topology;
                BSGraphics_pContext->IASetPrimitiveTopology(topology);
                shadow->topology = topology;
            }
            if (abIsComputeShader)
                flags &= 0x20;
            else
                flags = 0;
            state->dirty = flags;
        }
    }

    if (!shadersOnly) {
        unsigned long i;
        uint32_t mask;
        while (state->csAccessDirty) {
            _BitScanForward(&i, state->csAccessDirty);
            state->csAccessDirty &= ~(1 << i);
            BSGraphics_pContext->CSSetUnorderedAccessViews(i, 1, &state->csAccess[i], 0);
        }
        mask = state->vsSamplerDirty;
        while (mask) {
            _BitScanForward(&i, mask);
            mask &= ~(1 << i);
            state->vsSamplerDirty = mask;
            BSGraphics_pContext->VSSetSamplers(i, 1, &BSGraphics_SamplerStateObject[state->vsAddress[i]][state->vsFilter[i]][state->vsLevel[i]]);
        }
        while (state->vsViewDirty) {
            _BitScanForward(&i, state->vsViewDirty);
            state->vsViewDirty &= ~(1 << i);
            BSGraphics_pContext->VSSetShaderResources(i, 1, &state->vsViews[i]);
        }
        mask = state->dsSamplerDirty;
        while (mask) {
            _BitScanForward(&i, mask);
            mask &= ~(1 << i);
            state->dsSamplerDirty = mask;
            BSGraphics_pContext->DSSetSamplers(i, 1, &BSGraphics_SamplerStateObject[state->dsAddress[i]][state->dsFilter[i]][state->dsLevel[i]]);
        }
        while (state->dsViewDirty) {
            _BitScanForward(&i, state->dsViewDirty);
            state->dsViewDirty &= ~(1 << i);
            BSGraphics_pContext->DSSetShaderResources(i, 1, &state->dsViews[i]);
        }
        mask = state->psSamplerDirty;
        while (mask) {
            _BitScanForward(&i, mask);
            mask &= ~(1 << i);
            state->psSamplerDirty = mask;
            BSGraphics_pContext->PSSetSamplers(i, 1, &BSGraphics_SamplerStateObject[state->psAddress[i]][state->psFilter[i]][state->psLevel[i]]);
        }
        mask = state->csSamplerDirty;
        while (mask) {
            _BitScanForward(&i, mask);
            mask &= ~(1 << i);
            state->csSamplerDirty = mask;
            BSGraphics_pContext->CSSetSamplers(i, 1, &BSGraphics_SamplerStateObject[state->csAddress[i]][state->csFilter[i]][state->csLevel[i]]);
        }
        while (state->psViewDirty) {
            _BitScanForward(&i, state->psViewDirty);
            state->psViewDirty &= ~(1 << i);
            BSGraphics_pContext->PSSetShaderResources(i, 1, &state->psViews[i]);
        }
        while (state->csViewDirty) {
            _BitScanForward(&i, state->csViewDirty);
            state->csViewDirty &= ~(1 << i);
            BSGraphics_pContext->CSSetShaderResources(i, 1, &state->csViews[i]);
        }
    }
}
}   // namespace ns_BSGraphics_SetDirtyStates

// @f4 0x141d17be0  bsgraphics/win32/BSGraphicsRenderer.cpp:1686
namespace ns_BSGraphics_CreateSwapChainRenderTarget {
class BSD3DResourceCreator;
namespace BSGraphics
{
    struct RendererShadowState;
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    enum Format : int { RGBA8 = DXGI_FORMAT_R8G8B8A8_UNORM };
    struct RenderTargetProperties
    {
        unsigned int uiWidth, uiHeight;
        Format eFormat;
        unsigned int uiMultiSample;
        bool bCopyable, bSupportUnorderedAccess, bAllowMipGeneration, bForceLinear;
        int iMipLevel;
        unsigned int uiTextureTarget;
        bool bEnableFastClear;
    };

    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
    };

    class RenderTargetManager
    {
    public:
        void SetFrameBufferProperties(const RenderTargetProperties&);
    };
    void CreateSwapChainRenderTarget(unsigned int auiIndex);
}
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::RendererData* BSGraphics_pData;
extern ID3D11Device* BSGraphics_pDevice;
extern const IID GUID_6f15aaf2_d208_4e89_9ab4_489535d34f9c; // IID_ID3D11Texture2D
extern unsigned int BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight, BSGraphics_gState_uiScreenWidth, BSGraphics_gState_uiScreenHeight;

// src: PC_PDB_2019 0x141d17be0
void BSGraphics::CreateSwapChainRenderTarget(unsigned int auiIndex)
{
    ID3D11Texture2D* ptex;
    BSGraphics_pData->renderWindow[auiIndex].swapChain->GetBuffer(0, GUID_6f15aaf2_d208_4e89_9ab4_489535d34f9c, reinterpret_cast<void**>(&ptex));
    BSGraphics_pDevice->CreateRenderTargetView(ptex, 0, &BSGraphics_pData->renderWindow[auiIndex].swapChainRenderTarget.rtView);
    BSGraphics_pDevice->CreateShaderResourceView(ptex, 0, &BSGraphics_pData->renderWindow[auiIndex].swapChainRenderTarget.srView);
    BSGraphics_pDevice->CreateUnorderedAccessView(ptex, 0, &BSGraphics_pData->renderWindow[auiIndex].swapChainRenderTarget.uaView);
    D3D11_TEXTURE2D_DESC desc;
    ptex->GetDesc(&desc);
    if (auiIndex < 2) {
        BSGraphics_gState_uiBackBufferWidth = desc.Width;
        BSGraphics_gState_uiBackBufferHeight = desc.Height;
        BSGraphics_gState_uiScreenWidth = desc.Width;
        BSGraphics_gState_uiScreenHeight = desc.Height;
    } else {
        BSGraphics_gState_uiBackBufferWidth = desc.Width > BSGraphics_gState_uiBackBufferWidth ? desc.Width : BSGraphics_gState_uiBackBufferWidth;
        BSGraphics_gState_uiBackBufferHeight = desc.Height > BSGraphics_gState_uiBackBufferHeight ? desc.Height : BSGraphics_gState_uiBackBufferHeight;
    }
    RenderTargetProperties props;
    props.uiHeight = desc.Height;
    props.uiWidth = desc.Width;
    props.bCopyable = false;
    props.bSupportUnorderedAccess = true;
    props.eFormat = RGBA8;
    props.uiMultiSample = 0;
    BSGraphics_gRenderTargetManager.SetFrameBufferProperties(props);
    BSGraphics_pData->renderWindow[auiIndex].swapChainRenderTarget.copyTexture = 0;
    ptex->Release();
}
}   // namespace ns_BSGraphics_CreateSwapChainRenderTarget

// @f4 0x141d18040  bsgraphics/win32/BSGraphicsRenderer.cpp:1836
namespace ns_BSGraphics_CreateConstantBuffers {
// Creates the renderer's pools of dynamic constant buffers: for each pool, one buffer for every multiple of 16 bytes
// up to the pool's limit (slot 0 stays unused), then three single buffers of fixed sizes.

typedef unsigned int UINT;

enum D3D11_USAGE
{
    D3D11_USAGE_DEFAULT = 0,
    D3D11_USAGE_IMMUTABLE = 1,
    D3D11_USAGE_DYNAMIC = 2,
    D3D11_USAGE_STAGING = 3,
};

enum D3D11_BIND_FLAG
{
    D3D11_BIND_CONSTANT_BUFFER = 0x4,
};

enum D3D11_CPU_ACCESS_FLAG
{
    D3D11_CPU_ACCESS_WRITE = 0x10000,
};

// The Direct3D 11 buffer description.  src: Windows SDK (d3d11.h)
struct D3D11_BUFFER_DESC
{
    UINT ByteWidth;           // 00
    D3D11_USAGE Usage;        // 04
    UINT BindFlags;           // 08
    UINT CPUAccessFlags;      // 0C
    UINT MiscFlags;           // 10
    UINT StructureByteStride; // 14
};

struct D3D11_SUBRESOURCE_DATA;
struct ID3D11Buffer;

// The start of the Direct3D 11 device interface.  src: Windows SDK (d3d11.h)
class ID3D11Device
{
public:
    virtual long __stdcall QueryInterface(const void* riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall CreateBuffer(const D3D11_BUFFER_DESC* desc, const D3D11_SUBRESOURCE_DATA* initialData,
                                        ID3D11Buffer** buffer) = 0;
};

extern ID3D11Device* BSGraphics_pDevice;

struct Context
{
    uint64_t unk00; // 00
    ID3D11Buffer* buffers8[541]; // 8: one buffer per 16-byte size below 0x21D0
    ID3D11Buffer* buffers10F0[20]; // 10F0: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1190[10]; // 1190: one buffer per 16-byte size below 0xA0
    ID3D11Buffer* buffers11E0[28]; // 11E0: one buffer per 16-byte size below 0x1C0
    ID3D11Buffer* buffers12C0[20]; // 12C0: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1360[10]; // 1360: one buffer per 16-byte size below 0xA0
    ID3D11Buffer* buffers13B0[20]; // 13B0: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1450[20]; // 1450: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers14F0[10]; // 14F0: one buffer per 16-byte size below 0xA0
    ID3D11Buffer* buffers1540[20]; // 1540: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers15E0[36]; // 15E0: one buffer per 16-byte size below 0x240
    ID3D11Buffer* buffers1700[20]; // 1700: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers17A0[40]; // 17A0: one buffer per 16-byte size below 0x280
    ID3D11Buffer* buffers18E0[20]; // 18E0: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1980[20]; // 1980: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1A20[34]; // 1A20: one buffer per 16-byte size below 0x220
    ID3D11Buffer* unk1B30;   // 1B30
    ID3D11Buffer* unk1B38;   // 1B38
    ID3D11Buffer* unk1B40;   // 1B40
    ID3D11Buffer* unk1B48;   // 1B48
};

void BSGraphics_CreateConstantBuffers(Context* apContext)
{
    D3D11_BUFFER_DESC desc;
    desc.Usage = D3D11_USAGE_DYNAMIC;
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;

    for (uint32_t index = 1; index < 541; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->buffers8[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->buffers10F0[index]);
    }
    for (uint32_t index = 1; index < 10; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->buffers1190[index]);
    }
    for (uint32_t index = 1; index < 28; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->buffers11E0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->buffers12C0[index]);
    }
    for (uint32_t index = 1; index < 10; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->buffers1360[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->buffers13B0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->buffers1450[index]);
    }
    for (uint32_t index = 1; index < 10; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->buffers14F0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->buffers1540[index]);
    }
    for (uint32_t index = 1; index < 36; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->buffers15E0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->buffers1700[index]);
    }
    for (uint32_t index = 1; index < 40; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->buffers17A0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->buffers18E0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->buffers1980[index]);
    }
    for (uint32_t index = 1; index < 34; ++index) {
        desc.ByteWidth = index * 16;
        BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->buffers1A20[index]);
    }

    desc.ByteWidth = 0x2F0;
    BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->unk1B38);
    desc.ByteWidth = 0x240;
    BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->unk1B40);
    desc.ByteWidth = 0xFFF0;
    BSGraphics_pDevice->CreateBuffer(&desc, 0, &apContext->unk1B48);
}
}   // namespace ns_BSGraphics_CreateConstantBuffers

// @f4 0x141d18450  bsgraphics/win32/BSGraphicsRenderer.cpp:1972
namespace ns_BSGraphics_CreateDynamicGeometryBuffer {
struct ID3D11Buffer;
struct ID3D11Query;
struct ID3D11Device;
enum D3D11_USAGE { D3D11_USAGE_DEFAULT, D3D11_USAGE_IMMUTABLE, D3D11_USAGE_DYNAMIC };
enum {
  D3D11_BIND_VERTEX_BUFFER = 1,
  D3D11_BIND_INDEX_BUFFER = 2,
  D3D11_CPU_ACCESS_WRITE = 0x10000,
  D3D11_QUERY_EVENT = 0
};
struct D3D11_BUFFER_DESC {
  unsigned ByteWidth;
  D3D11_USAGE Usage;
  unsigned BindFlags, CPUAccessFlags, MiscFlags, StructureByteStride;
};
struct D3D11_SUBRESOURCE_DATA {
  const void *pSysMem;
  unsigned SysMemPitch, SysMemSlicePitch;
};
struct D3D11_QUERY_DESC {
  unsigned Query, MiscFlags;
};
struct DeviceMethods {
  void *unknownMethods[3];
  long (*CreateBuffer)(ID3D11Device *, const D3D11_BUFFER_DESC *, const D3D11_SUBRESOURCE_DATA *,
                       ID3D11Buffer **);
  void *resourceAndStateMethods[20];
  long (*CreateQuery)(ID3D11Device *, const D3D11_QUERY_DESC *, ID3D11Query **);
};
struct ID3D11Device {
  const DeviceMethods *methods;
};
namespace DirectX {
namespace PackedVector {
inline unsigned short XMConvertFloatToHalf(float value) {
  unsigned bits = *reinterpret_cast<const unsigned *>(&value);
  unsigned sign = (bits >> 16) & 0x8000;
  bits &= 0x7fffffff;
  unsigned mantissa;
  if (bits > 0x47ffefff) {
    mantissa = 0x7fff;
  } else {
    if (bits < 0x38800000) {
      unsigned shift = 113 - (bits >> 23);
      bits = ((bits & 0x7fffff) | 0x800000) >> shift;
    } else {
      bits += 0xc8000000;
    }
    mantissa = ((bits + 0xfff + ((bits >> 13) & 1)) >> 13) & 0x7fff;
  }
  return static_cast<unsigned short>(sign | mantissa);
}
} // namespace PackedVector
} // namespace DirectX

extern ID3D11Device *BSGraphics_pDevice;
namespace BSGraphics {
class Context {
public:
  char rendererState[11664];
  ID3D11Buffer *pDynamicVertexBuffer[8];
  ID3D11Query *pDynamicVertexBufferAvailQuery[8];
  int bDynamicVertexBufferAvail[8];
  unsigned uiCurrentDynamicVertexBuffer, uiCurrentDynamicVertexBufferOffset;
  ID3D11Buffer *pSharedParticleIndexBuffer, *pSharedParticleStaticBuffer;
};

// src: PC_PDB_2019 0x141d18450
void CreateDynamicGeometryBuffer(Context *apContext) {
  D3D11_BUFFER_DESC vbdesc;
  vbdesc.ByteWidth = 1024 * 1024;
  vbdesc.Usage = D3D11_USAGE_DYNAMIC;
  vbdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
  vbdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
  vbdesc.MiscFlags = 0;
  vbdesc.StructureByteStride = 0;
  for (unsigned i = 0; i < 8; ++i) {
    BSGraphics_pDevice->methods->CreateBuffer(BSGraphics_pDevice, &vbdesc, 0,
                                         &apContext->pDynamicVertexBuffer[i]);
    D3D11_QUERY_DESC queryDesc = {D3D11_QUERY_EVENT, 0};
    BSGraphics_pDevice->methods->CreateQuery(BSGraphics_pDevice, &queryDesc,
                                        &apContext->pDynamicVertexBufferAvailQuery[i]);
    apContext->bDynamicVertexBufferAvail[i] = 1;
  }
  MemoryManager::AutoScrapBuffer indices(1024 * 6 * sizeof(unsigned short), 8);
  unsigned short *pindicesA = static_cast<unsigned short *>(indices.pPtr);
  unsigned short vertex = 0;
  for (unsigned i = 0; i < 1024; ++i) {
    *pindicesA++ = vertex++;
    *pindicesA++ = vertex++;
    *pindicesA++ = vertex;
    vertex -= 2;
    *pindicesA++ = vertex;
    vertex += 2;
    *pindicesA++ = vertex++;
    *pindicesA++ = vertex++;
  }
  D3D11_BUFFER_DESC ibdesc = {1024 * 12, D3D11_USAGE_DEFAULT, D3D11_BIND_INDEX_BUFFER, 0, 0, 0};
  D3D11_SUBRESOURCE_DATA ibdata;
  ibdata.pSysMem = indices.pPtr;
  BSGraphics_pDevice->methods->CreateBuffer(BSGraphics_pDevice, &ibdesc, &ibdata,
                                       &apContext->pSharedParticleIndexBuffer);
  MemoryManager::AutoScrapBuffer texcoords(1024 * 8 * sizeof(unsigned short), 8);
  unsigned short *ptexcoordsA = static_cast<unsigned short *>(texcoords.pPtr);
  const unsigned short zero = DirectX::PackedVector::XMConvertFloatToHalf(0.0f);
  const unsigned short one = DirectX::PackedVector::XMConvertFloatToHalf(1.0f);
  for (unsigned i = 0; i < 1024; ++i) {
    *ptexcoordsA++ = zero;
    *ptexcoordsA++ = one;
    *ptexcoordsA++ = one;
    *ptexcoordsA++ = one;
    *ptexcoordsA++ = one;
    *ptexcoordsA++ = zero;
    *ptexcoordsA++ = zero;
    *ptexcoordsA++ = zero;
  }
  vbdesc.ByteWidth = 1024 * 16;
  vbdesc.Usage = D3D11_USAGE_DEFAULT;
  vbdesc.CPUAccessFlags = 0;
  vbdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
  vbdesc.MiscFlags = 0;
  vbdesc.StructureByteStride = 0;
  D3D11_SUBRESOURCE_DATA vbdata;
  vbdata.pSysMem = texcoords.pPtr;
  BSGraphics_pDevice->methods->CreateBuffer(BSGraphics_pDevice, &vbdesc, &vbdata,
                                       &apContext->pSharedParticleStaticBuffer);
}
} // namespace BSGraphics
}   // namespace ns_BSGraphics_CreateDynamicGeometryBuffer

// @f4 0x141d18740  bsgraphics/win32/BSGraphicsRenderer.cpp:2057
namespace ns_BSGraphics_DestroyConstantBuffers {
struct _GUID;
struct IUnknown {
    virtual long QueryInterface(const _GUID& iid, void** object) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3D11Buffer : IUnknown {};

struct ID3D11DeviceContext;

namespace BSGraphics {
struct Context {
    ID3D11DeviceContext* deferredContext;
    ID3D11Buffer* shaderConstantBuffer[541];
    ID3D11Buffer* vertexShaderConstantBufferTechnique[20];
    ID3D11Buffer* vertexShaderConstantBufferMaterial[10];
    ID3D11Buffer* vertexShaderConstantBufferGeometry[28];
    ID3D11Buffer* hullShaderConstantBufferTechnique[20];
    ID3D11Buffer* hullShaderConstantBufferMaterial[10];
    ID3D11Buffer* hullShaderConstantBufferGeometry[20];
    ID3D11Buffer* domainShaderConstantBufferTechnique[20];
    ID3D11Buffer* domainShaderConstantBufferMaterial[10];
    ID3D11Buffer* domainShaderConstantBufferGeometry[20];
    ID3D11Buffer* pixelShaderConstantBufferTechnique[36];
    ID3D11Buffer* pixelShaderConstantBufferMaterial[20];
    ID3D11Buffer* pixelShaderConstantBufferGeometry[40];
    ID3D11Buffer* computeShaderConstantBufferTechnique[20];
    ID3D11Buffer* computeShaderConstantBufferMaterial[20];
    ID3D11Buffer* computeShaderConstantBufferGeometry[34];
    ID3D11Buffer* alphaTestConstantBuffer;
    ID3D11Buffer* perFrameConstantBuffer;
    ID3D11Buffer* computeConstantBuffer;
    ID3D11Buffer* instanceTransformConstantBuffer;
};

// src: REASONED from the constant buffer pools and the renderer context layout
void ReleaseConstantBuffers(Context* apContext) {
    for (size_t slot = 1; slot < _countof(apContext->shaderConstantBuffer); ++slot)
        apContext->shaderConstantBuffer[slot]->Release();
    for (size_t slot = 1; slot < _countof(apContext->vertexShaderConstantBufferTechnique); ++slot)
        apContext->vertexShaderConstantBufferTechnique[slot]->Release();
    for (size_t slot = 1; slot < _countof(apContext->vertexShaderConstantBufferMaterial); ++slot)
        apContext->vertexShaderConstantBufferMaterial[slot]->Release();
    for (size_t slot = 1; slot < _countof(apContext->vertexShaderConstantBufferGeometry); ++slot)
        apContext->vertexShaderConstantBufferGeometry[slot]->Release();
    for (size_t slot = 1; slot < _countof(apContext->hullShaderConstantBufferTechnique); ++slot)
        apContext->hullShaderConstantBufferTechnique[slot]->Release();
    for (size_t slot = 1; slot < _countof(apContext->hullShaderConstantBufferMaterial); ++slot)
        apContext->hullShaderConstantBufferMaterial[slot]->Release();
    for (size_t slot = 1; slot < _countof(apContext->hullShaderConstantBufferGeometry); ++slot)
        apContext->hullShaderConstantBufferGeometry[slot]->Release();
    for (size_t slot = 1; slot < _countof(apContext->domainShaderConstantBufferTechnique); ++slot)
        apContext->domainShaderConstantBufferTechnique[slot]->Release();
    for (size_t slot = 1; slot < _countof(apContext->domainShaderConstantBufferMaterial); ++slot)
        apContext->domainShaderConstantBufferMaterial[slot]->Release();
    for (size_t slot = 1; slot < _countof(apContext->domainShaderConstantBufferGeometry); ++slot)
        apContext->domainShaderConstantBufferGeometry[slot]->Release();
    for (size_t slot = 1; slot < _countof(apContext->pixelShaderConstantBufferTechnique); ++slot)
        apContext->pixelShaderConstantBufferTechnique[slot]->Release();
    for (size_t slot = 1; slot < _countof(apContext->pixelShaderConstantBufferMaterial); ++slot)
        apContext->pixelShaderConstantBufferMaterial[slot]->Release();
    for (size_t slot = 1; slot < _countof(apContext->pixelShaderConstantBufferGeometry); ++slot)
        apContext->pixelShaderConstantBufferGeometry[slot]->Release();
    for (size_t slot = 1; slot < _countof(apContext->computeShaderConstantBufferTechnique); ++slot)
        apContext->computeShaderConstantBufferTechnique[slot]->Release();
    for (size_t slot = 1; slot < _countof(apContext->computeShaderConstantBufferMaterial); ++slot)
        apContext->computeShaderConstantBufferMaterial[slot]->Release();
    for (size_t slot = 1; slot < _countof(apContext->computeShaderConstantBufferGeometry); ++slot)
        apContext->computeShaderConstantBufferGeometry[slot]->Release();
    apContext->perFrameConstantBuffer->Release();
    apContext->computeConstantBuffer->Release();
    apContext->instanceTransformConstantBuffer->Release();
}
}
}   // namespace ns_BSGraphics_DestroyConstantBuffers

// @f4 0x141d189b0  bsgraphics/win32/BSGraphicsRenderer.cpp:2133
namespace ns_BSGraphics_InitD3D {
extern "C" void* memset(void*, int, uint64_t);

struct Context;

struct Renderer
{
    uint8_t pad0[0x88];
    void* mBackBuffer;
    void* mDepthBuffer;
    uint8_t pad98[0x8];
    void* mMSAABuffer;
    uint8_t pada8[0x9c0];
    void* mSwapChainTarget;
    void* mSwapChainTarget2;
    uint8_t pada78[0x8];
    void* mSwapChainTarget3;
};

struct RendererInitOSData
{
    uint8_t pad0[0x2c];
    uint32_t mCreateSwapChain;
};

extern Renderer* BSGraphics_pData;
extern unsigned char BSGraphics_gRenderTargetManager[];
extern void (*BSGraphics_gRenderTargetManager_Create)();
extern Context* BSGraphics_pDefaultContext;
extern __declspec(thread) int etMemContextS;
extern __declspec(thread) Context* BSGraphics_pCurContext;

void BSGraphics_CreateD3DAndSwapChain();
void BSGraphics_CreateSwapChainRenderTarget(unsigned int);
void BSGraphics_RenderTargetManager_DestroyRenderTargets(void*);
void BSGraphics_CreateAlphaBlendStateObjects();
void BSGraphics_CreateDepthStencilStateObjects();
void BSGraphics_CreateRasterStateObjects();
void BSGraphics_CreateSamplerStateObjects();
Context* BSGraphics_Context_ctor(Context*);
void BSGraphics_CreateDynamicGeometryBuffer(Context*);
void BSGraphics_CreateConstantBuffers(Context*);

static inline void* Allocate(uint64_t size, uint32_t alignment, bool aligned)
{
    return MemoryManager::Instance().Allocate(size, alignment, aligned);
}

enum MEM_CONTEXT
{
    kRenderer = 0x18
};

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    int previousContext;
};

void BSGraphics_InitD3D(const RendererInitOSData& aOSData)
{
    memset((uint8_t*)BSGraphics_pData + 0x1d48, 0, 0x7b8);
    BSGraphics_CreateD3DAndSwapChain();

    if (aOSData.mCreateSwapChain != 0)
    {
        BSGraphics_CreateSwapChainRenderTarget(0);
        BSGraphics_pData->mSwapChainTarget = BSGraphics_pData->mBackBuffer;
        BSGraphics_pData->mSwapChainTarget2 = BSGraphics_pData->mDepthBuffer;
        BSGraphics_pData->mSwapChainTarget3 = BSGraphics_pData->mMSAABuffer;
    }

    BSGraphics_RenderTargetManager_DestroyRenderTargets(BSGraphics_gRenderTargetManager);

    if (BSGraphics_gRenderTargetManager_Create)
        BSGraphics_gRenderTargetManager_Create();

    BSGraphics_CreateAlphaBlendStateObjects();
    BSGraphics_CreateDepthStencilStateObjects();
    BSGraphics_CreateRasterStateObjects();
    BSGraphics_CreateSamplerStateObjects();

    Context* context = 0;
    {
        AutoMemContext memContext(kRenderer);
        void* memory = Allocate(0x2ff0, 0, false);
        if (memory)
            context = BSGraphics_Context_ctor((Context*)memory);
        else
            context = 0;
        BSGraphics_CreateDynamicGeometryBuffer(context);
        BSGraphics_CreateConstantBuffers(context);
    }

    BSGraphics_pDefaultContext = context;
    BSGraphics_pCurContext = context;
}
}   // namespace ns_BSGraphics_InitD3D

// @f4 0x141d18b20  bsgraphics/win32/BSGraphicsRenderer.cpp:8199
namespace ns_BSGraphics_InitOcclusionQueries {
// src: PC_PDB_2019 0x141d18b20

namespace BSGraphics
{
    typedef struct
    {
        ID3D11Query* pQuery;
        volatile long state;
        unsigned int pad;
    } OcclusionQuery;

    void InitOcclusionQueries();
}

namespace BSTLocklessQueue
{
    typedef struct
    {
        BSGraphics::OcclusionQuery* m_slots[512];
        char pad0[0x80];
        volatile long m_tail;
        char pad1[0x7c];
        volatile long m_outHead;
        char pad2[0x7c];
        volatile long m_head;
        char pad3[0x80];

        void Add(BSGraphics::OcclusionQuery* apElement)
        {
            long head = m_head;
            for (;;)
            {
                long next = head + 1;
                if (((m_tail ^ next) & 0x1ff) == 0)
                {
                    Sleep(0);
                    head = m_head;
                    continue;
                }
                if (_InterlockedCompareExchange((long*)&m_head, next, head) == head)
                    break;
                head = m_head;
            }
            m_slots[head & 0x1ff] = apElement;
            long outHead = m_outHead;
            while (m_slots[outHead & 0x1ff] != 0)
            {
                if (m_outHead == m_head)
                    break;
                if (_InterlockedCompareExchange((long*)&m_outHead, outHead + 1, outHead) != outHead)
                    break;
                outHead = m_outHead;
            }
        }
    } PtrMultiProdConsOcclusionQueue;
}

extern BSGraphics::OcclusionQuery BSGraphics_OcclusionQueryA[256];
extern BSTLocklessQueue::PtrMultiProdConsOcclusionQueue BSGraphics_OcclusionQueryPool;
extern ID3D11Device* BSGraphics_pDevice;

void BSGraphics::InitOcclusionQueries()
{
    for (unsigned int i = 0; i < 256; ++i)
    {
        if (!BSGraphics_OcclusionQueryA[i].pQuery)
        {
            D3D11_QUERY_DESC queryDesc;
            queryDesc.Query = D3D11_QUERY_OCCLUSION;
            queryDesc.MiscFlags = 0;
            BSGraphics_pDevice->CreateQuery(&queryDesc, &BSGraphics_OcclusionQueryA[i].pQuery);
            _InterlockedExchange(&BSGraphics_OcclusionQueryA[i].state, 0);
            BSGraphics_OcclusionQueryPool.Add(&BSGraphics_OcclusionQueryA[i]);
        }
    }
}
}   // namespace ns_BSGraphics_InitOcclusionQueries

// @f4 0x141d18c40  bsgraphics/win32/BSGraphicsRenderer.cpp:4491
namespace ns_BSGraphics_CSSetBufferUAV {
// The per-thread object that receives the flag update.  src: reasoned name
class TlsObject {
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void VSSetConstantBuffers();
    virtual void PSSetShaderResources();
    virtual void PSSetShader();
    virtual void PSSetSamplers();
    virtual void VSSetShader();
    virtual void DrawIndexed();
    virtual void Draw();
    virtual void Map();
    virtual void Unmap();
    virtual void PSSetConstantBuffers();
    virtual void IASetInputLayout();
    virtual void IASetVertexBuffers();
    virtual void IASetIndexBuffer();
    virtual void DrawIndexedInstanced();
    virtual void DrawInstanced();
    virtual void GSSetConstantBuffers();
    virtual void GSSetShader();
    virtual void IASetPrimitiveTopology();
    virtual void VSSetShaderResources();
    virtual void VSSetSamplers();
    virtual void Begin();
    virtual void End();
    virtual void GetData();
    virtual void SetPredication();
    virtual void GSSetShaderResources();
    virtual void GSSetSamplers();
    virtual void OMSetRenderTargets();
    virtual void OMSetRenderTargetsAndUnorderedAccessViews();
    virtual void OMSetBlendState();
    virtual void OMSetDepthStencilState();
    virtual void SOSetTargets();
    virtual void DrawAuto();
    virtual void DrawIndexedInstancedIndirect();
    virtual void DrawInstancedIndirect();
    virtual void Dispatch();
    virtual void DispatchIndirect();
    virtual void RSSetState();
    virtual void RSSetViewports();
    virtual void RSSetScissorRects();
    virtual void CopySubresourceRegion();
    virtual void CopyResource();
    virtual void UpdateSubresource();
    virtual void CopyStructureCount();
    virtual void ClearRenderTargetView();
    virtual void ClearUnorderedAccessViewUint();
    virtual void ClearUnorderedAccessViewFloat();
    virtual void ClearDepthStencilView();
    virtual void GenerateMips();
    virtual void SetResourceMinLOD();
    virtual void GetResourceMinLOD();
    virtual void ResolveSubresource();
    virtual void ExecuteCommandList();
    virtual void HSSetShaderResources();
    virtual void HSSetShader();
    virtual void HSSetSamplers();
    virtual void HSSetConstantBuffers();
    virtual void DSSetShaderResources();
    virtual void DSSetShader();
    virtual void DSSetSamplers();
    virtual void DSSetConstantBuffers();
    virtual void CSSetShaderResources();
    virtual void Update(uint32_t bit, int one, void* argument, void* zero);  // slot 0x220

    uint8_t m_pad08[8];
};

// The default argument when no object is supplied.  src: reasoned name
extern "C" uint8_t pnullview_BSGraphicsRenderer[];
// The default target object.  src: reasoned name
extern "C" void* BSGraphics_pDefaultContext;

// Thread-local state at .tls offsets 0xb18 and 0xb20.  src: reasoned name
extern "C" __declspec(thread) TlsObject* BSGraphics_pContext;
extern "C" __declspec(thread) void* BSGraphics_pCurContext;

// The object carrying the flag word at +0x24.  src: reasoned name
struct FlagObject {
    uint8_t m_pad00[0x24];
    uint32_t m_flags24;  // +0x24
};

// The thread's settings block, or the process-wide fallback.  src: reasoned name
__forceinline FlagObject* GetFlagObject()
{
    void* base = BSGraphics_pCurContext;
    if (base != NULL)
        return (FlagObject*)((char*)base + 0x1b70);
    return (FlagObject*)((char*)BSGraphics_pDefaultContext + 0x1b70);
}

// Clears the given bit in the thread's flag object.  src: reasoned name
void ClearFlag(uint32_t auiSlot, void* apBuffer)
{
    void* argument = apBuffer != NULL ? (char*)apBuffer + 0x20 : (char*)pnullview_BSGraphicsRenderer;

    BSGraphics_pContext->Update(auiSlot, 1, argument, NULL);

    GetFlagObject()->m_flags24 &= ~(1u << auiSlot);
}
}   // namespace ns_BSGraphics_CSSetBufferUAV

// @f4 0x141d18ce0  bsgraphics/win32/BSGraphicsRenderer.cpp:4505
namespace ns_BSGraphics_CSSetBufferSR {

namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        BSTAtomicValue<unsigned int> SRAcquire, UAVAcquire, PendingRequests;
        unsigned int DataOffset;
        bool InvalidCpuData, HeapAllocated;
        volatile bool PendingCopy;
    };
    struct __declspec(align(16)) RendererShadowState
    {
        int uiDirty;
        int uiVSTextureDirty;
        int uiVSTextureStateDirty;
        int uiDSTextureDirty;
        int uiDSTextureStateDirty;
        int uiPSTextureDirty;
        int uiPSTextureStateDirty;
        int uiCSTextureDirty;
    };
    struct ConstantGroup
    {
        ID3D11Buffer* buffer;
        float* data;
        bool dataIsCPUWorkBuffer;
    };

    template<unsigned int Techniques, unsigned int Materials, unsigned int Geometries>
    struct StageBuffers
    {
        ID3D11Buffer* technique[Techniques];
        ID3D11Buffer* material[Materials];
        ID3D11Buffer* geometry[Geometries];
    };

    class Context
    {
    public:
        ID3D11DeviceContext* deferredContext;
        ID3D11Buffer* shaderConstantBuffer[541];
        StageBuffers<20, 10, 28> vertexBuffers;
        StageBuffers<20, 10, 20> hullBuffers, domainBuffers;
        StageBuffers<36, 20, 40> pixelBuffers;
        StageBuffers<20, 20, 34> computeBuffers;
        ID3D11Buffer* alphaTestConstantBuffer;
        ID3D11Buffer* perFrameConstantBuffer;
        ID3D11Buffer* computeConstantBuffer;
        ID3D11Buffer* instanceTransformConstantBuffer;
        ConstantGroup miscConstantGroup;
        RendererShadowState shadowState;
    };
    void CSSetBufferSR(unsigned int aSlot, Buffer* apBuffer);
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern ID3D11ShaderResourceView* pnullview_BSGraphicsRenderer_2;

// src: PC_PDB_2019 0x141d18ce0
void BSGraphics::CSSetBufferSR(unsigned int aSlot, Buffer* apBuffer)
{
    BSGraphics_pContext->CSSetShaderResources(aSlot, 1, apBuffer ? &apBuffer->pShaderResource : &pnullview_BSGraphicsRenderer_2);
    RendererShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    state.uiCSTextureDirty &= ~(1U << aSlot);
}
}   // namespace ns_BSGraphics_CSSetBufferSR

// @f4 0x141d18d70  bsgraphics/win32/BSGraphicsRenderer.cpp:4519
namespace ns_BSGraphics_VSSetBufferSR {
// Binds a vertex-shader shader resource view and clears the matching dirty bit.
// BSGraphics::VSSetBufferSR  // src: PDB 1.10.155

extern unsigned tls_index;                  // thread-local storage index  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pContext;  // device context bound to this thread  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pCurContext;  // renderer context bound to this thread  // src: PDB 1.10.155
extern void* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext  // src: CommonLibF4
extern void* pnullview_BSGraphicsRenderer_3;                     // null shader-resource view  // src: PDB 1.10.155

struct D3D11DeviceContextVtbl
{
    char pad_0000[0xC8];
    void (__fastcall *VSSetShaderResources)(void* aContext, unsigned int aStartSlot, unsigned int aNumViews, void** aResources);
};

struct D3D11DeviceContext
{
    D3D11DeviceContextVtbl* vtable;
};

struct Buffer
{
    char pad_0000[0x18];
    void* pShaderResource;  // 0018
};

struct BSGraphicsRendererShadowState
{
    int uiDirty;                    // 0000
    unsigned int uiVSTextureDirty;  // 0004
};

struct BSGraphicsRenderer
{
    char pad_0000[0x1B70];
    BSGraphicsRendererShadowState shadowState;  // 1B70
};

void BSGraphics_VSSetBufferSR(unsigned int aSlot, Buffer* apBuffer)
{
    unsigned int numViews = 1;
    void** resources;
    if (apBuffer != nullptr)
        resources = &apBuffer->pShaderResource;
    else
        resources = &pnullview_BSGraphicsRenderer_3;

    D3D11DeviceContext* device = (D3D11DeviceContext*)BSGraphics_pContext;
    device->vtable->VSSetShaderResources(device, aSlot, numViews, resources);

    BSGraphicsRendererShadowState* state;
    if (BSGraphics_pCurContext != nullptr)
        state = &((BSGraphicsRenderer*)BSGraphics_pCurContext)->shadowState;
    else
        state = &((BSGraphicsRenderer*)BSGraphics_pDefaultContext)->shadowState;
    state->uiVSTextureDirty &= ~(numViews << aSlot);
}
}   // namespace ns_BSGraphics_VSSetBufferSR

// @f4 0x141d18e40  bsgraphics/win32/BSGraphicsRenderer.cpp:4551
namespace ns_BSGraphics_ClearBufferUAVSRV {
extern "C" void BSD3DResourceCreator_AddSRVToRelease_Buffer(void* self, void* obj);
extern "C" void BSD3DResourceCreator_AddUAVToRelease_Buffer(void* self, void* obj);
extern "C" void* BSGraphics_pData;

struct Buffer {
    uint8_t unk00[0x3c];
    uint32_t unk3c;
    uint32_t unk40;
};

extern "C" void BSGraphics_ClearBufferUAVSRV(Buffer* apBuffer)
{
    if (apBuffer->unk3c > 0) {
        void* mgr = BSGraphics_pData;
        BSD3DResourceCreator_AddSRVToRelease_Buffer(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 8), apBuffer);
    }
    if (apBuffer->unk40 > 0) {
        void* mgr = BSGraphics_pData;
        BSD3DResourceCreator_AddUAVToRelease_Buffer(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 8), apBuffer);
    }
}
}   // namespace ns_BSGraphics_ClearBufferUAVSRV

// @f4 0x141d18e90  bsgraphics/win32/BSGraphicsRenderer.cpp:4981
namespace ns_BSGraphics_CopyBuffer {
struct Buffer;
struct Localm28;
struct Arg3;
class ID3D11DeviceContext;

struct Buffer
{
	unsigned __int64 u0;
};

#pragma pack(push, 1)
struct Localm28
{
	unsigned int u0;
	unsigned __int64 u4;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
};
#pragma pack(pop)

struct Arg3
{
	unsigned __int64 u0;
};

class ID3D11DeviceContext
{

public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
	virtual void GetDevice();
	virtual void GetPrivateData();
	virtual void SetPrivateData();
	virtual void SetPrivateDataInterface();
	virtual void VSSetConstantBuffers();
	virtual void PSSetShaderResources();
	virtual void PSSetShader();
	virtual void PSSetSamplers();
	virtual void VSSetShader();
	virtual void DrawIndexed();
	virtual void Draw();
	virtual void Map();
	virtual void Unmap();
	virtual void PSSetConstantBuffers();
	virtual void IASetInputLayout();
	virtual void IASetVertexBuffers();
	virtual void IASetIndexBuffer();
	virtual void DrawIndexedInstanced();
	virtual void DrawInstanced();
	virtual void GSSetConstantBuffers();
	virtual void GSSetShader();
	virtual void IASetPrimitiveTopology();
	virtual void VSSetShaderResources();
	virtual void VSSetSamplers();
	virtual void Begin();
	virtual void End();
	virtual void GetData();
	virtual void SetPredication();
	virtual void GSSetShaderResources();
	virtual void GSSetSamplers();
	virtual void OMSetRenderTargets();
	virtual void OMSetRenderTargetsAndUnorderedAccessViews();
	virtual void OMSetBlendState();
	virtual void OMSetDepthStencilState();
	virtual void SOSetTargets();
	virtual void DrawAuto();
	virtual void DrawIndexedInstancedIndirect();
	virtual void DrawInstancedIndirect();
	virtual void Dispatch();
	virtual void DispatchIndirect();
	virtual void RSSetState();
	virtual void RSSetViewports();
	virtual void RSSetScissorRects();
	virtual void CopySubresourceRegion(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int, unsigned __int64, unsigned int, void*);
};

void BSGraphics_CopyBuffer(ID3D11DeviceContext* apContext, Buffer* apDstBuffer, unsigned int aDstOffsetBytes, Arg3* apSrcBuffer, unsigned int aSrcOffsetBytes, unsigned int aSizeInBytes)
{
	Localm28 box;
	unsigned __int64 v0 = apDstBuffer->u0;
	box.u0 = (unsigned int)aSrcOffsetBytes;
	box.uc = (unsigned int)aSrcOffsetBytes + (unsigned int)aSizeInBytes;
	box.u4 = 0;
	box.u10 = 1;
	box.u14 = 1;
	apContext->CopySubresourceRegion(v0, 0, (unsigned int)aDstOffsetBytes, 0, 0, apSrcBuffer->u0, 0, &box);
}
}   // namespace ns_BSGraphics_CopyBuffer

// @f4 0x141d18f10  bsgraphics/win32/BSGraphicsRenderer.cpp:5482
namespace ns_BSGraphics_CreateTextureArrayHelper {
extern "C" void* BSGraphics_pDevice;
extern "C" void BSGraphics_RegisterD3DTexture(void* texture);
extern "C" void* BSGraphics_CreateTexture(const void* header, bool flag);

struct D3D11_TEXTURE2D_DESC { char data[0x40]; };
struct TextureHeader { char data[0x40]; };

struct Desc20 {
    uint32_t a;
    uint32_t b;
    uint32_t pad0;
    uint32_t c;
    uint32_t pad1;
    uint32_t d;
};

namespace BSGraphics {
// src: PC_PDB_2019 0x141d18f10
Texture* CreateTextureArrayHelper(D3D11_TEXTURE2D_DESC& arDesc, const TextureHeader& arHeader) {
    void* pD3DTex2D = 0;
    int hr = ((int (*)(void*, void*, void*, void**))(*(void***)BSGraphics_pDevice)[0x28 / 8])(BSGraphics_pDevice, &arDesc, 0, &pD3DTex2D);
    if (hr < 0 || !pD3DTex2D) return 0;

    BSGraphics_RegisterD3DTexture(pD3DTex2D);
    Texture* tex = (Texture*)BSGraphics_CreateTexture(&arHeader, false);
    *(void**)((char*)tex + 8) = pD3DTex2D;
    *(char*)((char*)tex + 0x3c) = 0;
    *(void**)((char*)tex + 0x10) = 0;

    uint32_t flags = *(uint32_t*)((char*)&arDesc + 0x28);
    Desc20 SRVDesc = {};
    SRVDesc.a = *(uint32_t*)((char*)&arDesc + 0x10);
    uint32_t b;
    if ((flags & 4) > 0) b = 0xa; else b = 5;
    SRVDesc.c = *(uint32_t*)((char*)&arDesc + 8);
    SRVDesc.b = b;
    if (flags & 4) {
        SRVDesc.d = *(uint32_t*)((char*)&arDesc + 0xc) / 6;
    } else {
        SRVDesc.d = *(uint32_t*)((char*)&arDesc + 0xc);
    }

    ((void (*)(void*, void*, void*, void*))(*(void***)BSGraphics_pDevice)[0x38 / 8])(BSGraphics_pDevice, pD3DTex2D, &SRVDesc, tex);
    return tex;
}
}
}   // namespace ns_BSGraphics_CreateTextureArrayHelper

// @f4 0x141d19050  bsgraphics/win32/BSGraphicsRenderer.cpp:5661
namespace ns_BSGraphics_SaveD3D11TextureToFile {
struct ID3D11Device;
struct ID3D11DeviceContext;
struct ID3D11Resource {};
struct ID3D11Texture2D : ID3D11Resource {};
struct _GUID;
enum DXGI_FORMAT { RGBA8 = 28, BGRA8 = 87, BGRX8 = 88 };
namespace DirectX {
struct Image {
  size_t width, height;
  DXGI_FORMAT format;
  size_t rowPitch, slicePitch;
  unsigned char *pixels;
};
struct TexMetadata {
  size_t width, height, depth, arraySize, mipLevels;
  unsigned miscFlags;
  DXGI_FORMAT format;
  int dimension;
};
class ScratchImage {
  size_t _nimages, _size;
  TexMetadata _metadata;
  Image *_image;
  unsigned char *_memory;

public:
  ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
  ~ScratchImage() { Release(); }
  void Release();
  const Image *GetImage(size_t, size_t, size_t) const;
};
enum WICCodecs { BMP = 1, JPEG, PNG };
long CaptureTexture(ID3D11Device *, ID3D11DeviceContext *, ID3D11Resource *,
                    ScratchImage &);
long Convert(const Image &, DXGI_FORMAT, unsigned long, float, ScratchImage &);
long SaveToDDSFile(const Image *, size_t, const TexMetadata &, unsigned long,
                   const wchar_t *);
long SaveToTGAFile(const Image &, const wchar_t *);
const _GUID &GetWICCodec(WICCodecs);
long SaveToWICFile(const Image &, unsigned long, const _GUID &,
                   const wchar_t *);
} // namespace DirectX
struct RendererDevice {
  char rendererState[0x48];
  ID3D11Device *device;
  ID3D11DeviceContext *context;
};
extern RendererDevice *BSGraphics_pData;
namespace BSGraphics {
enum TextureFileFormat { Bitmap, Jpeg, Targa, Png, Dds };
// src: PC_PDB_2019 0x141d19050
void SaveD3D11TextureToFile(ID3D11Texture2D *apTexture, const char *apFilename,
                            TextureFileFormat eFormat, bool abSaveAlphaChannel,
                            bool abNoConversion) {
  using namespace DirectX;
  ScratchImage captured;
  CaptureTexture(BSGraphics_pData->device, BSGraphics_pData->context, apTexture,
                 captured);
  wchar_t pfilenameW[260];
  mbstowcs(pfilenameW, apFilename, 260);
  const Image *image = captured.GetImage(0, 0, 0);
  if (abSaveAlphaChannel && image->format == RGBA8) {
    abSaveAlphaChannel = false;
    const unsigned char *row = image->pixels;
    for (size_t y = 0; y < image->height && !abSaveAlphaChannel;
         row += image->rowPitch, ++y) {
      const unsigned char *alpha = row + 3;
      const unsigned char *end = alpha + 4 * image->width;
      for (; alpha < end && !abSaveAlphaChannel; alpha += 4)
        if (*alpha != 255)
          abSaveAlphaChannel = true;
    }
  }
  ScratchImage converted;
  if (!abNoConversion || eFormat != Dds) {
    Convert(*image, abSaveAlphaChannel ? BGRA8 : BGRX8, 0, 0.0f, converted);
    image = converted.GetImage(0, 0, 0);
  }
  switch (eFormat) {
  case Bitmap:
    SaveToWICFile(*image, 0, GetWICCodec(BMP), pfilenameW);
    break;
  case Jpeg:
    SaveToWICFile(*image, 0, GetWICCodec(JPEG), pfilenameW);
    break;
  case Targa:
    SaveToTGAFile(*image, pfilenameW);
    break;
  case Png:
    SaveToWICFile(*image, 0, GetWICCodec(PNG), pfilenameW);
    break;
  case Dds: {
    TexMetadata meta;
    memset(&meta, 0, sizeof(meta));
    meta.width = image->width;
    meta.height = image->height;
    meta.depth = 1;
    meta.arraySize = 1;
    meta.mipLevels = 1;
    meta.format = image->format;
    meta.dimension = ::DirectX::TEX_DIMENSION_TEXTURE2D;
    SaveToDDSFile(image, 1, meta, 0, pfilenameW);
    break;
  }
  }
}
} // namespace BSGraphics
}   // namespace ns_BSGraphics_SaveD3D11TextureToFile

// @f4 0x141d192a0  bsgraphics/win32/BSGraphicsRenderer.cpp:5744
namespace ns_BSGraphics_DebugPrintLastComError {
extern const char str_Last_Win32_COM_error_s[];  // "Last Win32 COM error: '%s'"

void BSCoreMessage_DebugString(const char* format, const char* text);

// BSGraphics::`anonymous namespace'::DebugPrintLastComError
void BSGraphics_DebugPrintLastComError()  // src: PC_PDB_2019 0x141d192a0
{
    HRESULT lastError = (HRESULT)GetLastError();
    if (lastError > 0)
        lastError = (HRESULT)((unsigned short)lastError | 0x80070000u);

    _com_error cerr(lastError);
    BSCoreMessage_DebugString(str_Last_Win32_COM_error_s, cerr.ErrorMessage());
}
}   // namespace ns_BSGraphics_DebugPrintLastComError

// @f4 0x141d19330  bsgraphics/win32/BSGraphicsRenderer.cpp:5752
namespace ns_BSGraphics_CopyBitmapToClipboard {
// BSGraphics_CopyBitmapToClipboard: copies a .bmp file image to the clipboard as CF_DIB (skipping the 14-byte
// file header). Returns whether the clipboard took the data.

extern "C" __declspec(dllimport) int __stdcall OpenClipboard(void* a_window);
extern "C" __declspec(dllimport) int __stdcall EmptyClipboard();
extern "C" __declspec(dllimport) int __stdcall CloseClipboard();
extern "C" __declspec(dllimport) void* __stdcall SetClipboardData(unsigned int a_format, void* a_memory);
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int a_flags, unsigned long long a_bytes);
extern "C" __declspec(dllimport) void* __stdcall GlobalLock(void* a_memory);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* a_memory);
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void* a_memory);

struct WindowState
{
    unsigned char pad00[0x58];
    void* window;
};

extern WindowState* BSGraphics_pData;

bool BSGraphics_CopyBitmapToClipboard(const unsigned char* apBuf, unsigned int auiBufLen)
{
    if (!OpenClipboard(BSGraphics_pData->window)) {
        return false;
    }
    if (!EmptyClipboard()) {
        return false;
    }
    auiBufLen -= 14;
    void* memory = GlobalAlloc(2, auiBufLen);
    if (!memory) {
        return false;
    }
    void* locked = GlobalLock(memory);
    memcpy(locked, apBuf + 14, auiBufLen);
    GlobalUnlock(memory);
    if (!SetClipboardData(8, memory)) {
        CloseClipboard();
        return false;
    }
    CloseClipboard();
    GlobalFree(memory);
    return true;
}
}   // namespace ns_BSGraphics_CopyBitmapToClipboard

// @f4 0x141d19400  bsgraphics/win32/BSGraphicsRenderer.cpp:5967
namespace ns_BSGraphics_GetShaderDesc {
struct _D3D11_SHADER_DESC
{
    unsigned int Version;
    const char* Creator;
    unsigned int Flags;
    unsigned int ConstantBuffers;
    unsigned int BoundResources;
    unsigned int InputParameters;
};

struct D3D11_SIGNATURE_PARAMETER_DESC
{
    const char* SemanticName;
    unsigned int SemanticIndex;
    unsigned int Register;
    unsigned int SystemValueType;
    unsigned int ComponentType;
    unsigned char Mask;
    unsigned char ReadWriteMask;
    unsigned int Stream;
    unsigned int MinPrecision;
};

struct ID3D11ShaderReflection
{
    virtual long QueryInterface(const void*, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long GetDesc(_D3D11_SHADER_DESC*) = 0;
    virtual void* GetConstantBufferByIndex(unsigned int) = 0;
    virtual void* GetConstantBufferByName(const char*) = 0;
    virtual long GetResourceBindingDesc(unsigned int, void*) = 0;
    virtual long GetInputParameterDesc(unsigned int, D3D11_SIGNATURE_PARAMETER_DESC*) = 0;
};

unsigned __int64 BSGraphics_GetShaderDesc(ID3D11ShaderReflection* apReflect, const _D3D11_SHADER_DESC& aShaderDesc)
{
    struct Attribute
    {
        const char* semantic;
        unsigned int index;
        unsigned __int64 mask;
    };
    bool bhasattrib[10] = {};
    const Attribute semantics[] = {
        {"POSITION", 0, 0x0040100000000000ull},
        {"TEXCOORD", 0, 0x0080200000000f00ull},
        {"TEXCOORD", 1, 0x010040000000f000ull},
        {"NORMAL", 0, 0x02008000000f0000ull},
        {"BINORMAL", 0, 0x0401000000f00000ull},
        {"COLOR", 0, 0x080200000f000000ull},
        {"BLENDWEIGHT", 0, 0x10040000f0000000ull},
        {"TEXCOORD", 3, 0x2008000f00000000ull},
        {"TEXCOORD", 2, 0x401000f000000000ull},
        {"TEXCOORD", 4, 0x80200f0000000000ull}
    };
    for (unsigned int input = 0; input < aShaderDesc.InputParameters; ++input) {
        D3D11_SIGNATURE_PARAMETER_DESC desc;
        apReflect->GetInputParameterDesc(input, &desc);
        for (unsigned int attr = 0; attr < 10; ++attr) {
            if (strcmp(desc.SemanticName, semantics[attr].semantic) == 0 &&
                desc.SemanticIndex == semantics[attr].index) {
                bhasattrib[attr] = true;
                break;
            }
        }
    }

    if (bhasattrib[7])
        bhasattrib[8] = false;
    unsigned __int64 mask = 0xff;
    for (unsigned int attr = 0; attr < 10; ++attr) {
        if (bhasattrib[attr])
            mask |= semantics[attr].mask;
    }
    return mask;
}
}   // namespace ns_BSGraphics_GetShaderDesc

// @f4 0x141d196d0  bsgraphics/win32/BSGraphicsRenderer.cpp:6064
namespace ns_BSGraphics_CreateConstantTable_VertexShader {
// Binds a shader's constant buffers by name ("PerTechnique", "PerMaterial", "PerGeometry"):
// stores each buffer's size in 16-byte registers and, for every used variable whose name
// matches one of the shader's constant names, the variable's register offset.

// Direct3D 11 reflection interfaces, only the slots used here (layout from the public API).
struct D3D11_SHADER_DESC_PART
{
	uint32_t Version;
	const char* Creator;
	uint32_t Flags;
	uint32_t ConstantBuffers; // 0x14
};

struct D3D11_SHADER_BUFFER_DESC
{
	const char* Name;
	uint32_t Type;
	uint32_t Variables; // 0x0C
	uint32_t Size;      // 0x10
	uint32_t uFlags;
};

struct D3D11_SHADER_VARIABLE_DESC
{
	const char* Name;
	uint32_t StartOffset; // 0x08
	uint32_t Size;
	uint32_t uFlags;      // 0x10
	void* DefaultValue;
	uint32_t StartTexture;
	uint32_t TextureSize;
	uint32_t StartSampler;
	uint32_t SamplerSize;
};

struct ID3D11ShaderReflectionVariable
{
	virtual long GetDesc(D3D11_SHADER_VARIABLE_DESC* desc) = 0;
};

struct ID3D11ShaderReflectionConstantBuffer
{
	virtual long GetDesc(D3D11_SHADER_BUFFER_DESC* desc) = 0;
	virtual ID3D11ShaderReflectionVariable* GetVariableByIndex(uint32_t index) = 0;
};

struct ID3D11ShaderReflection
{
	virtual long QueryInterface(const void* iid, void** object) = 0;
	virtual unsigned long AddRef() = 0;
	virtual unsigned long Release() = 0;
	virtual long GetDesc(void* desc) = 0;
	virtual ID3D11ShaderReflectionConstantBuffer* GetConstantBufferByIndex(uint32_t index) = 0;
};

struct ConstantBufferInfo_BSGraphics_CreateConstantTable_VertexShader
{
	uint64_t registerCount;
	uint64_t unk08;
	uint64_t unk10;
};

struct Shader_BSGraphics_CreateConstantTable_VertexShader
{
	uint8_t pad00[0x18];
	ConstantBufferInfo_BSGraphics_CreateConstantTable_VertexShader buffers[3]; // 0x18
	uint64_t unk60;
	uint8_t constantOffsets[32];                 // 0x68
};

void BSGraphics_CreateConstantTable_VertexShader(Shader_BSGraphics_CreateConstantTable_VertexShader* apShader, ID3D11ShaderReflection* apReflect, const D3D11_SHADER_DESC_PART* aShaderDesc, uint32_t auiConstantCount, const char* (*apConstantNameFunc)(uint32_t index))
{
	ID3D11ShaderReflectionConstantBuffer* pcb[3];
	pcb[0] = 0;
	pcb[1] = 0;
	pcb[2] = 0;
	for (uint32_t i = 0; i < aShaderDesc->ConstantBuffers; ++i)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = apReflect->GetConstantBufferByIndex(i);
		D3D11_SHADER_BUFFER_DESC desc;
		buffer->GetDesc(&desc);
		if (!strncmp("PerTechnique", desc.Name, 10))
			pcb[0] = buffer;
		if (!strncmp("PerMaterial", desc.Name, 10))
			pcb[1] = buffer;
		if (!strncmp("PerGeometry", desc.Name, 10))
			pcb[2] = buffer;
	}

	memset(apShader->constantOffsets, 0xFF, sizeof(apShader->constantOffsets));
	for (uint32_t b = 0; b < 3; ++b)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = pcb[b];
		if (buffer)
		{
			D3D11_SHADER_BUFFER_DESC desc;
			buffer->GetDesc(&desc);
			for (uint32_t v = 0; v < desc.Variables; ++v)
			{
				ID3D11ShaderReflectionVariable* variable = buffer->GetVariableByIndex(v);
				D3D11_SHADER_VARIABLE_DESC vardesc;
				variable->GetDesc(&vardesc);
				uint32_t k;
				for (k = 0; k < auiConstantCount; ++k)
				{
					const char* variableName = vardesc.Name;
					const char* constantName = apConstantNameFunc(k);
					if (!strcmp(constantName, variableName))
						break;
				}
				if (k < auiConstantCount && (vardesc.uFlags & 2))
					apShader->constantOffsets[k] = (uint8_t)(vardesc.StartOffset >> 2);
			}
			apShader->buffers[b].registerCount = (desc.Size + 15) >> 4;
		}
		else
			apShader->buffers[b].registerCount = 0;
	}
}
}   // namespace ns_BSGraphics_CreateConstantTable_VertexShader

// @f4 0x141d19910  bsgraphics/win32/BSGraphicsRenderer.cpp:6125
namespace ns_BSGraphics_CreateShaderCache_VertexShader {
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" char BSGraphics_bShaderCache_uValue_str;

extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, uint32_t access, uint32_t share, void* sa, uint32_t disposition, uint32_t flags, void* template_);
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* file, const void* buffer, uint32_t bytes, uint32_t* written, void* overlapped);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct VertexShader {
    uint8_t unk00[0x10];
    uint32_t uiByteCodeSize;
};

extern "C" void BSGraphics_CreateShaderCache_VertexShader(const char* apFilename, uint32_t auiID, VertexShader* apShader)
{
    if (BSGraphics_bShaderCache_uValue_str == 0) {
        return;
    }
    char pcachefilename[0x104];
    BSsprintf_char_uint64(pcachefilename, 0x104, "Data/ShaderCache/%s%X.vsc", apFilename, auiID);
    void* file = CreateFileA(pcachefilename, 0x40000000U, 0, nullptr, 2, 0x80, nullptr);
    if (file == reinterpret_cast<void*>(-1)) {
        return;
    }
    uint32_t uibytesWritten;
    uint32_t uisize = apShader->uiByteCodeSize + 0x88;
    WriteFile(file, &uisize, 4, &uibytesWritten, nullptr);
    WriteFile(file, apShader, uisize, &uibytesWritten, nullptr);
    CloseHandle(file);
}
}   // namespace ns_BSGraphics_CreateShaderCache_VertexShader

// @f4 0x141d19a00  bsgraphics/win32/BSGraphicsRenderer.cpp:6145
#pragma push_macro("FILE_ATTRIBUTE_NORMAL")
#pragma push_macro("GENERIC_READ")
#pragma push_macro("INVALID_HANDLE_VALUE")
#pragma push_macro("OPEN_EXISTING")
namespace ns_BSGraphics_IsCacheFileValid {
// Win32 declarations (the kit has no Windows SDK).
typedef void* HANDLE;
typedef unsigned long DWORD;
typedef int BOOL;

struct FILETIME
{
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
};

struct BY_HANDLE_FILE_INFORMATION
{
    DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD dwVolumeSerialNumber;
    DWORD nFileSizeHigh;
    DWORD nFileSizeLow;
    DWORD nNumberOfLinks;
    DWORD nFileIndexHigh;
    DWORD nFileIndexLow;
};

struct SECURITY_ATTRIBUTES;

extern "C" __declspec(dllimport) HANDLE __stdcall CreateFileA(const char* lpFileName, DWORD dwDesiredAccess,
    DWORD dwShareMode, SECURITY_ATTRIBUTES* lpSecurityAttributes, DWORD dwCreationDisposition,
    DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
extern "C" __declspec(dllimport) BOOL __stdcall GetFileInformationByHandle(HANDLE hFile,
    BY_HANDLE_FILE_INFORMATION* lpFileInformation);
extern "C" __declspec(dllimport) long __stdcall CompareFileTime(const FILETIME* lpFileTime1, const FILETIME* lpFileTime2);
extern "C" __declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE hObject);

#define INVALID_HANDLE_VALUE ((HANDLE)(__int64)-1)
#define GENERIC_READ 0x80000000
#define OPEN_EXISTING 3
#define FILE_ATTRIBUTE_NORMAL 0x80

namespace BSGraphics
{
    void* IsCacheFileValid(const char* apCacheFilename, const char* apShaderFilename);
}

// src: PC_PDB_2019 0x141d19a00
// Opens the shader cache file; if its shader source is newer, closes it again and returns INVALID_HANDLE_VALUE.
void* BSGraphics::IsCacheFileValid(const char* apCacheFilename, const char* apShaderFilename)
{
    HANDLE hCacheFile = CreateFileA(apCacheFilename, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (hCacheFile != INVALID_HANDLE_VALUE)
    {
        HANDLE hShaderFile = CreateFileA(apShaderFilename, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
        if (hShaderFile != INVALID_HANDLE_VALUE)
        {
            BY_HANDLE_FILE_INFORMATION cacheinfo;
            BY_HANDLE_FILE_INFORMATION shaderinfo;
            GetFileInformationByHandle(hCacheFile, &cacheinfo);
            GetFileInformationByHandle(hShaderFile, &shaderinfo);
            if (CompareFileTime(&shaderinfo.ftLastWriteTime, &cacheinfo.ftLastWriteTime) == 1)
            {
                CloseHandle(hCacheFile);
                hCacheFile = INVALID_HANDLE_VALUE;
            }
            CloseHandle(hShaderFile);
        }
    }
    return hCacheFile;
}
}   // namespace ns_BSGraphics_IsCacheFileValid
#pragma pop_macro("FILE_ATTRIBUTE_NORMAL")
#pragma pop_macro("GENERIC_READ")
#pragma pop_macro("INVALID_HANDLE_VALUE")
#pragma pop_macro("OPEN_EXISTING")

// @f4 0x141d19af0  bsgraphics/win32/BSGraphicsRenderer.cpp:6176
namespace ns_BSGraphics_CreateVertexShaderFromCache {
// src: strings "Data/ShaderCache/%s%X.vsc" and "Data/Shaders/%s": loads a compiled vertex shader from the shader
// cache unless the source file is newer, then creates the shader object on the render device.

struct FileTime {
    uint32_t low;
    uint32_t high;
};

struct FileInformation {
    uint32_t attributes;
    FileTime creationTime;
    FileTime lastAccessTime;
    FileTime lastWriteTime;
    uint32_t volumeSerialNumber;
    uint32_t sizeHigh;
    uint32_t sizeLow;
    uint32_t links;
    uint32_t indexHigh;
    uint32_t indexLow;
};

extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, uint32_t access, uint32_t share,
    void* security, uint32_t disposition, uint32_t attributes, void* templateFile);
extern "C" __declspec(dllimport) int __stdcall GetFileInformationByHandle(void* file, FileInformation* info);
extern "C" __declspec(dllimport) long __stdcall CompareFileTime(const FileTime* a, const FileTime* b);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* file, void* buffer, uint32_t size, uint32_t* read,
    void* overlapped);

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

MemoryManager* MemoryManager_Instance();

struct ID3D11Device {
    virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); virtual void CreateBuffer(); virtual void CreateTexture1D();
    virtual void CreateTexture2D(); virtual void CreateTexture3D(); virtual void CreateShaderResourceView(); virtual void CreateUnorderedAccessView(); virtual void CreateRenderTargetView();
    virtual void CreateDepthStencilView(); virtual void CreateInputLayout();
    virtual long CreateVertexShader(const void* code, uint64_t length, void* linkage, void** shader);
};
extern ID3D11Device* BSGraphics_pDevice;

struct VertexShader {
    char pad00[8];
    void* shader;
    uint32_t length;
    char pad14[0x74];
    char code[1];
};
VertexShader* BSGraphics_AllocateUCodeBuffer(uint32_t size);

extern bool BSGraphics_bShaderCache_uValue_str;
extern "C" const char str_Data_ShaderCache_s_X_vsc[];
extern "C" const char str_Data_Shaders_s[];

VertexShader* BSGraphics_CreateVertexShaderFromCache(const char* apFilename, const char* apShadername, uint32_t auiID)
{
    VertexShader* result = 0;
    if (BSGraphics_bShaderCache_uValue_str) {
        char pcachefilename[0x104];
        char pshaderfilename[0x104];
        FormatTextBuffer(pcachefilename, 0x104, str_Data_ShaderCache_s_X_vsc, apShadername, auiID);
        FormatTextBuffer(pshaderfilename, 0x104, str_Data_Shaders_s, apFilename);
        void* file = CreateFileA(pcachefilename, 0x80000000, 0, 0, 3, 0x80, 0);
        if (file != (void*)-1) {
            void* source = CreateFileA(pshaderfilename, 0x80000000, 0, 0, 3, 0x80, 0);
            if (source != (void*)-1) {
                FileInformation cacheInfo;
                FileInformation sourceInfo;
                GetFileInformationByHandle(file, &cacheInfo);
                GetFileInformationByHandle(source, &sourceInfo);
                if (CompareFileTime(&sourceInfo.lastWriteTime, &cacheInfo.lastWriteTime) == 1) {
                    CloseHandle(file);
                    file = (void*)-1;
                }
                CloseHandle(source);
            }
            if (file != (void*)-1) {
                uint32_t uisize = 0;
                uint32_t uibytesRead;
                if (ReadFile(file, &uisize, 4, &uibytesRead, 0) && uibytesRead == 4) {
                    result = BSGraphics_AllocateUCodeBuffer(uisize);
                    if (ReadFile(file, result, uisize, &uibytesRead, 0) && uibytesRead == uisize) {
                        BSGraphics_pDevice->CreateVertexShader(result->code, result->length, 0, &result->shader);
                    } else {
                        MemoryManager_Instance()->Deallocate(result, false);
                        result = 0;
                    }
                }
                CloseHandle(file);
            }
        }
    }
    return result;
}
}   // namespace ns_BSGraphics_CreateVertexShaderFromCache

// @f4 0x141d19d20  bsgraphics/win32/BSGraphicsRenderer.cpp:6556
namespace ns_BSGraphics_CreateConstantTable_HullShader {
// Binds a shader's constant buffers by name ("PerTechnique", "PerMaterial", "PerGeometry"):
// stores each buffer's size in 16-byte registers and, for every used variable whose name
// matches one of the shader's constant names, the variable's register offset.

// Direct3D 11 reflection interfaces, only the slots used here (layout from the public API).
struct D3D11_SHADER_DESC_PART
{
	uint32_t Version;
	const char* Creator;
	uint32_t Flags;
	uint32_t ConstantBuffers; // 0x14
};

struct D3D11_SHADER_BUFFER_DESC
{
	const char* Name;
	uint32_t Type;
	uint32_t Variables; // 0x0C
	uint32_t Size;      // 0x10
	uint32_t uFlags;
};

struct D3D11_SHADER_VARIABLE_DESC
{
	const char* Name;
	uint32_t StartOffset; // 0x08
	uint32_t Size;
	uint32_t uFlags;      // 0x10
	void* DefaultValue;
	uint32_t StartTexture;
	uint32_t TextureSize;
	uint32_t StartSampler;
	uint32_t SamplerSize;
};

struct ID3D11ShaderReflectionVariable
{
	virtual long GetDesc(D3D11_SHADER_VARIABLE_DESC* desc) = 0;
};

struct ID3D11ShaderReflectionConstantBuffer
{
	virtual long GetDesc(D3D11_SHADER_BUFFER_DESC* desc) = 0;
	virtual ID3D11ShaderReflectionVariable* GetVariableByIndex(uint32_t index) = 0;
};

struct ID3D11ShaderReflection
{
	virtual long QueryInterface(const void* iid, void** object) = 0;
	virtual unsigned long AddRef() = 0;
	virtual unsigned long Release() = 0;
	virtual long GetDesc(void* desc) = 0;
	virtual ID3D11ShaderReflectionConstantBuffer* GetConstantBufferByIndex(uint32_t index) = 0;
};

struct ConstantBufferInfo_BSGraphics_CreateConstantTable_HullShader
{
	uint64_t registerCount;
	uint64_t unk08;
	uint64_t unk10;
};

struct Shader_BSGraphics_CreateConstantTable_HullShader
{
	uint8_t pad00[0x18];
	ConstantBufferInfo_BSGraphics_CreateConstantTable_HullShader buffers[3]; // 0x18
	uint64_t unk60;
	uint8_t constantOffsets[32];                 // 0x68
};

void BSGraphics_CreateConstantTable_HullShader(Shader_BSGraphics_CreateConstantTable_HullShader* apShader, ID3D11ShaderReflection* apReflect, const D3D11_SHADER_DESC_PART* aShaderDesc, uint32_t auiConstantCount, const char* (*apConstantNameFunc)(uint32_t index))
{
	ID3D11ShaderReflectionConstantBuffer* pcb[3];
	pcb[0] = 0;
	pcb[1] = 0;
	pcb[2] = 0;
	for (uint32_t i = 0; i < aShaderDesc->ConstantBuffers; ++i)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = apReflect->GetConstantBufferByIndex(i);
		D3D11_SHADER_BUFFER_DESC desc;
		buffer->GetDesc(&desc);
		if (!strncmp("PerTechnique", desc.Name, 10))
			pcb[0] = buffer;
		if (!strncmp("PerMaterial", desc.Name, 10))
			pcb[1] = buffer;
		if (!strncmp("PerGeometry", desc.Name, 10))
			pcb[2] = buffer;
	}

	memset(apShader->constantOffsets, 0xFF, sizeof(apShader->constantOffsets));
	for (uint32_t b = 0; b < 3; ++b)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = pcb[b];
		if (buffer)
		{
			D3D11_SHADER_BUFFER_DESC desc;
			buffer->GetDesc(&desc);
			for (uint32_t v = 0; v < desc.Variables; ++v)
			{
				ID3D11ShaderReflectionVariable* variable = buffer->GetVariableByIndex(v);
				D3D11_SHADER_VARIABLE_DESC vardesc;
				variable->GetDesc(&vardesc);
				uint32_t k;
				for (k = 0; k < auiConstantCount; ++k)
				{
					const char* variableName = vardesc.Name;
					const char* constantName = apConstantNameFunc(k);
					if (!strcmp(constantName, variableName))
						break;
				}
				if (k < auiConstantCount && (vardesc.uFlags & 2))
					apShader->constantOffsets[k] = (uint8_t)(vardesc.StartOffset >> 2);
			}
			apShader->buffers[b].registerCount = (desc.Size + 15) >> 4;
		}
		else
			apShader->buffers[b].registerCount = 0;
	}
}
}   // namespace ns_BSGraphics_CreateConstantTable_HullShader

// @f4 0x141d19f60  bsgraphics/win32/BSGraphicsRenderer.cpp:6617
namespace ns_BSGraphics_CreateShaderCache_HullShader {
typedef void* HANDLE;

extern "C" __declspec(dllimport) HANDLE __stdcall CreateFileA(const char* fileName, unsigned long access,
    unsigned long shareMode, void* security, unsigned long creation, unsigned long flags, HANDLE templateFile);
extern "C" __declspec(dllimport) int __stdcall WriteFile(HANDLE file, const void* buffer, unsigned long bytesToWrite,
    unsigned long* bytesWritten, void* overlapped);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(HANDLE object);

int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

extern bool BSGraphics_bShaderCache_uValue_str;

struct HullShader
{
    uint64_t unk00;
    uint64_t pShader;
    uint32_t uiByteCodeSize;
};

void BSGraphics_CreateShaderCache_HullShader(const char* apFilename, uint32_t auiID, HullShader* apShader)
{
    if (!BSGraphics_bShaderCache_uValue_str)
        return;

    char pcachefilename[0x104];
    FormatTextBuffer(pcachefilename, 0x104, "Data/ShaderCache/%s%X.hsc", apFilename, auiID);
    HANDLE file = CreateFileA(pcachefilename, 0x40000000, 0, 0, 2, 0x80, 0);
    if (file == (HANDLE)-1)
        return;

    unsigned long uibytesWritten;
    unsigned long uisize = apShader->uiByteCodeSize + 0x88;
    WriteFile(file, &uisize, 4, &uibytesWritten, 0);
    WriteFile(file, apShader, uisize, &uibytesWritten, 0);
    CloseHandle(file);
}
}   // namespace ns_BSGraphics_CreateShaderCache_HullShader

// @f4 0x141d1a050  bsgraphics/win32/BSGraphicsRenderer.cpp:6640
namespace ns_BSGraphics_CreateHullShaderFromCache {
// src: strings "Data/ShaderCache/%s%X.hsc" and "Data/Shaders/%s": loads a compiled hull shader from the shader
// cache unless the source file is newer, then creates the shader object on the render device.

struct FileTime {
    uint32_t low;
    uint32_t high;
};

struct FileInformation {
    uint32_t attributes;
    FileTime creationTime;
    FileTime lastAccessTime;
    FileTime lastWriteTime;
    uint32_t volumeSerialNumber;
    uint32_t sizeHigh;
    uint32_t sizeLow;
    uint32_t links;
    uint32_t indexHigh;
    uint32_t indexLow;
};

extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, uint32_t access, uint32_t share,
    void* security, uint32_t disposition, uint32_t attributes, void* templateFile);
extern "C" __declspec(dllimport) int __stdcall GetFileInformationByHandle(void* file, FileInformation* info);
extern "C" __declspec(dllimport) long __stdcall CompareFileTime(const FileTime* a, const FileTime* b);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* file, void* buffer, uint32_t size, uint32_t* read,
    void* overlapped);

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

MemoryManager* MemoryManager_Instance();

struct ID3D11Device {
    virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); virtual void CreateBuffer(); virtual void CreateTexture1D();
    virtual void CreateTexture2D(); virtual void CreateTexture3D(); virtual void CreateShaderResourceView(); virtual void CreateUnorderedAccessView(); virtual void CreateRenderTargetView();
    virtual void CreateDepthStencilView(); virtual void CreateInputLayout();
    virtual void CreateVertexShader(); virtual void CreateGeometryShader(); virtual void CreateGeometryShaderWithStreamOutput(); virtual void CreatePixelShader();
    virtual long CreateHullShader(const void* code, uint64_t length, void* linkage, void** shader);
};
extern ID3D11Device* BSGraphics_pDevice;

struct HullShader {
    char pad00[8];
    void* shader;
    uint32_t length;
    char pad14[0x74];
    char code[1];
};
HullShader* BSGraphics_AllocateUCodeBuffer(uint32_t size);

extern bool BSGraphics_bShaderCache_uValue_str;
extern "C" const char str_Data_ShaderCache_s_X_hsc[];
extern "C" const char str_Data_Shaders_s[];

HullShader* BSGraphics_CreateHullShaderFromCache(const char* apFilename, const char* apShadername, uint32_t auiID)
{
    HullShader* result = 0;
    if (BSGraphics_bShaderCache_uValue_str) {
        char pcachefilename[0x104];
        char pshaderfilename[0x104];
        FormatTextBuffer(pcachefilename, 0x104, str_Data_ShaderCache_s_X_hsc, apShadername, auiID);
        FormatTextBuffer(pshaderfilename, 0x104, str_Data_Shaders_s, apFilename);
        void* file = CreateFileA(pcachefilename, 0x80000000, 0, 0, 3, 0x80, 0);
        if (file != (void*)-1) {
            void* source = CreateFileA(pshaderfilename, 0x80000000, 0, 0, 3, 0x80, 0);
            if (source != (void*)-1) {
                FileInformation cacheInfo;
                FileInformation sourceInfo;
                GetFileInformationByHandle(file, &cacheInfo);
                GetFileInformationByHandle(source, &sourceInfo);
                if (CompareFileTime(&sourceInfo.lastWriteTime, &cacheInfo.lastWriteTime) == 1) {
                    CloseHandle(file);
                    file = (void*)-1;
                }
                CloseHandle(source);
            }
            if (file != (void*)-1) {
                uint32_t uisize = 0;
                uint32_t uibytesRead;
                if (ReadFile(file, &uisize, 4, &uibytesRead, 0) && uibytesRead == 4) {
                    result = BSGraphics_AllocateUCodeBuffer(uisize);
                    if (ReadFile(file, result, uisize, &uibytesRead, 0) && uibytesRead == uisize) {
                        BSGraphics_pDevice->CreateHullShader(result->code, result->length, 0, &result->shader);
                    } else {
                        MemoryManager_Instance()->Deallocate(result, false);
                        result = 0;
                    }
                }
                CloseHandle(file);
            }
        }
    }
    return result;
}
}   // namespace ns_BSGraphics_CreateHullShaderFromCache

// @f4 0x141d1a280  bsgraphics/win32/BSGraphicsRenderer.cpp:6895
namespace ns_BSGraphics_CreateConstantTable_DomainShader {
// Binds a shader's constant buffers by name ("PerTechnique", "PerMaterial", "PerGeometry"):
// stores each buffer's size in 16-byte registers and, for every used variable whose name
// matches one of the shader's constant names, the variable's register offset.

// Direct3D 11 reflection interfaces, only the slots used here (layout from the public API).
struct D3D11_SHADER_DESC_PART
{
	uint32_t Version;
	const char* Creator;
	uint32_t Flags;
	uint32_t ConstantBuffers; // 0x14
};

struct D3D11_SHADER_BUFFER_DESC
{
	const char* Name;
	uint32_t Type;
	uint32_t Variables; // 0x0C
	uint32_t Size;      // 0x10
	uint32_t uFlags;
};

struct D3D11_SHADER_VARIABLE_DESC
{
	const char* Name;
	uint32_t StartOffset; // 0x08
	uint32_t Size;
	uint32_t uFlags;      // 0x10
	void* DefaultValue;
	uint32_t StartTexture;
	uint32_t TextureSize;
	uint32_t StartSampler;
	uint32_t SamplerSize;
};

struct ID3D11ShaderReflectionVariable
{
	virtual long GetDesc(D3D11_SHADER_VARIABLE_DESC* desc) = 0;
};

struct ID3D11ShaderReflectionConstantBuffer
{
	virtual long GetDesc(D3D11_SHADER_BUFFER_DESC* desc) = 0;
	virtual ID3D11ShaderReflectionVariable* GetVariableByIndex(uint32_t index) = 0;
};

struct ID3D11ShaderReflection
{
	virtual long QueryInterface(const void* iid, void** object) = 0;
	virtual unsigned long AddRef() = 0;
	virtual unsigned long Release() = 0;
	virtual long GetDesc(void* desc) = 0;
	virtual ID3D11ShaderReflectionConstantBuffer* GetConstantBufferByIndex(uint32_t index) = 0;
};

struct ConstantBufferInfo_BSGraphics_CreateConstantTable_DomainShader
{
	uint64_t registerCount;
	uint64_t unk08;
	uint64_t unk10;
};

struct Shader_BSGraphics_CreateConstantTable_DomainShader
{
	uint8_t pad00[0x18];
	ConstantBufferInfo_BSGraphics_CreateConstantTable_DomainShader buffers[3]; // 0x18
	uint64_t unk60;
	uint8_t constantOffsets[32];                 // 0x68
};

void BSGraphics_CreateConstantTable_DomainShader(Shader_BSGraphics_CreateConstantTable_DomainShader* apShader, ID3D11ShaderReflection* apReflect, const D3D11_SHADER_DESC_PART* aShaderDesc, uint32_t auiConstantCount, const char* (*apConstantNameFunc)(uint32_t index))
{
	ID3D11ShaderReflectionConstantBuffer* pcb[3];
	pcb[0] = 0;
	pcb[1] = 0;
	pcb[2] = 0;
	for (uint32_t i = 0; i < aShaderDesc->ConstantBuffers; ++i)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = apReflect->GetConstantBufferByIndex(i);
		D3D11_SHADER_BUFFER_DESC desc;
		buffer->GetDesc(&desc);
		if (!strncmp("PerTechnique", desc.Name, 10))
			pcb[0] = buffer;
		if (!strncmp("PerMaterial", desc.Name, 10))
			pcb[1] = buffer;
		if (!strncmp("PerGeometry", desc.Name, 10))
			pcb[2] = buffer;
	}

	memset(apShader->constantOffsets, 0xFF, sizeof(apShader->constantOffsets));
	for (uint32_t b = 0; b < 3; ++b)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = pcb[b];
		if (buffer)
		{
			D3D11_SHADER_BUFFER_DESC desc;
			buffer->GetDesc(&desc);
			for (uint32_t v = 0; v < desc.Variables; ++v)
			{
				ID3D11ShaderReflectionVariable* variable = buffer->GetVariableByIndex(v);
				D3D11_SHADER_VARIABLE_DESC vardesc;
				variable->GetDesc(&vardesc);
				uint32_t k;
				for (k = 0; k < auiConstantCount; ++k)
				{
					const char* variableName = vardesc.Name;
					const char* constantName = apConstantNameFunc(k);
					if (!strcmp(constantName, variableName))
						break;
				}
				if (k < auiConstantCount && (vardesc.uFlags & 2))
					apShader->constantOffsets[k] = (uint8_t)(vardesc.StartOffset >> 2);
			}
			apShader->buffers[b].registerCount = (desc.Size + 15) >> 4;
		}
		else
			apShader->buffers[b].registerCount = 0;
	}
}
}   // namespace ns_BSGraphics_CreateConstantTable_DomainShader

// @f4 0x141d1a4c0  bsgraphics/win32/BSGraphicsRenderer.cpp:6956
namespace ns_BSGraphics_CreateShaderCache_DomainShader {
// src: PC_PDB_2019 0x141d1a4c0

extern bool BSGraphics_bShaderCache_uValue_str;

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...);

namespace BSGraphics
{
    struct ConstantGroup
    {
        char pad[0x48];
    };

    class DomainShader
    {
    public:
        unsigned int uiID;                  // +0x00
        void* pShader;                      // +0x08
        unsigned int uiByteCodeSize;        // +0x10
        ConstantGroup ConstantBuffers;      // +0x18
        unsigned __int64 uiShaderDesc;      // +0x60
        unsigned char ConstantTable[32];    // +0x68
    };

    void CreateShaderCache(const char* apFilename, unsigned int auiID, DomainShader* apShader);
}

void BSGraphics::CreateShaderCache(const char* apFilename, unsigned int auiID, DomainShader* apShader)
{
    if (BSGraphics_bShaderCache_uValue_str)
    {
        char pcachefilename[MAX_PATH];
        FormatTextBuffer(pcachefilename, MAX_PATH, "Data/ShaderCache/%s%X.dsc", apFilename, auiID);
        HANDLE hFile = CreateFileA(pcachefilename, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
        if (hFile != INVALID_HANDLE_VALUE)
        {
            DWORD uibytesWritten;
            unsigned int uisize = apShader->uiByteCodeSize + sizeof(DomainShader);
            WriteFile(hFile, &uisize, sizeof(uisize), &uibytesWritten, 0);
            WriteFile(hFile, apShader, uisize, &uibytesWritten, 0);
            CloseHandle(hFile);
        }
    }
}
}   // namespace ns_BSGraphics_CreateShaderCache_DomainShader

// @f4 0x141d1a5b0  bsgraphics/win32/BSGraphicsRenderer.cpp:6979
namespace ns_BSGraphics_CreateDomainShaderFromCache {
// src: strings "Data/ShaderCache/%s%X.dsc" and "Data/Shaders/%s": loads a compiled domain shader from the shader
// cache unless the source file is newer, then creates the shader object on the render device.

struct FileTime {
    uint32_t low;
    uint32_t high;
};

struct FileInformation {
    uint32_t attributes;
    FileTime creationTime;
    FileTime lastAccessTime;
    FileTime lastWriteTime;
    uint32_t volumeSerialNumber;
    uint32_t sizeHigh;
    uint32_t sizeLow;
    uint32_t links;
    uint32_t indexHigh;
    uint32_t indexLow;
};

extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, uint32_t access, uint32_t share,
    void* security, uint32_t disposition, uint32_t attributes, void* templateFile);
extern "C" __declspec(dllimport) int __stdcall GetFileInformationByHandle(void* file, FileInformation* info);
extern "C" __declspec(dllimport) long __stdcall CompareFileTime(const FileTime* a, const FileTime* b);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* file, void* buffer, uint32_t size, uint32_t* read,
    void* overlapped);

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

MemoryManager* MemoryManager_Instance();

struct ID3D11Device {
    virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); virtual void CreateBuffer(); virtual void CreateTexture1D();
    virtual void CreateTexture2D(); virtual void CreateTexture3D(); virtual void CreateShaderResourceView(); virtual void CreateUnorderedAccessView(); virtual void CreateRenderTargetView();
    virtual void CreateDepthStencilView(); virtual void CreateInputLayout();
    virtual void CreateVertexShader(); virtual void CreateGeometryShader(); virtual void CreateGeometryShaderWithStreamOutput(); virtual void CreatePixelShader(); virtual void CreateHullShader();
    virtual long CreateDomainShader(const void* code, uint64_t length, void* linkage, void** shader);
};
extern ID3D11Device* BSGraphics_pDevice;

struct DomainShader {
    char pad00[8];
    void* shader;
    uint32_t length;
    char pad14[0x74];
    char code[1];
};
DomainShader* BSGraphics_AllocateUCodeBuffer(uint32_t size);

extern bool BSGraphics_bShaderCache_uValue_str;
extern "C" const char str_Data_ShaderCache_s_X_dsc[];
extern "C" const char str_Data_Shaders_s[];

DomainShader* BSGraphics_CreateDomainShaderFromCache(const char* apFilename, const char* apShadername, uint32_t auiID)
{
    DomainShader* result = 0;
    if (BSGraphics_bShaderCache_uValue_str) {
        char pcachefilename[0x104];
        char pshaderfilename[0x104];
        FormatTextBuffer(pcachefilename, 0x104, str_Data_ShaderCache_s_X_dsc, apShadername, auiID);
        FormatTextBuffer(pshaderfilename, 0x104, str_Data_Shaders_s, apFilename);
        void* file = CreateFileA(pcachefilename, 0x80000000, 0, 0, 3, 0x80, 0);
        if (file != (void*)-1) {
            void* source = CreateFileA(pshaderfilename, 0x80000000, 0, 0, 3, 0x80, 0);
            if (source != (void*)-1) {
                FileInformation cacheInfo;
                FileInformation sourceInfo;
                GetFileInformationByHandle(file, &cacheInfo);
                GetFileInformationByHandle(source, &sourceInfo);
                if (CompareFileTime(&sourceInfo.lastWriteTime, &cacheInfo.lastWriteTime) == 1) {
                    CloseHandle(file);
                    file = (void*)-1;
                }
                CloseHandle(source);
            }
            if (file != (void*)-1) {
                uint32_t uisize = 0;
                uint32_t uibytesRead;
                if (ReadFile(file, &uisize, 4, &uibytesRead, 0) && uibytesRead == 4) {
                    result = BSGraphics_AllocateUCodeBuffer(uisize);
                    if (ReadFile(file, result, uisize, &uibytesRead, 0) && uibytesRead == uisize) {
                        BSGraphics_pDevice->CreateDomainShader(result->code, result->length, 0, &result->shader);
                    } else {
                        MemoryManager_Instance()->Deallocate(result, false);
                        result = 0;
                    }
                }
                CloseHandle(file);
            }
        }
    }
    return result;
}
}   // namespace ns_BSGraphics_CreateDomainShaderFromCache

// @f4 0x141d1a7d0  bsgraphics/win32/BSGraphicsRenderer.cpp:7196
namespace ns_BSGraphics_CreateConstantTable_ComputeShader {
// Binds a shader's constant buffers by name ("PerTechnique", "PerMaterial", "PerGeometry"):
// stores each buffer's size in 16-byte registers and, for every used variable whose name
// matches one of the shader's constant names, the variable's register offset.

// Direct3D 11 reflection interfaces, only the slots used here (layout from the public API).
struct D3D11_SHADER_DESC_PART
{
	uint32_t Version;
	const char* Creator;
	uint32_t Flags;
	uint32_t ConstantBuffers; // 0x14
};

struct D3D11_SHADER_BUFFER_DESC
{
	const char* Name;
	uint32_t Type;
	uint32_t Variables; // 0x0C
	uint32_t Size;      // 0x10
	uint32_t uFlags;
};

struct D3D11_SHADER_VARIABLE_DESC
{
	const char* Name;
	uint32_t StartOffset; // 0x08
	uint32_t Size;
	uint32_t uFlags;      // 0x10
	void* DefaultValue;
	uint32_t StartTexture;
	uint32_t TextureSize;
	uint32_t StartSampler;
	uint32_t SamplerSize;
};

struct ID3D11ShaderReflectionVariable
{
	virtual long GetDesc(D3D11_SHADER_VARIABLE_DESC* desc) = 0;
};

struct ID3D11ShaderReflectionConstantBuffer
{
	virtual long GetDesc(D3D11_SHADER_BUFFER_DESC* desc) = 0;
	virtual ID3D11ShaderReflectionVariable* GetVariableByIndex(uint32_t index) = 0;
};

struct ID3D11ShaderReflection
{
	virtual long QueryInterface(const void* iid, void** object) = 0;
	virtual unsigned long AddRef() = 0;
	virtual unsigned long Release() = 0;
	virtual long GetDesc(void* desc) = 0;
	virtual ID3D11ShaderReflectionConstantBuffer* GetConstantBufferByIndex(uint32_t index) = 0;
};

struct ConstantBufferInfo_BSGraphics_CreateConstantTable_ComputeShader
{
	uint64_t registerCount;
	uint64_t unk08;
	uint64_t unk10;
};

struct Shader_BSGraphics_CreateConstantTable_ComputeShader
{
	uint8_t pad00[0x18];
	ConstantBufferInfo_BSGraphics_CreateConstantTable_ComputeShader buffers[3]; // 0x18
	uint64_t unk60;
	uint8_t constantOffsets[32];                 // 0x68
};

void BSGraphics_CreateConstantTable_ComputeShader(Shader_BSGraphics_CreateConstantTable_ComputeShader* apShader, ID3D11ShaderReflection* apReflect, const D3D11_SHADER_DESC_PART* aShaderDesc, uint32_t auiConstantCount, const char* (*apConstantNameFunc)(uint32_t index))
{
	ID3D11ShaderReflectionConstantBuffer* pcb[3];
	pcb[0] = 0;
	pcb[1] = 0;
	pcb[2] = 0;
	for (uint32_t i = 0; i < aShaderDesc->ConstantBuffers; ++i)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = apReflect->GetConstantBufferByIndex(i);
		D3D11_SHADER_BUFFER_DESC desc;
		buffer->GetDesc(&desc);
		if (!strncmp("PerTechnique", desc.Name, 10))
			pcb[0] = buffer;
		if (!strncmp("PerMaterial", desc.Name, 10))
			pcb[1] = buffer;
		if (!strncmp("PerGeometry", desc.Name, 10))
			pcb[2] = buffer;
	}

	memset(apShader->constantOffsets, 0xFF, sizeof(apShader->constantOffsets));
	for (uint32_t b = 0; b < 3; ++b)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = pcb[b];
		if (buffer)
		{
			D3D11_SHADER_BUFFER_DESC desc;
			buffer->GetDesc(&desc);
			for (uint32_t v = 0; v < desc.Variables; ++v)
			{
				ID3D11ShaderReflectionVariable* variable = buffer->GetVariableByIndex(v);
				D3D11_SHADER_VARIABLE_DESC vardesc;
				variable->GetDesc(&vardesc);
				uint32_t k;
				for (k = 0; k < auiConstantCount; ++k)
				{
					const char* variableName = vardesc.Name;
					const char* constantName = apConstantNameFunc(k);
					if (!strcmp(constantName, variableName))
						break;
				}
				if (k < auiConstantCount && (vardesc.uFlags & 2))
					apShader->constantOffsets[k] = (uint8_t)(vardesc.StartOffset >> 2);
			}
			apShader->buffers[b].registerCount = (desc.Size + 15) >> 4;
		}
		else
			apShader->buffers[b].registerCount = 0;
	}
}
}   // namespace ns_BSGraphics_CreateConstantTable_ComputeShader

// @f4 0x141d1aa10  bsgraphics/win32/BSGraphicsRenderer.cpp:7257
namespace ns_BSGraphics_CreateShaderCache_ComputeShader {
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, uint32_t access, uint32_t share, void* security, uint32_t disposition, uint32_t attributes, void* templateFile);
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* file, const void* buffer, uint32_t size, uint32_t* written, void* overlapped);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern char BSGraphics_bShaderCache_uValue_str;

struct ComputeShader
{
    char pad00[0x10];
    uint32_t uiByteCodeSize;      // 0x10
};

void BSGraphics_CreateShaderCache_ComputeShader(const char* apFilename, uint32_t auiID, ComputeShader* apShader)
{
    if (BSGraphics_bShaderCache_uValue_str)
    {
        char pcachefilename[0x104];
        uint32_t uibytesWritten;
        FormatTextBuffer(pcachefilename, 0x104, "Data/ShaderCache/%s%X.csc", apFilename, auiID);
        void* file = CreateFileA(pcachefilename, 0x40000000, 0, 0, 2, 0x80, 0);
        if (file != (void*)-1)
        {
            uint32_t uisize = apShader->uiByteCodeSize + 0x88;
            WriteFile(file, &uisize, 4, &uibytesWritten, 0);
            WriteFile(file, apShader, uisize, &uibytesWritten, 0);
            CloseHandle(file);
        }
    }
}
}   // namespace ns_BSGraphics_CreateShaderCache_ComputeShader

// @f4 0x141d1ab10  bsgraphics/win32/BSGraphicsRenderer.cpp:7318
namespace ns_BSGraphics_CreateComputeShaderFromCache {
// src: strings "Data/ShaderCache/%s%X.csc" and "Data/Shaders/%s": loads a compiled compute shader from the shader
// cache unless the source file is newer, then creates the shader object on the render device.

struct FileTime {
    uint32_t low;
    uint32_t high;
};

struct FileInformation {
    uint32_t attributes;
    FileTime creationTime;
    FileTime lastAccessTime;
    FileTime lastWriteTime;
    uint32_t volumeSerialNumber;
    uint32_t sizeHigh;
    uint32_t sizeLow;
    uint32_t links;
    uint32_t indexHigh;
    uint32_t indexLow;
};

extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, uint32_t access, uint32_t share,
    void* security, uint32_t disposition, uint32_t attributes, void* templateFile);
extern "C" __declspec(dllimport) int __stdcall GetFileInformationByHandle(void* file, FileInformation* info);
extern "C" __declspec(dllimport) long __stdcall CompareFileTime(const FileTime* a, const FileTime* b);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* file, void* buffer, uint32_t size, uint32_t* read,
    void* overlapped);

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

MemoryManager* MemoryManager_Instance();

struct ID3D11Device {
    virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); virtual void CreateBuffer(); virtual void CreateTexture1D();
    virtual void CreateTexture2D(); virtual void CreateTexture3D(); virtual void CreateShaderResourceView(); virtual void CreateUnorderedAccessView(); virtual void CreateRenderTargetView();
    virtual void CreateDepthStencilView(); virtual void CreateInputLayout();
    virtual void CreateVertexShader(); virtual void CreateGeometryShader(); virtual void CreateGeometryShaderWithStreamOutput(); virtual void CreatePixelShader(); virtual void CreateHullShader(); virtual void CreateDomainShader();
    virtual long CreateComputeShader(const void* code, uint64_t length, void* linkage, void** shader);
};
extern ID3D11Device* BSGraphics_pDevice;

struct ComputeShader {
    char pad00[8];
    void* shader;
    uint32_t length;
    char pad14[0x74];
    char code[1];
};
ComputeShader* BSGraphics_AllocateUCodeBuffer(uint32_t size);

extern bool BSGraphics_bShaderCache_uValue_str;
extern "C" const char str_Data_ShaderCache_s_X_csc[];
extern "C" const char str_Data_Shaders_s[];

ComputeShader* BSGraphics_CreateComputeShaderFromCache(const char* apFilename, const char* apShadername, uint32_t auiID)
{
    ComputeShader* result = 0;
    if (BSGraphics_bShaderCache_uValue_str) {
        char pcachefilename[0x104];
        char pshaderfilename[0x104];
        FormatTextBuffer(pcachefilename, 0x104, str_Data_ShaderCache_s_X_csc, apShadername, auiID);
        FormatTextBuffer(pshaderfilename, 0x104, str_Data_Shaders_s, apFilename);
        void* file = CreateFileA(pcachefilename, 0x80000000, 0, 0, 3, 0x80, 0);
        if (file != (void*)-1) {
            void* source = CreateFileA(pshaderfilename, 0x80000000, 0, 0, 3, 0x80, 0);
            if (source != (void*)-1) {
                FileInformation cacheInfo;
                FileInformation sourceInfo;
                GetFileInformationByHandle(file, &cacheInfo);
                GetFileInformationByHandle(source, &sourceInfo);
                if (CompareFileTime(&sourceInfo.lastWriteTime, &cacheInfo.lastWriteTime) == 1) {
                    CloseHandle(file);
                    file = (void*)-1;
                }
                CloseHandle(source);
            }
            if (file != (void*)-1) {
                uint32_t uisize = 0;
                uint32_t uibytesRead;
                if (ReadFile(file, &uisize, 4, &uibytesRead, 0) && uibytesRead == 4) {
                    result = BSGraphics_AllocateUCodeBuffer(uisize);
                    if (ReadFile(file, result, uisize, &uibytesRead, 0) && uibytesRead == uisize) {
                        BSGraphics_pDevice->CreateComputeShader(result->code, result->length, 0, &result->shader);
                    } else {
                        MemoryManager_Instance()->Deallocate(result, false);
                        result = 0;
                    }
                }
                CloseHandle(file);
            }
        }
    }
    return result;
}
}   // namespace ns_BSGraphics_CreateComputeShaderFromCache

// @f4 0x141d1ad40  bsgraphics/win32/BSGraphicsRenderer.cpp:7694
namespace ns_BSGraphics_CreateConstantTable_PixelShader {
struct _D3D11_SHADER_DESC {
    unsigned Version;
    const char* Creator;
    unsigned Flags, ConstantBuffers;
};
struct D3D11_SHADER_BUFFER_DESC {
    const char* Name;
    unsigned Type, Variables, Size, uFlags;
};
struct D3D11_SHADER_VARIABLE_DESC {
    const char* Name;
    unsigned StartOffset, Size, uFlags;
    void* DefaultValue;
    unsigned StartTexture, TextureSize, StartSampler, SamplerSize;
};
enum { D3D_SVF_USED = 2 };
struct ID3D11ShaderReflectionVariable {
    virtual long GetDesc(D3D11_SHADER_VARIABLE_DESC*) = 0;
};
struct ID3D11ShaderReflectionConstantBuffer {
    virtual long GetDesc(D3D11_SHADER_BUFFER_DESC*) = 0;
    virtual ID3D11ShaderReflectionVariable* GetVariableByIndex(unsigned) = 0;
};
struct ID3D11ShaderReflection {
    virtual long QueryInterface(const void*, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long GetDesc(_D3D11_SHADER_DESC*) = 0;
    virtual ID3D11ShaderReflectionConstantBuffer* GetConstantBufferByIndex(unsigned) = 0;
};

struct ConstantGroup {
    size_t registerCount;
    void* buffer;
    void* data;
};

struct PixelShader {
    void* shader;
    void* pShader;
    ConstantGroup groups[3];
    unsigned char offsets[32];
};

typedef const char* (*ConstantName)(unsigned);

void BSGraphics_CreateConstantTable_PixelShader(PixelShader* apShader, ID3D11ShaderReflection* apReflect,
                   const _D3D11_SHADER_DESC& aShaderDesc, unsigned auiConstantCount, ConstantName apConstantNameFunc)
{
    ID3D11ShaderReflectionConstantBuffer* pcb[3] = {0, 0, 0};
    for (unsigned i = 0; i < aShaderDesc.ConstantBuffers; ++i) {
        ID3D11ShaderReflectionConstantBuffer* buffer = apReflect->GetConstantBufferByIndex(i);
        D3D11_SHADER_BUFFER_DESC desc;
        buffer->GetDesc(&desc);
        if (strncmp("PerTechnique", desc.Name, 10) == 0) pcb[0] = buffer;
        if (strncmp("PerMaterial", desc.Name, 10) == 0) pcb[1] = buffer;
        if (strncmp("PerGeometry", desc.Name, 10) == 0) pcb[2] = buffer;
    }
    memset(apShader->offsets, 0xff, sizeof(apShader->offsets));
    for (unsigned group = 0; group < 3; ++group) {
        ID3D11ShaderReflectionConstantBuffer* buffer = pcb[group];
        if (buffer) {
            D3D11_SHADER_BUFFER_DESC desc;
            buffer->GetDesc(&desc);
            for (unsigned j = 0; j < desc.Variables; ++j) {
                D3D11_SHADER_VARIABLE_DESC vardesc;
                buffer->GetVariableByIndex(j)->GetDesc(&vardesc);
                unsigned matches = 0;
                for (unsigned k = 0; k < auiConstantCount; ++k) {
                    const char* variableName = vardesc.Name;
                    const size_t length = strlen(variableName);
                    const char* name = apConstantNameFunc(k);
                    if (strncmp(name, variableName, length) == 0 &&
                        (vardesc.uFlags & D3D_SVF_USED)) {
                        apShader->offsets[k] = static_cast<unsigned char>((vardesc.StartOffset / 4) + 4 * matches);
                        ++matches;
                    }
                }
            }
            apShader->groups[group].registerCount = (desc.Size + 15) / 16;
        } else {
            apShader->groups[group].registerCount = 0;
        }
    }
}
}   // namespace ns_BSGraphics_CreateConstantTable_PixelShader

// @f4 0x141d1afc0  bsgraphics/win32/BSGraphicsRenderer.cpp:7756
namespace ns_BSGraphics_CreateShaderCache_PixelShader {
struct ID3D10Blob;

struct ID3D10Blob
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void* GetBufferPointer();
    virtual int GetBufferSize();
};

extern unsigned char BSGraphics_bShaderCache_uValue_str;
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(void*, int, int, int, int, int, __int64);
void* BSsprintf_char_uint64(void*, int, const char*, void*, int);
extern "C" __declspec(dllimport) void* __stdcall WriteFile(void*, void*, int, void*, __int64);

void BSGraphics_CreateShaderCache_PixelShader(void* apFilename, unsigned int auiID, void* apShader, ID3D10Blob* apByteCode)
{
    unsigned char pcachefilename[272];
    unsigned char uibytesWritten[6];
    int uisize;
    if (BSGraphics_bShaderCache_uValue_str != 0)
    {
        BSsprintf_char_uint64(pcachefilename, 0x104, "Data/ShaderCache/%s%X.psc", apFilename, auiID);
        void* result2 = CreateFileA(pcachefilename, 0x40000000, 0, 0, 2, 0x80, 0);
        if ((unsigned __int64)result2 != -1)
        {
            WriteFile(result2, apShader, 0 + 0x78, uibytesWritten, 0);
            int result4 = apByteCode->GetBufferSize();
            uisize = result4;
            WriteFile(result2, &uisize, 0 + 4, uibytesWritten, 0);
            void* result6 = apByteCode->GetBufferPointer();
            WriteFile(result2, result6, uisize, uibytesWritten, 0);
            CloseHandle(result2);
        }
    }
}
}   // namespace ns_BSGraphics_CreateShaderCache_PixelShader

// @f4 0x141d1b0e0  bsgraphics/win32/BSGraphicsRenderer.cpp:7777
namespace ns_BSGraphics_CreatePixelShader {
struct PixelShader
{
    char data[0x78];
};

extern PixelShader Cache_BSGraphicsRenderer[];
extern unsigned int uiCurrent;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* mgr, unsigned __int64 size, unsigned int align, bool zero);

// src: PC_PDB_2019 0x141d1b0e0
extern "C" PixelShader* BSGraphics_CreatePixelShader()
{
    if (uiCurrent < 0x800)
        return &Cache_BSGraphicsRenderer[uiCurrent++];
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* p = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x78, 0, false);
    uiCurrent++;
    return (PixelShader*)p;
}
}   // namespace ns_BSGraphics_CreatePixelShader

// @f4 0x141d1b3f0  bsgraphics/win32/BSGraphicsRenderer.cpp:8696
namespace ns_BSGraphics_CreateTriShapeDataAccess {
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct ID3D11Buffer;
struct ID3D11Query;
struct D3D11_QUERY_DESC {
  unsigned Query, MiscFlags;
};
enum {
  D3D11_QUERY_EVENT = 0,
  D3D11_USAGE_STAGING = 3,
  D3D11_CPU_ACCESS_READ = 0x20000
};
struct D3D11_BUFFER_DESC {
  unsigned ByteWidth, Usage, BindFlags, CPUAccessFlags, MiscFlags,
      StructureByteStride;
};
struct D3D11_BOX {
  unsigned left, top, front, right, bottom, back;
};
struct ID3D11Device;
struct ID3D11DeviceContext;
struct DeviceMethods {
  void *unknown[3];
  long (*CreateBuffer)(ID3D11Device *, const D3D11_BUFFER_DESC *, const void *,
                       ID3D11Buffer **);
  void *resourcesAndShaders[20];
  long (*CreateQuery)(ID3D11Device *, const D3D11_QUERY_DESC *, ID3D11Query **);
};
struct ID3D11Device {
  const DeviceMethods *methods;
};
struct ContextMethods {
  void *beforeEnd[28];
  void (*End)(ID3D11DeviceContext *, ID3D11Query *);
  void *beforeCopy[17];
  void (*CopySubresourceRegion)(ID3D11DeviceContext *, ID3D11Buffer *, unsigned,
                                unsigned, unsigned, unsigned, ID3D11Buffer *,
                                unsigned, const D3D11_BOX *);
};
struct ID3D11DeviceContext {
  const ContextMethods *methods;
};

namespace BSGraphics {
class Buffer {
public:
  ID3D11Buffer *pBuffer;
  void *pData;
  char resourceState[0x20];
  unsigned uiSize;
  char allocationState[0x14];
  unsigned uiDataOffset;
  bool bPendingCopy;
};
class TriShapeDataAccess {
public:
  ID3D11Query *pQuery;
  ID3D11Buffer *pStagingBuffer;
  Buffer *pVertexBuffer;
  Buffer *pIndexBuffer;
  unsigned uiVertexSize;
  void *pVertexData;
  void *pIndexData;
};
class Renderer {
public:
  bool GetTriShapeDataIsReady(TriShapeDataAccess *);
};
void WaitBufferUntilReady(const Buffer *, ID3D11DeviceContext *);
} // namespace BSGraphics
class TriShapeAccessPool;
class QueryQueue;
extern TriShapeAccessPool *BSGraphics_TriShapeDataAccessCache_pAlloc;
extern QueryQueue EventQueryPool;
extern CRITICAL_SECTION BSGraphics_gRenderer_Data_RendererLock_CriticalSection_DebugInfo;
extern ID3D11Device *BSGraphics_pDevice;
extern ID3D11DeviceContext *BSGraphics_pImmediateContext;
extern __declspec(thread) ID3D11DeviceContext *BSGraphics_pContext;
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void *BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_56_BSGraphics(TriShapeAccessPool *);
extern ID3D11Query *BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_Next(QueryQueue *);

namespace BSGraphics {
// src: PC_PDB_2019 0x141d1b3f0
TriShapeDataAccess *CreateTriShapeDataAccess(Buffer *apVB, Buffer *apIB,
                                             bool abWait) {
  TriShapeDataAccess *access =
      static_cast<TriShapeDataAccess *>(BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_56_BSGraphics(BSGraphics_TriShapeDataAccessCache_pAlloc));
  access->pVertexBuffer = apVB;
  access->pIndexBuffer = apIB;
  bool ready = !apIB->bPendingCopy && (apVB ? !apVB->bPendingCopy : 1);
  if (apIB->pData && ready) {
    access->pStagingBuffer = 0;
    access->pVertexData = apVB ? apVB->pData : 0;
    access->pIndexData = apIB->pData;
    access->pQuery = 0;
    access->uiVertexSize = 0;
  } else {
    EnterCriticalSection(&BSGraphics_gRenderer_Data_RendererLock_CriticalSection_DebugInfo);
    access->pVertexData = 0;
    access->pIndexData = 0;
    access->uiVertexSize = apVB ? apVB->uiSize : 0;
    ID3D11Query *query = BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_Next(&EventQueryPool);
    if (!query) {
      D3D11_QUERY_DESC queryDesc = {D3D11_QUERY_EVENT, 0};
      BSGraphics_pDevice->methods->CreateQuery(BSGraphics_pDevice, &queryDesc, &query);
    }
    access->pQuery = query;
    WaitBufferUntilReady(apVB, BSGraphics_pImmediateContext);
    WaitBufferUntilReady(apIB, BSGraphics_pImmediateContext);
    D3D11_BUFFER_DESC bufferdesc = {access->uiVertexSize + apIB->uiSize,
                                    D3D11_USAGE_STAGING,
                                    0,
                                    D3D11_CPU_ACCESS_READ,
                                    0,
                                    0};
    BSGraphics_pDevice->methods->CreateBuffer(BSGraphics_pDevice, &bufferdesc, 0,
                                         &access->pStagingBuffer);
    D3D11_BOX box;
    box.top = box.front = 0;
    box.bottom = 1;
    box.back = 1;
    if (apVB) {
      box.left = apVB->uiDataOffset;
      box.right = box.left + apVB->uiSize;
      BSGraphics_pContext->methods->CopySubresourceRegion(
          BSGraphics_pContext, access->pStagingBuffer, 0, 0, 0, 0, apVB->pBuffer, 0,
          &box);
    }
    box.left = apIB->uiDataOffset;
    box.right = box.left + apIB->uiSize;
    BSGraphics_pImmediateContext->methods->CopySubresourceRegion(
        BSGraphics_pImmediateContext, access->pStagingBuffer, 0, access->uiVertexSize, 0, 0,
        apIB->pBuffer, 0, &box);
    BSGraphics_pImmediateContext->methods->End(BSGraphics_pImmediateContext, access->pQuery);
    while (abWait) {
      if (BSGraphics_gRenderer.GetTriShapeDataIsReady(access))
        break;
      Sleep(1);
    }
    LeaveCriticalSection(&BSGraphics_gRenderer_Data_RendererLock_CriticalSection_DebugInfo);
  }
  return access;
}
} // namespace BSGraphics
}   // namespace ns_BSGraphics_CreateTriShapeDataAccess

// @f4 0x141d1b730  bsgraphics/win32/BSGraphicsRenderer.cpp:10136
namespace ns_BSGraphics_RenderZPrePass {
typedef unsigned long long VertexDescriptor;
struct DeviceContext;
struct InputLayout;
struct RasterState;
struct GpuBuffer;
struct MappedResource {
  __m128 *data;
  unsigned rowPitch, depthPitch;
};
struct ContextMethods {
  void *beforeDraw[12];
  void (*drawIndexed)(DeviceContext *, unsigned, unsigned, int);
  void *draw;
  long (*map)(DeviceContext *, GpuBuffer *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*unmap)(DeviceContext *, GpuBuffer *, unsigned);
  void *setConstantBuffers;
  void (*setLayout)(DeviceContext *, InputLayout *);
  void (*setVertexBuffers)(DeviceContext *, unsigned, unsigned,
                           GpuBuffer *const *, const unsigned *,
                           const unsigned *);
  void (*setIndexBuffer)(DeviceContext *, GpuBuffer *, unsigned, unsigned);
  void *beforeRaster[23];
  void (*setRasterState)(DeviceContext *, RasterState *);
};
struct DeviceContext {
  ContextMethods *methods;
};
struct LayoutCache {
  struct Entry {
    VertexDescriptor descriptor;
    InputLayout *layout;
    Entry *next;
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *find(VertexDescriptor key) const;
  bool BSTScatterTableKernel_SetAt_uint64_ID3D11InputLayout_NoOpPreviousValueFunctor(Entry *, unsigned, const VertexDescriptor *,
                     InputLayout *const *, unsigned *);
  void BSTScatterTableBase_Rehash_ID3D11InputLayout();
  void insert(const VertexDescriptor &key, unsigned bucket,
              InputLayout *const &value);
};
void BSCRC32_GenerateCRC_uint64(unsigned *, VertexDescriptor, unsigned);
// __forceinline: the game inlines this lookup (its loop is in the listing at
// +0x137); MSVC 2012 keeps a plain inline out of line here.
__forceinline LayoutCache::Entry *
LayoutCache::find(VertexDescriptor key) const {
  unsigned hash;
  BSCRC32_GenerateCRC_uint64(&hash, key, 0);
  Entry *found = 0;
  if (entries) {
    Entry *entry = entries + (hash & (capacity - 1));
    if (entry && entry->next) {
      do {
        if (entry->descriptor == key) {
          found = entry;
          break;
        }
        entry = entry->next;
      } while (entry && entry != sentinel);
    }
  }
  return found;
}
inline void LayoutCache::insert(const VertexDescriptor &key, unsigned bucket,
                                InputLayout *const &value) {
  unsigned position;
  while (!BSTScatterTableKernel_SetAt_uint64_ID3D11InputLayout_NoOpPreviousValueFunctor(entries, bucket, &key, &value, &position))
    BSTScatterTableBase_Rehash_ID3D11InputLayout();
}
struct RenderThread {
  char renderingState[0x2fb8];
  LayoutCache layouts;
};
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern __declspec(thread) RenderThread *BSGraphics_pCurContext;
extern GpuBuffer *BSGraphics_pZPrePassConstantBuffer;
extern RasterState *BSGraphics_RasterStateObject[2][3][9][2];
extern bool BSSubIndexTriShape_bDisableSegmentedTriShapes;
// DirectXMath g_XMMask3 and g_XMIdentityR3, bound by address (no DirectXMath
// header in the kit).
extern const __m128 DirectX_g_XMMask3, DirectX_g_XMIdentityR3;
InputLayout *BSGraphics_CreateInputLayout(VertexDescriptor);
struct IndexBuffer {
  GpuBuffer *resource;
  char state[0x40];
  unsigned offset;
  void BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(DeviceContext *);
};
struct TriShape {
  VertexDescriptor descriptor;
  IndexBuffer *vertices, *indices;
};
struct DrawData {
  unsigned firstIndex, triangles;
};
struct BSGeometrySegmentData {
  char geometryState[0x20];
  DrawData *segments;
  unsigned uiNumDraws;
  char segmentation[8];
  unsigned triangles;
  char visibility[5];
  bool bIgnoreSegments;
  void BSGeometrySegmentData_UpdateDrawData();
};
struct MatrixRows {
  __m128 row[4];

  MatrixRows transpose() const {
    MatrixRows result;
    __m128 xy = _mm_shuffle_ps(row[0], row[1], 0x44);
    __m128 xyHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
    __m128 zw = _mm_shuffle_ps(row[2], row[3], 0x44);
    result.row[0] = _mm_shuffle_ps(xy, zw, 0x88);
    result.row[1] = _mm_shuffle_ps(xy, zw, 0xdd);
    __m128 zwHigh = _mm_shuffle_ps(row[2], row[3], 0xee);
    result.row[2] = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    result.row[3] = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
    return result;
  }
};
struct NiTransform {
  __m128 rotation[3], translateScale;
  MatrixRows matrix() const {
    __m128 translation = translateScale;
    MatrixRows m;
    __m128 scale =
        _mm_shuffle_ps(translation, translation, _MM_SHUFFLE(3, 3, 3, 3));
    m.row[3] = _mm_castsi128_ps(
        _mm_or_si128(_mm_castps_si128(_mm_and_ps(DirectX_g_XMMask3, translation)),
                     _mm_castps_si128(DirectX_g_XMIdentityR3)));
    m.row[0] = _mm_mul_ps(rotation[0], scale);
    m.row[1] = _mm_mul_ps(rotation[1], scale);
    m.row[2] = _mm_mul_ps(rotation[2], scale);
    return m;
  }
};
struct ZPrePassDrawData {
  TriShape *geometry;
  const NiTransform *transform;
  BSGeometrySegmentData *segments;
  unsigned indexCount;
  unsigned short cull, bias;
};
struct RendererShadowState {
  char pipelineState[0xb8];
  int fillMode;
  unsigned rasterSettings[2];
  int scissor;
};
// src: PC_PDB_2019 0x141d1b730
// BSGraphics::RenderZPrePass(const RendererShadowState &, const
// ZPrePassDrawData &, unsigned __int64 &, unsigned short &, unsigned short &).
// Rule 1 (bound by address): written as BSGraphics_RenderZPrePass so DoZPrePass can carry
// it as a second body. The PDB's references are written as pointers (same
// code); RasterOptions and DrawRecord are stand-ins for RendererShadowState and
// ZPrePassDrawData with only the fields used here.
void BSGraphics_RenderZPrePass(RendererShadowState *rshadowState, ZPrePassDrawData *aZPreData,
                   VertexDescriptor *currentLayout, unsigned short *currentCull,
                   unsigned short *aDepthBiasMode) {
  TriShape *geometry = aZPreData->geometry;
  const NiTransform *transform = aZPreData->transform;
  MappedResource mappedData;
  BSGraphics_pContext->methods->map(BSGraphics_pContext, BSGraphics_pZPrePassConstantBuffer, 0, 4, 0, &mappedData);
  MatrixRows *out = reinterpret_cast<MatrixRows *>(mappedData.data);
  *out = transform->matrix().transpose();
  BSGraphics_pContext->methods->unmap(BSGraphics_pContext, BSGraphics_pZPrePassConstantBuffer, 0);
  VertexDescriptor masked = geometry->descriptor & 0x401000000000ffULL;
  const VertexDescriptor uivertexdesc = masked;
  if (masked != *currentLayout) {
    *currentLayout = uivertexdesc;
    RenderThread *thread = BSGraphics_pCurContext;
    InputLayout *layout;
    unsigned bucket;
    LayoutCache::Entry *found = thread->layouts.find(uivertexdesc);
    bool present = found != 0;
    if (present)
      layout = found->layout;
    if (!present) {
      layout = BSGraphics_CreateInputLayout(masked);
      InputLayout *pinputlayout = layout;
      BSCRC32_GenerateCRC_uint64(&bucket, masked, 0);
      thread->layouts.insert(uivertexdesc, bucket, pinputlayout);
    }
    BSGraphics_pContext->methods->setLayout(BSGraphics_pContext, layout);
  }
  if (*currentCull != aZPreData->cull || *aDepthBiasMode != aZPreData->bias) {
    *currentCull = aZPreData->cull;
    *aDepthBiasMode = aZPreData->bias;
    BSGraphics_pContext->methods->setRasterState(
        BSGraphics_pContext, BSGraphics_RasterStateObject[rshadowState->fillMode][*currentCull]
                                    [*aDepthBiasMode][rshadowState->scissor]);
  }
  geometry->indices->BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(BSGraphics_pContext);
  BSGraphics_pContext->methods->setIndexBuffer(BSGraphics_pContext,
                                         geometry->indices->resource, 57,
                                         geometry->indices->offset);
  unsigned offset;
  unsigned uistride = unsigned((geometry->descriptor << 2) & 60);
  offset = geometry->vertices->offset;
  geometry->vertices->BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(BSGraphics_pContext);
  BSGraphics_pContext->methods->setVertexBuffers(
      BSGraphics_pContext, 0, 1, &geometry->vertices->resource, &uistride, &offset);
  BSGeometrySegmentData *segments = aZPreData->segments;
  if (segments && !BSSubIndexTriShape_bDisableSegmentedTriShapes) {
    segments->BSGeometrySegmentData_UpdateDrawData();
    unsigned count =
        segments->bIgnoreSegments && segments->triangles > 0 ? 1 : segments->uiNumDraws;
    for (unsigned i = 0; i < count; ++i) {
      unsigned first, triangles;
      if (segments->bIgnoreSegments) {
        first = 0;
        triangles = segments->triangles;
      } else {
        const DrawData &segment = segments->segments[i];
        first = segment.firstIndex;
        triangles = segment.triangles;
      }
      BSGraphics_pContext->methods->drawIndexed(BSGraphics_pContext, triangles * 3, first,
                                          0);
    }
  } else {
    BSGraphics_pContext->methods->drawIndexed(BSGraphics_pContext, aZPreData->indexCount, 0, 0);
  }
}
}   // namespace ns_BSGraphics_RenderZPrePass

// @f4 0x141d1bb00  bsgraphics/win32/BSGraphicsRenderer.cpp:10194
namespace ns_BSGraphics_RenderAlphaTestZPrePass {
struct ID3D11Resource {};
struct ID3D11Buffer : ID3D11Resource {};
struct ID3D11InputLayout;
struct ID3D11RasterizerState;
struct ID3D11SamplerState;
struct ID3D11ShaderResourceView;

struct D3D11_MAPPED_SUBRESOURCE {
    void *pData;
    unsigned RowPitch;
    unsigned DepthPitch;
};

struct ID3D11DeviceContext {
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void VSSetConstantBuffers();
    virtual void PSSetShaderResources(unsigned StartSlot, unsigned NumViews,
                                      ID3D11ShaderResourceView *const *ppShaderResourceViews);
    virtual void PSSetShader();
    virtual void PSSetSamplers(unsigned StartSlot, unsigned NumSamplers, ID3D11SamplerState *const *ppSamplers);
    virtual void VSSetShader();
    virtual void DrawIndexed(unsigned IndexCount, unsigned StartIndexLocation, int BaseVertexLocation);
    virtual void Draw();
    virtual long Map(ID3D11Resource *pResource, unsigned Subresource, int MapType, unsigned MapFlags,
                     D3D11_MAPPED_SUBRESOURCE *pMappedResource);
    virtual void Unmap(ID3D11Resource *pResource, unsigned Subresource);
    virtual void PSSetConstantBuffers();
    virtual void IASetInputLayout(ID3D11InputLayout *pInputLayout);
    virtual void IASetVertexBuffers(unsigned StartSlot, unsigned NumBuffers,
                                    ID3D11Buffer *const *ppVertexBuffers, const unsigned *pStrides,
                                    const unsigned *pOffsets);
    virtual void IASetIndexBuffer(ID3D11Buffer *pIndexBuffer, int Format, unsigned Offset);
    virtual void DrawIndexedInstanced();
    virtual void DrawInstanced();
    virtual void GSSetConstantBuffers();
    virtual void GSSetShader();
    virtual void IASetPrimitiveTopology();
    virtual void VSSetShaderResources();
    virtual void VSSetSamplers();
    virtual void Begin();
    virtual void End();
    virtual void GetData();
    virtual void SetPredication();
    virtual void GSSetShaderResources();
    virtual void GSSetSamplers();
    virtual void OMSetRenderTargets();
    virtual void OMSetRenderTargetsAndUnorderedAccessViews();
    virtual void OMSetBlendState();
    virtual void OMSetDepthStencilState();
    virtual void SOSetTargets();
    virtual void DrawAuto();
    virtual void DrawIndexedInstancedIndirect();
    virtual void DrawInstancedIndirect();
    virtual void Dispatch();
    virtual void DispatchIndirect();
    virtual void RSSetState(ID3D11RasterizerState *pRasterizerState);
};

typedef unsigned long long VertexDescriptor;

struct LayoutCache {
    struct Entry {
        VertexDescriptor descriptor;
        ID3D11InputLayout *layout;
        Entry *next;
        Entry(Entry *link, const VertexDescriptor &key, ID3D11InputLayout *const &value)
            : descriptor(key), layout(value), next(link) {}
    };
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    Entry *BSTScatterTableKernel_GetNewEntry_ID3D11InputLayout(Entry *);
    Entry *find(VertexDescriptor key) const;
    void BSTScatterTableBase_Rehash_ID3D11InputLayout();
    void insert(const VertexDescriptor &key, unsigned bucket, ID3D11InputLayout *const &value);
};

void BSCRC32_GenerateCRC_uint64(unsigned &, VertexDescriptor, unsigned);
ID3D11InputLayout *BSGraphics_CreateInputLayout(VertexDescriptor);

typedef LayoutCache::Entry LayoutEntry;

// SetAt passes the table object in the first argument and the five insert arguments after it.
// @f4-second-body 0x141d1c580
bool BSTScatterTableKernel_SetAt_uint64_ID3D11InputLayout_NoOpPreviousValueFunctor(LayoutCache *self, LayoutEntry *apTable, unsigned auiHashValue,
                   const VertexDescriptor &aKey, ID3D11InputLayout *const &aValue,
                   NoOpPreviousValueFunctor &arPreviousValueHandler) {
    bool inserted = false;
    if (apTable) {
        LayoutEntry *slot = &apTable[auiHashValue & (self->capacity - 1)];
        if (!slot->next) {
            new (slot) LayoutEntry(self->sentinel, aKey, aValue);
            --self->freeCount;
            inserted = true;
        } else {
            LayoutEntry *item = slot;
            do {
                if (item->descriptor == aKey) {
                    item->layout = aValue;
                    inserted = true;
                    break;
                }
                item = item->next;
            } while (item != self->sentinel);
            if (!inserted) {
                LayoutEntry *fresh = self->BSTScatterTableKernel_GetNewEntry_ID3D11InputLayout(apTable);
                if (fresh) {
                    unsigned hash;
                    BSCRC32_GenerateCRC_uint64(hash, slot->descriptor, 0);
                    LayoutEntry *head = &apTable[hash & (self->capacity - 1)];
                    if (slot == head) {
                        new (fresh) LayoutEntry(slot->next, aKey, aValue);
                        slot->next = fresh;
                    } else {
                        while (head->next != slot)
                            head = head->next;
                        memcpy_s(fresh, sizeof(LayoutEntry), slot, sizeof(LayoutEntry));
                        head->next = fresh;
                        new (slot) LayoutEntry(self->sentinel, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}

__forceinline LayoutCache::Entry *LayoutCache::find(VertexDescriptor key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    Entry *found = 0;
    if (entries) {
        Entry *entry = entries + (hash & (capacity - 1));
        if (entry && entry->next) {
            do {
                if (entry->descriptor == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found;
}

__forceinline void LayoutCache::insert(const VertexDescriptor &key, unsigned bucket, ID3D11InputLayout *const &value) {
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_uint64_ID3D11InputLayout_NoOpPreviousValueFunctor(this, entries, bucket, key, value, functor))
        BSTScatterTableBase_Rehash_ID3D11InputLayout();
}

struct RenderThread {
    char renderingState[0x2fb8];
    LayoutCache layouts;
};

namespace BSGraphics {
struct Buffer {
    ID3D11Buffer *pBuffer;
    char bufferState[0x40];
    unsigned DataOffset;
};
extern void BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(const Buffer *apBuffer, ID3D11DeviceContext *apContext);
struct VertexBuffer : Buffer {};
struct IndexBuffer : Buffer {};
struct TriShape {
    VertexDescriptor uiVertexDesc;
    VertexBuffer *pVB;
    IndexBuffer *pIB;
    unsigned uiRefCount;
};
struct Texture {
    ID3D11ShaderResourceView *pSRView;
    char streamingState[0x34];
    unsigned char uiMinLOD;
};
} // namespace BSGraphics
struct BSGeometrySegmentData {
    struct DrawData {
        unsigned uiStartIndex, uiNumPrimitives;
    };
    char geometryState[0x20];
    DrawData *pSegmentDrawData;
    unsigned uiNumDraws, uiNumSegments, uiTotalNumSegments, uiTotalNumPrimitives;
    unsigned uiSegToZeroMap;
    bool bSegmentsChanged, bIgnoreSegments;
    void BSGeometrySegmentData_UpdateDrawData();
};

struct MatrixRows {
    __m128 row[4];
    MatrixRows transpose() const {
        MatrixRows result;
        __m128 xy = _mm_shuffle_ps(row[0], row[1], 0x44);
        __m128 xyHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
        __m128 zw = _mm_shuffle_ps(row[2], row[3], 0x44);
        result.row[0] = _mm_shuffle_ps(xy, zw, 0x88);
        result.row[1] = _mm_shuffle_ps(xy, zw, 0xdd);
        __m128 zwHigh = _mm_shuffle_ps(row[2], row[3], 0xee);
        result.row[2] = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
        result.row[3] = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
        return result;
    }
};
extern const __m128 DirectX_g_XMMask3, DirectX_g_XMIdentityR3;
static inline MatrixRows matrix(const NiTransform &transform) {
    __m128 translation = _mm_load_ps(&transform.m_Translate.x);
    MatrixRows m;
    __m128 scale = _mm_shuffle_ps(translation, translation, _MM_SHUFFLE(3, 3, 3, 3));
    m.row[3] = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(_mm_and_ps(DirectX_g_XMMask3, translation)),
                                             _mm_castps_si128(DirectX_g_XMIdentityR3)));
    m.row[0] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[0].m_pt), scale);
    m.row[1] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[1].m_pt), scale);
    m.row[2] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[2].m_pt), scale);
    return m;
}

namespace BSGraphics {
struct RendererShadowState {
    char renderTargets[0xb8];
    int eRasterStateFillMode;
    char rasterModes[0xc4 - 0xbc];
    int eRasterStateScissorMode;
};
struct ZPrePassDrawData {
    TriShape *pTriShape;
    const NiTransform *pTransform;
    BSGeometrySegmentData *pSegmentData;
    unsigned uiNumIndices;
    unsigned short CullMode;
    unsigned short DepthBiasMode;
};
struct AlphaTestZPrePassDrawData : ZPrePassDrawData {
    const Texture *pTexture;
    const NiAlphaProperty *pAlpha;
    NiColorA TexCoordTransform;
    unsigned ClampMode;
};
} // namespace BSGraphics

extern __declspec(thread) ID3D11DeviceContext *BSGraphics_pContext;
extern __declspec(thread) RenderThread *BSGraphics_pCurContext;
extern ID3D11Buffer *BSGraphics_pZPrePassConstantBuffer;
extern ID3D11Buffer *BSGraphics_pAlphaTestZPrePassConstantBufferPS;
extern ID3D11RasterizerState *BSGraphics_RasterStateObject[2][3][9][2];
extern ID3D11SamplerState *BSGraphics_SamplerStateObject_0_3_0[][80];
extern bool BSSubIndexTriShape_bDisableSegmentedTriShapes;
extern float real_3b808081, real_3b80802c, real_461c4000;

__forceinline void DrawSegments(BSGeometrySegmentData *segments, unsigned indexCount) {
    if (segments && !BSSubIndexTriShape_bDisableSegmentedTriShapes) {
        segments->BSGeometrySegmentData_UpdateDrawData();
        unsigned count =
            segments->bIgnoreSegments && segments->uiTotalNumPrimitives > 0 ? 1 : segments->uiNumDraws;
        for (unsigned i = 0; i < count; ++i) {
            unsigned first, triangles;
            if (segments->bIgnoreSegments) {
                first = 0;
                triangles = segments->uiTotalNumPrimitives;
            } else {
                const BSGeometrySegmentData::DrawData &segment = segments->pSegmentDrawData[i];
                first = segment.uiStartIndex;
                triangles = segment.uiNumPrimitives;
            }
            BSGraphics_pContext->DrawIndexed(triangles * 3, first, 0);
        }
    } else {
        BSGraphics_pContext->DrawIndexed(indexCount, 0, 0);
    }
}

namespace BSGraphics {
// src: PC_PDB_2019 0x141d1bb00
void RenderAlphaTestZPrePass(const BSGraphics::RendererShadowState &rshadowState,
                             const BSGraphics::AlphaTestZPrePassDrawData &aZPreData,
                             unsigned long long &aVertexDesc, unsigned short &aCullmode,
                             unsigned short &aDepthBiasMode, ID3D11SamplerState **aCurSamplerState) {
    const NiTransform *transform = aZPreData.pTransform;
    const Texture *texture = aZPreData.pTexture;
    TriShape *geometry = aZPreData.pTriShape;
    const NiAlphaProperty *material = aZPreData.pAlpha;
    bool sso = (geometry->uiVertexDesc & 0x802000000000000ULL) != 0;
    VertexDescriptor uivertexdesc = (geometry->uiVertexDesc & 0xc030000f000fffULL) | 0x2000000000000ULL;
    const VertexDescriptor key = uivertexdesc;
    D3D11_MAPPED_SUBRESOURCE mappedData;
    BSGraphics_pContext->Map(BSGraphics_pZPrePassConstantBuffer, 0, 4, 0, &mappedData);
    *static_cast<MatrixRows *>(mappedData.pData) = matrix(*transform).transpose();
    float *pf = reinterpret_cast<float *>(mappedData.pData);
    pf[16] = aZPreData.TexCoordTransform.r;
    pf[17] = aZPreData.TexCoordTransform.g;
    pf[18] = aZPreData.TexCoordTransform.b;
    pf[19] = aZPreData.TexCoordTransform.a;
    BSGraphics_pContext->Unmap(BSGraphics_pZPrePassConstantBuffer, 0);
    BSGraphics_pContext->Map(BSGraphics_pAlphaTestZPrePassConstantBufferPS, 0, 4, 0, &mappedData);
    static_cast<float *>(mappedData.pData)[0] = material->m_ucAlphaTestRef * real_3b808081 + real_3b80802c;
    static_cast<float *>(mappedData.pData)[1] = sso ? 0.0f : real_461c4000;
    BSGraphics_pContext->Unmap(BSGraphics_pAlphaTestZPrePassConstantBufferPS, 0);
    BSGraphics_pContext->PSSetShaderResources(0, 1, &texture->pSRView);
    ID3D11SamplerState *sampler = BSGraphics_SamplerStateObject_0_3_0[aZPreData.ClampMode][texture->uiMinLOD];
    if (*aCurSamplerState != sampler) {
        *aCurSamplerState = sampler;
        BSGraphics_pContext->PSSetSamplers(0, 1, &sampler);
    }
    if (uivertexdesc != aVertexDesc) {
        aVertexDesc = uivertexdesc;
        RenderThread *thread = BSGraphics_pCurContext;
        ID3D11InputLayout *layout;
        unsigned bucket;
        LayoutCache::Entry *found = thread->layouts.find(uivertexdesc);
        bool present = found != 0;
        if (present)
            layout = found->layout;
        if (!present) {
            layout = BSGraphics_CreateInputLayout(uivertexdesc);
            ID3D11InputLayout *const &pinputlayout = layout;
            BSCRC32_GenerateCRC_uint64(bucket, uivertexdesc, 0);
            thread->layouts.insert(key, bucket, pinputlayout);
        }
        BSGraphics_pContext->IASetInputLayout(layout);
    }
    if (aCullmode != aZPreData.CullMode || aDepthBiasMode != aZPreData.DepthBiasMode) {
        aCullmode = aZPreData.CullMode;
        aDepthBiasMode = aZPreData.DepthBiasMode;
        BSGraphics_pContext->RSSetState(BSGraphics_RasterStateObject[rshadowState.eRasterStateFillMode][aCullmode][aDepthBiasMode]
                                               [rshadowState.eRasterStateScissorMode]);
    }
    BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(geometry->pIB, BSGraphics_pContext);
    BSGraphics_pContext->IASetIndexBuffer(geometry->pIB->pBuffer, 57, geometry->pIB->DataOffset);
    unsigned uioffset;
    unsigned uistride = unsigned((geometry->uiVertexDesc << 2) & 60);
    uioffset = geometry->pVB->DataOffset;
    BSGraphics_WaitBufferUntilReady_ID3D11DeviceContext(geometry->pVB, BSGraphics_pContext);
    BSGraphics_pContext->IASetVertexBuffers(0, 1, &geometry->pVB->pBuffer, &uistride, &uioffset);
    DrawSegments(aZPreData.pSegmentData, aZPreData.uiNumIndices);
}
} // namespace BSGraphics
}   // namespace ns_BSGraphics_RenderAlphaTestZPrePass

// @f4 0x141d1bff0  bsgraphics/win32/BSGraphicsRenderer.cpp:10850
namespace ns_BSGraphics_EnableBypassHeap {
extern __declspec(thread) uint8_t BSD3DResourceCreator_bCreateBypassHeap;

uint8_t BSGraphics_EnableBypassHeap(bool abEnable)

{
  uint8_t value1;
  value1 = BSD3DResourceCreator_bCreateBypassHeap;
  BSD3DResourceCreator_bCreateBypassHeap = abEnable;
  return value1;
}
}   // namespace ns_BSGraphics_EnableBypassHeap

// @f4 0x141d1c020  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSGraphicsRenderer_lambda_f8e04f7e_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x141d1c030  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSGraphicsRenderer_lambda_f8e04f7e_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSGraphicsRenderer_lambda_f8e04f7e_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSGraphicsRenderer_lambda_f8e04f7e_operator_call

// @f4 0x141d1c0c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSGraphicsRenderer_lambda_8c269c9c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSGraphicsRenderer_lambda_8c269c9c_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSTextureDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSGraphicsRenderer_lambda_8c269c9c_operator_call

// @f4 0x141d1c110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSGraphicsRenderer_lambda_8c269c9c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSGraphicsRenderer_lambda_8c269c9c_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSTextureDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSGraphicsRenderer_lambda_8c269c9c_helper_func_cdecl

// @f4 0x141d1c170  bsgraphics/win32/BSGraphicsRenderer.cpp:168
namespace ns_AcquireTarget_2 {
uint64_t BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Next(uint64_t);
uint64_t BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(uint64_t, uint64_t);

uint32_t AcquireTarget_2(uint64_t arCount, uint64_t arFreeTarget)
{
    const uint64_t callResult1 = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Next(arFreeTarget + 0x80);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1);
        BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(arFreeTarget + 0x300, callResult1);
        return value2;
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(arCount)->fetch_add(1));
    return atomicValue2;
}
}   // namespace ns_AcquireTarget_2

// @f4 0x141d1c1d0  bsgraphics/win32/BSGraphicsRenderer.cpp:168
namespace ns_AcquireTarget_16 {
uint64_t BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next(uint64_t);
uint64_t BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(uint64_t, uint64_t);

uint32_t AcquireTarget_16(uint64_t arCount, uint64_t arFreeTarget)
{
    const uint64_t callResult1 = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next(arFreeTarget + 0x80);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1);
        BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(arFreeTarget + 0x380, callResult1);
        return value2;
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(arCount)->fetch_add(1));
    return atomicValue2;
}
}   // namespace ns_AcquireTarget_16

// @f4 0x141d1c230  bsgraphics/win32/BSGraphicsRenderer.cpp:168
namespace ns_AcquireTarget_128 {
uint64_t BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Next(uint64_t);
uint64_t BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Add(uint64_t, uint64_t);

uint32_t AcquireTarget_128(uint64_t arCount, uint64_t arFreeTarget)
{
    const uint64_t callResult1 = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Next(arFreeTarget + 0x200);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1);
        BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Add(arFreeTarget + 0xc00, callResult1);
        return value2;
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(arCount)->fetch_add(1));
    return atomicValue2;
}
}   // namespace ns_AcquireTarget_128

// @f4 0x141d1c2d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_ID3D11InputLayout_BSGraphicsRenderer {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_ID3D11InputLayout_BSGraphicsRenderer(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_ID3D11InputLayout_BSGraphicsRenderer(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_ID3D11InputLayout_BSGraphicsRenderer

// @f4 0x141d1c340  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint64_ID3D11InputLayout_BSTScatterTableHeapAllocator {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_uint64_ID3D11InputLayout_BSTScatterTableHeapAllocator(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint64_ID3D11InputLayout_BSTScatterTableHeapAllocator

// @f4 0x141d1c400  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint64_ID3D11InputLayout_BSContainer {

// An object released through its own virtual slot.
struct ID3D11InputLayout
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

// One chained hash-table slot.
struct Slot
{
    void* key;                 // 00
    ID3D11InputLayout* value;  // 08
    Slot* next;      // 10
};

// The table: bucket array at 0x20.
struct Table
{
    int unk00;
    uint32_t count;      // 04
    uint32_t limit;      // 08
    uint32_t unk0C;      // 0C
    void* end;           // 10
    int unk18;
    Slot* buckets;  // 20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

// Releases every used slot's value and optionally frees the bucket array.
void BSTScatterTableBase_KillTable_uint64_ID3D11InputLayout_BSContainer(Table* table, int aFunctor, bool abFreeMemory)
{
    Slot* slot = table->buckets;
    if (slot != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (slot->next != 0)
            {
                slot->value->Release();
                slot->next = 0;
            }
            ++slot;
        }
        if (abFreeMemory)
        {
            slot = table->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)slot, 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint64_ID3D11InputLayout_BSContainer

// @f4 0x141d1c4c0  bsgraphics/win32/BSGraphicsRenderer.cpp:190
namespace ns_ReleaseTarget_2 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Next(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(void* self, void* ptr);

extern "C" void ReleaseTarget_2(uint32_t aTarget, void* arFreeTarget)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(arFreeTarget);
    void* result = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Next(base + 0x300);
    if (result != nullptr) {
        *reinterpret_cast<uint32_t*>(result) = aTarget;
        BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(base + 0x80, result);
    }
}
}   // namespace ns_ReleaseTarget_2

// @f4 0x141d1c500  bsgraphics/win32/BSGraphicsRenderer.cpp:190
namespace ns_ReleaseTarget_16 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(void* self, void* ptr);

extern "C" void ReleaseTarget_16(int aTarget, void* arFreeTarget)
{
    void* result = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next(reinterpret_cast<uint8_t*>(arFreeTarget) + 0x380);
    if (result != nullptr) {
        *reinterpret_cast<int*>(result) = aTarget;
        BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(reinterpret_cast<uint8_t*>(arFreeTarget) + 0x80, result);
    }
}
}   // namespace ns_ReleaseTarget_16

// @f4 0x141d1c540  bsgraphics/win32/BSGraphicsRenderer.cpp:190
namespace ns_ReleaseTarget_128 {
struct LockFreePointerRing;
void PushPointer(LockFreePointerRing* ring, void* pointer);

struct QueueNode {
    uint32_t value;
};

struct NodePool;
QueueNode* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Next(NodePool* pool);

struct ValueQueue;

// Takes a node from the queue's pool, stores value in it and pushes it onto the ring.
void ReleaseTarget_128(uint32_t aTarget, ValueQueue* arFreeTarget) {
    QueueNode* node = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Next(reinterpret_cast<NodePool*>(reinterpret_cast<char*>(arFreeTarget) + 0xC00));
    if (node) {
        node->value = aTarget;
        PushPointer(reinterpret_cast<LockFreePointerRing*>(reinterpret_cast<char*>(arFreeTarget) + 0x200), node);
    }
}
}   // namespace ns_ReleaseTarget_128

// @f4 0x141d1c580  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_uint64_ID3D11InputLayout_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ID3D11InputLayout(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x141d1c580
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ID3D11InputLayout(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_ID3D11InputLayout_NoOpPreviousValueFunctor

// @f4 0x141d1c6f0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_ID3D11InputLayout_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_ID3D11InputLayout(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_uint64_ID3D11InputLayout_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_uint64_ID3D11InputLayout_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_ID3D11InputLayout_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_ID3D11InputLayout(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_ID3D11InputLayout_BSTScatterTableKernel

// @f4 0x141d1c970
namespace ns_BSTLocklessQueue_ObjMultiProdCons_unsigned_int_2_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_uint_2(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_unsigned_int_2_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_uint_2(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_unsigned_int_2_0_ctor

// @f4 0x141d1c990
namespace ns_BSTLocklessQueue_ObjMultiProdCons_unsigned_int_16_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_uint_16(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_unsigned_int_16_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_uint_16(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_unsigned_int_16_0_ctor

// @f4 0x141d1c9b0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_unsigned_int_128_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_uint_256(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_unsigned_int_128_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_uint_256(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_unsigned_int_128_0_ctor

// @f4 0x141d1cf80  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_ctor {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x800];
    uint32_t count800;
    char unknown804[0x7c];
    uint32_t count880;
    char unknown884[0x7c];
    uint32_t count900;
    char unknown904[0x7c];
    uint32_t count980;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_ctor()
{
    memset(data, 0, sizeof(data));
    count800 = 0;
    count900 = 0;
    count880 = 0;
    count980 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_ctor

// @f4 0x141d1cfc0  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_ctor {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x100];
    uint32_t count100;
    char unknown104[0x7c];
    uint32_t count180;
    char unknown184[0x7c];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_ctor()
{
    memset(data, 0, sizeof(data));
    count100 = 0;
    count200 = 0;
    count180 = 0;
    count280 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_ctor

// @f4 0x141d1d000  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_ctor {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x800];
    uint32_t count800;
    char unknown804[0x7c];
    uint32_t count880;
    char unknown884[0x7c];
    uint32_t count900;
    char unknown904[0x7c];
    uint32_t count980;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_ctor()
{
    memset(data, 0, sizeof(data));
    count800 = 0;
    count900 = 0;
    count880 = 0;
    count980 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_ctor

// @f4 0x141d1d040  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_ctor {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x1000];
    uint32_t count1000;
    char unknown1004[0x7c];
    uint32_t count1080;
    char unknown1084[0x7c];
    uint32_t count1100;
    char unknown1104[0x7c];
    uint32_t count1180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_ctor()
{
    memset(data, 0, sizeof(data));
    count1000 = 0;
    count1100 = 0;
    count1080 = 0;
    count1180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_ctor

// @f4 0x141d1d0d0  bscore/BSSmallBlockAllocator.h:409
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_32_BSGraphics {
// src: RTTI (??_7?$TLockingUserPool@$0CA@UResourceCacheAllocator@BSGraphics@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_32_BSGraphics, the vtable installed here).
extern const void* const BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_32_BSGraphics;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by BSSmallBlockAllocatorUtil_UserPoolBase_ctor.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct BSNonReentrantSpinLock
{
	uint32_t uiLock;              // 00

	BSNonReentrantSpinLock& operator=(uint32_t a_value) { uiLock = a_value; return *this; }
};

void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x20, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool : SmallBlockUserPoolBase
{
	BSNonReentrantSpinLock m_lock;  // 38

	LockingUserPool* BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_32_BSGraphics(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x20-byte elements, installs this class's vtable and clears the lock.
LockingUserPool* LockingUserPool::BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_32_BSGraphics(void* apOwner, uint32_t aInitialReserve)
{
	BSSmallBlockAllocatorUtil_UserPoolBase_ctor(this, apOwner, 0x20, aInitialReserve);
	m_vtable = &BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_32_BSGraphics;
	m_lock = 0;
	return this;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_32_BSGraphics

// @f4 0x141d1d110  bscore/BSSmallBlockAllocator.h:409
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_40_BSGraphics {
// Forward declarations from DECLS.txt
extern "C" const unsigned char BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_40_BSGraphics[];

// UserPoolBase constructor (callee) // src: PDB 1.10.155
struct BSSmallBlockAllocator; // src: PDB 1.10.155
extern "C" void *BSSmallBlockAllocatorUtil_UserPoolBase_ctor(void *pThis, BSSmallBlockAllocator *owner, unsigned int size, unsigned int initialReserve);

// TLockingUserPool template specialization // src: PDB 1.10.155
struct TLockingUserPool_40 { // src: reasoned
    const void *vftable;
    char pad_0x08[0x30];
    uint32_t lock; // offset 0x38 // src: PDB 1.10.155
};

TLockingUserPool_40 *BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_40_BSGraphics(TLockingUserPool_40 *pThis, BSSmallBlockAllocator *apOwner, unsigned int aInitialReserve) {
    BSSmallBlockAllocatorUtil_UserPoolBase_ctor(pThis, apOwner, 0x28, aInitialReserve);
    const void **pVftable = &pThis->vftable;
    *pVftable = (const void *)&BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_40_BSGraphics;
    pThis->lock = 0;
    return pThis;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_40_BSGraphics

// @f4 0x141d1d150  bscore/BSSmallBlockAllocator.h:409
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_48_BSGraphics {
// src: RTTI (??_7?$TLockingUserPool@$0DA@UResourceCacheAllocator@BSGraphics@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_48_BSGraphics, the vtable installed here).
extern const void* const BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_48_BSGraphics;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by BSSmallBlockAllocatorUtil_UserPoolBase_ctor.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct BSNonReentrantSpinLock
{
	uint32_t uiLock;              // 00

	BSNonReentrantSpinLock& operator=(uint32_t a_value) { uiLock = a_value; return *this; }
};

void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x30, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool : SmallBlockUserPoolBase
{
	BSNonReentrantSpinLock m_lock;  // 38

	LockingUserPool* BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_48_BSGraphics(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x30-byte elements, installs this class's vtable and clears the lock.
LockingUserPool* LockingUserPool::BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_48_BSGraphics(void* apOwner, uint32_t aInitialReserve)
{
	BSSmallBlockAllocatorUtil_UserPoolBase_ctor(this, apOwner, 0x30, aInitialReserve);
	m_vtable = &BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_48_BSGraphics;
	m_lock = 0;
	return this;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_48_BSGraphics

// @f4 0x141d1d190  bscore/BSSmallBlockAllocator.h:409
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_56_BSGraphics {
// src: RTTI (??_7?$TLockingUserPool@$0DI@UResourceCacheAllocator@BSGraphics@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_56_BSGraphics, the vtable installed here).
extern const void* const BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_56_BSGraphics;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by BSSmallBlockAllocatorUtil_UserPoolBase_ctor.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct BSNonReentrantSpinLock
{
	uint32_t uiLock;              // 00

	BSNonReentrantSpinLock& operator=(uint32_t a_value) { uiLock = a_value; return *this; }
};

void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x38, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool : SmallBlockUserPoolBase
{
	BSNonReentrantSpinLock m_lock;  // 38

	LockingUserPool* BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_56_BSGraphics(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x38-byte elements, installs this class's vtable and clears the lock.
LockingUserPool* LockingUserPool::BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_56_BSGraphics(void* apOwner, uint32_t aInitialReserve)
{
	BSSmallBlockAllocatorUtil_UserPoolBase_ctor(this, apOwner, 0x38, aInitialReserve);
	m_vtable = &BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_56_BSGraphics;
	m_lock = 0;
	return this;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_56_BSGraphics

// @f4 0x141d1d5f0  bsgraphics/win32/bsgraphicsrenderer_win32.h:1093
namespace ns_BSGraphics_RendererData_ctor {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

struct HWND__;
struct HINSTANCE__;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct IDXGISwapChain;
class BSD3DResourceCreator;

struct DXGI_RATIONAL
{
    unsigned int Numerator;
    unsigned int Denominator;
};

enum DXGI_MODE_SCALING
{
    DXGI_MODE_SCALING_UNSPECIFIED = 0
};

enum DXGI_MODE_SCANLINE_ORDER
{
    DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED = 0
};

class BSCriticalSection
{
public:
    BSCriticalSection() { InitializeCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(CriticalSection)); }

    uint64_t CriticalSection[5];
};

namespace BSGraphics
{
    class RendererShadowState;

    struct RenderTarget
    {
        uint8_t unk00[0x30];
    };

    struct DepthStencilTarget
    {
        uint8_t unk00[0x98];
    };

    struct CubeMapRenderTarget
    {
        uint8_t unk00[0x80];
    };

    struct RendererWindow
    {
        RendererWindow()
            : hWnd(0), iWindowX(0), iWindowY(0), uiWindowWidth(0), uiWindowHeight(0), pSwapChain(0),
              unk20(0), unk28(0), unk30(0), unk38(0), unk40(0)
        {
        }

        HWND__* hWnd;
        int iWindowX;
        int iWindowY;
        unsigned int uiWindowWidth;
        unsigned int uiWindowHeight;
        IDXGISwapChain* pSwapChain;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
        void* unk40;
        uint32_t unk48;
    };

    struct RendererData
    {
        RendererData();

        RendererShadowState* pShadowState;
        BSD3DResourceCreator* D3DResourceCreator;
        unsigned int uiAdapter;
        DXGI_RATIONAL DesiredRefreshRate;
        DXGI_RATIONAL ActualRefreshRate;
        DXGI_MODE_SCALING ScaleMode;
        DXGI_MODE_SCANLINE_ORDER ScanlineMode;
        int bFullScreen;
        bool bAppFullScreen;
        bool bBorderlessWindow;
        bool bVSync;
        bool bInitialized;
        bool bRequestWindowSizeChange;
        unsigned int uiNewWidth;
        unsigned int uiNewHeight;
        unsigned int uiPresentInterval;
        ID3D11Device* pDevice;
        ID3D11DeviceContext* pContext;
        RendererWindow RenderWindowA[32];
        RenderTarget pRenderTargetsA[101];
        DepthStencilTarget pDepthStencilTargetsA[13];
        CubeMapRenderTarget pCubeMapRenderTargetsA[1];
        BSCriticalSection RendererLock;
        const char* pClassName;
        HINSTANCE__* hInstance;
        bool bNVAPIEnabled;
    };

    // src: PC_PDB_2019 0x141d1d5f0
    RendererData::RendererData()
        : D3DResourceCreator(0), uiAdapter(0), ScaleMode(DXGI_MODE_SCALING_UNSPECIFIED),
          ScanlineMode(DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED), bFullScreen(0), bAppFullScreen(false),
          bBorderlessWindow(false), bVSync(false), bInitialized(false), bRequestWindowSizeChange(false),
          pDevice(0), pContext(0), bNVAPIEnabled(false)
    {
        memset(pRenderTargetsA, 0, sizeof(pRenderTargetsA));
        memset(pDepthStencilTargetsA, 0, sizeof(pDepthStencilTargetsA));
    }
}
}   // namespace ns_BSGraphics_RendererData_ctor

// @f4 0x141d1d6a0  bsgraphics/win32/bsgraphicsrenderer_win32.h:746
namespace ns_BSGraphics_RendererShadowState_ctor {
// src: PC_PDB_2019 0x141d1d6a0

struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;
struct ID3D11Buffer;


__declspec(align(16)) struct NiPoint3A {
    NiPoint3A(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    float x;   // +0x00
    float y;   // +0x04
    float z;   // +0x08
    float w;   // +0x0c
};

template <class T>
struct NiRect {
    NiRect(T left, T right, T top, T bottom) : m_left(left), m_right(right), m_top(top), m_bottom(bottom) {}

    T m_left;     // +0x00
    T m_right;    // +0x04
    T m_top;      // +0x08
    T m_bottom;   // +0x0c
};

struct D3D11_VIEWPORT {
    float TopLeftX;   // +0x00
    float TopLeftY;   // +0x04
    float Width;      // +0x08
    float Height;     // +0x0c
    float MinDepth;   // +0x10
    float MaxDepth;   // +0x14
};

extern NiPoint3 NiPoint3_ZERO;
extern NiPoint2 NiPoint2_ZERO;

namespace BSGraphics {

class VertexShader;
class DomainShader;
class HullShader;
class PixelShader;

struct ViewData {
    ViewData() : kViewPort(0.0f, 1.0f, 1.0f, 0.0f), kViewDepthRange(NiPoint2_ZERO) {}

    NiRect<float> kViewPort;                           // +0x00
    NiPoint2 kViewDepthRange;                          // +0x10
    __m128 kViewUp;                                    // +0x20
    __m128 kViewRight;                                 // +0x30
    __m128 kViewDir;                                   // +0x40
    XMMATRIX kViewMat;                                 // +0x50
    XMMATRIX kProjMat;                                 // +0x90
    XMMATRIX kViewProjMat;                             // +0xd0
    XMMATRIX kUnknownMat1;                             // +0x110
    XMMATRIX kViewProjMatrixUnjittered;                // +0x150
    XMMATRIX kPreviousViewProjMatrixUnjittered;        // +0x190
    XMMATRIX kProjMatrixUnjittered;                    // +0x1d0
};

class RendererShadowState {
public:
    RendererShadowState();
    void Invalidate();

    int uiDirty;                                       // +0x00
    int uiVSTextureDirty;                              // +0x04
    int uiVSTextureStateDirty;                         // +0x08
    int uiDSTextureDirty;                              // +0x0c
    int uiDSTextureStateDirty;                         // +0x10
    int uiPSTextureDirty;                              // +0x14
    int uiPSTextureStateDirty;                         // +0x18
    int uiCSTextureDirty;                              // +0x1c
    int uiCSTextureStateDirty;                         // +0x20
    int uiCSUAVDirty;                                  // +0x24
    bool bReadOnlyDepth;                               // +0x28
    bool bReadOnlyStencil;                             // +0x29
    bool UsesVertexIndexBuffer;                        // +0x2a
    int iRenderTargets[8];                             // +0x2c
    int iDepthStencil;                                 // +0x4c
    int iDepthStencilSlice;                            // +0x50
    int iCubeMapRenderTarget;                          // +0x54
    int iCubeMapRenderTargetView;                      // +0x58
    int eSetRenderTargetMode[8];                       // +0x5c
    int eSetDepthStencilMode;                          // +0x7c
    int eSetCubeMapRenderTargetMode;                   // +0x80
    int CurrentRenderTargetIndex;                      // +0x84
    int CurrentDepthStencilTargetIndex;                // +0x88
    int CurrentCubeMapRenderTargetIndex;               // +0x8c
    D3D11_VIEWPORT ViewPort;                           // +0x90
    int eDepthStencilDepthMode;                        // +0xa8
    int eDepthStencilStencilMode;                      // +0xac
    int eDepthStencilExMode;                           // +0xb0
    unsigned int uiStencilRef;                         // +0xb4
    int eRasterStateFillMode;                          // +0xb8
    int eRasterStateCullMode;                          // +0xbc
    int eRasterStateDepthBiasMode;                     // +0xc0
    int eRasterStateScissorMode;                       // +0xc4
    int eAlphaBlendMode;                               // +0xc8
    int eAlphaBlendAlphaToCoverage;                    // +0xcc
    int eAlphaBlendWriteMode;                          // +0xd0
    bool bAlphaTestEnabled;                            // +0xd4
    float fAlphaTestRef;                               // +0xd8
    int eVSTextureAddressMode[16];                     // +0xdc
    int eVSTextureFilterMode[16];                      // +0x11c
    ID3D11ShaderResourceView* pVSTexture[16];          // +0x160
    unsigned int uiVSTextureMinLodMode[16];            // +0x1e0
    int eDSTextureAddressMode[16];                     // +0x220
    int eDSTextureFilterMode[16];                      // +0x260
    ID3D11ShaderResourceView* pDSTexture[16];          // +0x2a0
    unsigned int uiDSTextureMinLodMode[16];            // +0x320
    int ePSTextureAddressMode[16];                     // +0x360
    int ePSTextureFilterMode[16];                      // +0x3a0
    ID3D11ShaderResourceView* pPSTexture[16];          // +0x3e0
    unsigned int uiPSTextureMinLodMode[16];            // +0x460
    int eCSTextureAddressMode[16];                     // +0x4a0
    int eCSTextureFilterMode[16];                      // +0x4e0
    ID3D11ShaderResourceView* pCSTexture[16];          // +0x520
    unsigned int uiCSTextureMinLodMode[16];            // +0x5a0
    ID3D11UnorderedAccessView* pCSUAV[8];              // +0x5e0
    ID3D11Buffer* pVertexConstantBuffer[3];            // +0x620
    ID3D11Buffer* pPixelConstantBuffer[3];             // +0x638
    ID3D11Buffer* pDomainConstantBuffer[3];            // +0x650
    ID3D11Buffer* pHullConstantBuffer[3];              // +0x668
    unsigned __int64 uiVertexDesc;                     // +0x680
    VertexShader* pCurrentVertexShader;                // +0x688
    DomainShader* pCurrentDomainShader;                // +0x690
    HullShader* pCurrentHullShader;                    // +0x698
    PixelShader* pCurrentPixelShader;                  // +0x6a0
    int eTopology;                                     // +0x6a8
    NiPoint3A PosAdjust;                               // +0x6b0
    NiPoint3A PreviousPosAdjust;                       // +0x6c0
    ViewData CameraData;                               // +0x6d0
    float ClearColor[4];                               // +0x8e0
    float PreviousClearColor[4];                       // +0x8f0
    unsigned char ClearStencil;                        // +0x900
};

RendererShadowState::RendererShadowState()
    : bReadOnlyDepth(false),
      bReadOnlyStencil(false),
      UsesVertexIndexBuffer(true),
      iCubeMapRenderTarget(-1),
      iCubeMapRenderTargetView(-1),
      eSetDepthStencilMode(0),
      eSetCubeMapRenderTargetMode(0),
      CurrentRenderTargetIndex(-1),
      CurrentDepthStencilTargetIndex(-1),
      CurrentCubeMapRenderTargetIndex(-1),
      eDepthStencilDepthMode(0),
      eDepthStencilStencilMode(0),
      eDepthStencilExMode(0),
      bAlphaTestEnabled(false),
      fAlphaTestRef(0.0f),
      eTopology(4),
      PosAdjust(NiPoint3_ZERO),
      PreviousPosAdjust(NiPoint3_ZERO),
      ClearStencil(0)
{
    for (int i = 0; i < 8; ++i) {
        iRenderTargets[i] = -1;
        eSetRenderTargetMode[i] = 0;
    }
    for (int i = 0; i < 16; ++i) {
        eDSTextureAddressMode[i] = 0;
        ePSTextureAddressMode[i] = 0;
        eCSTextureAddressMode[i] = 0;
        eDSTextureFilterMode[i] = 3;
        ePSTextureFilterMode[i] = 3;
        eCSTextureFilterMode[i] = 3;
        uiDSTextureMinLodMode[i] = 0;
        uiPSTextureMinLodMode[i] = 0;
        uiCSTextureMinLodMode[i] = 0;
        eVSTextureAddressMode[i] = 0;
        eVSTextureFilterMode[i] = 3;
        uiVSTextureMinLodMode[i] = 0;
    }
    ClearColor[0] = PreviousClearColor[0] = 0.3f;
    ClearColor[1] = PreviousClearColor[1] = 0.3f;
    ClearColor[2] = PreviousClearColor[2] = 0.3f;
    ClearColor[3] = PreviousClearColor[3] = 1.0f;
    Invalidate();
}

}  // namespace BSGraphics
}   // namespace ns_BSGraphics_RendererShadowState_ctor

// @f4 0x141d1d980  VC/comdef.h:273
namespace ns_com_error_ctor {
extern "C" void* com_error_vftable;

struct com_error {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
};

extern "C" com_error* com_error_ctor(com_error* self, uint32_t hr, void* perrinfo, bool fAddRef)
{
    self->unk08 = hr;
    self->unk10 = perrinfo;
    self->unk18 = nullptr;
    self->vtable = &com_error_vftable;
    if (perrinfo != nullptr && fAddRef) {
        void** vt = *reinterpret_cast<void***>(perrinfo);
        reinterpret_cast<void(*)(void*)>(vt[1])(perrinfo);
    }
    return self;
}
}   // namespace ns_com_error_ctor

// @f4 0x141d1d9f0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSGraphics {
struct Slot {
    uint64_t f0;
};

struct Block {
    Slot slots[128];
    Block* next;
};

struct LocalBlockQueue {
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    Slot* writeCur;
    Slot* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_dtor_BSGraphics();
};

// src: reasoned name (BlockQueue destructor)
void LocalBlockQueue::BSTObjectArena_dtor_BSGraphics() {
    while (count != 0) {
        ++readCur;
        Slot* end = reinterpret_cast<Slot*>(&head->next);
        if (readCur >= end) {
            Block* next = *reinterpret_cast<Block**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_BSGraphics

// @f4 0x141d1db00  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ID3D11InputLayout {
struct EntryValue;

struct HashEntry
{
    uintptr_t key;
    EntryValue* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* end;
    void* allocator;
    HashEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_ID3D11InputLayout(uintptr_t& key, EntryValue*& value);
void MemoryManager_UpdateInitState(MemoryManager*, int32_t* state);
void MemoryManager_Deallocate(MemoryManager*, void* allocation, bool aligned);

inline void FreeEntries(HashEntry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void BSTScatterTableBase_dtor_ID3D11InputLayout(HashTable* table)
{
    HashEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_ID3D11InputLayout(entry->key, entry->value);
                entry->next = nullptr;
            }
            ++entry;
        }
        FreeEntries(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = nullptr;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
    }
    table->freeCursor = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_ID3D11InputLayout

// @f4 0x141d1dc50  bsgraphics/win32/directxtex/directxtex.h:179
void DirectX_ScratchImage_Release();

void DirectX_ScratchImage_dtor(void)
{
    DirectX_ScratchImage_Release();
    return;
}

// @f4 0x141d1dc60  VC/comdef.h:288
namespace ns_com_error_dtor {
extern "C" void* com_error_vftable;
extern "C" void* imp_LocalFree;

struct com_error {
    void* vtable;
    uint64_t unk08;
    void* unk10;
    void* unk18;
};

extern "C" void com_error_dtor(com_error* self)
{
    self->vtable = &com_error_vftable;
    void* p = self->unk10;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vt[2])(p);
    }
    void* q = self->unk18;
    if (q != nullptr) {
        reinterpret_cast<void(__stdcall*)(void*)>(imp_LocalFree)(q);
    }
}
}   // namespace ns_com_error_dtor

// @f4 0x141d1dcb0  bsmain/bstiostream.h:98
namespace ns_BSTIOStream_TIStream_BSIOStreamTraits_operator_shr_uint64 {
void BSIOStreamTraits_Read(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 BSTIOStream_TIStream_BSIOStreamTraits_operator_shr_uint64(unsigned __int64 auiArg0, unsigned __int64 arVal)
{
	BSIOStreamTraits_Read(auiArg0 + 8, arVal, 8);
	return auiArg0;
}
}   // namespace ns_BSTIOStream_TIStream_BSIOStreamTraits_operator_shr_uint64

// @f4 0x141d1dd30  bscore/BSTObjectArena.h:485
namespace ns_BSTObjectArena_Iterator_operator_eq_BSGraphics {
class NiObject {
public:
    bool BSTObjectArena_Iterator_operator_eq_BSGraphics(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTObjectArena_Iterator_operator_eq_BSGraphics(const NiObject* aRhs)
{
    return vtable == aRhs->vtable;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_eq_BSGraphics

// @f4 0x141d1dd40  bscore/BSTObjectArena.h:488
namespace ns_BSTObjectArena_Iterator_operator_ne_BSGraphics {
class NiObject {
public:
    bool BSTObjectArena_Iterator_operator_ne_BSGraphics(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTObjectArena_Iterator_operator_ne_BSGraphics(const NiObject* aRhs)
{
    return vtable != aRhs->vtable;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_ne_BSGraphics

// @f4 0x141d1dd50  bscore/BSTArray.inl:471
namespace ns_BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_operator_index {
struct Object
{
    uint64_t* BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_operator_index(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object::BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_operator_index(uint32_t aiIndex) const
{
    return &items[aiIndex];
}
}   // namespace ns_BSTArray_BSGraphics_TriShape_BSScrapArrayAllocator_operator_index

// @f4 0x141d1dd60  bscore/BSTObjectArena.h:517
namespace ns_BSTObjectArena_Iterator_operator_mul_BSGraphics {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSTObjectArena_Iterator_operator_mul_BSGraphics(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_mul_BSGraphics

// @f4 0x141d1dd70  bscore/BSTObjectArena.h:491
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy8ToBoundary400(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x8;
    const uintptr_t end = chunk + 0x400;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}

// @f4 0x141d1dda0  bsgraphics/win32/BSGraphicsRenderer.cpp:118
class Arg2;

class Arg2
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

unsigned int BSContainer_HashMapDeleter_operator_call_uint64(void*, void*, Arg2* apArg2)
{
	apArg2->V2();
	return 1;
}

// @f4 0x141d1ddc0
namespace ns_BSTObjectArena_scalar_deleting_dtor_BSGraphics {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTObjectArena_dtor_BSGraphics(void*, int);

void* BSTObjectArena_scalar_deleting_dtor_BSGraphics(void* apArg1, int apArg2)
{
    BSTObjectArena_dtor_BSGraphics(apArg1, apArg2);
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
}   // namespace ns_BSTObjectArena_scalar_deleting_dtor_BSGraphics

// @f4 0x141d1de20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ID3D11InputLayout {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_ID3D11InputLayout(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ID3D11InputLayout

// @f4 0x141d1de70
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_32_BSGraphics {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor(void*, int);

void* BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_32_BSGraphics(void* apArg1, int apArg2)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_32_BSGraphics

// @f4 0x141d1ded0
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_40_BSGraphics {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor(void*, int);

void* BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_40_BSGraphics(void* apArg1, int apArg2)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_40_BSGraphics

// @f4 0x141d1df30
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_48_BSGraphics {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor(void*, int);

void* BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_48_BSGraphics(void* apArg1, int apArg2)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_48_BSGraphics

// @f4 0x141d1df90
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_56_BSGraphics {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor(void*, int);

void* BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_56_BSGraphics(void* apArg1, int apArg2)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_56_BSGraphics

// @f4 0x141d1dff0
namespace ns_com_error_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const com_error_vftable[];
extern "C" __declspec(dllimport) void* LocalFree(void* memory);

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct IErrorInfo
{
    virtual long QueryInterface(const void* interfaceId, void** result);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct _com_error
{
    const void* dispatch;
    long m_hresult;
    IErrorInfo* errorInfo;
    wchar_t* m_pszMsg;

    _com_error* com_error_scalar_deleting_dtor(uint32_t deletionFlags);
};

_com_error* _com_error::com_error_scalar_deleting_dtor(uint32_t deletionFlags)
{
    dispatch = com_error_vftable;
    if (errorInfo)
        errorInfo->Release();
    if (m_pszMsg)
        LocalFree(m_pszMsg);

    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_com_error_scalar_deleting_dtor

// @f4 0x141d1e070  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BSGraphics {
void* BSTObjectArena_Reserve_BSGraphics(void*, void*);

int BSTObjectArena_Add_BSGraphics(void* apArg1, void* arElem)
{
    void* result = BSTObjectArena_Reserve_BSGraphics(apArg1, arElem);
    if (result != 0)
    {
        *(void**)result = *(void**)arElem;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x30);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_Add_BSGraphics

// @f4 0x141d1e0a0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add {
struct LockFreeQueue {
    void* items[0x4];
    uint64_t gap0_00;
    uint64_t gap0_01;
    uint64_t gap0_02;
    uint64_t gap0_03;
    uint64_t gap0_04;
    uint64_t gap0_05;
    uint64_t gap0_06;
    uint64_t gap0_07;
    uint64_t gap0_08;
    uint64_t gap0_09;
    uint64_t gap0_10;
    uint64_t gap0_11;
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3] = apElement;
    long tail = writeTail;
    if (items[tail & 0x3]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add

// @f4 0x141d1e160  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Add {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer(LockFreePointerRing* ring, void* apElement)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = apElement;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Add

// @f4 0x141d1e210  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add {
struct LockFreeQueue {
    void* items[0x20];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x1f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x1f] = apElement;
    long tail = writeTail;
    if (items[tail & 0x1f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x1f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add

// @f4 0x141d1e2d0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_Add {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer(LockFreePointerRing* ring, void* apElement)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = apElement;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_Add

// @f4 0x141d1e380  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Add {
struct LockFreeQueue {
    void* items[0x200];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Add(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x1ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x1ff] = apElement;
    long tail = writeTail;
    if (items[tail & 0x1ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x1ff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Add

// @f4 0x141d1e450  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_4_2 {
struct Object;

struct Object
{
    uint8_t unknown000[0x80];
    uint8_t unknown080[0x280];
    uint8_t unknown300[0x8];
};

void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(uint8_t*, uint32_t*);
uint32_t* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Next(uint8_t*);

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_4_2(Object* object, uint32_t* apObj)
{
    uint32_t* node;

    node = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Next(object->unknown300);
    if (node == NULL)
    {
        return false;
    }
    *node = *apObj;
    BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(object->unknown080, node);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_4_2

// @f4 0x141d1e4a0  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_uint_256 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Next(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Add(void* ring, void* ptr);

struct Cls {
    uint8_t unk00[0x200];
    uint8_t ring[0xa00];
    uint8_t unkC00[0x400];
};

extern "C" bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_uint_256(Cls* self, uint32_t* apObj)
{
    void* slot = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Next(&self->unkC00[0]);
    if (slot == nullptr) {
        return false;
    }
    *static_cast<uint32_t*>(slot) = *apObj;
    BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Add(&self->ring[0], slot);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_uint_256

// @f4 0x141d1e4f0  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_uint_16 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(void* self, void* value);

struct Cls {
    uint8_t unk00[0x80];
    uint8_t unk80[0x300];
};

extern "C" bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_uint_16(Cls* self, uint32_t* apObj)
{
    void* base = self;
    void* result = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next(static_cast<uint8_t*>(base) + 0x380);
    if (result == nullptr) {
        return false;
    }
    *static_cast<uint32_t*>(result) = *apObj;
    BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(static_cast<uint8_t*>(base) + 0x80, result);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_uint_16

// @f4 0x141d1e570  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ID3D11InputLayout {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_ID3D11InputLayout(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ID3D11InputLayout

// @f4 0x141d1e5c0  bscore/BSSmallBlockAllocator.h:412
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_32_BSGraphics {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d1e5c0
template <>
void* TLockingUserPool<32, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_32_BSGraphics

// @f4 0x141d1e670  bscore/BSSmallBlockAllocator.h:412
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_40_BSGraphics {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d1e670
template <>
void* TLockingUserPool<40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_40_BSGraphics

// @f4 0x141d1e720  bscore/BSSmallBlockAllocator.h:412
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_48_BSGraphics {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d1e720
template <>
void* TLockingUserPool<48, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_48_BSGraphics

// @f4 0x141d1e7d0  bscore/BSSmallBlockAllocator.h:412
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_56_BSGraphics {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d1e7d0
template <>
void* TLockingUserPool<56, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_56_BSGraphics

// @f4 0x141d1e880  bscore/BSSmallBlockAllocator.h:412
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_64_BSGraphics {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d1e880
template <>
void* TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_64_BSGraphics

// @f4 0x141d1e930  bsgraphics/bsgraphicsresourcecache.h:36
namespace ns_BSGraphics_ResourceCacheAllocator_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSGraphics_ResourceCacheAllocator_Allocate(size_t aiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, aiSize, 0, false);
}
}   // namespace ns_BSGraphics_ResourceCacheAllocator_Allocate

// @f4 0x141d1e9c0  bsgraphics/win32/BSGraphicsRenderer.inl:315
namespace ns_BSGraphics_Renderer_AlphaBlendStateSetMode {
// Sub-block of the per-thread state: a flags word at its start and a cached value 0xc8 bytes further in.
struct DirtyCachedBlock {
    uint32_t flags;
    char pad[0xc4];
    int cachedValue;
};

// Owner of the sub-block, which sits at offset 0x1b70.
struct StateHolder {
    char pad[0x1b70];
    DirtyCachedBlock block;
};

// Thread-local state pointer and the process-wide fallback used when the thread has none.
extern __declspec(thread) StateHolder* BSGraphics_pCurContext;
extern StateHolder* BSGraphics_pDefaultContext;

// Stores value in the cached slot and sets the dirty bit when the value changes.
void BSGraphics_Renderer_AlphaBlendStateSetMode(void* unused, int aeMode) {
    DirtyCachedBlock* block;
    if (BSGraphics_pCurContext != nullptr) {
        block = &BSGraphics_pCurContext->block;
    } else {
        block = &BSGraphics_pDefaultContext->block;
    }
    if (block->cachedValue != aeMode) {
        block->flags |= 0x10;
        block->cachedValue = aeMode;
    }
}
}   // namespace ns_BSGraphics_Renderer_AlphaBlendStateSetMode

// @f4 0x141d1ea10  bsgraphics/win32/BSGraphicsRenderer.inl:1719
namespace ns_BSGraphics_Renderer_ApplyConstantGroupVS {
namespace BSGraphics {
enum ConstantGroupLevel { Technique, Material, Geometry, CachedGroupCount };

class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};

struct RendererShadowState {
    char precedingState[0x620];
    ID3D11Buffer* vertexConstantBuffers[CachedGroupCount];
};

struct RendererData {
    char precedingData[0x1b70];
    RendererShadowState shadowState;
};

extern __declspec(thread) RendererData* BSGraphics_pCurContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern RendererData* BSGraphics_pDefaultContext;

class Renderer {
public:
    void ApplyConstantGroupVS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel);
};

// src: PC_PDB_2019 0x141d1ea10
void Renderer::ApplyConstantGroupVS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel)
{
    // Q14: Select the shadow-state reference rather than the enclosing data pointer.
    RendererShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    if (aeLevel >= CachedGroupCount || apConstantGroup->pBuffer != state.vertexConstantBuffers[aeLevel]) {
        BSGraphics_pContext->VSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
        if (aeLevel < CachedGroupCount)
            state.vertexConstantBuffers[aeLevel] = apConstantGroup->pBuffer;
    }
}
}
}   // namespace ns_BSGraphics_Renderer_ApplyConstantGroupVS

// @f4 0x141d1eaa0  bscore/win32/bscoreutils_win32.inl:619
namespace ns_BSCreateWindow {
struct HINSTANCE__;
struct HMENU__;
struct HWND__;
extern "C" __declspec(dllimport) void* __stdcall CreateWindowExA(
    uint32_t dwExStyle,
    const char* lpClassName,
    const char* lpWindowName,
    uint32_t dwStyle,
    int X,
    int Y,
    int nWidth,
    int nHeight,
    void* hWndParent,
    void* hMenu,
    void* hInstance,
    void* lpParam);

extern "C" void* BSCreateWindow(
    const char* apClassNameC,
    const char* apWindowNameC,
    unsigned long auiStyle,
    int aiX,
    int aiY,
    int aiWidth,
    int aiHeight,
    HWND__* ahWndParent,
    HMENU__* ahMenu,
    HINSTANCE__* ahInstance,
    void* apParam)
{
    return CreateWindowExA(0, apClassNameC, apWindowNameC, auiStyle, aiX, aiY, aiWidth, aiHeight,
                           ahWndParent, ahMenu, ahInstance, apParam);
}
}   // namespace ns_BSCreateWindow

// @f4 0x141d1eb40  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_BSGraphics {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin_BSGraphics() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin_BSGraphics() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_Begin_BSGraphics

// @f4 0x141d1ebb0  bsgraphics/win32/BSGraphicsRenderer.cpp:348
// Does nothing (an empty override or callback).
void BSGraphics_CheckCurrentThread()
{
}

// @f4 0x141d1ebc0  bsgraphics/win32/bsgraphicsrenderer_win32.h:906
// src: reasoned; keeps only bit 5 of the flags when the argument is true, else clears them. Name unknown.
void BSGraphics_RendererShadowState_Clean(unsigned int* flags, bool keep)
{
    if (keep) {
        *flags &= 0x20;
        return;
    }
    *flags = 0;
}

// @f4 0x141d1ebd0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSGraphics {
struct QueuePage {
    uint64_t items[128];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    uint64_t* writePtr;
    uint64_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 128) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (abFreeMemory) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSGraphics

// @f4 0x141d1ed30  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Clear {
// BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Clear: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Clear();

    uint64_t         table[0x100];  // 000
    Bucket buckets[4];    // 800
};

void Object::BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Clear

// @f4 0x141d1ed70  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Clear {
// BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Clear: clears the object's 0x100-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Clear();

    uint64_t       table[0x20];  // 0
    Bucket buckets[4];    // 100
};

void Object::BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Clear

// @f4 0x141d1edb0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_Clear {
// BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_Clear: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_Clear();

    uint64_t         table[0x100];  // 000
    Bucket buckets[4];    // 800
};

void Object::BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_Clear

// @f4 0x141d1edf0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Clear {
// BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Clear: clears the object's 0x1000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Clear();

    uint64_t       table[0x200];  // 0
    Bucket buckets[4];    // 1000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Clear

// @f4 0x141d1ee30  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSGraphics {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page {
    uint64_t items[128];
    Page* next;
};

struct ChunkQueue {
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* q, bool abFreeMemory)
{
    unsigned char take = abFreeMemory;
    q->curItem += 1;
    Page* cur = q->head;
    uint64_t* pageEnd = cur->items + 128;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSGraphics

// @f4 0x141d1ef20  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ID3D11InputLayout {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ID3D11InputLayout(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ID3D11InputLayout

// @f4 0x141d1ef60  bscore/BSSmallBlockAllocator.h:419
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_32_BSGraphics {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d1ef60
template <>
void TLockingUserPool<32, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_32_BSGraphics

// @f4 0x141d1f020  bscore/BSSmallBlockAllocator.h:419
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_40_BSGraphics {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d1f020
template <>
void TLockingUserPool<40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_40_BSGraphics

// @f4 0x141d1f0e0  bscore/BSSmallBlockAllocator.h:419
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_48_BSGraphics {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d1f0e0
template <>
void TLockingUserPool<48, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_48_BSGraphics

// @f4 0x141d1f1a0  bscore/BSSmallBlockAllocator.h:419
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_56_BSGraphics {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d1f1a0
template <>
void TLockingUserPool<56, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_56_BSGraphics

// @f4 0x141d1f260  bsgraphics/bsgraphicsresourcecache.h:38
namespace ns_BSGraphics_ResourceCacheAllocator_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSGraphics_ResourceCacheAllocator_Deallocate(void* apPtr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
}
}   // namespace ns_BSGraphics_ResourceCacheAllocator_Deallocate

// @f4 0x141d1f3f0  bscore/BSSmallBlockAllocator.h:128
namespace ns_BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc_BSGraphics {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool a, bool b);
extern "C" void BSSmallBlockAllocatorUtil_Pool_AddPageExternal(void* self, void* node);
extern "C" void* BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(void* self, void* node);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* unk00;
    void* unk08;
    uint32_t unk10;
};

struct Node {
    uint8_t unk00[0x1a];
    uint16_t unk1a;
};

extern "C" void* BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc_BSGraphics(Cls* self, Cls* arPool)
{
    void* rbx;
    if (arPool->unk10 != 0) {
        rbx = arPool->unk08;
        if (rbx != nullptr) {
            if (static_cast<Node*>(rbx)->unk1a != 0) {
                goto done;
            }
        }
        rbx = arPool->unk00;
    } else {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x2000, false, false);
        rbx = static_cast<uint8_t*>(mem) + 0x1fe0;
        BSSmallBlockAllocatorUtil_Pool_AddPageExternal(arPool, rbx);
    }
done:
    if (rbx != nullptr) {
        return BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(arPool, rbx);
    }
    return nullptr;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc_BSGraphics

// @f4 0x141d1f490  bscore/BSSmallBlockAllocator.h:165
namespace ns_BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalDealloc_BSGraphics {
// A block of the arena's circular block list.  src: reasoned name
struct BlockPage {
    char pad00[0x08];
    BlockPage* pRight;   // +0x08
};

// The arena owning the block list.  src: reasoned name
struct Pool {
    BlockPage* pPageList;   // +0x00
};

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* memory, void* state);
uint64_t BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(BlockPage* block);
void BSSmallBlockAllocatorUtil_Pool_RemovePage(Pool* arena, BlockPage* block);
bool BSSmallBlockAllocatorUtil_Pool_DeallocateToPage(Pool* arena, BlockPage* block, uint64_t address);

// Releases the arena block holding the address.  src: reasoned name
bool BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalDealloc_BSGraphics(void* unused, uint64_t apPtr, Pool* arPool)
{
    BlockPage* head = arPool->pPageList;
    if (head != NULL) {
        BlockPage* block = head;
        do {
            uint64_t base = BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(block);
            if (apPtr >= base && apPtr < base + 0x2000) {
                if (BSSmallBlockAllocatorUtil_Pool_DeallocateToPage(arPool, block, apPtr)) {
                    BSSmallBlockAllocatorUtil_Pool_RemovePage(arPool, block);

                    uint64_t start = BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(block);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

                    MemoryManager_Instance_cbuffer.Deallocate((void*)start, false);
                }
                return true;
            }

            block = block->pRight;
        } while (block != head);
        return false;
    }
    return false;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalDealloc_BSGraphics

// @f4 0x141d1f630  bsgraphics/bsgraphicsresourcecache.h:78
extern "C" {
    void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_48_BSGraphics(void* param_rcx);
}

struct BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Get_Param {
    uint8_t unk00[0x40];
    void* ptr_40;
};

struct BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Get_Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Get_Result* BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Get(BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Get_Param* self)
{
    void* ptr = self->ptr_40;
    BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Get_Result* result = static_cast<BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Get_Result*>(BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_48_BSGraphics(ptr));

    if (result != nullptr)
    {
        uint64_t zero = 0;
        result->unk00 = zero;
        result->unk08 = zero;
        result->unk10 = zero;
        result->unk18 = static_cast<uint32_t>(zero);
        result->unk20 = zero;
        result->unk28 = 0xFFFFFFFFU;
    }
    else
    {
        result = nullptr;
    }

    return result;
}

// @f4 0x141d1f670  bsgraphics/bsgraphicsresourcecache.h:78
namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Get {
// src: reasoned (a zeroed record)
struct DynamicTriShape
{
    DynamicTriShape() : unk00(NULL), unk08(NULL), unk10(NULL), unk18(0), unk20(0) {}

    void*    unk00; // 0x00
    void*    unk08; // 0x08
    void*    unk10; // 0x10
    uint32_t unk18; // 0x18
    uint32_t unk1C;
    uint32_t unk20; // 0x20
    uint32_t unk24;
};

void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_40_BSGraphics(void* pool); // allocates a record from the pool

// src: reasoned
struct Owner
{
    DynamicTriShape* BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Get();

    uint8_t unk00[0x40];
    void*   pool; // 0x40
};

// Allocates a new empty record from the owner's pool.
DynamicTriShape* Owner::BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Get()
{
    void* block = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_40_BSGraphics(pool);
    return block ? new (block) DynamicTriShape() : NULL;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Get

// @f4 0x141d1f6b0  bsgraphics/bsgraphicsresourcecache.h:78
namespace ns_BSGraphics_ResourceCache_BSGraphics_LineShape_Get {
namespace BSGraphics {
// A line shape.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct LineShape {
    LineShape() : vertexBuffer(0), indexBuffer(0), vertexDesc(0), indexCount(0) {}

    void* vertexBuffer;
    void* indexBuffer;
    uint64_t vertexDesc;
    uint32_t indexCount;
};

// The pool new cache entries come from.  src: modding community (Buffout 4 PDB)
struct ResourcePool {
    // TLockingUserPool<32,...>::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_32_BSGraphics();
};

// A cache of graphics resources.  src: modding community (Buffout 4 PDB)
template <class T>
class ResourceCache {
public:
    T* Get();

    uint8_t pad00[0x40];
    ResourcePool* pool;  // src: reasoned
};

// A new, empty entry.  src: modding community (Buffout 4 PDB, name); body src: reasoned
template <>
LineShape* ResourceCache<LineShape>::Get()
{
    void* memory = pool->BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_32_BSGraphics();
    return memory ? new (memory) LineShape : 0;
}
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_LineShape_Get

// @f4 0x141d1f6f0  bsgraphics/bsgraphicsresourcecache.h:78
namespace ns_BSGraphics_ResourceCache_BSGraphics_Texture_Get {
extern uint32_t BSGraphics_gState_uiFrameCount;

class ID3D11ShaderResourceView;
class ID3D11Texture2D;
class ID3D11UnorderedAccessView;
class BSEventFlag;
class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
template <uint32_t Size, class Allocator, class Lock>
class TLockingUserPool
{
public:
    void* Allocate();
};
}

namespace BSGraphics
{
struct ResourceCacheAllocator
{
};

struct TextureStreamData;

struct TextureHeader
{
    TextureHeader() : uiBits(0) {}
    uint64_t uiBits;
};

template <class T>
struct BSTAtomicValue
{
    BSTAtomicValue() : value(0) {}
    T value;
};

class Texture
{
public:
    Texture()
        : pSRView(nullptr)
        , pTexture2D(nullptr)
        , pUAView(nullptr)
        , pStreamData(nullptr)
        , pRequestEventToWait(nullptr)
        , uiRefCount(0)
    {
        uiCreationFrame = BSGraphics_gState_uiFrameCount;
        uiMinLOD = 0;
        uiDegradeLevel = 0;
        usDesiredDegradeLevel = 0;
        usFlags = 0;
    }

    ID3D11ShaderResourceView* pSRView;
    ID3D11Texture2D* pTexture2D;
    ID3D11UnorderedAccessView* pUAView;
    TextureStreamData* pStreamData;
    BSEventFlag* pRequestEventToWait;
    TextureHeader Header;
    BSTAtomicValue<uint32_t> PendingRequests;
    uint32_t uiRefCount;
    uint32_t uiCreationFrame;
    uint8_t uiMinLOD;
    uint8_t uiDegradeLevel;
    uint8_t usDesiredDegradeLevel;
    uint8_t usFlags;
};

template <class T>
class ResourceCache
{
public:
    T* Get() const;

    char cAllocInstanceBuffer[64];
    BSSmallBlockAllocatorUtil::TLockingUserPool<64, ResourceCacheAllocator, BSNonReentrantSpinLock>* pAlloc;
};

// src: PC_PDB_2019 0x141d1f6f0
template <>
Texture* ResourceCache<Texture>::Get() const
{
    return new (pAlloc->Allocate()) Texture();
}
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_Texture_Get

// @f4 0x141d1f740  bsgraphics/bsgraphicsresourcecache.h:78
namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShape_Get {
struct TriShape
{
    TriShape() throw() : a(0), b(0), c(0), d(0) {}

    void* a;            // 0x00
    void* b;            // 0x08
    void* c;            // 0x10
    uint32_t d;         // 0x18
};

void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_32_BSGraphics(void* pool);

class Owner
{
public:
    TriShape* BSGraphics_ResourceCache_BSGraphics_TriShape_Get();

    char pad00[0x40];
    void* pool;         // 0x40
};

TriShape* Owner::BSGraphics_ResourceCache_BSGraphics_TriShape_Get()
{
    void* memory = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_32_BSGraphics(pool);
    return memory ? new (memory) TriShape() : 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShape_Get

// @f4 0x141d1f7a0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_ID3D11InputLayout_BSGraphicsRenderer_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_ID3D11InputLayout_BSGraphicsRenderer_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_ID3D11InputLayout_BSGraphicsRenderer_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_ID3D11InputLayout_BSGraphicsRenderer_2

// @f4 0x141d1f800  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ID3D11InputLayout {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_ID3D11InputLayout(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ID3D11InputLayout

// @f4 0x141d1f9a0  bsgraphics/win32/BSGraphicsRenderer.inl:1524
namespace ns_BSGraphics_Renderer_GetCustomShaderConstantGroup {
struct ID3D11Resource;
struct ID3D11Buffer;

struct D3D11_MAPPED_SUBRESOURCE {
    void* pData;
    uint32_t RowPitch;
    uint32_t DepthPitch;
};

enum D3D11_MAP {
    D3D11_MAP_READ = 1,
    D3D11_MAP_WRITE = 2,
    D3D11_MAP_READ_WRITE = 3,
    D3D11_MAP_WRITE_DISCARD = 4,
    D3D11_MAP_WRITE_NO_OVERWRITE = 5
};

struct ID3D11DeviceContext {
    virtual long __stdcall QueryInterface(const void* riid, void** object);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual void __stdcall GetDevice(void** device);
    virtual long __stdcall GetPrivateData(const void* guid, uint32_t* size, void* data);
    virtual long __stdcall SetPrivateData(const void* guid, uint32_t size, const void* data);
    virtual long __stdcall SetPrivateDataInterface(const void* guid, const void* data);
    virtual void __stdcall VSSetConstantBuffers(uint32_t startSlot, uint32_t count, ID3D11Buffer* const* buffers);
    virtual void __stdcall PSSetShaderResources(uint32_t startSlot, uint32_t count, void* const* views);
    virtual void __stdcall PSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void __stdcall PSSetSamplers(uint32_t startSlot, uint32_t count, void* const* samplers);
    virtual void __stdcall VSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void __stdcall DrawIndexed(uint32_t indexCount, uint32_t startIndex, int32_t baseVertex);
    virtual void __stdcall Draw(uint32_t vertexCount, uint32_t startVertex);
    virtual long __stdcall Map(ID3D11Buffer* resource, uint32_t subresource, D3D11_MAP mapType, uint32_t mapFlags, D3D11_MAPPED_SUBRESOURCE* mapped);
};

namespace BSGraphics {

class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};

// Per-thread renderer state.
struct ThreadState {
    uint64_t unk00;
    ID3D11Buffer* CustomConstantBuffers[64];    // 0x08, indexed by register count
    uint8_t unk208[0x1b50 - 0x208];
    ConstantGroup CustomConstantGroup;          // 0x1b50
};

}

extern __declspec(thread) BSGraphics::ThreadState* BSGraphics_pCurContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

namespace BSGraphics {

class Renderer {
public:
    ConstantGroup* GetCustomShaderConstantGroup(unsigned int auiNumRegisters, float** apfData);

    bool bSkipNextPresent;
};

// src: PC_PDB_2019 0x141d1f9a0
ConstantGroup* Renderer::GetCustomShaderConstantGroup(unsigned int auiNumRegisters, float** apfData)
{
    ThreadState* state = BSGraphics_pCurContext;
    ConstantGroup* group = &state->CustomConstantGroup;
    group->pBuffer = state->CustomConstantBuffers[auiNumRegisters];
    D3D11_MAPPED_SUBRESOURCE mappedData;
    BSGraphics_pContext->Map(group->pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
    *apfData = static_cast<float*>(mappedData.pData);
    return group;
}

}
}   // namespace ns_BSGraphics_Renderer_GetCustomShaderConstantGroup

// @f4 0x141d1fb70  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ID3D11InputLayout {
// Scatter-table entry: key, value, and the next free entry. // src: PDB 1.10.155
struct ScatterEntry
{
    unsigned __int64 key;          // 0x00 // src: PDB 1.10.155
    void* value;                   // 0x08 // src: PDB 1.10.155
    ScatterEntry* pNext;           // 0x10 // src: PDB 1.10.155
};

// Kernel counters: table size, free-slot count and the last slot probed. // src: PDB 1.10.155
struct ScatterKernel
{
    unsigned int reserved;         // 0x00
    unsigned int uiSize;           // 0x04 // src: PDB 1.10.155
    unsigned int uiFree;           // 0x08 // src: PDB 1.10.155
    unsigned int uiLastFree;       // 0x0c // src: PDB 1.10.155
};

// BSTScatterTableKernel<...>::GetNewEntry // src: PDB 1.10.155
ScatterEntry* BSTScatterTableKernel_GetNewEntry_ID3D11InputLayout(ScatterKernel* apKernel, ScatterEntry* apTable)
{
    unsigned int uiFree = apKernel->uiFree;
    ScatterEntry* result = nullptr;
    if (uiFree != 0)
    {
        unsigned int uiSizeMask = apKernel->uiSize - 1;
        do
        {
            apKernel->uiLastFree = uiSizeMask & (apKernel->uiLastFree - 1);
            if (apTable[apKernel->uiLastFree].pNext == nullptr)
                result = &apTable[apKernel->uiLastFree];
        } while (result == nullptr);
        apKernel->uiFree = uiFree - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ID3D11InputLayout

// @f4 0x141d1fd30  bsgraphics/bsgraphicsresourcecache.h:59
namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Init {
class BSSmallBlockAllocator;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSSmallBlockAllocator* cbuffer_1072;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return cbuffer_1072;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class DynamicLineShape {
    char resourceStorage[48];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d1fd30
template <>
void BSGraphics::ResourceCache<BSGraphics::DynamicLineShape>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Init

// @f4 0x141d1fdb0  bsgraphics/bsgraphicsresourcecache.h:59
namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Init {
class BSSmallBlockAllocator;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSSmallBlockAllocator* cbuffer_1072;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return cbuffer_1072;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class DynamicTriShape {
    char resourceStorage[40];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d1fdb0
template <>
void BSGraphics::ResourceCache<BSGraphics::DynamicTriShape>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Init

// @f4 0x141d1fe30  bsgraphics/bsgraphicsresourcecache.h:59
namespace ns_BSGraphics_ResourceCache_BSGraphics_LineShape_Init {
class BSSmallBlockAllocator;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSSmallBlockAllocator* cbuffer_1072;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return cbuffer_1072;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class LineShape {
    char resourceStorage[32];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d1fe30
template <>
void BSGraphics::ResourceCache<BSGraphics::LineShape>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_LineShape_Init

// @f4 0x141d1feb0  bsgraphics/bsgraphicsresourcecache.h:59
namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShape_Init {
class BSSmallBlockAllocator;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSSmallBlockAllocator* cbuffer_1072;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return cbuffer_1072;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class TriShape {
    char resourceStorage[32];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d1feb0
template <>
void BSGraphics::ResourceCache<BSGraphics::TriShape>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShape_Init

// @f4 0x141d1ff30  bsgraphics/bsgraphicsresourcecache.h:59
namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShapeDataAccess_Init {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* cbuffer_1072;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*);

class BSNonReentrantSpinLock;
namespace BSGraphics { struct ResourceCacheAllocator; }

class __declspec(novtable) BSSmallBlockAllocatorUtil_UserPoolBase_ctor_
{
public:
    BSSmallBlockAllocatorUtil_UserPoolBase_ctor_(void* manager, uint32_t size, uint32_t count);
    virtual void Dummy() = 0;
    char pad[0x30];
    uint32_t extra;
};

namespace BSSmallBlockAllocatorUtil
{
    template <int N, class A, class L>
    class TLockingUserPool : public BSSmallBlockAllocatorUtil_UserPoolBase_ctor_
    {
    public:
        TLockingUserPool(void* manager, uint32_t count)
            : BSSmallBlockAllocatorUtil_UserPoolBase_ctor_(manager, N, count) { extra = 0; }
        virtual void Dummy();
    };
    template <int N, class A, class L>
    void TLockingUserPool<N, A, L>::Dummy() {}
}

template class BSSmallBlockAllocatorUtil::TLockingUserPool<0x38, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>;
typedef BSSmallBlockAllocatorUtil::TLockingUserPool<0x38, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool38;

inline void* GetManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return cbuffer_1072;
}

namespace BSGraphics {
class TriShapeDataAccess;
template <class T> class ResourceCache
{
public:
    void Init(unsigned int auiSize);
    char cAllocInstanceBuffer[64];
    Pool38* pAlloc;
};

// src: PC_PDB_2019 0x141d4ebb0
template <class T>
void ResourceCache<T>::Init(unsigned int auiSize)
{
    if (!pAlloc)
    {
        new (cAllocInstanceBuffer) Pool38(GetManager(), auiSize);
        pAlloc = (Pool38*)cAllocInstanceBuffer;
    }
}
template void ResourceCache<TriShapeDataAccess>::Init(unsigned int);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShapeDataAccess_Init

// @f4 0x141d1ffd0  bsgraphics/win32/bsgraphicsrenderer_win32.h:791
namespace ns_BSGraphics_RendererShadowState_Invalidate {
void BSGraphics_RendererShadowState_Invalidate(uint64_t self)
{
    *reinterpret_cast<uint32_t*>(self) = 0xffffffffu;
    *reinterpret_cast<uint32_t*>(self + 0x4) = 0xffff;
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0xffff;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0xffff;
    *reinterpret_cast<uint32_t*>(self + 0x10) = 0xffff;
    *reinterpret_cast<uint32_t*>(self + 0x14) = 0xffff;
    *reinterpret_cast<uint32_t*>(self + 0x18) = 0xffff;
    *reinterpret_cast<uint32_t*>(self + 0x1c) = 0xffff;
    *reinterpret_cast<uint32_t*>(self + 0x20) = 0xffff;
    *reinterpret_cast<uint32_t*>(self + 0x24) = 0xff;
    uint64_t loopValue1 = self + 0x2a0;
    uint64_t loopValue2 = static_cast<uint64_t>(16);
    for (;;) {
        *reinterpret_cast<uint64_t*>(loopValue1 - 0x140) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue1 + 0x140) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue1 + 0x280) = static_cast<uint64_t>(0);
        loopValue1 = loopValue1 + 0x8;
        loopValue2 = (loopValue2 - 1);
        if (loopValue2 != 0) {
            continue;
        } else {
            *reinterpret_cast<uint64_t*>(self + 0x5e0) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x5e8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x5f0) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x5f8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x600) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x608) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x610) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x618) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x620) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x638) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x650) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x668) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x628) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x640) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x658) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x670) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x630) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x648) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x660) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x678) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x688) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x690) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x698) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(self + 0x6a0) = static_cast<uint64_t>(0);
            return;
        }
    }
}
}   // namespace ns_BSGraphics_RendererShadowState_Invalidate

// @f4 0x141d200f0  bsgraphics/win32/bsgraphicsrenderer_win32.h:902
uint32_t BSGraphics_RendererShadowState_IsDirty(uint32_t* object, int count)
{
    uint32_t mask = 1u << count;
    return mask & *object;
}

// @f4 0x141d201b0  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Next {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(LockFreePointerRing* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Next

// @f4 0x141d20260  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next {
// Lock-free ring of 32 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* slots[32];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(LockFreePointerRing* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x1f];
    ring->slots[reserved & 0x1f] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x1f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next

// @f4 0x141d20310  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_Next {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(LockFreePointerRing* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_Next

// @f4 0x141d203c0  bscore/bstlocklessqueue.h:289
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue {
    void* slots[512];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop(RingQueue* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x1ff);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x1ff] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}

// @f4 0x141d20480  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ID3D11InputLayout {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ID3D11InputLayout()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ID3D11InputLayout

// @f4 0x141d20490  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_BSGraphics(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}

// @f4 0x141d204a0  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_BSGraphics(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}

// @f4 0x141d204b0  bscore/bstlocklessqueue.h:354
namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_4_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_4_2(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(&apArg1->m80);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_4_2

// @f4 0x141d204c0  bscore/bstlocklessqueue.h:354
namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_uint_256 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Add(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_uint_256(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Add(&apArg1->m200);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_uint_256

// @f4 0x141d204d0  bscore/bstlocklessqueue.h:354
namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_32_16 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_32_16(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(&apArg1->m80);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_32_16

// @f4 0x141d204e0  bsgraphics/bsgraphicstypes.h:707
struct C {
    long long unk00;
    char unk08;
};

void* BSGraphics_TextureStreamData_QChunkA(C* self)
{
    return &self->unk08;
}

// @f4 0x141d204f0  gamebryo/corelibs/nimain/BSDynamicTriShape.h:67
namespace ns_BSDynamicTriShape_QDynamicData {
    struct BSDynamicTriShape { char m_pad[1];
    BSDynamicTriShape* QDynamicData();
};
BSDynamicTriShape* BSDynamicTriShape::QDynamicData() { return (BSDynamicTriShape*)(this + 0x190); }
}   // namespace ns_BSDynamicTriShape_QDynamicData

// @f4 0x141d20500  gamebryo/corelibs/nimain/BSDynamicTriShape.h:54
namespace ns_BSDynamicTriShape_QDynamicDataSize {
struct BSDynamicTriShape {
    char m_pad[0x170];
    int uiDynamicDataSize;
    int QDynamicDataSize();
};

int BSDynamicTriShape::QDynamicDataSize() { return uiDynamicDataSize; }
}   // namespace ns_BSDynamicTriShape_QDynamicDataSize

// @f4 0x141d20510  gamebryo/corelibs/nimain/BSDynamicTriShape.h:69
namespace ns_BSDynamicTriShape_QDynamicDrawData {
    struct BSDynamicTriShape { char m_pad[1];
    BSDynamicTriShape* QDynamicDrawData();
};
BSDynamicTriShape* BSDynamicTriShape::QDynamicDrawData() { return (BSDynamicTriShape*)(this + 0x1a0); }
}   // namespace ns_BSDynamicTriShape_QDynamicDrawData

// @f4 0x141d20520  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_QEmpty_BSGraphics {
// BSTObjectArena_QEmpty_BSGraphics: whether the 32-bit value at +0x30 is zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t value;  // 30

    bool BSTObjectArena_QEmpty_BSGraphics();
};

bool Object::BSTObjectArena_QEmpty_BSGraphics()
{
    return value == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_BSGraphics

// @f4 0x141d20530  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_unsigned_int64_ID3D11InputLayout_QKey(void* value)
{
    return value;
}

// @f4 0x141d20540  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_ID3D11InputLayout(void* value)
{
    return value;
}

// @f4 0x141d20550  bsmain/BSMergeInstancedTriShape.h:76
struct BSMergeInstancedTriShape {
    char m_pad_0x0[0x178];
    void* pLookupTableBuffer;
    void* QLookupTableBuffer();
};

void* BSMergeInstancedTriShape::QLookupTableBuffer() { return pLookupTableBuffer; }

// @f4 0x141d20560  bsgraphics/win32/BSGraphicsRenderer.inl:1419
namespace ns_BSGraphics_Renderer_QPreviousPosAdjust {
extern __declspec(thread) uint64_t BSGraphics_pCurContext;
extern uint64_t BSGraphics_pDefaultContext;

uint64_t BSGraphics_Renderer_QPreviousPosAdjust()
{
    const uint64_t value241 = BSGraphics_pCurContext;
    if (value241 != 0) {
        return (value241 + 0x2230);
    } else {
        const uint64_t value331 = BSGraphics_pDefaultContext;
        return (value331 + 0x2230);
    }
}
}   // namespace ns_BSGraphics_Renderer_QPreviousPosAdjust

// @f4 0x141d20810  bsgraphics/win32/BSGraphicsRenderer.inl:451
namespace ns_BSGraphics_Renderer_RasterStateSetCullMode {
// The raster-state block sits 0x1b70 bytes past the renderer's current-state
// base.  A per-thread base is used when present, otherwise the module-wide one.
// src: PC_PDB_2019 0x141d20810
namespace BSGraphics {

enum class RasterStateCullMode : uint32_t {
    None = 0,
    Front = 1,
    Back = 2,
};

struct RasterStateBlock {
    uint32_t flags;       // +0x00
    uint8_t  pad[0xb8];   // +0x04
    uint32_t cullMode;    // +0xbc
};

extern "C" __declspec(thread) char* BSGraphics_pCurContext;
extern "C" char* BSGraphics_pDefaultContext;

class Renderer {
public:
    void RasterStateSetCullMode(RasterStateCullMode mode);
};

void Renderer::RasterStateSetCullMode(RasterStateCullMode aeMode)
{
    RasterStateBlock* state;
    if (BSGraphics_pCurContext)
        state = reinterpret_cast<RasterStateBlock*>(BSGraphics_pCurContext + 0x1b70);
    else
        state = reinterpret_cast<RasterStateBlock*>(BSGraphics_pDefaultContext + 0x1b70);

    const uint32_t value = static_cast<uint32_t>(aeMode);
    if (state->cullMode != value) {
        state->flags |= 8u;
        state->cullMode = value;
    }
}

} // namespace BSGraphics
}   // namespace ns_BSGraphics_Renderer_RasterStateSetCullMode

// @f4 0x141d20860  bsgraphics/win32/BSGraphicsRenderer.inl:429
namespace ns_BSGraphics_Renderer_RasterStateSetFillMode {
namespace BSGraphics {

enum class RasterStateFillMode : uint32_t {
    kSolid = 0,
    kWireframe = 1,
    kPoint = 2
};

struct Renderer {
    struct State {
        uint32_t flags;
        uint8_t gap[0xb4];
        RasterStateFillMode fillMode;
    };

    void RasterStateSetFillMode(RasterStateFillMode mode);
};

} // namespace BSGraphics

extern __declspec(thread) void* BSGraphics_pCurContext;
extern void* BSGraphics_pDefaultContext;

// src: shared symbol map (PDB)
void BSGraphics::Renderer::RasterStateSetFillMode(RasterStateFillMode aeMode)
{
    void* state;
    if (BSGraphics_pCurContext) {
        state = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(BSGraphics_pCurContext) + 0x1b70);
    } else {
        state = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(BSGraphics_pDefaultContext) + 0x1b70);
    }

    BSGraphics::Renderer::State* data = reinterpret_cast<BSGraphics::Renderer::State*>(state);
    if (data->fillMode != aeMode) {
        data->flags |= 8;
        data->fillMode = aeMode;
    }
}
}   // namespace ns_BSGraphics_Renderer_RasterStateSetFillMode

// @f4 0x141d208b0  bsgraphics/win32/BSGraphicsRenderer.inl:497
namespace ns_BSGraphics_Renderer_RasterStateSetScissorMode {
namespace BSGraphics {

enum class RasterStateScissorMode : uint32_t {
    None = 0,
    Front = 1,
    Back = 2,
};

struct RasterStateBlock {
    uint32_t flags;       // +0x00
    uint8_t  pad[0xc0];   // +0x04
    uint32_t scissorMode; // +0xc4
};

extern "C" __declspec(thread) char* BSGraphics_pCurContext;
extern "C" char* BSGraphics_pDefaultContext;

class Renderer {
public:
    // src: shared symbol map (PC_PDB_2019)
    void RasterStateSetScissorMode(RasterStateScissorMode mode);
};

void Renderer::RasterStateSetScissorMode(RasterStateScissorMode aeMode)
{
    RasterStateBlock* state;
    if (BSGraphics_pCurContext)
        state = reinterpret_cast<RasterStateBlock*>(BSGraphics_pCurContext + 0x1b70);
    else
        state = reinterpret_cast<RasterStateBlock*>(BSGraphics_pDefaultContext + 0x1b70);

    const uint32_t value = static_cast<uint32_t>(aeMode);
    if (state->scissorMode != value) {
        state->flags |= 8u;
        state->scissorMode = value;
    }
}

} // namespace BSGraphics
}   // namespace ns_BSGraphics_Renderer_RasterStateSetScissorMode

// @f4 0x141d20900  bsgraphics/BSGraphicsRenderTargetManager.h:235
typedef void (*BSGraphics_RenderTargetManager_RecreateRenderTargets_Callback)();

struct BSGraphics_RenderTargetManager_RecreateRenderTargets_Owner
{
    void BSGraphics_RenderTargetManager_DestroyRenderTargets();
    void BSGraphics_RenderTargetManager_RecreateRenderTargets();

    uint8_t                unk000[0xfb8];
    BSGraphics_RenderTargetManager_RecreateRenderTargets_Callback callback; // 0xfb8
};

// Reasoned: does the base update, then runs the optional callback.
void BSGraphics_RenderTargetManager_RecreateRenderTargets_Owner::BSGraphics_RenderTargetManager_RecreateRenderTargets()
{
    BSGraphics_RenderTargetManager_DestroyRenderTargets();
    if (callback)
        callback();
}

// @f4 0x141d20930  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ID3D11InputLayout {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_uint64_ID3D11InputLayout_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_ID3D11InputLayout(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_uint64_ID3D11InputLayout_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_ID3D11InputLayout

// @f4 0x141d20a40  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSGraphics {
uint64_t BSTObjectArenaHeapAlloc_Deallocate(uint64_t, uint64_t);

uint64_t BSTObjectArena_RemoveHeadPage_BSGraphics(uint64_t self, uint64_t abFreeMemory)
{
    uint64_t result;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value161 = *reinterpret_cast<const uint64_t*>(value131 + 0x400);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value131 != value231)) {
        *reinterpret_cast<uint64_t*>(self + 0x8) = self;
        *reinterpret_cast<uint64_t*>(self + 0x20) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(self + 0x28) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(self + 0x10) = static_cast<uint64_t>(0);
    } else {
        *reinterpret_cast<uint64_t*>(self + 0x28) = value161;
    }
    if (!(static_cast<uint8_t>(abFreeMemory) == 0)) {
        const uint64_t callResult631 = BSTObjectArenaHeapAlloc_Deallocate(self, value131);
        *reinterpret_cast<uint64_t*>(self) = value161;
        result = callResult631;
    } else {
        const uint64_t value821 = *reinterpret_cast<const uint64_t*>(self + 0x18);
        *reinterpret_cast<uint64_t*>(value131 + 0x400) = value821;
        const uint64_t value931 = *reinterpret_cast<const uint64_t*>(self);
        *reinterpret_cast<uint64_t*>(self) = value161;
        *reinterpret_cast<uint64_t*>(self + 0x18) = value931;
        result = value931;
    }
    return result;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSGraphics

// @f4 0x141d20ac0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSGraphics {
struct Pool;

extern "C" void* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, unsigned int size);

struct Block
{
    unsigned char data[0x400];
    Block* next;
};

struct Pool
{
    unsigned char pad_0[0x8];
    Block** tail;
    Block* current;
    Block* recycled;
    unsigned char* cursor;
    Block* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc(Pool* pool)
{
    Block* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x400)
    {
        Block* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block*)BSTObjectArenaHeapAlloc_Allocate(pool, 0x408);
        }
        if (fresh != 0)
        {
            Block** link = &fresh->next;
            *link = 0;
            Block** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x8;
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_BSGraphics

// @f4 0x141d20b50  bsgraphics/win32/directxtex/directxtex.inl:214
namespace ns_DirectX_SaveToDDSFile_BSGraphicsRenderer {
namespace DirectX {
enum TEX_DIMENSION {
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4,
};
struct TexMetadata {
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    DXGI_FORMAT format;
    TEX_DIMENSION dimension;
};
struct Image {
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};
HRESULT SaveToDDSFile(const Image* images, size_t nimages, const TexMetadata& metadata, DWORD flags, LPCWSTR szFile);
// src: PC_PDB_2019 0x141d20b50
HRESULT SaveToDDSFile(const Image& image, DWORD flags, LPCWSTR szFile)
{
    TexMetadata mdata;
    memset( &mdata, 0, sizeof(mdata) );
    mdata.width = image.width;
    mdata.height = image.height;
    mdata.depth = 1;
    mdata.arraySize = 1;
    mdata.mipLevels = 1;
    mdata.format = image.format;
    mdata.dimension = TEX_DIMENSION_TEXTURE2D;

    return SaveToDDSFile( &image, 1, mdata, flags, szFile );
}
}
}   // namespace ns_DirectX_SaveToDDSFile_BSGraphicsRenderer

// @f4 0x141d20c10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_uint64_ID3D11InputLayout_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ID3D11InputLayout(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_uint64_ID3D11InputLayout_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ID3D11InputLayout(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_ID3D11InputLayout_BSTScatterTableHeapAllocator

// @f4 0x141d20d60  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_ID3D11InputLayout_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_uint64_ID3D11InputLayout_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_ID3D11InputLayout(HashMap* map);

void BSTScatterTableBase_SetAtImpl_uint64_ID3D11InputLayout_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_ID3D11InputLayout_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_ID3D11InputLayout(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_ID3D11InputLayout_BSTScatterTableHeapAllocator

// @f4 0x141d20e30  bsgraphics/win32/BSGraphicsRenderer.inl:593
namespace ns_BSGraphics_Renderer_SetTextureMode {
struct StateBlock {
    char pad0[0x18];
    uint32_t dirtyMask;
    char pad1[0x360 - 0x1c];
    uint32_t valueA[16];
    uint32_t valueB[16];
};

struct RenderGlobals {
    char pad[0x1b70];
    StateBlock state;
};

extern __declspec(thread) RenderGlobals* BSGraphics_pCurContext;
extern RenderGlobals* BSGraphics_pDefaultContext;

void BSGraphics_Renderer_SetTextureMode(int, uint32_t auiStage, uint32_t aeAddrMode, uint32_t aeFilterMode)
{
    RenderGlobals* g = BSGraphics_pCurContext;
    StateBlock* s;
    if (g)
        s = &g->state;
    else
        s = &BSGraphics_pDefaultContext->state;
    if (s->valueA[auiStage] != aeAddrMode) {
        s->valueA[auiStage] = aeAddrMode;
        s->dirtyMask |= 1u << auiStage;
    }
    if (s->valueB[auiStage] != aeFilterMode) {
        s->valueB[auiStage] = aeFilterMode;
        s->dirtyMask |= 1u << auiStage;
    }
}
}   // namespace ns_BSGraphics_Renderer_SetTextureMode

// @f4 0x141d20f30  bsgraphics/bsgraphicsresourcecache.h:71
namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Shutdown

// @f4 0x141d20f60  bsgraphics/bsgraphicsresourcecache.h:71
namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Shutdown

// @f4 0x141d20f90  bsgraphics/bsgraphicsresourcecache.h:71
namespace ns_BSGraphics_ResourceCache_BSGraphics_LineShape_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_LineShape_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_LineShape_Shutdown

// @f4 0x141d20fc0  bsgraphics/bsgraphicsresourcecache.h:71
namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShape_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_TriShape_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShape_Shutdown

// @f4 0x141d20ff0  bsgraphics/bsgraphicsresourcecache.h:71
namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShapeDataAccess_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_TriShapeDataAccess_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShapeDataAccess_Shutdown

// @f4 0x141d21070  bscore/bstlocklessqueue.h:254
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_TryAdd {
// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (tries to reserve a slot; when the ring is full returns false, else stores the item and advances the publish cursor over filled slots)
bool TryPushPointer(LockFreePointerRing* ring, void* apElement)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0)
            return false;
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = apElement;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published)
            break;
        published = ring->publishIndex;
    }
    return true;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_TryAdd

// @f4 0x141d21120  bscore/win32/bscriticalsection_win32.inl:62
bool BSCriticalSection_TryLock(CRITICAL_SECTION* section)
{
    return TryEnterCriticalSection(section) != 0;
}

// @f4 0x141d21160  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_BSGraphics {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin_BSGraphics() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin_BSGraphics() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_begin_BSGraphics

// @f4 0x142af5b00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSGraphicsRenderer {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSGraphicsRenderer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSGraphicsRenderer()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSGraphicsRenderer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSGraphicsRenderer

// @f4 0x142af5b10  bsgraphics/win32/BSGraphicsRenderer.cpp:199
namespace ns_init_EventQueryPool {
extern "C" void* memset_2(void* dest, int value, size_t count);
extern "C" uint8_t EventQueryPool;
extern "C" uint32_t EventQueryPool_uiQueueStart;
extern "C" uint32_t EventQueryPool_uiQueueEnd;
extern "C" uint32_t EventQueryPool_uiQueueFetched;
extern "C" uint32_t EventQueryPool_uiQueueAlloced;

extern "C" void init_EventQueryPool()
{
    memset_2(&EventQueryPool, 0, 0x800);
    EventQueryPool_uiQueueStart = 0;
    EventQueryPool_uiQueueEnd = 0;
    EventQueryPool_uiQueueFetched = 0;
    EventQueryPool_uiQueueAlloced = 0;
}
}   // namespace ns_init_EventQueryPool

// @f4 0x142af5b50  bsgraphics/win32/BSGraphicsRenderer.cpp:160
namespace ns_init_FreeCubeMapRenderTargets {
extern unsigned char FreeCubeMapRenderTargets[];
void BSTLocklessQueue_ObjQueueBase_ctor_uint_2(void*);

void init_FreeCubeMapRenderTargets()
{
    BSTLocklessQueue_ObjQueueBase_ctor_uint_2(FreeCubeMapRenderTargets);
}
}   // namespace ns_init_FreeCubeMapRenderTargets

// @f4 0x142af5b60  bsgraphics/win32/BSGraphicsRenderer.cpp:159
namespace ns_init_FreeDepthStencilTargets {
extern unsigned char FreeDepthStencilTargets[];
void BSTLocklessQueue_ObjQueueBase_ctor_uint_16(void*);

void init_FreeDepthStencilTargets()
{
    BSTLocklessQueue_ObjQueueBase_ctor_uint_16(FreeDepthStencilTargets);
}
}   // namespace ns_init_FreeDepthStencilTargets

// @f4 0x142af5b70  bsgraphics/win32/BSGraphicsRenderer.cpp:158
namespace ns_init_FreeRenderTargets {
extern unsigned char FreeRenderTargets[];
void BSTLocklessQueue_ObjQueueBase_ctor_uint_256(void*);

void init_FreeRenderTargets()
{
    BSTLocklessQueue_ObjQueueBase_ctor_uint_256(FreeRenderTargets);
}
}   // namespace ns_init_FreeRenderTargets

// @f4 0x142af5bd0  bsgraphics/win32/BSGraphicsRenderer.cpp:235
namespace ns_init_BSGraphics_InputLayoutLock {
extern unsigned char BSGraphics_InputLayoutLock[];
extern unsigned char atexit_BSGraphics_InputLayoutLock[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_BSGraphics_InputLayoutLock()
{
    InitializeCriticalSection(&BSGraphics_InputLayoutLock);
    atexit_atonexit((void (*)())&atexit_BSGraphics_InputLayoutLock);
}
}   // namespace ns_init_BSGraphics_InputLayoutLock

// @f4 0x142af5c00  bsgraphics/win32/BSGraphicsRenderer.cpp:8195
namespace ns_init_BSGraphics_OcclusionQueryA {
struct init_BSGraphics_OcclusionQueryA_Entry
{
    void*    value; // 0x00
    uint32_t count; // 0x08
    uint32_t unk0c;
};

extern init_BSGraphics_OcclusionQueryA_Entry BSGraphics_OcclusionQueryA[256];

// Static initialiser: empty entries with count 1.
void init_BSGraphics_OcclusionQueryA()
{
    init_BSGraphics_OcclusionQueryA_Entry* entry = BSGraphics_OcclusionQueryA;
    for (int32_t i = 0xff; i >= 0; --i)
    {
        entry->value = NULL;
        entry->count = 1;
        ++entry;
    }
}
}   // namespace ns_init_BSGraphics_OcclusionQueryA

// @f4 0x142af5c30  bsgraphics/win32/BSGraphicsRenderer.cpp:8196
namespace ns_init_BSGraphics_OcclusionQueryPool {
extern char BSGraphics_OcclusionQueryPool[0x1000];
extern uint32_t BSGraphics_OcclusionQueryPool_uiQueueStart;
extern uint32_t BSGraphics_OcclusionQueryPool_uiQueueFetched;
extern uint32_t BSGraphics_OcclusionQueryPool_uiQueueEnd;
extern uint32_t BSGraphics_OcclusionQueryPool_uiQueueAlloced;

// Clears the 4 KB block at 0x1461e4100 and the four counters after it.
void init_BSGraphics_OcclusionQueryPool()
{
    memset(BSGraphics_OcclusionQueryPool, 0, sizeof(BSGraphics_OcclusionQueryPool));
    BSGraphics_OcclusionQueryPool_uiQueueStart = 0;
    BSGraphics_OcclusionQueryPool_uiQueueEnd = 0;
    BSGraphics_OcclusionQueryPool_uiQueueFetched = 0;
    BSGraphics_OcclusionQueryPool_uiQueueAlloced = 0;
}
}   // namespace ns_init_BSGraphics_OcclusionQueryPool
