// Functions of bsgraphics/BSGraphicsRenderer_Common in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "Setting.h"
#include <stdlib.h>
#include "BSTArray.h"
#include "shared/SettingLifetime.h"

// @f4 0x141d35700  bsgraphics/BSGraphicsRenderer_Common.cpp:107
// src: intrusive handle reassignment in the Fallout 4 engine.  The holder at the
// second argument keeps a ref-counted pointer at offset 8; replacing it retains
// the incoming pointer before releasing the old one.
void BSGraphics_Renderer_IncRef_VertexBuffer(void* owner, void* ptr);
void BSGraphics_Renderer_DecRef_VertexBuffer(void* owner, void* ptr);

struct RefCountedHolder
{
    void* field0;
    void* ptr;
};

void BSGraphics_Renderer_SetVertexBuffer(void* owner, RefCountedHolder* holder, void* ptr)
{
    if (ptr == holder->ptr)
        return;

    if (ptr)
        BSGraphics_Renderer_IncRef_VertexBuffer(owner, ptr);

    void* oldPtr = holder->ptr;
    if (oldPtr)
        BSGraphics_Renderer_DecRef_VertexBuffer(owner, oldPtr);

    holder->ptr = ptr;
}

// @f4 0x141d35760  bsgraphics/BSGraphicsRenderer_Common.cpp:98
namespace ns_BSGraphics_Renderer_Create3DTextureFrom2D_char {
namespace BSGraphics
{

class Texture;

}

namespace BSResource
{

class Location;

}

class BSResourceNiBinaryStream
{
public:
    BSResourceNiBinaryStream(const char* filename, bool write, BSResource::Location* location, bool fullReadHint);
    virtual ~BSResourceNiBinaryStream();

    uint64_t m_uiAbsoluteCurrentPos;
    uint64_t spStream_pPtr;
    uint64_t pBuffer;
    uint64_t uiStreamPos;
    uint64_t unk28;
    uint64_t unk30;
};

namespace BSGraphics
{

class Renderer
{
public:
    Texture* Create3DTextureFrom2D(const char* apFilename);
    Texture* Create3DTextureFrom2D(BSResourceNiBinaryStream& stream);
};

}

// src: PC_PDB_2019 0x141d35760
BSGraphics::Texture* BSGraphics::Renderer::Create3DTextureFrom2D(const char* apFilename)
{
    BSResourceNiBinaryStream stream(apFilename, false, nullptr, false);
    return Create3DTextureFrom2D(stream);
}
}   // namespace ns_BSGraphics_Renderer_Create3DTextureFrom2D_char

// @f4 0x141d357c0  bsgraphics/BSGraphicsRenderer_Common.cpp:28
uint32_t BSGraphics_Renderer_GetTextureMaxDegradeLevel()
{
    return 3;
}

// @f4 0x141d357d0  bsgraphics/BSGraphicsRenderer_Common.cpp:128
namespace ns_BSGraphics_Renderer_RasterStateSetScissorRect_float {
namespace BSGraphics {

class RenderTargetManager {
public:
    unsigned int QCurrentRenderTargetWidth() const;
    unsigned int QCurrentRenderTargetHeight() const;
};

class Renderer {
public:
    void RasterStateSetScissorRect(unsigned int aLeft, unsigned int aTop, unsigned int aWidth, unsigned int aHeight);
    void RasterStateSetScissorRect(float aLeft, float aTop, float aRight, float aBottom);
};

}

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;

// src: PC_PDB_2019 0x141d357d0
void BSGraphics::Renderer::RasterStateSetScissorRect(float aLeft, float aTop, float aRight, float aBottom)
{
    float width = (float)BSGraphics_gRenderTargetManager.QCurrentRenderTargetWidth();
    float height = (float)BSGraphics_gRenderTargetManager.QCurrentRenderTargetHeight();

    unsigned int left = (unsigned int)(width * aLeft);
    unsigned int right = (unsigned int)(width * aRight) + 1;
    unsigned int top = (unsigned int)(height * aTop);
    unsigned int bottom = (unsigned int)(height * aBottom) + 1;

    if (left)
        --left;
    if (top)
        --top;

    RasterStateSetScissorRect(left, top, right - left, bottom - top);
}
}   // namespace ns_BSGraphics_Renderer_RasterStateSetScissorRect_float

// @f4 0x141d358c0  bsgraphics/BSGraphicsRenderer_Common.cpp:39
namespace ns_BSGraphics_Renderer_CreateTextureStreamData {
// src: PC_PDB_2019 0x141d358c0

namespace BSTextureStreamer {
    // src: PC_PDB_2019 0x141d358c0
    struct ChunkDesc {
        uint64_t ulOffset;
        unsigned int uiCompressedSize;
        unsigned int uiUncompressedSize;
        unsigned short usMipFirst;
        unsigned short usMipLast;
        unsigned int uiPadding;
        ChunkDesc& BSTextureStreamer_ChunkDesc_operator_assign(const ChunkDesc& rhs);
    };
}

namespace BSGraphics {
    // src: PC_PDB_2019 0x141d358c0
    struct TextureStreamData {
        unsigned int uiRefCount;
        unsigned char ucDataFileIndex;
        unsigned char ucChunkCount;
        unsigned short usMinLOD;
    };

