// Functions of bsgraphics/win32/BSGraphicsRenderer_Resources in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <string.h>
#include <dxgiformat.h>
#include <d3d11.h>
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/BSEventFlag.h"
#include "shared/BSTAtomicValue.h"
#include "enums/NV_COOLER_ACTIVITY_LEVEL.h"

// @f4 0x141d35ac0  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:85
namespace ns_BSGraphics_Renderer_SetTextureLoadLevel {
extern __declspec(thread) unsigned int BSGraphics_uiLODLevel;

// src: reasoned; stores the thread-local value (the second argument). Name unknown.
void BSGraphics_Renderer_SetTextureLoadLevel(void* unused, unsigned int auiLevel)
{
    BSGraphics_uiLODLevel = auiLevel;
}
}   // namespace ns_BSGraphics_Renderer_SetTextureLoadLevel

// @f4 0x141d35af0  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:1128
namespace ns_BSGraphics_Renderer_ReadStreamingTextureData {
// src: PC_PDB_2019 0x141d35af0

namespace BSTextureStreamer
{
    struct Stream
    {
        void* pStreamDetail;                       // 0x00
        const void* pChunkA;                       // 0x08
        const unsigned int* puiUncompressedSizesA; // 0x10
        void* pPreload;                            // 0x18
        void* pRead;                               // 0x20
        void* pEventFlag;                          // 0x28
        void* pShadowBuffer;                       // 0x30
        unsigned int uiShadowBufferSize;           // 0x38
        unsigned int uiShadowAvail;                // 0x3c
        unsigned int uiChunkCount;                 // 0x40
        unsigned int uiCurrentChunk;               // 0x44
        unsigned int uiCurrentMip;                 // 0x48
        unsigned int uiFirstAvailChunk;            // 0x4c
        unsigned int uiLastAvailChunk;             // 0x50
    };

    void GetAvailableMipsFromStream(const Stream& arStream, unsigned int& aruiFirstMip, unsigned int& aruiLastMip);
    void GetChunkUncompressedSizesFromStream(const Stream& arStream, const unsigned int*& arpSizes, unsigned int& aruiChunkCount);
    bool ReadMipsToTexture(Stream& arStream, void* apData);
}

namespace BSGraphics
{
    class Renderer;
    class Texture;
}

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abZeroFill);
    void Deallocate(void* apData, bool abUnknown);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiInitFence);

    friend class BSGraphics::Renderer;
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;
extern unsigned int MemoryManager_Instance_uiinitFence_global;

namespace BSGraphics
{
    class Texture
    {
    public:
        void* pSRView;                          // 0x00
        void* pTexture2D;                       // 0x08
        void* pUAView;                          // 0x10
        void* pStreamData;                      // 0x18
        void* pRequestEventToWait;              // 0x20
        void* pHeader;                          // 0x28
        volatile unsigned int PendingRequests;  // 0x30
        unsigned int uiRefCount;                // 0x34
        unsigned int uiCreationFrame;           // 0x38
        unsigned char uiMinLOD;                 // 0x3c
        unsigned char uiDegradeLevel;           // 0x3d
        unsigned char usDesiredDegradeLevel;    // 0x3e
        unsigned char usFlags;                  // 0x3f
    };

    void LoadTextureData(Texture* apTexture, const char* apData, unsigned int auiSize, unsigned int auiFirstMip);

    class Renderer
    {
    public:
        bool ReadStreamingTextureData(Texture* apTexture, BSTextureStreamer::Stream& arStream);
    };
}

bool BSGraphics::Renderer::ReadStreamingTextureData(BSGraphics::Texture* apTexture, BSTextureStreamer::Stream& arStream)
{
    unsigned int uifirstmip = 0;
    unsigned int uilastmip = 0;
    BSTextureStreamer::GetAvailableMipsFromStream(arStream, uifirstmip, uilastmip);

    if (uifirstmip < apTexture->uiDegradeLevel)
    {
        const unsigned int* puiSizes = 0;
        unsigned int uichunkcount = 0;
        BSTextureStreamer::GetChunkUncompressedSizesFromStream(arStream, puiSizes, uichunkcount);

        unsigned int uitotalsize = 0;
        if (uichunkcount != 0)
        {
            const unsigned int* puiChunk = puiSizes;
            size_t uichunksleft = uichunkcount;
            do
            {
                uitotalsize += *puiChunk;
                ++puiChunk;
            } while (--uichunksleft != 0);
        }

        if (MemoryManager_Instance_uiinitFence_global != 2)
            MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer_global, &MemoryManager_Instance_uiinitFence_global);

        unsigned char* pucA = (unsigned char*)MemoryManager_Instance_cbuffer_global.Allocate(uitotalsize, 0, false);

        BSTextureStreamer::ReadMipsToTexture(arStream, pucA);
        BSGraphics::LoadTextureData(apTexture, (const char*)pucA, uitotalsize, uifirstmip);

        if (MemoryManager_Instance_uiinitFence_global != 2)
            MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer_global, &MemoryManager_Instance_uiinitFence_global);

        MemoryManager_Instance_cbuffer_global.Deallocate(pucA, false);
        return true;
    }
    return false;
}
}   // namespace ns_BSGraphics_Renderer_ReadStreamingTextureData

// @f4 0x141d35c00  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:929
namespace ns_BSGraphics_Renderer_Create3DTextureFrom2D_BSResourceNiBinaryStream {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned __int64 BSGraphics_pDevice;

// Callees.  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* a_buffer, unsigned* a_fence);
void* MemoryManager_Allocate(void* a_buffer, unsigned __int64 a_size, unsigned int a_align, bool a_clear);
void* MemoryManager_Instance();
void* MemoryManager_GetThreadScrapHeap(void* a_manager);
void* ScrapHeap_Allocate(void* a_heap, unsigned __int64 a_size, unsigned int a_align);
void ScrapHeap_Deallocate(void* a_heap, void* a_memory);
void MemoryManager_Deallocate(void* a_buffer, void* a_memory, bool a_clear);
void* BSGraphics_ResourceCache_BSGraphics_Texture_Get(void* a_cache);
void BSGraphics_GetSurfaceInfo(unsigned int a_width, unsigned int a_height, int a_format, unsigned int* a_slicePitch, unsigned int* a_pitch);

// Stream vtable order and buffer info.  // src: PDB 1.10.155
struct NiBinaryStream
{
    struct BufferInfo
    {
        void* pvBuffer;                     // 00
        unsigned __int64 uiTotalSize;       // 08
        unsigned __int64 uiBufferAllocSize; // 10
        unsigned __int64 uiBufferReadSize;  // 18
        unsigned __int64 uiBufferPos;       // 20
        unsigned __int64 uiStreamPos;       // 28
    };

    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(__int64 a_offset);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& a_info);
    virtual unsigned __int64 DoRead(void* a_buffer, unsigned __int64 a_bytes);

    unsigned __int64 m_uiAbsoluteCurrentPos;  // 08
};
struct BSResourceNiBinaryStream : NiBinaryStream
{
};

struct D3D11_SUBRESOURCE_DATA
{
    const void* pSysMem;         // 00
    unsigned int SysMemPitch;    // 08
    unsigned int SysMemSlicePitch; // 0c
};
struct D3D11_TEXTURE3D_DESC
{
    unsigned int Width;          // 00
    unsigned int Height;         // 04
    unsigned int Depth;          // 08
    unsigned int MipLevels;      // 0c
    int Format;                  // 10
    unsigned int Usage;          // 14
    unsigned int BindFlags;      // 18
    unsigned int CPUAccessFlags; // 1c
    unsigned int MiscFlags;      // 20
};
struct D3D11_SRV_Header
{
    int Format;                  // 00
    unsigned int ViewDimension;  // 04
};
union D3D11_SRV_Head
{
    D3D11_SRV_Header Fields;
    unsigned __int64 Qword;
};
union D3D11_BUFFER_SRV
{
    unsigned int Texture3D[4];   // 00
    unsigned __int64 Qword[2];   // 00
};
struct D3D11_SHADER_RESOURCE_VIEW_DESC
{
    D3D11_SRV_Head Head;         // 00
    D3D11_BUFFER_SRV Body;         // 08
};

struct UnknownVtbl
{
    void* reserved[2];
    void (*Release)(void* a_self);  // 10
};
struct Unknown
{
    UnknownVtbl* vtbl;
};
struct DeviceVtbl
{
    void* reserved[6];
    void (*CreateTexture3D)(void* a_self, void* a_desc, void* a_data, void** a_out);       // 30
    void (*CreateShaderResourceView)(void* a_self, void* a_texture, void* a_desc, void** a_out); // 38
};
struct D3DDevice
{
    DeviceVtbl* vtbl;
};

namespace BSGraphics
{
class Texture;
}

struct BSD3DResourceCreator
{
    char reserved[0x50];
    void* TextureCache;  // 50
};

namespace BSGraphics
{
class Renderer
{
public:
    bool bSkipNextPresent;                 // 00
    char reserved0[7];
    void* ResetRenderTargets;              // 08
    struct RendererData
    {
        char reserved[8];
        BSD3DResourceCreator* D3DResourceCreator; // 08
    } Data;                                // 10

    Texture* Create3DTextureFrom2D(BSResourceNiBinaryStream& arStream);
};
} // namespace BSGraphics

namespace BSGraphics
{
class Texture
{
public:
    void* pSRView;                 // 00
    void* pTexture2D;              // 08
    char reserved[0x24];           // 10
    unsigned int uiRefCount;       // 34
    char reserved2[4];             // 38
    unsigned char uiMinLOD;        // 3c
};
} // namespace BSGraphics

// src: PC_PDB_2019 0x141d35c00
BSGraphics::Texture* BSGraphics::Renderer::Create3DTextureFrom2D(BSResourceNiBinaryStream& arStream)
{
    void* pD3DTex3D;
    NiBinaryStream::BufferInfo kfileinfo;
    D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc;
    D3D11_TEXTURE3D_DESC desc;
    D3D11_SUBRESOURCE_DATA srd;
    unsigned __int64 nil = 0;
    kfileinfo.pvBuffer = (void*)nil;
    kfileinfo.uiTotalSize = nil;
    kfileinfo.uiBufferAllocSize = nil;
    kfileinfo.uiBufferReadSize = nil;
    kfileinfo.uiBufferPos = nil;
    kfileinfo.uiStreamPos = nil;
    arStream.GetBufferInfo(kfileinfo);

    unsigned int uiTotalSize = (unsigned int)kfileinfo.uiTotalSize;
    Texture* result = nullptr;
    if (uiTotalSize != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* data = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, uiTotalSize, 0, false);
        arStream.m_uiAbsoluteCurrentPos += arStream.DoRead(data, uiTotalSize);

        unsigned int flags = *(unsigned int*)((char*)data + 0x50);
        bool dxt = (flags & 4) != 0 && *(unsigned int*)((char*)data + 0x54) == 0x30315844;

        if ((flags & 0x40) != 0 &&
            *(unsigned int*)((char*)data + 0x58) == 24 &&
            *(unsigned int*)((char*)data + 0x10) == 256 &&
            *(unsigned int*)((char*)data + 0xc) == 16)
        {
            desc.Depth = 16;
            desc.Width = 16;
            desc.Height = 16;
            desc.MipLevels = 1;
            desc.Format = 28;
            desc.Usage = 0;
            desc.BindFlags = 8;
            desc.CPUAccessFlags = 0;
            desc.MiscFlags = (unsigned int)nil;

            void* instance = MemoryManager_Instance();
            void* heap = MemoryManager_GetThreadScrapHeap(instance);
            void* scratch = ScrapHeap_Allocate(heap, 0x4000, 8);

            unsigned int offset = 0x80 + (dxt ? 0x14 : 0);
            unsigned char* src = (unsigned char*)data + offset;
            unsigned char* dstBase = (unsigned char*)scratch;
            for (__int64 layer = 16; layer != 0; --layer)
            {
                unsigned char* dst = dstBase;
                for (__int64 row = 16; row != 0; --row)
                {
                    for (__int64 pixel = 4; pixel != 0; --pixel)
                    {
                        dst[2] = src[0];
                        dst[1] = src[1];
                        unsigned char red0 = src[2];
                        dst[3] = 0;
                        dst[0] = red0;
                        dst[6] = src[3];
                        dst[5] = src[4];
                        unsigned char red1 = src[5];
                        dst[7] = 0;
                        dst[4] = red1;
                        dst[10] = src[6];
                        dst[9] = src[7];
                        unsigned char red2 = src[8];
                        dst[11] = 0;
                        dst[8] = red2;
                        dst[14] = src[9];
                        dst[13] = src[10];
                        unsigned char red3 = src[11];
                        dst[15] = 0;
                        dst[12] = red3;
                        dst += 16;
                        src += 12;
                    }
                    dst += 960;
                }
                dstBase += 64;
            }

            srd.pSysMem = scratch;
            srd.SysMemPitch = (unsigned int)nil;
            srd.SysMemSlicePitch = (unsigned int)nil;
            BSGraphics_GetSurfaceInfo(desc.Width, desc.Height, desc.Format, &srd.SysMemSlicePitch, &srd.SysMemPitch);

            D3DDevice* device = (D3DDevice*)BSGraphics_pDevice;
            device->vtbl->CreateTexture3D(device, &desc, &srd, &pD3DTex3D);

            memset(&SRVDesc, 0, sizeof(SRVDesc));
            SRVDesc.Head.Fields.Format = 28;
            SRVDesc.Head.Fields.ViewDimension = 8;
            SRVDesc.Body.Texture3D[1] = 1;

            BSD3DResourceCreator* creator = Data.D3DResourceCreator;
            result = (Texture*)BSGraphics_ResourceCache_BSGraphics_Texture_Get(&creator->TextureCache);
            result->uiRefCount = 1;
            result->pTexture2D = (void*)nil;
            result->uiMinLOD = (unsigned char)nil;
            device = (D3DDevice*)BSGraphics_pDevice;
            device->vtbl->CreateShaderResourceView(device, pD3DTex3D, &SRVDesc, (void**)&result->pSRView);
            ((Unknown*)pD3DTex3D)->vtbl->Release(pD3DTex3D);

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* heap2 = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
            ScrapHeap_Deallocate(heap2, scratch);
        }

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, data, false);
    }
    return result;
}
}   // namespace ns_BSGraphics_Renderer_Create3DTextureFrom2D_BSResourceNiBinaryStream

// @f4 0x141d35f40  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:1298
namespace ns_BSGraphics_Renderer_LoadUpgradeTextureDataFromStream {
struct NiBinaryStream
{
    struct BufferInfo
    {
        void* pBuffer;
        unsigned __int64 uiSize;
        unsigned __int64 uiPos;
        unsigned __int64 uiUnk18;
        unsigned __int64 uiUnk20;
        unsigned __int64 uiUnk28;

        BufferInfo()
            : pBuffer(0), uiSize(0), uiPos(0), uiUnk18(0), uiUnk20(0), uiUnk28(0)
        {
        }
    };

    virtual ~NiBinaryStream();
    virtual bool IsValid() const;
    virtual void Seek(__int64 iNumBytes);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& arInfo);
    virtual unsigned __int64 DoRead(void* apvBuffer, unsigned __int64 auiBytes);
    virtual unsigned __int64 DoWrite(const void* apvBuffer, unsigned __int64 auiBytes);

    unsigned __int64 Read(void* apvBuffer, unsigned __int64 auiBytes)
    {
        unsigned __int64 uiRead = DoRead(apvBuffer, auiBytes);
        uiCurrentPos += uiRead;
        return uiRead;
    }

    unsigned __int64 uiCurrentPos;
};

class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    void* spStream;
    void* pBuffer;
    unsigned __int64 uiStreamPos;
    unsigned int eLastError;
};

struct DdsPixelFormat
{
    unsigned int dwSize;
    unsigned int dwFlags;
    unsigned int dwFourCC;
    unsigned int dwRGBBitCount;
    unsigned int dwRBitMask;
    unsigned int dwGBitMask;
    unsigned int dwBBitMask;
    unsigned int dwABitMask;
};

struct DdsHeader
{
    unsigned int dwMagic;
    unsigned int dwSize;
    unsigned int dwFlags;
    unsigned int dwHeight;
    unsigned int dwWidth;
    unsigned int dwPitchOrLinearSize;
    unsigned int dwDepth;
    unsigned int dwMipMapCount;
    unsigned int dwReserved1[11];
    DdsPixelFormat ddspf;
    unsigned int dwCaps;
    unsigned int dwCaps2;
    unsigned int dwCaps3;
    unsigned int dwCaps4;
    unsigned int dwReserved2;
};

namespace BSGraphics
{
    class Texture
    {
    public:
        void* pSRView;
        void* pTexture2D;
        void* pUAView;
        void* pStreamData;
        void* pRequestEventToWait;
        unsigned char Header[8];
        unsigned int PendingRequests;
        unsigned int uiRefCount;
        unsigned int uiCreationFrame;
        unsigned char uiMinLOD;
        unsigned char uiDegradeLevel;
        unsigned char usDesiredDegradeLevel;
        unsigned char usFlags;
    };

    void LoadTextureData(Texture* apTexture, const char* apData, unsigned int auiDataSize, unsigned int auiDesiredDegradeLevel);

    class Renderer
    {
    public:
        void LoadUpgradeTextureDataFromStream(Texture* apTexture, BSResourceNiBinaryStream* apStream);
    };
}

extern "C" unsigned __int64 BSGraphics_uiTextureMemoryUpgradeLimit;
extern "C" unsigned __int64 BSGraphics_uiTotalTextureMemory;

// src: PC_PDB_2019 0x141d35f40
void BSGraphics::Renderer::LoadUpgradeTextureDataFromStream(BSGraphics::Texture* apTexture, BSResourceNiBinaryStream* apStream)
{
    if (!apStream)
        return;

    if ((apTexture->usFlags & 1) == 0)
        return;

    if ((apTexture->usFlags & 2) != 0)
        return;

    if (apTexture->uiDegradeLevel <= apTexture->usDesiredDegradeLevel)
        return;

    if (BSGraphics_uiTotalTextureMemory >= BSGraphics_uiTextureMemoryUpgradeLimit)
        return;

    NiBinaryStream::BufferInfo kfileinfo;
    apStream->GetBufferInfo(kfileinfo);

    unsigned int uiSize = static_cast<unsigned int>(kfileinfo.uiSize);
    char* pBuffer = new char[uiSize];
    apStream->Read(pBuffer, uiSize);

    const DdsHeader* pHeader = reinterpret_cast<const DdsHeader*>(pBuffer);
    unsigned int uiPixelFormatFlags = pHeader->ddspf.dwFlags;
    bool bIsDX10 = ((uiPixelFormatFlags & 4) != 0 && pHeader->ddspf.dwFourCC == 0x30315844);
    if ((uiPixelFormatFlags & 4) != 0 && pHeader->ddspf.dwFourCC == 0x30315844)
        bIsDX10 = true;

    unsigned int uiHeaderOffset = 0x80 + (bIsDX10 ? 0x14 : 0);
    BSGraphics::LoadTextureData(
        apTexture,
        pBuffer + uiHeaderOffset,
        uiSize - uiHeaderOffset,
        static_cast<unsigned int>(apTexture->usDesiredDegradeLevel));

    delete[] pBuffer;
}
}   // namespace ns_BSGraphics_Renderer_LoadUpgradeTextureDataFromStream

// @f4 0x141d36060  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:1185
namespace ns_BSGraphics_Renderer_ReadStreamingTextureDataToArraySlice {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct Source;

void BSTextureStreamer_GetAvailableMipsFromStream(Source* source, uint32_t* first, uint32_t* last);
void BSTextureStreamer_GetChunkUncompressedSizesFromStream(Source* source, uint32_t** sizes, uint32_t* count);
void BSTextureStreamer_ReadMipsToTexture(Source* source, void* buffer);

struct Texture
{
    char pad00[0x2c];
    uint8_t levelCount;         // 0x2c
};

void BSGraphics_LoadTextureDataToArraySlice(Texture* target, void* data, uint32_t size, uint32_t flags);

struct Renderer
{
    bool BSGraphics_Renderer_ReadStreamingTextureDataToArraySlice(Texture* target, Source* source, uint32_t flags);
};

bool Renderer::BSGraphics_Renderer_ReadStreamingTextureDataToArraySlice(Texture* apTexture, Source* arStream, uint32_t auiSlice)
{
    uint32_t uifirstmip = 0;
    uint32_t uilastmip = 0;
    BSTextureStreamer_GetAvailableMipsFromStream(arStream, &uifirstmip, &uilastmip);
    if (uifirstmip != 0 || uilastmip != apTexture->levelCount - 1)
        return false;
    uint32_t* pucA = 0;
    uint32_t uichunkcount = 0;
    BSTextureStreamer_GetChunkUncompressedSizesFromStream(arStream, &pucA, &uichunkcount);
    uint32_t total = 0;
    for (uint32_t i = 0; i < uichunkcount; ++i)
        total += pucA[i];
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* buffer = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(total, 0, false);
    BSTextureStreamer_ReadMipsToTexture(arStream, buffer);
    BSGraphics_LoadTextureDataToArraySlice(apTexture, buffer, total, auiSlice);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(buffer, false);
    return true;
}
}   // namespace ns_BSGraphics_Renderer_ReadStreamingTextureDataToArraySlice

// @f4 0x141d36190  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:1155
namespace ns_BSGraphics_Renderer_ReadTextureDataToAraySlice {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// What a stream reports about itself; only the size is used here.
struct StreamInfo
{
    uint64_t unk00;
    uint64_t size;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;

    StreamInfo() : unk00(0), size(0), unk10(0), unk18(0), unk20(0), unk28(0)
    {
    }
};

struct BSResourceNiBinaryStream
{
    virtual void unk00();
    virtual void unk08();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetInfo(StreamInfo* info);
    virtual uint64_t ReadBytes(void* buffer, uint64_t size);

    uint64_t m_uiAbsoluteCurrentPos;
};

// DDS pixel format block.
struct DDS_PIXELFORMAT
{
    uint32_t size;
    uint32_t flags;
    uint32_t fourCC;
    uint32_t RGBBitCount;
    uint32_t RBitMask;
    uint32_t GBitMask;
    uint32_t BBitMask;
    uint32_t ABitMask;
};

// A DDS file as it sits in memory: the magic number followed by the header.
struct DDSFile
{
    uint32_t magic;
    uint32_t headerSize;
    uint32_t headerFlags;
    uint32_t height;
    uint32_t width;
    uint32_t pitch;
    uint32_t depth;
    uint32_t mipMapCount;
    uint32_t reserved1[11];
    DDS_PIXELFORMAT pixelFormat;
    uint32_t caps;
    uint32_t caps2;
};

// Compact texture description.
struct TextureHeader
{
    uint16_t height;
    uint16_t width;
    uint8_t mipCount;
    uint8_t format;
    uint8_t isCubemap;
    uint8_t unk07;
};

struct Texture
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    TextureHeader desc;
};