    // src: PC_PDB_2019 0x141d358c0
    class Renderer {
    public:
        TextureStreamData* CreateTextureStreamData(
            const BSTextureStreamer::ChunkDesc* apChunkA,
            const unsigned int* apuiUncompressedSizesA,
            unsigned int auiChunkCount,
            unsigned int auiDataFileIndex);
    };
}

extern __declspec(thread) unsigned int etMemContextS;

// src: PC_PDB_2019 0x141d358c0
struct ScopedMemoryContext {
    unsigned int uiPrev;
    ScopedMemoryContext(unsigned int auiContext) {
        uiPrev = etMemContextS;
        etMemContextS = auiContext;
    }
    ~ScopedMemoryContext() {
        etMemContextS = uiPrev;
    }
};

BSGraphics::TextureStreamData* BSGraphics::Renderer::CreateTextureStreamData(
    const BSTextureStreamer::ChunkDesc* apChunkA,
    const unsigned int* apuiUncompressedSizesA,
    unsigned int auiChunkCount,
    unsigned int auiDataFileIndex)
{
    ScopedMemoryContext tempMemContext19(0x18);
    TextureStreamData* pData = static_cast<TextureStreamData*>(
        MemoryManager::Instance().Allocate(
            sizeof(TextureStreamData) + static_cast<uint64_t>(auiChunkCount) * (sizeof(BSTextureStreamer::ChunkDesc) + sizeof(unsigned int)),
            0,
            false));
    pData->uiRefCount = 1;
    pData->ucDataFileIndex = static_cast<unsigned char>(auiDataFileIndex);
    pData->ucChunkCount = static_cast<unsigned char>(auiChunkCount);
    pData->usMinLOD = 0;

    BSTextureStreamer::ChunkDesc* pChunks = reinterpret_cast<BSTextureStreamer::ChunkDesc*>(pData + 1);
    unsigned int* pSizes = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + sizeof(TextureStreamData) + pData->ucChunkCount * sizeof(BSTextureStreamer::ChunkDesc));

    const BSTextureStreamer::ChunkDesc* pSrc = apChunkA;
    for (unsigned int i = 0; i < auiChunkCount; ++i) {
        (pChunks++)->BSTextureStreamer_ChunkDesc_operator_assign(*pSrc++);
        *pSizes++ = apuiUncompressedSizesA[i];
    }
    return pData;
}
}   // namespace ns_BSGraphics_Renderer_CreateTextureStreamData

// @f4 0x141d359f0  bsgraphics/BSGraphicsRenderer_Common.cpp:61
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void BSGraphics_Renderer_DecRef_TextureStreamData(void* self, volatile long* refcount)
{
    if (_InterlockedDecrement(refcount) == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, const_cast<long*>(refcount), 0);
    }
}

// @f4 0x141d35a40  bsgraphics/BSGraphicsRenderer_Common.cpp:68
uint8_t BSGraphics_Renderer_IsFormatSRGB(uint32_t auiFormat)

{

  uint8_t value1;

  value1 = 0;

  switch(auiFormat) {

  case 0x1d:

  case 0x48:

  case 0x4b:

  case 0x4e:

  case 0x5b:

  case 0x5d:

  case 99:

    value1 = 1;

  }

  return value1;

}

// @f4 0x142af6f30  bsgraphics/BSGraphicsRenderer_Common.cpp:25
class BSFixedString;

extern BSFixedString Timer_FrameDurationC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSGraphics_Timer_FrameDurationC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSGraphics_Timer_FrameDurationC()
{
    BSFixedString_ctor_char(&Timer_FrameDurationC, "Frame Duration");
    atexit_atonexit(atexit_BSGraphics_Timer_FrameDurationC);
}

// @f4 0x142af6f60  bsgraphics/BSGraphicsRenderer_Common.cpp:22
namespace ns_init_BSGraphics_iUseDXDeviceDebug {
// src: placeholder name init_BSGraphics_iUseDXDeviceDebug (dynamic initializer for 'iUseDXDeviceDebug', PC_PDB_2019 0x142af6f60)

extern SettingT<INISettingCollection> BSGraphics_iUseDXDeviceDebug;
extern void atexit_BSGraphics_iUseDXDeviceDebug();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&BSGraphics_iUseDXDeviceDebug);
    }
};

int init_BSGraphics_iUseDXDeviceDebug()
{
    reinterpret_cast<SettingInit &>(BSGraphics_iUseDXDeviceDebug).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_iUseDXDeviceDebug);
}
}   // namespace ns_init_BSGraphics_iUseDXDeviceDebug

// @f4 0x142bff860
namespace ns_atexit_BSGraphics_Timer_FrameDurationC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Timer_FrameDurationC;
void BSFixedString_dtor(void *object);

void atexit_BSGraphics_Timer_FrameDurationC() { BSFixedString_dtor(&Timer_FrameDurationC); }
}   // namespace ns_atexit_BSGraphics_Timer_FrameDurationC

// @f4 0x142bff870
// src: placeholder name atexit_BSGraphics_iUseDXDeviceDebug (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff870)

extern SettingT<INISettingCollection> BSGraphics_iUseDXDeviceDebug;

void atexit_BSGraphics_iUseDXDeviceDebug()
{
    BSGraphics_iUseDXDeviceDebug.~SettingT();
}