uint8_t BSGraphics_GetDXGIFormat(const DDS_PIXELFORMAT* pixelFormat);
uint8_t DirectX_IsSRGB(uint8_t format);
void BSGraphics_Renderer_SetSRGB(TextureHeader* desc, uint8_t format);
bool BSGraphics_LoadTextureDataToArraySlice(Texture* target, const uint8_t* data, uint32_t size, uint32_t flags);

// Reads a whole DDS stream, checks it against the target's description and loads its pixel data.
bool BSGraphics_Renderer_ReadTextureDataToAraySlice(void* context, BSResourceNiBinaryStream* stream, Texture* apTexture, uint32_t auiSlice, TextureHeader* apOutSourceHeader)
{
    StreamInfo kfileinfo;
    stream->GetInfo(&kfileinfo);
    const uint32_t size = (uint32_t)kfileinfo.size;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    uint8_t* buffer = (uint8_t*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    stream->m_uiAbsoluteCurrentPos += stream->ReadBytes(buffer, size);

    const DDSFile* file = (const DDSFile*)buffer;
    const bool isDX10 = (file->pixelFormat.flags & 4) && file->pixelFormat.fourCC == 0x30315844;
    const uint32_t dataOffset = 0x80 + (isDX10 ? 0x14 : 0);
    const uint8_t* data = buffer + dataOffset;
    const uint32_t isCubemap = (file->caps2 >> 9) & 1;
    const uint32_t mipMapCount = file->mipMapCount;
    const uint8_t format = BSGraphics_GetDXGIFormat(&file->pixelFormat);

    const uint32_t height = file->height;
    TextureHeader desc;
    desc.width = (uint16_t)file->width;
    desc.format = format;
    desc.height = (uint16_t)height;
    desc.mipCount = mipMapCount < 1 ? 1 : (uint8_t)mipMapCount;
    desc.isCubemap = (uint8_t)isCubemap;
    desc.unk07 = 0;
    BSGraphics_Renderer_SetSRGB(&desc, DirectX_IsSRGB(apTexture->desc.format));

    bool result = desc.height == apTexture->desc.height
        && desc.width == apTexture->desc.width
        && desc.format == apTexture->desc.format
        && desc.isCubemap == apTexture->desc.isCubemap
        && desc.mipCount >= apTexture->desc.mipCount;
    if (apOutSourceHeader)
    {
        *apOutSourceHeader = desc;
        apOutSourceHeader->unk07 = 0;
    }
    if (result)
        result = BSGraphics_LoadTextureDataToArraySlice(apTexture, data, size - dataOffset, auiSlice);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
    return result;
}
}   // namespace ns_BSGraphics_Renderer_ReadTextureDataToAraySlice

// @f4 0x141d363a0  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:1322
namespace ns_BSGraphics_Renderer_CanTextureDegrade {
extern uint8_t BSGraphics_bEnableDegrades;

bool BSGraphics_Renderer_CanTextureDegrade(const void *unused, const void *apTexture) {
  const char *bytes = static_cast<const char *>(apTexture);
  uint32_t enabled = *(bytes + 0x3f) & 1;
  if (enabled <= 0 || !BSGraphics_bEnableDegrades) {
    return false;
  }
  uint16_t first = *reinterpret_cast<const uint16_t *>(bytes + 0x28);
  uint16_t second = *reinterpret_cast<const uint16_t *>(bytes + 0x2a);
  if (first < 0x200 && second < 0x200) {
    return false;
  }
  if (*(bytes + 0x2c) == 1 ||
      (*(bytes + 0x2e) & 1)) {
    return false;
  }
  return true;
}
}   // namespace ns_BSGraphics_Renderer_CanTextureDegrade

// @f4 0x141d363e0  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:94
namespace ns_BSGraphics_Renderer_SetDegradesEnabled {
extern uint8_t BSGraphics_bEnableDegrades;

struct Renderer
{
    void BSGraphics_Renderer_SetDegradesEnabled(bool value);
};

// Sets the global value.
void Renderer::BSGraphics_Renderer_SetDegradesEnabled(bool abEnable)
{
    BSGraphics_bEnableDegrades = abEnable;
}
}   // namespace ns_BSGraphics_Renderer_SetDegradesEnabled

// @f4 0x141d363f0  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:1288
// An object with a byte flag at +0x3e.
struct FlaggedObject
{
	void* m_unk00;           // 00
	void* m_unk08;           // 08
	void* m_unk10;           // 10
	void* m_unk18;           // 18
	void* m_unk20;           // 20
	void* m_unk28;           // 28
	void* m_unk30;           // 30
	unsigned int m_unk38;    // 38
	unsigned short m_unk3C;  // 3c
	bool m_flag;             // 3e
};

// Callback: hands the object back through the fifth argument, sets its flag from the third, and reports success.
bool BSGraphics_Renderer_TextureUpgrade(void* a_context, FlaggedObject* a_object, bool a_flag, void* a_unused,
	FlaggedObject** a_result)
{
	*a_result = a_object;
	a_object->m_flag = a_flag;
	return true;
}

// @f4 0x141d36410  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:1233
namespace ns_BSGraphics_Renderer_StreamingTextureUpgrade {
namespace BSResource {
struct ID {
  unsigned file, ext, dir;
};
} // namespace BSResource
namespace BSTextureStreamer {
struct ChunkDesc {
  unsigned __int64 offset;
  unsigned packedSize, size;
  unsigned short first, last;
  unsigned align;
};
struct ChunkReadDesc {
  unsigned *pSizes;
  void *pBuffer;
  unsigned short chunkCount, dataFileIndex;
  unsigned short firstChunk, lastChunk;
};
struct StreamingDesc {
  unsigned pad00;
  unsigned char dataFileIndex, chunkCount;
  unsigned short pad06;
  ChunkDesc chunks[1];
};
} // namespace BSTextureStreamer
namespace BSGraphics {
class Texture {
public:
  char pad00[0x18];
  BSTextureStreamer::StreamingDesc *pStreamDesc;
  char pad20[0x3d - 0x20];
  unsigned char mipCount;
  char pad3e;
  unsigned char flags;
};
class Renderer {
public:
  bool StreamingTextureUpgrade(Texture *apTexture, unsigned auiDegradeLevel, bool abForce, Texture *&apNewTexture,
                               BSTextureStreamer::ChunkDesc *apChunkOutA,
                               BSTextureStreamer::ChunkReadDesc &arOutDesc);
};
} // namespace BSGraphics
extern unsigned __int64 BSGraphics_uiTotalTextureMemory;
extern unsigned __int64 BSGraphics_uiTextureMemoryUpgradeLimit;

// src: PC_PDB_2019 0x141d36410
bool BSGraphics::Renderer::StreamingTextureUpgrade(Texture *apTexture, unsigned auiDegradeLevel, bool abForce,
                                                   Texture *&apNewTexture, BSTextureStreamer::ChunkDesc *apChunkOutA,
                                                   BSTextureStreamer::ChunkReadDesc &arOutDesc) {
  bool bUpgraded = false;
  BSTextureStreamer::StreamingDesc *pDesc = apTexture->pStreamDesc;
  if (pDesc && (apTexture->flags & 1) && !(apTexture->flags & 2) && apTexture->mipCount > auiDegradeLevel &&
      BSGraphics_uiTotalTextureMemory < BSGraphics_uiTextureMemoryUpgradeLimit) {
    const BSTextureStreamer::ChunkDesc *pChunks = pDesc->chunks;
    unsigned *pSizes = reinterpret_cast<unsigned *>(&apTexture->pStreamDesc->chunks[apTexture->pStreamDesc->chunkCount]);
    unsigned chunkCount = pDesc->chunkCount;
    unsigned first = 0;
    while (pChunks[first].last < auiDegradeLevel && first < chunkCount)
      ++first;
    if (first < chunkCount) {
      unsigned last = chunkCount - 1;
      bUpgraded = true;
      while (pChunks[last].first >= static_cast<unsigned>(apTexture->mipCount) && last > first)
        --last;
      memcpy_s(apChunkOutA, chunkCount * sizeof(BSTextureStreamer::ChunkDesc), pChunks,
               chunkCount * sizeof(BSTextureStreamer::ChunkDesc));
      memcpy_s(arOutDesc.pSizes, chunkCount * sizeof(unsigned), pSizes, chunkCount * sizeof(unsigned));
      arOutDesc.pBuffer = 0;
      arOutDesc.chunkCount = chunkCount;
      arOutDesc.dataFileIndex = apTexture->pStreamDesc->dataFileIndex;
      arOutDesc.firstChunk = first;
      arOutDesc.lastChunk = last;
    }
  }
  apNewTexture = apTexture;
  return bUpgraded;
}
}   // namespace ns_BSGraphics_Renderer_StreamingTextureUpgrade

// @f4 0x141d36580  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:1282
// Does nothing (an empty override or callback).
void BSGraphics_Renderer_FinishStreamingTextureUpgrade()
{
}

// @f4 0x141d36590  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:1218
namespace ns_BSGraphics_Renderer_TextureDegrade {
extern "C" void* BSGraphics_pData;
extern "C" void BSD3DResourceCreator_AddDeferredTextureCopy(void* self, void* a, uint32_t b, uint32_t c);

struct Obj {
    uint8_t unk00[0x3D];
    uint8_t unk3D;
    uint8_t unk3E;
    uint8_t unk3F;
};

extern "C" Obj* BSGraphics_Renderer_TextureDegrade(Obj* self, Obj* apTexture, uint32_t auiDegradeLevel)
{
    if (apTexture->unk3D < auiDegradeLevel && (apTexture->unk3F & 1) && !(apTexture->unk3F & 2)) {
        void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(BSGraphics_pData) + 8);
        BSD3DResourceCreator_AddDeferredTextureCopy(p, apTexture, auiDegradeLevel, 0);
        apTexture->unk3F &= 2;
    }
    return apTexture;
}
}   // namespace ns_BSGraphics_Renderer_TextureDegrade

// @f4 0x141d365e0  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:106
// Returns the number of bits per pixel of a DXGI format, or 0 for an unknown one.
size_t BSGraphics_BitsPerPixel(int format)
{
    switch (format) {
    case 1:
    case 2:
    case 3:
    case 4:
        return 128;

    case 5:
    case 6:
    case 7:
    case 8:
        return 96;

    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        return 64;

    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 67:
    case 68:
    case 69:
    case 87:
    case 88:
    case 89:
    case 90:
    case 91:
    case 92:
    case 93:
        return 32;

    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 85:
    case 86:
        return 16;

    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 65:
    case 73:
    case 74:
    case 75:
    case 76:
    case 77:
    case 78:
    case 82:
    case 83:
    case 84:
    case 94:
    case 95:
    case 96:
    case 97:
    case 98:
    case 99:
        return 8;

    case 66:
        return 1;

    case 70:
    case 71:
    case 72:
    case 79:
    case 80:
    case 81:
        return 4;
    default:
        return 0;
    }
}

// @f4 0x141d366d0  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:240
namespace ns_BSGraphics_GetMipSizes {
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

namespace BSGraphics {
struct TextureHeader {
    unsigned short uiHeight;
    unsigned short uiWidth;
    unsigned char uiMipCount;
    unsigned char uiFormat;
    unsigned char uiFlags;
    unsigned char uiTilemode;
};
unsigned int BitsPerPixel(DXGI_FORMAT);

// src: PC_PDB_2019 0x141d366d0
void GetMipSizes(unsigned int* apOutSizes, TextureHeader const& aHeader)
{
    unsigned char compressed = 0;
    unsigned int blockSize = 0;
    switch (aHeader.uiFormat) {
    case 0x46: case 0x47: case 0x48:
    case 0x4f: case 0x50: case 0x51:
        blockSize = 8; compressed = 1; break;
    case 0x49: case 0x4a: case 0x4b:
    case 0x4c: case 0x4d: case 0x4e:
    case 0x52: case 0x53: case 0x54:
    case 0x5e: case 0x5f: case 0x60: case 0x61: case 0x62: case 0x63:
        blockSize = 16; compressed = 1; break;
    case 0x55: case 0x56: case 0x57:
    case 0x58: case 0x59: case 0x5a:
    case 0x5b: case 0x5c: case 0x5d:
        break;
    }
    unsigned int width = aHeader.uiWidth;
    unsigned int height = aHeader.uiHeight;
    unsigned int i = 0;
    unsigned int minimum = i + 1;
    while (i < aHeader.uiMipCount) {
        unsigned int rowSize, numRows;
        if (compressed) {
            unsigned int w = 0;
            if (width) { w = (width + 3) >> 2; if (w < minimum) w = minimum; }
            unsigned int h = 0;
            if (height) { h = (height + 3) >> 2; if (h < minimum) h = minimum; }
            rowSize = w * blockSize;
            numRows = h;
        } else {
            rowSize = (BitsPerPixel((DXGI_FORMAT)aHeader.uiFormat) * width + 7) >> 3;
            numRows = height;
        }
        unsigned int size = numRows * rowSize;
        width >>= 1; if (width < minimum) width = minimum;
        height >>= 1;
        apOutSizes[i] = size;
        if (height < minimum) height = minimum;
        ++i;
    }
}
}
}   // namespace ns_BSGraphics_GetMipSizes

// @f4 0x141d36800  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:317
struct BSGraphics_GetChunkSizes_Entry
{
    uint8_t  unk00[0xc];
    uint32_t value; // 0x0c
    uint8_t  unk10[8];
};

// Reasoned: gathers the value of each entry.
void BSGraphics_GetChunkSizes(uint32_t* out, const BSGraphics_GetChunkSizes_Entry* entries, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        out[i] = entries[i].value;
}

// @f4 0x141d36830  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:327
namespace ns_BSGraphics_CanDegrade {
extern bool BSGraphics_bEnableDegrades;

bool BSGraphics_CanDegrade(uint32_t auiWidth, uint32_t auiHeight, uint32_t auiMips, uint32_t auiArraySize)
{
    if (!BSGraphics_bEnableDegrades)
        return false;
    if (auiHeight < 0x200 && auiWidth < 0x200)
        return false;
    if (auiMips == 1)
        return false;
    if (auiArraySize != 6)
        return true;
    return false;
}
}   // namespace ns_BSGraphics_CanDegrade

// @f4 0x141d36860  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:338
namespace ns_BSGraphics_MakeSRGB {
namespace BSGraphics
{
    // src: PC_PDB_2019 0x141d36860
    DXGI_FORMAT MakeSRGB(DXGI_FORMAT aeFormat)
    {
        switch (aeFormat)
        {
        case 0x57:
            return static_cast<DXGI_FORMAT>(91);
        case 0x1B:
            return static_cast<DXGI_FORMAT>(29);
        case 0x1C:
            return static_cast<DXGI_FORMAT>(29);
        case 0x1E:
            return static_cast<DXGI_FORMAT>(29);
        case 0x1F:
            return static_cast<DXGI_FORMAT>(29);
        case 0x20:
            return static_cast<DXGI_FORMAT>(29);
        case 0x58:
            return static_cast<DXGI_FORMAT>(93);
        case 0x46:
            return static_cast<DXGI_FORMAT>(72);
        case 0x47:
            return static_cast<DXGI_FORMAT>(72);
        case 0x49:
            return static_cast<DXGI_FORMAT>(75);
        case 0x4A:
            return static_cast<DXGI_FORMAT>(75);
        case 0x4C:
            return static_cast<DXGI_FORMAT>(78);
        case 0x4D:
            return static_cast<DXGI_FORMAT>(78);
        case 0x61:
            return static_cast<DXGI_FORMAT>(99);
        case 0x62:
            return static_cast<DXGI_FORMAT>(99);
        default:
            return aeFormat;
        }
    }
}
}   // namespace ns_BSGraphics_MakeSRGB

// @f4 0x141d36930  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:373
#pragma push_macro("FOUR_CC")
namespace ns_BSGraphics_GetDXGIFormat {
enum DXGI_FORMAT {
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
    DXGI_FORMAT_R16G16B16A16_FLOAT = 10,
    DXGI_FORMAT_R16G16B16A16_UNORM = 11,
    DXGI_FORMAT_R16G16B16A16_SNORM = 13,
    DXGI_FORMAT_R32G32_FLOAT = 16,
    DXGI_FORMAT_R10G10B10A2_UNORM = 24,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R16G16_FLOAT = 34,
    DXGI_FORMAT_R16G16_UNORM = 35,
    DXGI_FORMAT_R32_FLOAT = 41,
    DXGI_FORMAT_R16_FLOAT = 54,
    DXGI_FORMAT_R8_UNORM = 61,
    DXGI_FORMAT_R8G8_B8G8_UNORM = 68,
    DXGI_FORMAT_G8R8_G8B8_UNORM = 69,
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC2_UNORM = 74,
    DXGI_FORMAT_BC3_UNORM = 77,
    DXGI_FORMAT_BC4_UNORM = 80,
    DXGI_FORMAT_BC4_SNORM = 81,
    DXGI_FORMAT_BC5_UNORM = 83,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_B5G6R5_UNORM = 85,
    DXGI_FORMAT_B5G5R5A1_UNORM = 86,
    DXGI_FORMAT_B8G8R8A8_UNORM = 87,
    DXGI_FORMAT_B8G8R8X8_UNORM = 88,
};

struct DdsPixelFormat {
    unsigned size, flags, fourCC, rgbBitCount;
    unsigned redMask, greenMask, blueMask, alphaMask;

    bool masks(unsigned red, unsigned green, unsigned blue, unsigned alpha) const {
        return redMask == red && greenMask == green && blueMask == blue && alphaMask == alpha;
    }
};

#define FOUR_CC(a,b,c,d) (unsigned(a) | (unsigned(b) << 8) | (unsigned(c) << 16) | (unsigned(d) << 24))

// src: REASONED from the DDS pixel masks and the returned DXGI formats
DXGI_FORMAT GetDdsDxgiFormat(const DdsPixelFormat& arPixelFormat) {
    if (arPixelFormat.flags & 0x40) {
        switch (arPixelFormat.rgbBitCount) {
        case 32:
            if (arPixelFormat.masks(0xff, 0xff00, 0xff0000, 0xff000000))
                return DXGI_FORMAT_R8G8B8A8_UNORM;
            if (arPixelFormat.masks(0xff0000, 0xff00, 0xff, 0xff000000))
                return DXGI_FORMAT_B8G8R8A8_UNORM;
            if (arPixelFormat.masks(0xff0000, 0xff00, 0xff, 0))
                return DXGI_FORMAT_B8G8R8X8_UNORM;
            if (arPixelFormat.masks(0x3ff00000, 0xffc00, 0x3ff, 0xc0000000))
                return DXGI_FORMAT_R10G10B10A2_UNORM;
            if (arPixelFormat.masks(0xffff, 0xffff0000, 0, 0))
                return DXGI_FORMAT_R16G16_UNORM;
            if (arPixelFormat.masks(0xffffffff, 0, 0, 0))
                return DXGI_FORMAT_R32_FLOAT;
            break;
        case 16:
            if (arPixelFormat.masks(0x7c00, 0x3e0, 0x1f, 0x8000))
                return DXGI_FORMAT_B5G5R5A1_UNORM;
            if (arPixelFormat.masks(0xf800, 0x7e0, 0x1f, 0))
                return DXGI_FORMAT_B5G6R5_UNORM;
            break;
        }
    } else if (arPixelFormat.flags & 4) {
        if (arPixelFormat.fourCC == FOUR_CC('D','X','T','1')) return DXGI_FORMAT_BC1_UNORM;
        if (arPixelFormat.fourCC == FOUR_CC('D','X','T','3')) return DXGI_FORMAT_BC2_UNORM;
        if (arPixelFormat.fourCC == FOUR_CC('D','X','T','5')) return DXGI_FORMAT_BC3_UNORM;
        if (arPixelFormat.fourCC == FOUR_CC('D','X','T','2')) return DXGI_FORMAT_BC2_UNORM;
        if (arPixelFormat.fourCC == FOUR_CC('D','X','T','4')) return DXGI_FORMAT_BC3_UNORM;
        if (arPixelFormat.fourCC == FOUR_CC('A','T','I','1')) return DXGI_FORMAT_BC4_UNORM;
        if (arPixelFormat.fourCC == FOUR_CC('B','C','4','U')) return DXGI_FORMAT_BC4_UNORM;
        if (arPixelFormat.fourCC == FOUR_CC('B','C','4','S')) return DXGI_FORMAT_BC4_SNORM;
        if (arPixelFormat.fourCC == FOUR_CC('A','T','I','2')) return DXGI_FORMAT_BC5_UNORM;
        if (arPixelFormat.fourCC == FOUR_CC('B','C','5','U')) return DXGI_FORMAT_BC5_UNORM;
        if (arPixelFormat.fourCC == FOUR_CC('B','C','5','S')) return DXGI_FORMAT_BC5_SNORM;
        if (arPixelFormat.fourCC == FOUR_CC('R','G','B','G')) return DXGI_FORMAT_R8G8_B8G8_UNORM;
        if (arPixelFormat.fourCC == FOUR_CC('G','R','G','B')) return DXGI_FORMAT_G8R8_G8B8_UNORM;
        switch (arPixelFormat.fourCC) {
        case 36: return DXGI_FORMAT_R16G16B16A16_UNORM;
        case 110: return DXGI_FORMAT_R16G16B16A16_SNORM;
        case 111: return DXGI_FORMAT_R16_FLOAT;
        case 112: return DXGI_FORMAT_R16G16_FLOAT;
        case 113: return DXGI_FORMAT_R16G16B16A16_FLOAT;
        case 114: return DXGI_FORMAT_R32_FLOAT;
        case 115: return DXGI_FORMAT_R32G32_FLOAT;
        case 116: return DXGI_FORMAT_R32G32B32A32_FLOAT;
        }
    } else if (arPixelFormat.flags & 0x20000) {
        return DXGI_FORMAT_R8_UNORM;
    }
    return DXGI_FORMAT_UNKNOWN;
}
}   // namespace ns_BSGraphics_GetDXGIFormat
#pragma pop_macro("FOUR_CC")

// @f4 0x141d36c10  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:556
namespace ns_BSGraphics_GetSurfaceInfo {
namespace BSGraphics
{
unsigned int BitsPerPixel(DXGI_FORMAT aeFormat);

// src: PC_PDB_2019 0x141d36c10
void GetSurfaceInfo(unsigned int auiWidth, unsigned int auiHeight, DXGI_FORMAT aeFormat, unsigned int* apNumBytesOut, unsigned int* apRowBytesOut)
{
    unsigned int numBytes = 0;
    unsigned int rowBytes = 0;
    unsigned int numRows = 0;

    bool bc = false;
    bool packed = false;
    unsigned int bcnumBytesPerBlock;
    switch (aeFormat)
    {
    case DXGI_FORMAT_BC1_TYPELESS:
    case DXGI_FORMAT_BC1_UNORM:
    case DXGI_FORMAT_BC1_UNORM_SRGB:
    case DXGI_FORMAT_BC4_TYPELESS:
    case DXGI_FORMAT_BC4_UNORM:
    case DXGI_FORMAT_BC4_SNORM:
        bc = true;
        bcnumBytesPerBlock = 8;
        break;
    case DXGI_FORMAT_BC2_TYPELESS:
    case DXGI_FORMAT_BC2_UNORM:
    case DXGI_FORMAT_BC2_UNORM_SRGB:
    case DXGI_FORMAT_BC3_TYPELESS:
    case DXGI_FORMAT_BC3_UNORM:
    case DXGI_FORMAT_BC3_UNORM_SRGB:
    case DXGI_FORMAT_BC5_TYPELESS:
    case DXGI_FORMAT_BC5_UNORM:
    case DXGI_FORMAT_BC5_SNORM:
    case DXGI_FORMAT_BC6H_TYPELESS:
    case DXGI_FORMAT_BC6H_UF16:
    case DXGI_FORMAT_BC6H_SF16:
    case DXGI_FORMAT_BC7_TYPELESS:
    case DXGI_FORMAT_BC7_UNORM:
    case DXGI_FORMAT_BC7_UNORM_SRGB:
        bc = true;
        bcnumBytesPerBlock = 16;
        break;
    case DXGI_FORMAT_R8G8_B8G8_UNORM:
    case DXGI_FORMAT_G8R8_G8B8_UNORM:
        packed = true;
        break;
    }

    if (bc)
    {
        unsigned int numBlocksWide = 0;
        if (auiWidth > 0)
        {
            numBlocksWide = (auiWidth + 3) / 4;
            if (numBlocksWide < 1)
                numBlocksWide = 1;
        }
        unsigned int numBlocksHigh = 0;
        if (auiHeight > 0)
        {
            numBlocksHigh = (auiHeight + 3) / 4;
            if (numBlocksHigh < 1)
                numBlocksHigh = 1;
        }
        rowBytes = numBlocksWide * bcnumBytesPerBlock;
        numRows = numBlocksHigh;
    }
    else if (packed)
    {
        rowBytes = ((auiWidth + 1) >> 1) * 4;
        numRows = auiHeight;
    }
    else
    {
        unsigned int bpp = BitsPerPixel(aeFormat);
        rowBytes = (auiWidth * bpp + 7) / 8;
        numRows = auiHeight;
    }

    numBytes = rowBytes * numRows;
    *apNumBytesOut = numBytes;
    *apRowBytesOut = rowBytes;
}
}
}   // namespace ns_BSGraphics_GetSurfaceInfo

// @f4 0x141d36d00  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:634
namespace ns_BSGraphics_FillInitData {
// stand-in: the texture description stored with a texture archive record
struct TextureHeader {
    uint16_t height;
    uint16_t width;
    uint8_t mipCount;
    uint8_t format;     // DXGI_FORMAT
    uint8_t flags;      // bit 0: cube map
};

// stand-in: same layout as D3D11_SUBRESOURCE_DATA
struct D3D11_SUBRESOURCE_DATA {
    const void* pSysMem;
    uint32_t SysMemPitch;
    uint32_t SysMemSlicePitch;
};

uint32_t BSGraphics_BitsPerPixel(uint32_t format);

// fills one subresource record per face and mip level, starting at the given mip level
void BSGraphics_FillInitData(const TextureHeader* aHeader, uint32_t auiSkippedMips, const uint8_t* apBuffer, uint32_t auiBufferSize, D3D11_SUBRESOURCE_DATA* apInitData)
{
    uint32_t width = aHeader->width >> auiSkippedMips;
    uint32_t height = aHeader->height >> auiSkippedMips;
    uint32_t arraySize = (aHeader->flags & 1) ? 6 : 1;
    uint32_t mipCount = aHeader->mipCount - auiSkippedMips;
    const uint8_t* end = apBuffer + auiBufferSize;
    const uint8_t* srcBits = apBuffer;
    uint32_t index = 0;
    for (uint32_t j = 0; j < arraySize; j++) {
        uint32_t w = width;
        uint32_t h = height;
        for (uint32_t i = 0; i < mipCount; i++) {
            uint32_t bytesPerBlock = 0;
            bool packed = false;
            switch (aHeader->format) {
            case 70: case 71: case 72:  // BC1
            case 79: case 80: case 81:  // BC4
                bytesPerBlock = 8;
                break;
            case 73: case 74: case 75:  // BC2
            case 76: case 77: case 78:  // BC3
            case 82: case 83: case 84:  // BC5
            case 94: case 95: case 96:  // BC6H
            case 97: case 98: case 99:  // BC7
                bytesPerBlock = 16;
                break;
            case 68: case 69:           // R8G8_B8G8, G8R8_G8B8
                packed = true;
                break;
            }
            uint32_t rowBytes;
            uint32_t numRows;
            if (bytesPerBlock) {
                uint32_t blocksWide = 0;
                if (w > 0)
                    blocksWide = (w + 3) / 4 < 1 ? 1 : (w + 3) / 4;
                uint32_t blocksHigh = 0;
                if (h > 0)
                    blocksHigh = (h + 3) / 4 < 1 ? 1 : (h + 3) / 4;
                rowBytes = blocksWide * bytesPerBlock;
                numRows = blocksHigh;
            } else if (packed) {
                rowBytes = ((w + 1) >> 1) * 4;
                numRows = h;
            } else {
                rowBytes = (w * BSGraphics_BitsPerPixel(aHeader->format) + 7) / 8;
                numRows = h;
            }
            uint32_t numBytes = rowBytes * numRows;
            apInitData[index].pSysMem = srcBits;
            apInitData[index].SysMemPitch = rowBytes;
            apInitData[index].SysMemSlicePitch = numBytes;
            index++;
            srcBits = srcBits + numBytes <= end ? srcBits + numBytes : apBuffer;
            w >>= 1;
            if (w == 0)
                w = 1;
            h >>= 1;
            if (h == 0)
                h = 1;
        }
    }
}
}   // namespace ns_BSGraphics_FillInitData

// @f4 0x141d36f10  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:686
namespace ns_BSGraphics_CreateTexture {
struct NodePool;

// Owner of the node pool.
struct PoolOwner
{
    uint8_t pad00[0x90];
    NodePool* pool;  // 0x90
};

// Global system state; the pool owner sits at 0x08.
struct SystemState
{
    void* unk00;
    PoolOwner* owner;  // 0x08
};

extern SystemState* BSGraphics_pData;
extern uint32_t BSGraphics_gState_uiFrameCount;

void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_64_BSGraphics(NodePool* pool);
uint8_t BSGraphics_MakeSRGB(uint8_t flags);

// Key a node is created for.
struct TextureHeader
{
    uint32_t id;
    uint8_t type;      // 0x04
    uint8_t flags;     // 0x05
    uint8_t extra;     // 0x06
    uint8_t pending;   // 0x07

    TextureHeader() : id(0), type(0), flags(0), extra(0), pending(0) {}
};

// Pooled node.
struct Texture
{
    Texture* next;
    Texture* previous;   // 0x08
    uint64_t data10;
    uint64_t data18;
    uint64_t data20;
    TextureHeader key;      // 0x28
    uint32_t count30;
    uint32_t state;   // 0x34
    uint32_t serial;  // 0x38
    union
    {
        uint32_t status;  // 0x3c
        struct
        {
            uint8_t active;  // 0x3c
            uint8_t type;    // 0x3d
        };
    };

    Texture()
        : next(0), previous(0), data10(0), data18(0), data20(0), key(), count30(0), state(0), serial(BSGraphics_gState_uiFrameCount), status(0)
    {
    }
};

// Creates a node from the pool for the key, optionally adjusting its flags.
Texture* BSGraphics_CreateTexture(const TextureHeader* arHeader, bool abForceSRGB)
{
    void* memory = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_64_BSGraphics(BSGraphics_pData->owner->pool);
    Texture* node = memory ? new (memory) Texture() : 0;
    node->state = 1;
    node->active = NVAPI_INACTIVE;
    node->type = arHeader->type;
    node->key = *arHeader;
    node->key.pending = 0;
    if (abForceSRGB)
        node->key.flags = BSGraphics_MakeSRGB(node->key.flags);
    node->previous = 0;
    node->next = 0;
    return node;
}
}   // namespace ns_BSGraphics_CreateTexture

// @f4 0x141d36fd0  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:713
namespace ns_BSGraphics_RegisterD3DTexture {
extern long BSGraphics_uiTotalTextureCount;
extern uint64_t BSGraphics_uiTotalTextureMemory;

struct D3D11_TEXTURE2D_DESC {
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

struct ID3D11Texture2D {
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
    virtual void GetDesc(D3D11_TEXTURE2D_DESC* pDesc);
};

namespace BSGraphics {

struct TextureHeader {
    uint16_t usHeight;
    uint16_t usWidth;
    uint8_t ucMipLevels;
    uint8_t ucFormat;
    bool bCubeMap;
    uint8_t ucTileMode;
};

void GetMipSizes(unsigned int* apMipSizes, const TextureHeader& aHeader);

// src: PDB signature
void RegisterD3DTexture(ID3D11Texture2D* apTexture) {
    D3D11_TEXTURE2D_DESC desc;
    TextureHeader header;
    unsigned int uimipSizes[20];

    _InterlockedIncrement(&BSGraphics_uiTotalTextureCount);

    apTexture->GetDesc(&desc);

    header.usWidth = static_cast<uint16_t>(desc.Width);
    uint8_t ucMipLevels = static_cast<uint8_t>(desc.MipLevels);
    header.usHeight = static_cast<uint16_t>(desc.Height);
    header.ucMipLevels = ucMipLevels;
    header.bCubeMap = false;
    header.ucTileMode = 0;
    header.ucFormat = static_cast<uint8_t>(desc.Format);

    GetMipSizes(uimipSizes, header);

    uint32_t uiTotalSize = 0;
    for (uint32_t i = 0; i < ucMipLevels; ++i) {
        uiTotalSize += uimipSizes[i];
    }

    BSGraphics_uiTotalTextureMemory += desc.ArraySize * uiTotalSize;
}

}
}   // namespace ns_BSGraphics_RegisterD3DTexture

// @f4 0x141d370b0  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:733
namespace ns_BSGraphics_UnregisterD3DTexture {
struct ID3D11Texture2D;
struct D3D11_TEXTURE2D_DESC {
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
struct ID3D11Texture2D {
    virtual void* QueryInterface(); virtual void* AddRef(); virtual void* Release(); virtual void* GetDevice();
    virtual void* GetPrivateData(); virtual void* SetPrivateData(); virtual void* SetPrivateDataInterface(); virtual void* GetType();
    virtual void* SetEvictionPriority();
    virtual void* GetEvictionPriority();
    virtual void GetDesc(D3D11_TEXTURE2D_DESC* desc);
};

namespace BSGraphics {
void UnregisterD3DTexture(ID3D11Texture2D* apTexture);
struct TextureHeader {
    uint16_t height;
    uint16_t width;
    uint8_t mipCount;
    uint8_t format;
    uint8_t flagsLo;
    uint8_t flagsHi;
};
void GetMipSizes(uint32_t* sizes, const TextureHeader& header);
}

extern volatile long BSGraphics_uiTotalTextureCount;
extern uint64_t BSGraphics_uiTotalTextureMemory;

// src: PC_PDB_2019 0x141d370b0
void BSGraphics::UnregisterD3DTexture(ID3D11Texture2D* apTexture)
{
    _InterlockedDecrement(&BSGraphics_uiTotalTextureCount);
    D3D11_TEXTURE2D_DESC desc;
    apTexture->GetDesc(&desc);
    TextureHeader header;
    header.width = (uint16_t)desc.Width;
    header.height = (uint16_t)desc.Height;
    uint8_t mipCount = (uint8_t)desc.MipLevels;
    header.mipCount = mipCount;
    header.flagsLo = 0;
    header.flagsHi = 0;
    header.format = (uint8_t)desc.Format;
    uint32_t uimipSizes[20];
    GetMipSizes(uimipSizes, header);
    uint32_t total = 0;
    for (uint32_t i = 0; i < (uint32_t)mipCount; i++)
        total += uimipSizes[i];
    BSGraphics_uiTotalTextureMemory -= total * desc.ArraySize;
}
}   // namespace ns_BSGraphics_UnregisterD3DTexture

// @f4 0x141d37190  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:753
namespace ns_BSGraphics_LoadTextureData {
struct IUnknown {
  virtual long QueryInterface(const void *iid, void **object) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct ID3D11Texture2D : IUnknown {};
struct ID3D11ShaderResourceView : IUnknown {};
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN };
enum D3D11_USAGE { D3D11_USAGE_DEFAULT };
enum {
  D3D11_BIND_SHADER_RESOURCE = 8,
  D3D11_RESOURCE_MISC_TEXTURECUBE = 4,
  D3D11_SRV_DIMENSION_TEXTURE2D = 4,
  D3D11_SRV_DIMENSION_TEXTURECUBE = 9
};
struct D3D11_TEXTURE2D_DESC {
  unsigned Width, Height, MipLevels, ArraySize;
  DXGI_FORMAT Format;
  struct {
    unsigned Count, Quality;
  } SampleDesc;
  D3D11_USAGE Usage;
  unsigned BindFlags, CPUAccessFlags, MiscFlags;
};
struct D3D11_SUBRESOURCE_DATA {
  const void *pSysMem;
  unsigned SysMemPitch, SysMemSlicePitch;
};
struct D3D11_SHADER_RESOURCE_VIEW_DESC {
  DXGI_FORMAT Format;
  unsigned ViewDimension;
  unsigned MostDetailedMip, MipLevels;
  unsigned FirstArraySlice, ArraySize;
};
struct ID3D11Device {
  struct Methods {
    void *earlierMethods[5];
    long (*CreateTexture2D)(ID3D11Device *, const D3D11_TEXTURE2D_DESC *,
                            const D3D11_SUBRESOURCE_DATA *, ID3D11Texture2D **);
    void *CreateTexture3D;
    long (*CreateShaderResourceView)(ID3D11Device *, ID3D11Texture2D *,
                                     const D3D11_SHADER_RESOURCE_VIEW_DESC *,
                                     ID3D11ShaderResourceView **);
  } *methods;
};
struct DeviceContext {
  struct Methods {
    void *earlierMethods[46];
    void (*CopySubresourceRegion)(DeviceContext *, ID3D11Texture2D *, unsigned,
                                  unsigned, unsigned, unsigned,
                                  ID3D11Texture2D *, unsigned, const void *);
  } *methods;
};

struct BSD3DResourceCreator;
namespace BSGraphics {
class Texture {
public:
  struct TextureHeader {
    unsigned short height, width;
    unsigned char levels, format, flags, tilemode;
  };
  ID3D11ShaderResourceView *view;
  ID3D11Texture2D *texture;
  ID3D11Texture2D *unorderedView;
  void *data;
  void *stream;
  TextureHeader header;
  unsigned flags, refCount;
  unsigned frame;
  unsigned char state, firstMip, extraState1, extraState2;
};
struct Renderer {
  void Lock();
  void Unlock();
};
} // namespace BSGraphics
struct BSD3DResourceCreator {};
struct RendererData {
  void *pShadowState;
  BSD3DResourceCreator *D3DResourceCreator;
};
struct TextureCreationRequest {
  BSGraphics::Texture *apTexture;
  const D3D11_SUBRESOURCE_DATA *apInitData;
  const D3D11_TEXTURE2D_DESC *apDesc;
};

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern ID3D11Device *BSGraphics_pDevice;
extern RendererData *BSGraphics_pData;
extern unsigned char BSGraphics_gState_ImmediateTextureLoads;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;

extern void BSGraphics_GetMipSizes(unsigned int *apOutSizes,
                          const BSGraphics::Texture::TextureHeader &aHeader);
extern void BSGraphics_FillInitData(const BSGraphics::Texture::TextureHeader &aHeader,
                          unsigned int auiSkippedMips, char const *apBuffer,
                          unsigned int auiBufferSize,
                          D3D11_SUBRESOURCE_DATA *apInitData);
extern void BSGraphics_RegisterD3DTexture(ID3D11Texture2D *apTexture);
extern void BSGraphics_UnregisterD3DTexture(ID3D11Texture2D *apTexture);
extern void BSD3DResourceCreator_AddDeferredTextureCopy(BSD3DResourceCreator *self,
                          BSGraphics::Texture *apTexture,
                          unsigned int aDegradeLevel,
                          D3D11_SUBRESOURCE_DATA *apSubResourceData);
extern void BSD3DResourceCreator_AddTextureToCreate(BSD3DResourceCreator *self,
                          const TextureCreationRequest &arRequest);
extern void BSD3DResourceCreator_AddSRVToCreate_Texture(BSD3DResourceCreator *self,
                          BSGraphics::Texture *__restrict apTexture);
extern void BSGraphics_WaitTextureUntilReady(const BSGraphics::Texture *apTexture);

namespace BSGraphics {
// src: PC_PDB_2019 0x141d37190
void LoadTextureData(Texture *apTexture, const char *apData,
                     unsigned int auiDataSize, unsigned int auiFirstMip) {
  unsigned int uimipsize[100];
  D3D11_SUBRESOURCE_DATA srd[100];
  D3D11_TEXTURE2D_DESC desc;
  BSGraphics_GetMipSizes(uimipsize, apTexture->header);
  unsigned int offset = 0;
  for (unsigned int i = 0; i < auiFirstMip; ++i)
    offset += uimipsize[i];
  BSGraphics_FillInitData(apTexture->header, auiFirstMip, apData + offset,
                auiDataSize - offset, srd);
  if (BSGraphics_gState_ImmediateTextureLoads) {
    ID3D11Texture2D *pnewtex;
    ID3D11ShaderResourceView *pnewsrv;
    desc.Width = apTexture->header.width >> auiFirstMip;
    desc.Height = apTexture->header.height >> auiFirstMip;
    desc.MipLevels = apTexture->header.levels - auiFirstMip;
    desc.ArraySize = (apTexture->header.flags & 1) ? 6 : 1;
    desc.Format = (DXGI_FORMAT)apTexture->header.format;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = (apTexture->header.flags & 1) ? D3D11_RESOURCE_MISC_TEXTURECUBE : 0;
    pnewtex = 0;
    BSGraphics_pDevice->methods->CreateTexture2D(BSGraphics_pDevice, &desc, srd, &pnewtex);
    if (pnewtex) {
      BSGraphics_RegisterD3DTexture(pnewtex);
      D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc = {};
      SRVDesc.Format = desc.Format;
      SRVDesc.ViewDimension = desc.MiscFlags ? D3D11_SRV_DIMENSION_TEXTURECUBE
                                             : D3D11_SRV_DIMENSION_TEXTURE2D;
      SRVDesc.MipLevels = desc.MipLevels;
      BSGraphics_pDevice->methods->CreateShaderResourceView(BSGraphics_pDevice, pnewtex,
                                                       &SRVDesc, &pnewsrv);
      if (apTexture->firstMip < apTexture->header.levels) {
        BSGraphics_gRenderer.Lock();
        unsigned int oldMip = apTexture->firstMip;
        for (unsigned int i = oldMip; i < apTexture->header.levels; ++i)
          BSGraphics_pContext->methods->CopySubresourceRegion(
              BSGraphics_pContext, pnewtex, i - auiFirstMip, 0, 0, 0,
              apTexture->texture, i - oldMip, 0);
        BSGraphics_gRenderer.Unlock();
      }
      if (apTexture->texture) {
        BSGraphics_UnregisterD3DTexture(apTexture->texture);
        apTexture->texture->Release();
      }
      if (apTexture->view) {
        apTexture->view->Release();
        apTexture->view = 0;
      }
      apTexture->texture = pnewtex;
      apTexture->firstMip = auiFirstMip;
      apTexture->view = pnewsrv;
    }
  } else {
    if (apTexture->texture) {
      BSD3DResourceCreator_AddDeferredTextureCopy(BSGraphics_pData->D3DResourceCreator, apTexture, auiFirstMip,
                    srd);
      apTexture->extraState2 &= 2;
    } else {
      apTexture->firstMip = auiFirstMip;
      desc.Width = apTexture->header.width >> auiFirstMip;
      desc.Height = apTexture->header.height >> auiFirstMip;
      desc.MipLevels = apTexture->header.levels - auiFirstMip;
      desc.ArraySize = (apTexture->header.flags & 1) ? 6 : 1;
      desc.Format = (DXGI_FORMAT)apTexture->header.format;
      desc.SampleDesc.Count = 1;
      desc.SampleDesc.Quality = 0;
      desc.Usage = D3D11_USAGE_DEFAULT;
      desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
      desc.CPUAccessFlags = 0;
      desc.MiscFlags = (apTexture->header.flags & 1) ? D3D11_RESOURCE_MISC_TEXTURECUBE : 0;
      TextureCreationRequest request = {apTexture, srd, &desc};
      BSD3DResourceCreator_AddTextureToCreate(BSGraphics_pData->D3DResourceCreator, request);
      BSD3DResourceCreator_AddSRVToCreate_Texture(BSGraphics_pData->D3DResourceCreator, apTexture);
    }
    BSGraphics_WaitTextureUntilReady(apTexture);
  }
}
} // namespace BSGraphics
}   // namespace ns_BSGraphics_LoadTextureData

// @f4 0x141d37520  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:864
namespace ns_BSGraphics_LoadTextureDataToArraySlice {
enum TextureFormat {
  format_R8G8_B8G8_UNORM = 68,
  format_G8R8_G8B8_UNORM,
  format_BC1_TYPELESS,
  format_BC1_UNORM,
  format_BC1_UNORM_SRGB,
  format_BC2_TYPELESS,
  format_BC2_UNORM,
  format_BC2_UNORM_SRGB,
  format_BC3_TYPELESS,
  format_BC3_UNORM,
  format_BC3_UNORM_SRGB,
  format_BC4_TYPELESS,
  format_BC4_UNORM,
  format_BC4_SNORM,
  format_BC5_TYPELESS,
  format_BC5_UNORM,
  format_BC5_SNORM,
  format_BC6H_TYPELESS = 94,
  format_BC6H_UF16,
  format_BC6H_SF16,
  format_BC7_TYPELESS,
  format_BC7_UNORM,
  format_BC7_UNORM_SRGB
};

struct TextureDesc {
  unsigned width, height, mips, layers;
  TextureFormat format;
  unsigned samples, quality;
  unsigned usage, bindings, cpuAccess, misc;
};
struct Texture;
struct TextureMethods {
  void *resourceMethods[10];
  void (*getDesc)(Texture *, TextureDesc *);
};
struct Texture {
  TextureMethods *methods;
};
struct RenderTexture {
  void *owner;
  Texture *resource;
};
struct DeviceContext;
struct ContextMethods {
  void *beforeUpdate[48];
  void (*update)(DeviceContext *, Texture *, unsigned, const void *,
                 const void *, unsigned, unsigned);
};
struct DeviceContext {
  ContextMethods *methods;
};
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
struct Renderer {
  void Lock();
  void Unlock();
};
extern Renderer BSGraphics_gRenderer;
extern unsigned BSGraphics_BitsPerPixel(unsigned);
static inline unsigned blockCount(unsigned extent) {
  unsigned n = (extent + 3) / 4;
  return n < 1 ? 1 : n;
}
static inline void surfaceSize(unsigned width, unsigned height,
                               TextureFormat format, unsigned &pitch,
                               unsigned &bytes) {
  bool bc = false, packed = false;
  unsigned block = 0;
  switch (format) {
  case format_BC1_TYPELESS:
  case format_BC1_UNORM:
  case format_BC1_UNORM_SRGB:
  case format_BC4_TYPELESS:
  case format_BC4_UNORM:
  case format_BC4_SNORM:
    bc = true;
    block = 8;
    break;
  case format_BC2_TYPELESS:
  case format_BC2_UNORM:
  case format_BC2_UNORM_SRGB:
  case format_BC3_TYPELESS:
  case format_BC3_UNORM:
  case format_BC3_UNORM_SRGB:
  case format_BC5_TYPELESS:
  case format_BC5_UNORM:
  case format_BC5_SNORM:
  case format_BC6H_TYPELESS:
  case format_BC6H_UF16:
  case format_BC6H_SF16:
  case format_BC7_TYPELESS:
  case format_BC7_UNORM:
  case format_BC7_UNORM_SRGB:
    bc = true;
    block = 16;
    break;
  case format_R8G8_B8G8_UNORM:
  case format_G8R8_G8B8_UNORM:
    packed = true;
    break;
  }
  unsigned rowBytes = 0, rows = 0;
  if (bc) {
    unsigned blocksWide = 0;
    if (width > 0)
      blocksWide = blockCount(width);
    unsigned blocksHigh = 0;
    if (height > 0)
      blocksHigh = blockCount(height);
    rowBytes = blocksWide * block;
    rows = blocksHigh;
  } else if (packed) {
    rowBytes = ((width + 1) >> 1) * 4;
    rows = height;
  } else {
    rowBytes = (width * BSGraphics_BitsPerPixel(format) + 7) / 8;
    rows = height;
  }
  bytes = rowBytes * rows;
  pitch = rowBytes;
}
bool BSGraphics_LoadTextureDataToArraySlice(RenderTexture *apTexture, const unsigned char *apData,
                   unsigned auiBufferSize, unsigned auiSlice) {
  Texture *texture = apTexture->resource;
  TextureDesc tdesc;
  texture->methods->getDesc(texture, &tdesc);
  unsigned subresource = tdesc.mips * auiSlice;
  unsigned faces = (tdesc.misc & 4) ? 6 : 1;
  unsigned consumed = 0;
  const unsigned char *cursor = apData;
  BSGraphics_gRenderer.Lock();
  for (unsigned face = 0; face < faces; ++face) {
    unsigned width = tdesc.width, height = tdesc.height;
    for (unsigned mip = 0; mip < tdesc.mips; ++mip, ++subresource) {
      unsigned pitch, bytes;
      surfaceSize(width == 0 ? 1u : width, height == 0 ? 1u : height,
                  tdesc.format, pitch, bytes);
      BSGraphics_pContext->methods->update(BSGraphics_pContext, texture, subresource, 0,
                                     cursor, pitch, 0);
      consumed += bytes;
      if (consumed >= auiBufferSize) {
        cursor = apData;
        consumed = 0;
      }
      cursor += bytes;

      width >>= 1;
      height >>= 1;
    }
  }
  BSGraphics_gRenderer.Unlock();
  return true;
}
}   // namespace ns_BSGraphics_LoadTextureDataToArraySlice

// @f4 0x141d377a0  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:901
namespace ns_BSGraphics_CreateLooseDDSTexture {
// The resource system's binary stream, as far as this function needs it (PC_PDB_2019: BSResourceNiBinaryStream is
// 48 bytes, NiBinaryStream at 0, then spStream (16), pBuffer (24), uiStreamPos (32) and eLastError (40)).
class NiBinaryStream
{
public:
    // What GetBufferInfo reports about a stream (48 bytes).
    struct BufferInfo
    {
        void* pExternalBuffer;    // 0: null unless the whole stream sits in one external buffer
        uint64_t uiTotalSize;     // 8: size of the stream
        void* pBuffer;            // 0x10: the locked read buffer
        uint64_t uiBufferSize;    // 0x18: its size
        uint64_t uiStreamPos;     // 0x20: stream position the buffer starts at
        uint64_t unk28;           // 0x28: meaning unknown
    };

    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(int64_t aiOffset);
    virtual uint64_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& arInfo);
    virtual uint64_t Read(void* apBuffer, uint64_t auiSize);

    uint64_t m_uiAbsoluteCurrentPos;    // 8: running total of the bytes Read() handed out
};

class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    void* spStream;        // 16: BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
    void* pBuffer;         // 24: BSResourceNiBinaryStream::BufferType*
    uint64_t uiStreamPos;  // 32
    int32_t eLastError;    // 40: BSResource::ErrorCode
};

// The serialized DDS file: the four-byte magic, then the header.
struct DdsPixelFormat
{
    uint32_t dwSize;          // 0x4c
    uint32_t dwFlags;         // 0x50
    uint32_t dwFourCC;        // 0x54
    uint32_t dwRGBBitCount;   // 0x58
    uint32_t dwRBitMask;      // 0x5c
    uint32_t dwGBitMask;      // 0x60
    uint32_t dwBBitMask;      // 0x64
    uint32_t dwABitMask;      // 0x68
};

struct DdsHeader
{
    uint32_t dwSize;               // 0x04
    uint32_t dwFlags;              // 0x08
    uint32_t dwHeight;             // 0x0c
    uint32_t dwWidth;              // 0x10
    uint32_t dwPitchOrLinearSize;  // 0x14
    uint32_t dwDepth;              // 0x18
    uint32_t dwMipMapCount;        // 0x1c
    uint32_t dwReserved1[11];      // 0x20
    DdsPixelFormat ddspf;          // 0x4c
    uint32_t dwCaps;               // 0x6c
    uint32_t dwCaps2;              // 0x70
    uint32_t dwCaps3;              // 0x74
    uint32_t dwCaps4;              // 0x78
    uint32_t dwReserved2;          // 0x7c
};

// Follows the header when the pixel format's fourCC is 'DX10'.
struct DdsHeaderDx10
{
    DXGI_FORMAT dxgiFormat;      // 0x80
    uint32_t resourceDimension;  // 0x84
    uint32_t miscFlag;           // 0x88
    uint32_t arraySize;          // 0x8c
    uint32_t miscFlags2;         // 0x90
};

struct DdsFile
{
    uint32_t magic;      // 0
    DdsHeader header;    // 4
};

const uint32_t DDPF_FOURCC = 0x4;
const uint32_t DDSCAPS2_CUBEMAP = 0x200;
const uint32_t DDS_FOURCC_DX10 = 0x30315844;

struct ID3D11ShaderResourceView;
struct ID3D11Texture2D;
struct ID3D11UnorderedAccessView;


namespace BSGraphics
{
    struct TextureHeader
    {
        uint16_t usHeight;      // 0
        uint16_t usWidth;       // 2
        uint8_t uiMipLevels;    // 4
        uint8_t eFormat;        // 5: DXGI_FORMAT
        uint8_t bCube;          // 6
        uint8_t unk07;          // 7: meaning unknown
    };

    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;           // 0
        ID3D11Texture2D* pTexture2D;                 // 8
        ID3D11UnorderedAccessView* pUAView;          // 16
        class TextureStreamData* pStreamData;        // 24
        class BSEventFlag* pRequestEventToWait;      // 32
        TextureHeader Header;                        // 40
        BSTAtomicValue<unsigned int> PendingRequests;// 48
        uint32_t uiRefCount;                         // 52
        uint32_t uiCreationFrame;                    // 56
        uint8_t uiMinLOD;                            // 60
        uint8_t uiDegradeLevel;                      // 61
        uint8_t usDesiredDegradeLevel;               // 62
        uint8_t usFlags;                             // 63
    };

    Texture* CreateTexture(const TextureHeader& arHeader, bool abForceSRGB);
    void LoadTextureData(Texture* apTexture, const char* apData, unsigned int auiSize, unsigned int auiFlags);
    Texture* CreateLooseDDSTexture(BSResourceNiBinaryStream* apStream, bool abForceSRGB, bool aAllowDegrade);
}

DXGI_FORMAT GetDdsDxgiFormat(const DdsPixelFormat& arFormat);

// Reads a whole DDS file from the stream, makes a texture from its header and queues the texel data for upload.
// A texture of at least 256x256 may be degraded when aAllowDegrade is set.
// src: PC_PDB_2019 0x141d377a0
BSGraphics::Texture* BSGraphics::CreateLooseDDSTexture(BSResourceNiBinaryStream* apStream, bool abForceSRGB, bool aAllowDegrade)
{
    NiBinaryStream::BufferInfo kfileinfo;
    kfileinfo.pExternalBuffer = nullptr;
    kfileinfo.uiTotalSize = 0;
    kfileinfo.pBuffer = nullptr;
    kfileinfo.uiBufferSize = 0;
    kfileinfo.uiStreamPos = 0;
    kfileinfo.unk28 = 0;
    apStream->GetBufferInfo(kfileinfo);

    uint32_t uiTotalSize = static_cast<uint32_t>(kfileinfo.uiTotalSize);
    Texture* pResult = nullptr;    // Q14: shares the zero of the buffer info.
    if (uiTotalSize)
    {
        // Q14: the file buffer never overlaps the local texture header, and __restrict says so; with it the
        // mip-count load is hoisted up to the width load.
        DdsFile* __restrict pFile = static_cast<DdsFile*>(MemoryManager::Instance().Allocate(uiTotalSize, 0, false));
        apStream->m_uiAbsoluteCurrentPos += apStream->Read(pFile, uiTotalSize);

        const DdsPixelFormat& pixelFormat = pFile->header.ddspf;
        const bool bDX10 = (pixelFormat.dwFlags & DDPF_FOURCC) != 0 && pixelFormat.dwFourCC == DDS_FOURCC_DX10;
        const char* pFileBytes = reinterpret_cast<const char*>(pFile);
        const DdsHeaderDx10* pDx10Header = bDX10 ? reinterpret_cast<const DdsHeaderDx10*>(pFileBytes + sizeof(DdsFile)) : nullptr;
        const uint32_t uiDataOffset = sizeof(DdsFile) + (bDX10 ? sizeof(DdsHeaderDx10) : 0);
        const char* pTextureData = pFileBytes + uiDataOffset;
        const DXGI_FORMAT eFormat = pDx10Header ? pDx10Header->dxgiFormat : GetDdsDxgiFormat(pixelFormat);

        uint32_t uiDegrade = 1;
        TextureHeader header;
        header.usWidth = static_cast<uint16_t>(pFile->header.dwWidth);
        uint32_t uiMipCount = pFile->header.dwMipMapCount;
        header.usHeight = static_cast<uint16_t>(pFile->header.dwHeight);
        header.eFormat = static_cast<uint8_t>(eFormat);
        header.uiMipLevels = uiMipCount < 1 ? 1 : static_cast<uint8_t>(uiMipCount);
        header.bCube = (pFile->header.dwCaps2 & DDSCAPS2_CUBEMAP) != 0;
        header.unk07 = 0;

        Texture* pTexture = CreateTexture(header, abForceSRGB);
        if (pFile->header.dwWidth < 0x100 || pFile->header.dwHeight < 0x100 || !aAllowDegrade)
            uiDegrade = 0;
        pTexture->usFlags |= static_cast<uint8_t>(uiDegrade);

        LoadTextureData(pTexture, pTextureData, uiTotalSize - uiDataOffset, 0);
        MemoryManager::Instance().Deallocate(pFile, false);
        pResult = pTexture;
    }
    return pResult;
}
}   // namespace ns_BSGraphics_CreateLooseDDSTexture

// @f4 0x141d37990  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:1017
namespace ns_BSGraphics_InitImagespaceLUT {
namespace MemoryManager
{
class AutoScrapBuffer
{
public:
    AutoScrapBuffer(size_t aSize, size_t aAlignment);
    ~AutoScrapBuffer();

    void* m_pBuffer;
};
}

extern "C" void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_64_BSGraphics(void* aPool);

struct Texture
{
    void* spSRV;            // 0x00
    void* spResource;       // 0x08
    uint64_t a10;           // 0x10
    uint64_t a18;           // 0x18
    uint64_t a20;           // 0x20
    uint64_t a28;           // 0x28
    union
    {
        uint64_t a30;       // 0x30
        struct
        {
            uint32_t pad30; // 0x30
            uint32_t refCount;  // 0x34
        };
    };
    uint32_t format;        // 0x38
    union
    {
        uint32_t flags3c;   // 0x3c
        uint8_t byte3c;     // 0x3c
    };
};

extern "C"
{
    extern ID3D11Device* BSGraphics_pDevice;
    extern uint8_t* BSGraphics_pData;
    extern unsigned int BSGraphics_gState_uiFrameCount;
    extern Texture* BSGraphics_gState_pDefaultImagespaceLUT;
}

namespace BSGraphics
{
// src: PC_PDB_2019 0x141d37990
void InitImagespaceLUT()
{
    MemoryManager::AutoScrapBuffer buffer(0x4000, 8);

    uint8_t* pixels = (uint8_t*)buffer.m_pBuffer;
    uint32_t blue = 0;
    do
    {
        uint32_t green = 0;
        do
        {
            uint32_t red = 0;
            do
            {
                *pixels++ = (uint8_t)red;
                *pixels++ = (uint8_t)green;
                *pixels++ = (uint8_t)blue;
                *pixels++ = 0xff;
                red += 0x11;
            } while (red <= 0xff);
            green += 0x11;
        } while (green <= 0xff);
        blue += 0x11;
    } while (blue <= 0xff);

    D3D11_SUBRESOURCE_DATA srd;
    srd.pSysMem = buffer.m_pBuffer;
    srd.SysMemSlicePitch = 0x400;
    srd.SysMemPitch = 0x40;

    D3D11_TEXTURE3D_DESC desc;
    desc.Depth = 0x10;
    desc.Width = 0x10;
    desc.Height = 0x10;
    desc.MipLevels = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;

    ID3D11Texture3D* pD3DTex3D;
    BSGraphics_pDevice->CreateTexture3D(&desc, &srd, &pD3DTex3D);

    D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc = {};
    SRVDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    SRVDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE3D;
    SRVDesc.Texture3D.MipLevels = 1;

    void* pPool = *(void**)(*(uint8_t**)(BSGraphics_pData + 8) + 0x90);
    Texture* pTexture = (Texture*)BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_64_BSGraphics(pPool);
    if (pTexture)
    {
        pTexture->spSRV = 0;
        pTexture->spResource = 0;
        pTexture->a10 = 0;
        pTexture->a18 = 0;
        pTexture->a20 = 0;
        pTexture->a28 = 0;
        pTexture->a30 = 0;
        pTexture->format = BSGraphics_gState_uiFrameCount;
        pTexture->flags3c = 0;
    }
    else
    {
        pTexture = 0;
    }
    BSGraphics_gState_pDefaultImagespaceLUT = pTexture;
    BSGraphics_gState_pDefaultImagespaceLUT->refCount = 1;
    BSGraphics_gState_pDefaultImagespaceLUT->spResource = 0;
    BSGraphics_gState_pDefaultImagespaceLUT->byte3c = 0;

    BSGraphics_pDevice->CreateShaderResourceView(pD3DTex3D, &SRVDesc, (ID3D11ShaderResourceView**)BSGraphics_gState_pDefaultImagespaceLUT);
    pD3DTex3D->Release();
}
}
}   // namespace ns_BSGraphics_InitImagespaceLUT

// @f4 0x141d37b50  bsgraphics/win32/BSGraphicsRenderer_Resources.cpp:1078
namespace ns_BSGraphics_CreateStreamingDDSTexture {
namespace BSResource {
struct ID {
  unsigned file, ext, dir;
};
} // namespace BSResource
namespace BSGraphics {
struct TextureHeader {
  unsigned short height, width;
  unsigned char mipCount, format, flags, tiling;
};
class Texture {
public:
  char pad00[0x3f];
  unsigned char flags;
};
Texture *CreateTexture(const TextureHeader &arHeader, bool abForceSRGB);
} // namespace BSGraphics
namespace BSTextureStreamer {
struct ChunkDesc {
  unsigned __int64 offset;
  unsigned packedSize, size;
  unsigned short first, last;
  unsigned align;
};
struct TextureDescHeader {
  BSResource::ID id;
  unsigned char dataFileIndex, chunkCount;
  unsigned short chunkOffset;
};
template <class T> struct NativeDesc : TextureDescHeader {
  T header;
};
struct ChunkReadDesc {
  unsigned *pSizes;
  void *pBuffer;
  unsigned short chunkCount, dataFileIndex;
  unsigned short firstChunk, lastChunk;
};
} // namespace BSTextureStreamer
extern BSTextureStreamer::ChunkDesc *BSTextureStreamer_TextureDescHeader_QChunkA(const BSTextureStreamer::TextureDescHeader *self);
extern bool BSGraphics_bEnableDegrades;
extern __declspec(thread) unsigned BSGraphics_uiLODLevel;

namespace BSGraphics {
bool CreateStreamingDDSTexture(const BSTextureStreamer::NativeDesc<TextureHeader> &arInDesc, Texture **ppTexture,
                               bool abForceSRGB, BSTextureStreamer::ChunkReadDesc &arOutDesc, bool aAllowDegrade);
}

// src: PC_PDB_2019 0x141d37b50
bool BSGraphics::CreateStreamingDDSTexture(const BSTextureStreamer::NativeDesc<TextureHeader> &arInDesc,
                                           Texture **ppTexture, bool abForceSRGB,
                                           BSTextureStreamer::ChunkReadDesc &arOutDesc, bool aAllowDegrade) {
  TextureHeader desc = arInDesc.header;
  unsigned faces = (desc.flags & 1) ? 6 : 1;
  unsigned mipCount = desc.mipCount;
  Texture *pTexture = CreateTexture(arInDesc.header, abForceSRGB);
  unsigned count = arInDesc.chunkCount;
  const BSTextureStreamer::ChunkDesc *pChunks = BSTextureStreamer_TextureDescHeader_QChunkA(&arInDesc);
  unsigned *pSizes = arOutDesc.pSizes;
  for (unsigned i = 0; i < count; ++i)
    pSizes[i] = pChunks[i].size;
  arOutDesc.pBuffer = 0;
  arOutDesc.chunkCount = arInDesc.chunkCount;
  arOutDesc.dataFileIndex = arInDesc.dataFileIndex;
  if (arInDesc.chunkCount != 1 && BSGraphics_bEnableDegrades && (desc.height >= 0x200 || desc.width >= 0x200) &&
      mipCount != 1 && faces != 6 && aAllowDegrade) {
    unsigned last = arInDesc.chunkCount - 1;
    unsigned first = (last == 3) + 1;
    unsigned mip = BSTextureStreamer_TextureDescHeader_QChunkA(&arInDesc)[first].first;
    unsigned limit = BSGraphics_uiLODLevel;
    if (limit > mip && limit <= mipCount - 1)
      mip = limit;
    while (mip > BSTextureStreamer_TextureDescHeader_QChunkA(&arInDesc)[first].last && first <= last)
      ++first;
    if (first <= last)
      BSTextureStreamer_TextureDescHeader_QChunkA(&arInDesc);
    pTexture->flags |= 1;
    arOutDesc.firstChunk = first;
    arOutDesc.lastChunk = last;
  } else {
    arOutDesc.firstChunk = 0;
    arOutDesc.lastChunk = arInDesc.chunkCount - 1;
  }
  *ppTexture = pTexture;
  return true;
}
}   // namespace ns_BSGraphics_CreateStreamingDDSTexture

// @f4 0x141d37d40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSGraphicsRenderer_Resources_lambda_bc2b3904_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSGraphicsRenderer_Resources_lambda_bc2b3904_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSGraphicsRenderer_Resources_lambda_bc2b3904_operator_call

// @f4 0x141d37dd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSGraphicsRenderer_Resources_lambda_1191c119_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSGraphicsRenderer_Resources_lambda_1191c119_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSGraphicsRenderer_Resources_lambda_1191c119_operator_call

// @f4 0x141d37e20  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSGraphicsRenderer_Resources_lambda_1191c119_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSTextureDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x141d37ee0  bsgraphics/win32/directxtex/directxtex.inl:109
namespace ns_DirectX_IsSRGB {
// True for the value kinds 29, 72, 75, 78, 91, 93 and 99. Real name and enum unknown.

bool DirectX_IsSRGB(int32_t fmt)
{
    switch (fmt) {
    case 29:
    case 72:
    case 75:
    case 78:
    case 91:
    case 93:
    case 99:
        return true;
    default:
        return false;
    }
}
}   // namespace ns_DirectX_IsSRGB

// @f4 0x141d37f60  bsgraphics/BSGraphicsState.h:152
// movzx eax, byte ptr [rcx + 0x3b1]. // src: reasoned name

unsigned char BSGraphics_State_QImmediateTextureLoads(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x3b1);
}

// @f4 0x141d37f70  bsgraphics/win32/BSD3DResourceCreator.h:177
void BSD3DResourceCreator_TextureCreationRequest_Setup(uint64_t *destination, uint64_t first, uint64_t second,
                   uint64_t third) {
  destination[0] = first;
  destination[1] = second;
  destination[2] = third;
}
