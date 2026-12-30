// Functions of bsshader/BSShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/OwnedObject.h"
#include "shared/HashTable.h"
#include "shared/HashEntry.h"
#include "shared/MapEntry.h"
#include "types/BSReloadShaderI.h"
#include "types/BSShaderProperty.h"
#include "types/NiAlphaProperty.h"
#include "types/BSMergeInstancedTriShape.h"
#include "types/ID3D11InputLayout.h"
#include "enums/BSContainer.h"

// @f4 0x142890be0  bsshader/BSShader.cpp:386
namespace ns_BSShader_SetupMaterial {
class BSShaderMaterial;

class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void SetupMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::SetupMaterial(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSShader_SetupMaterial

// @f4 0x142890bf0  bsshader/BSShader.cpp:396
namespace ns_BSShader_RestoreMaterial {
class BSShaderMaterial;

class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSShader_RestoreMaterial

// @f4 0x142890c00  bsshader/BSShader.cpp:406
namespace ns_BSShader_SetupMaterialSecondary {
class BSShaderMaterial;

class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void SetupMaterialSecondary(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::SetupMaterialSecondary(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSShader_SetupMaterialSecondary

// @f4 0x142890c10  bsshader/BSShader.cpp:184
namespace ns_BSShader_ctor {
// src: PC_PDB_2019 0x142890c10
// BSShader::BSShader(const char*) (BSShader/BSShader.cpp): empty technique -> shader maps, and the shader registers
// itself for reloading under its FXP file name.

extern volatile long NiRefObject_ms_uiObjects;   // NiRefObject live object count

// Scatter-table sentinels (0xdeadbeef), one per map instantiation
extern const unsigned int BSTScatterTableKernel_deadbeef_VertexShader;
extern const unsigned int BSTScatterTableKernel_deadbeef_HullShader;
extern const unsigned int BSTScatterTableKernel_deadbeef_DomainShader;
extern const unsigned int BSTScatterTableKernel_deadbeef_PixelShader;
extern const unsigned int BSTScatterTableKernel_deadbeef_ComputeShader;

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;   // 08
};


namespace BSGraphics
{
    struct VertexShader;
    struct HullShader;
    struct DomainShader;
    struct PixelShader;
    struct ComputeShader;
}

namespace BSShaderTechniqueIDMap
{
    // src: PC_PDB_2019 (BSShaderTechniqueIDMap::MapType<T>, a BSTHashMap<unsigned int, T>; reduced)
    template <class T>
    struct MapType
    {
        explicit MapType(const unsigned int* apSentinel) :
            uiCapacity(0),
            uiFree(0),
            uiGood(0),
            pSentinel(apSentinel),
            pEntries(0)
        {
        }

        unsigned __int64 uiPad00;       // 00
        unsigned int uiPad08;           // 08
        unsigned int uiCapacity;        // 0C
        unsigned int uiFree;            // 10
        unsigned int uiGood;            // 14
        const unsigned int* pSentinel;  // 18
        void* pAllocatorPad;            // 20
        void* pEntries;                 // 28
    };
}

// src: PC_PDB_2019 (BSShaderManager, reduced)
class BSShaderManager
{
public:
    static void RegisterShaderLoader(const char* apName, BSReloadShaderI* apLoader) throw();
};

// src: PC_PDB_2019 (BSShader, reduced)
class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    BSShader(const char* apFXPFilename);
    virtual ~BSShader();
    virtual void ReloadShaders(void* apStream);

    int iShaderType;                                                                  // 18
    BSShaderTechniqueIDMap::MapType<BSGraphics::VertexShader*> VertexShaderMap;       // 20
    BSShaderTechniqueIDMap::MapType<BSGraphics::HullShader*> HullShaderMap;           // 50
    BSShaderTechniqueIDMap::MapType<BSGraphics::DomainShader*> DomainShaderMap;       // 80
    BSShaderTechniqueIDMap::MapType<BSGraphics::PixelShader*> PixelShaderMap;         // B0
    BSShaderTechniqueIDMap::MapType<BSGraphics::ComputeShader*> ComputeShaderMap;     // E0
    const char* pFXPFilename;                                                         // 110
};

BSShader::BSShader(const char* apFXPFilename) :
    VertexShaderMap(&BSTScatterTableKernel_deadbeef_VertexShader),
    HullShaderMap(&BSTScatterTableKernel_deadbeef_HullShader),
    DomainShaderMap(&BSTScatterTableKernel_deadbeef_DomainShader),
    PixelShaderMap(&BSTScatterTableKernel_deadbeef_PixelShader),
    ComputeShaderMap(&BSTScatterTableKernel_deadbeef_ComputeShader),
    pFXPFilename(apFXPFilename)
{
    if (apFXPFilename)
    {
        BSShaderManager::RegisterShaderLoader(apFXPFilename, this);
    }
}
}   // namespace ns_BSShader_ctor

// @f4 0x142890d10  bsshader/BSShader.cpp:196
namespace ns_BSShader_dtor {
uint64_t BSShader_DeleteShaders(uint64_t);
uint64_t BSTScatterTableBase_dtor_ComputeShader(uint64_t);
uint64_t BSTScatterTableBase_dtor_PixelShader(uint64_t);
uint64_t BSTScatterTableBase_dtor_DomainShader(uint64_t);
uint64_t BSTScatterTableBase_dtor_HullShader(uint64_t);
uint64_t BSTScatterTableBase_dtor_VertexShader(uint64_t);
uint64_t BSShaderManager_UnregisterShaderLoader(uint64_t);

extern unsigned char BSShader_vftable_NiRefObject[];
extern unsigned char BSShader_vftable_BSReloadShaderI[];
extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;

uint64_t BSShader_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSShader_vftable_NiRefObject);
    *reinterpret_cast<uint64_t*>(self + 0x10) = reinterpret_cast<uintptr_t>(BSShader_vftable_BSReloadShaderI);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x110);
    if (value3 == 0) {
        const uint64_t callResult1 = BSShader_DeleteShaders(self);
        const uint64_t callResult2 = BSTScatterTableBase_dtor_ComputeShader(self + 0xe8);
        const uint64_t callResult3 = BSTScatterTableBase_dtor_PixelShader(self + 0xb8);
        const uint64_t callResult4 = BSTScatterTableBase_dtor_DomainShader(self + 0x88);
        const uint64_t callResult5 = BSTScatterTableBase_dtor_HullShader(self + 0x58);
        const uint64_t callResult6 = BSTScatterTableBase_dtor_VertexShader(self + 0x28);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
        return reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    }
    const uint64_t callResult1 = BSShaderManager_UnregisterShaderLoader(value3);
    const uint64_t callResult2 = BSShader_DeleteShaders(self);
    const uint64_t callResult3 = BSTScatterTableBase_dtor_ComputeShader(self + 0xe8);
    const uint64_t callResult4 = BSTScatterTableBase_dtor_PixelShader(self + 0xb8);
    const uint64_t callResult5 = BSTScatterTableBase_dtor_DomainShader(self + 0x88);
    const uint64_t callResult6 = BSTScatterTableBase_dtor_HullShader(self + 0x58);
    BSTScatterTableBase_dtor_VertexShader(self + 0x28);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    return reinterpret_cast<uintptr_t>(NiRefObject_vftable);
}
}   // namespace ns_BSShader_dtor

// @f4 0x142890da0  bsshader/BSShader.cpp:209
namespace ns_BSShader_RecreateRendererData {
class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void RecreateRendererData();
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::RecreateRendererData()
{
}
}   // namespace ns_BSShader_RecreateRendererData

// @f4 0x142890db0  bsshader/BSShader.cpp:218
namespace ns_BSShader_GetAlphaBlendMode {
class NiAlphaProperty {
public:
    enum AlphaFunction { One, Zero, SrcColor, InvSrcColor, DestColor, InvDestColor,
        SrcAlpha, InvSrcAlpha, DestAlpha, InvDestAlpha };
    unsigned char unk000[0x28];
    unsigned short m_uFlags;
    bool Blends() const { return (m_uFlags & 1) != 0; }
    unsigned short Source() const { return (m_uFlags >> 1) & 15; }
    unsigned short Destination() const { return (m_uFlags >> 5) & 15; }
};
namespace BSGraphics {
    enum AlphaBlendMode { BlendDisabled, BlendStandard, BlendAdditive, BlendMultiply, BlendPremultiplied };
}
class BSShader {
public:
    BSGraphics::AlphaBlendMode GetAlphaBlendMode(const NiAlphaProperty* apAlpha, BSShaderProperty* apShaderProperty);
};

// src: PC_PDB_2019 0x142890db0
BSGraphics::AlphaBlendMode BSShader::GetAlphaBlendMode(const NiAlphaProperty* apAlpha, BSShaderProperty* apShaderProperty)
{
    using namespace BSGraphics;
    typedef NiAlphaProperty A;
    AlphaBlendMode mode = BlendDisabled;
    bool blending = false;
    bool hasFactors = false;
    if (apAlpha && apAlpha->Blends()) {
        blending = true;
        hasFactors = true;
    }
    if (apShaderProperty->fAlpha < 1.0f || blending) {
        if (hasFactors) {
            if (apAlpha->Source() == A::SrcAlpha && apAlpha->Destination() == A::InvSrcAlpha)
                mode = BlendStandard;
            else if ((apAlpha->Source() == A::SrcAlpha && apAlpha->Destination() == A::One) || (apAlpha->Source() == A::One && apAlpha->Destination() == A::One))
                mode = BlendAdditive;
            else if ((apAlpha->Source() == A::Zero && apAlpha->Destination() == A::SrcColor) || (apAlpha->Source() == A::DestColor && apAlpha->Destination() == A::Zero))
                mode = BlendMultiply;
            else if (apAlpha->Source() == A::SrcAlpha && apAlpha->Destination() == A::InvDestAlpha)
                mode = BlendAdditive;
            else if (apAlpha->Source() == A::One && apAlpha->Destination() == A::InvSrcAlpha)
                mode = BlendPremultiplied;
        } else {
            mode = BlendStandard;
        }
    }
    return mode;
}

}   // namespace ns_BSShader_GetAlphaBlendMode

// @f4 0x142890eb0  bsshader/BSShader.cpp:293

namespace BSGraphics {
    enum AlphaBlendMode : int;
    struct RendererShadowState {
        unsigned int uiDirty;
        unsigned char unk004[0xc4];
        AlphaBlendMode eAlphaBlendMode;
    };
    class Context {
    public:
        unsigned char unk000[0x1b70];
        RendererShadowState shadowState;
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;

class BSShader {
public:
    BSGraphics::AlphaBlendMode GetAlphaBlendMode(const NiAlphaProperty*, BSShaderProperty*);
    void SetupGeometryAlphaBlending(const NiAlphaProperty* apAlpha, BSShaderProperty* apShaderProperty);
};

// src: PC_PDB_2019 0x142890eb0
void BSShader::SetupGeometryAlphaBlending(const NiAlphaProperty* apAlpha, BSShaderProperty* apShaderProperty)
{
    const BSGraphics::AlphaBlendMode mode = GetAlphaBlendMode(apAlpha, apShaderProperty);
    BSGraphics::RendererShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    if (state.eAlphaBlendMode != mode) {
        state.uiDirty |= 0x10;
        state.eAlphaBlendMode = mode;
    }
}

// @f4 0x142890f10  bsshader/BSShader.cpp:316
namespace ns_BSShader_SetupBoneMatrices {
class BSShader;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Instance
{
    char pad00[0x38];
    uint32_t count;             // 0x38
    char pad3c[0xa0 - 0x3c];
    void* first;                // 0xa0
    void* second;               // 0xa8
};

struct BSGeometry
{
    char pad00[0x140];
    Instance* spSkinInstance; // 0x140
};

void BSGraphics_Utility_CalculateBoneMatrices(BSGeometry* owner) throw();

void BSShader_SetupBoneMatrices(BSShader* unused, BSGeometry* arGeometry, void* apDest, void* apPreviousBonesDest, uint32_t auiDestSize)
{
    ScopedMemoryContext memoryContext(0x18);
    Instance* b = arGeometry->spSkinInstance;
    if (b && b->count != 0)
    {
        BSGraphics_Utility_CalculateBoneMatrices(arGeometry);
        void* second = b->second;
        if (apDest)
        {
            memcpy_s(apDest, auiDestSize, b->first, auiDestSize);
            memcpy_s(apPreviousBonesDest, auiDestSize, second, auiDestSize);
        }
    }
}
}   // namespace ns_BSShader_SetupBoneMatrices

// @f4 0x1428911d0  bsshader/BSShader.cpp:303
extern void* pCurrentSkinInstance;

void BSShader_InvalidateSkinInstance()
{
    pCurrentSkinInstance = 0;
}

// @f4 0x1428911f0  bsshader/BSShader.cpp:948
namespace ns_BSShader_BuildCommandBuffer {
namespace BSSkin {
class Instance {
public:
  char objectAndBones[0x28];
  struct BoneTransformArray : BSTArrayHeapAllocator, BSTArrayBase {
  } BoneTransA;
};
} // namespace BSSkin
namespace BSGraphics {
class TriShape;
}
class BSGeometry {
public:
  // Virtual slot 63 receives the geometry as its first argument.
  struct Methods {
    void *baseMethods[63];
    BSMergeInstancedTriShape *(*IsBSMergeInstancedTriShape)(BSGeometry *);
  } *methods;
  char objectState[0x138];
  BSSkin::Instance *spSkinInstance;
  BSGraphics::TriShape *pRendererData;
  unsigned __int64 uiVertexDesc;
  unsigned char ucType;
  char shapeState[7];
};
class BSTriShape : public BSGeometry {
public:
  unsigned uiNumTriangles;
};
class BSMeshLODTriShape : public BSTriShape {
public:
  unsigned GetNumPrimitivesAtLodMode(unsigned auiLODMode) const;
};
struct DrawBuffer {
  unsigned constantBytes;
  unsigned char valid, textureCount, shaderResourceCount, flags;
  unsigned boneBytes, rasterMode, instanceCount, startIndex;
  char graphicsState[0x24];
  unsigned indexCount;
  char commands[0x28];
  BSTriShape *dynamicShape;
  unsigned __int64 instances;
  unsigned stencilRef, worldOffset, previousWorldOffset;
};

struct ID3D11BlendState;
namespace BSGraphics {
class VertexBuffer;
class IndexBuffer;
class VertexShader;
struct ImmutableConstantBuffer;
struct CommandBufferPlatform {
  ID3D11InputLayout *pIl;
  VertexBuffer *pVb;
  IndexBuffer *pIb;
  ImmutableConstantBuffer *pPSPerGeometryConstants;
  ID3D11BlendState *pBlend;
  unsigned uiStride;
};
struct CommandBufferTexture {
  void *pTexture;
  void *pSampler;
  unsigned uiSlot;
};
struct CommandBufferShaderResource {
  void *pResource;
  unsigned uiSlot;
};
enum AlphaBlendMode : int;
enum AlphaBlendWriteMode : int;
class Renderer {
public:
  void BuildDrawCommandBuffer(TriShape *, CommandBufferPlatform *, VertexShader *, AlphaBlendMode,
                              AlphaBlendWriteMode, const char *, unsigned, const char *, unsigned,
                              unsigned);
};
} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;

class BSShader {
public:
  struct BuildCommandBufferParam {
    BSTriShape *pGeometry;
    unsigned uiVertexConstantCount, uiPixelConstantCount, uiTextureCount, uiShaderResourceCount,
        uiLODMode;
    const char *pVertexConstants, *pPixelConstants;
    BSGraphics::CommandBufferTexture *pTextures;
    BSGraphics::CommandBufferShaderResource *pShaderResources;
    BSGraphics::VertexShader *pVertexShader;
    BSGraphics::AlphaBlendMode eAlphaBlendMode;
    BSGraphics::AlphaBlendWriteMode eWriteMode;
    unsigned eRasterMode, uiStencilRef, uiWorldOffset, uiPreviousWorldOffset, uiInstanceCount;
    unsigned uiFlags;
  };
  void *BuildCommandBuffer(BuildCommandBufferParam &);
};

// src: PC_PDB_2019 0x1428911f0
void *BSShader::BuildCommandBuffer(BuildCommandBufferParam &aParam) {
  unsigned boneTransformBytes =
      aParam.pGeometry->spSkinInstance ? aParam.pGeometry->spSkinInstance->BoneTransA.size * 48 : 0;
  unsigned vertexBytes = aParam.uiVertexConstantCount * 16;
  unsigned pixelBytes = aParam.uiPixelConstantCount * 16;
  unsigned headerBytes =
      unsigned(sizeof(DrawBuffer) + sizeof(BSGraphics::CommandBufferPlatform)) + vertexBytes;
  unsigned tableBytes =
      2u * boneTransformBytes +
      unsigned(sizeof(BSGraphics::CommandBufferTexture)) * aParam.uiTextureCount +
      unsigned(sizeof(BSGraphics::CommandBufferShaderResource)) * aParam.uiShaderResourceCount;
  size_t commandBytes = headerBytes + tableBytes;
  DrawBuffer *buffer = static_cast<DrawBuffer *>(
      MemoryManager::Instance().Allocate(static_cast<unsigned>(commandBytes), 0, false));
  char *constants = reinterpret_cast<char *>(buffer + 1) + 2 * boneTransformBytes;
  BSGraphics::CommandBufferTexture *textures =
      reinterpret_cast<BSGraphics::CommandBufferTexture *>(constants + vertexBytes);
  BSGraphics::CommandBufferShaderResource *shaderResources =
      reinterpret_cast<BSGraphics::CommandBufferShaderResource *>(textures + aParam.uiTextureCount);
  BSGraphics::CommandBufferPlatform *platform = reinterpret_cast<BSGraphics::CommandBufferPlatform *>(
      shaderResources + aParam.uiShaderResourceCount);
  BSTriShape *shape = aParam.pGeometry;
  BSMergeInstancedTriShape *merge = shape->methods->IsBSMergeInstancedTriShape(shape);
  buffer->dynamicShape = aParam.pGeometry->ucType == 4 ? aParam.pGeometry : 0;
  buffer->boneBytes = boneTransformBytes * 2;
  buffer->constantBytes = vertexBytes;
  buffer->textureCount = static_cast<unsigned char>(aParam.uiTextureCount);
  buffer->shaderResourceCount = static_cast<unsigned char>(aParam.uiShaderResourceCount);
  buffer->valid = 1;
  unsigned &rasterMode = buffer->rasterMode;
  rasterMode = aParam.eRasterMode;
  buffer->startIndex = 0;
  if (merge) {
    unsigned &count = buffer->indexCount;
    count = aParam.pGeometry->ucType == 5 ? merge->GetNumPrimitivesAtLodMode(aParam.uiLODMode) * 3
                                          : aParam.pGeometry->uiNumTriangles * 3;
  } else {
    unsigned &count = buffer->indexCount;
    count = aParam.pGeometry->ucType == 5
                ? static_cast<const BSMeshLODTriShape *>(shape)->GetNumPrimitivesAtLodMode(
                      aParam.uiLODMode) *
                      3
                : aParam.pGeometry->uiNumTriangles * 3;
  }
  buffer->instances = 0;
  buffer->stencilRef = aParam.uiStencilRef;
  buffer->worldOffset = aParam.uiWorldOffset;
  buffer->previousWorldOffset = aParam.uiPreviousWorldOffset;
  buffer->instanceCount = aParam.uiInstanceCount;
  buffer->flags = static_cast<unsigned char>(aParam.uiFlags);
  memcpy(constants, aParam.pVertexConstants, vertexBytes);
  memcpy(textures, aParam.pTextures, aParam.uiTextureCount * sizeof(BSGraphics::CommandBufferTexture));
  memcpy(shaderResources, aParam.pShaderResources,
         aParam.uiShaderResourceCount * sizeof(BSGraphics::CommandBufferShaderResource));
  BSGraphics_gRenderer.BuildDrawCommandBuffer(aParam.pGeometry->pRendererData, platform, aParam.pVertexShader,
                                       aParam.eAlphaBlendMode, aParam.eWriteMode,
                                       aParam.pVertexConstants, aParam.uiVertexConstantCount * 16,
                                       aParam.pPixelConstants, pixelBytes, buffer->boneBytes);
  return buffer;
}
}   // namespace ns_BSShader_BuildCommandBuffer

// @f4 0x142891430  bsshader/BSShader.cpp:799
namespace ns_BSShader_ReloadShaders_bool {
void BSShader_DeleteShaders();

void BSShader_ReloadShaders(void)
{
    BSShader_DeleteShaders();
    return;
}
}   // namespace ns_BSShader_ReloadShaders_bool

// @f4 0x142891440  bsshader/BSShader.cpp:805
namespace ns_BSShader_ReloadShaders_BSIStream {
// src: PC_PDB_2019 0x142891440
class BSIStream;

class BSReloadShaderI
{
public:
    virtual void ReloadShaders(BSIStream* apStream) = 0;
};

class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    virtual void ReloadShaders(BSIStream* apStream) override;
    void Load(BSIStream* apStream);
};

// src: PC_PDB_2019 0x142891440
void BSShader::ReloadShaders(BSIStream* apStream)
{
    Load(apStream);
}
}   // namespace ns_BSShader_ReloadShaders_BSIStream

// @f4 0x142891450  bsshader/BSShader.cpp:732
namespace ns_BSShader_Load {
struct KeyedObject
{
    uint32_t id;
};

// Entry that keys on the object's own id.
struct ObjectEntry
{
    KeyedObject* value;
    ObjectEntry* next;
};

// Entry that stores the id next to the object.
struct IdEntry
{
    uint32_t key;
    KeyedObject* value;
    IdEntry* next;
};

template <class E>
struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    E* sentinel;
    uint64_t pad18;
    E* entries;
    uint64_t pad28;
};

struct BSIStream
{
    uint64_t pad00;
    uint64_t spStream;
    bool bValid;
};

struct BSShader
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ScatterTable<ObjectEntry> mapA;
    ScatterTable<IdEntry> mapB;
    ScatterTable<IdEntry> mapC;
    ScatterTable<ObjectEntry> mapD;
    ScatterTable<ObjectEntry> mapE;

    void BSShader_Load(BSIStream* stream);
};

extern uint8_t BSGraphics_gRenderer;
extern void BSIOStreamTraits_Read(uint64_t* input, uint32_t* out, uint32_t size);
extern KeyedObject* BSGraphics_Renderer_CreateVertexShaderFromStream(void* registry, BSIStream* stream);
extern KeyedObject* BSGraphics_Renderer_CreateHullShaderFromStream(void* registry, BSIStream* stream);
extern KeyedObject* BSGraphics_Renderer_CreateDomainShaderFromStream(void* registry, BSIStream* stream);
extern KeyedObject* BSGraphics_Renderer_CreatePixelShaderFromStream(void* registry, BSIStream* stream);
extern KeyedObject* BSGraphics_Renderer_CreateComputeShaderFromStream(void* registry, BSIStream* stream);
extern void BSTScatterTableBase_Rehash_VertexShader(ScatterTable<ObjectEntry>* table);
extern void BSTScatterTableBase_Rehash_HullShader(ScatterTable<IdEntry>* table);
extern void BSTScatterTableBase_Rehash_DomainShader(ScatterTable<IdEntry>* table);
extern void BSTScatterTableBase_Rehash_PixelShader(ScatterTable<ObjectEntry>* table);
extern void BSTScatterTableBase_Rehash_ComputeShader(ScatterTable<ObjectEntry>* table);

template <class E>
static inline E* FindFree(ScatterTable<E>* t, E* entries)
{
    E* freeEntry = 0;
    uint32_t freeCount = t->freeCount;
    if (freeCount) {
        do {
            t->freeCursor = (t->freeCursor - 1) & (t->capacity - 1);
            E* c = &entries[t->freeCursor];
            if (!c->next)
                freeEntry = c;
        } while (!freeEntry);
        t->freeCount = freeCount - 1;
    }
    return freeEntry;
}

// Reads five id-keyed object lists from a save stream into the five lookup maps.
void BSShader::BSShader_Load(BSIStream* stream)
{
    uint32_t countA = 0;
    uint32_t uinumhs = 0;
    uint32_t uinumds = 0;
    uint32_t uinumps = 0;
    uint32_t uinumcs = 0;
    uint32_t key;
    if (stream->bValid) {
        BSIOStreamTraits_Read(&stream->spStream, &countA, 4);
        BSIOStreamTraits_Read(&stream->spStream, &uinumhs, 4);
        BSIOStreamTraits_Read(&stream->spStream, &uinumds, 4);
        BSIOStreamTraits_Read(&stream->spStream, &uinumps, 4);
        BSIOStreamTraits_Read(&stream->spStream, &uinumcs, 4);
        for (uint32_t i = 0; i < countA; ++i) {
            KeyedObject* obj = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, stream);
            if (obj) {
                ScatterTable<ObjectEntry>* t = &mapA;
                key = obj->id;
                for (;;) {
                    ObjectEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        ObjectEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            ObjectEntry* end = t->sentinel;
                            bucket->value = obj;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        ObjectEntry* e = bucket;
                        do {
                            if (e->value->id == key) {
                                e->value = obj;
                                goto nextA;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        ObjectEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            ObjectEntry* home = &entries[bucket->value->id & (t->capacity - 1)];
                            if (bucket == home) {
                                ObjectEntry* chain = bucket->next;
                                freeEntry->value = obj;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(ObjectEntry), bucket, sizeof(ObjectEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->value = obj;
                            }
                            break;
                        }
                    }
                    BSTScatterTableBase_Rehash_VertexShader(t);
                }
            }
        nextA:;
        }
        for (uint32_t i = 0; i < uinumhs; ++i) {
            KeyedObject* obj = BSGraphics_Renderer_CreateHullShaderFromStream(&BSGraphics_gRenderer, stream);
            if (obj) {
                ScatterTable<IdEntry>* t = &mapB;
                key = obj->id;
                for (;;) {
                    IdEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        IdEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            IdEntry* end = t->sentinel;
                            bucket->key = key;
                            bucket->value = obj;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        IdEntry* e = bucket;
                        do {
                            if (e->key == key) {
                                e->value = obj;
                                goto nextB;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        IdEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            IdEntry* home = &entries[bucket->key & (t->capacity - 1)];
                            if (bucket == home) {
                                IdEntry* chain = bucket->next;
                                freeEntry->key = key;
                                freeEntry->value = obj;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(IdEntry), bucket, sizeof(IdEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->key = key;
                                bucket->value = obj;
                            }
                            break;
                        }
                    }
                    BSTScatterTableBase_Rehash_HullShader(t);
                }
            }
        nextB:;
        }
        for (uint32_t i = 0; i < uinumds; ++i) {
            KeyedObject* obj = BSGraphics_Renderer_CreateDomainShaderFromStream(&BSGraphics_gRenderer, stream);
            if (obj) {
                ScatterTable<IdEntry>* t = &mapC;
                key = obj->id;
                for (;;) {
                    IdEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        IdEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            IdEntry* end = t->sentinel;
                            bucket->key = key;
                            bucket->value = obj;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        IdEntry* e = bucket;
                        do {
                            if (e->key == key) {
                                e->value = obj;
                                goto nextC;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        IdEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            IdEntry* home = &entries[bucket->key & (t->capacity - 1)];
                            if (bucket == home) {
                                IdEntry* chain = bucket->next;
                                freeEntry->key = key;
                                freeEntry->value = obj;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(IdEntry), bucket, sizeof(IdEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->key = key;
                                bucket->value = obj;
                            }
                            break;
                        }
                    }
                    BSTScatterTableBase_Rehash_DomainShader(t);
                }
            }
        nextC:;
        }
        for (uint32_t i = 0; i < uinumps; ++i) {
            KeyedObject* obj = BSGraphics_Renderer_CreatePixelShaderFromStream(&BSGraphics_gRenderer, stream);
            if (obj) {
                ScatterTable<ObjectEntry>* t = &mapD;
                key = obj->id;
                for (;;) {
                    ObjectEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        ObjectEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            ObjectEntry* end = t->sentinel;
                            bucket->value = obj;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        ObjectEntry* e = bucket;
                        do {
                            if (e->value->id == key) {
                                e->value = obj;
                                goto nextD;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        ObjectEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            ObjectEntry* home = &entries[bucket->value->id & (t->capacity - 1)];
                            if (bucket == home) {
                                ObjectEntry* chain = bucket->next;
                                freeEntry->value = obj;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(ObjectEntry), bucket, sizeof(ObjectEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->value = obj;
                            }
                            break;
                        }
                    }
                    BSTScatterTableBase_Rehash_PixelShader(t);
                }
            }
        nextD:;
        }
        for (uint32_t i = 0; i < uinumcs; ++i) {
            KeyedObject* obj = BSGraphics_Renderer_CreateComputeShaderFromStream(&BSGraphics_gRenderer, stream);
            if (obj) {
                ScatterTable<ObjectEntry>* t = &mapE;
                key = obj->id;
                for (;;) {
                    ObjectEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        ObjectEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            ObjectEntry* end = t->sentinel;
                            bucket->value = obj;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        ObjectEntry* e = bucket;
                        do {
                            if (e->value->id == key) {
                                e->value = obj;
                                goto nextE;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        ObjectEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            ObjectEntry* home = &entries[bucket->value->id & (t->capacity - 1)];
                            if (bucket == home) {
                                ObjectEntry* chain = bucket->next;
                                freeEntry->value = obj;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(ObjectEntry), bucket, sizeof(ObjectEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->value = obj;
                            }
                            break;
                        }
                    }
                    BSTScatterTableBase_Rehash_ComputeShader(t);
                }
            }
        nextE:;
        }
    }
}
}   // namespace ns_BSShader_Load

// @f4 0x142891bf0  bsshader/BSShader.cpp:789
namespace ns_BSShader_DeleteShaders {
struct BSShader;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct BSShader
{
    uint8_t pad0[0x2c];
    int VertexShaderMap_uiSize;
    int VertexShaderMap_uiFree;
    int VertexShaderMap_uiLastFree;
    uint8_t pad38[0x10];
    Object2* VertexShaderMap_pTable;
    uint8_t pad50[0xc];
    int HullShaderMap_uiSize;
    int HullShaderMap_uiFree;
    int HullShaderMap_uiLastFree;
    uint8_t pad68[0x10];
    Object3* HullShaderMap_pTable;
    uint8_t pad80[0xc];
    int DomainShaderMap_uiSize;
    int DomainShaderMap_uiFree;
    int DomainShaderMap_uiLastFree;
    uint8_t pad98[0x10];
    Object4* DomainShaderMap_pTable;
    uint8_t padb0[0xc];
    int PixelShaderMap_uiSize;
    int PixelShaderMap_uiFree;
    int PixelShaderMap_uiLastFree;
    uint8_t padc8[0x10];
    Object5* PixelShaderMap_pTable;
    uint8_t pade0[0xc];
    int ComputeShaderMap_uiSize;
    int ComputeShaderMap_uiFree;
    int ComputeShaderMap_uiLastFree;
    uint8_t padf8[0x10];
    Object6* ComputeShaderMap_pTable;
    void DeleteShaders();
};

struct Object2
{
    void* m0;
    void* m8;
};

struct Object3
{
    void* m0;
    void* m8;
};

struct Object4
{
    void* m0;
    void* m8;
};

struct Object5
{
    void* m0;
    void* m8;
};

struct Object6
{
    void* m0;
    void* m8;
};

extern "C" unsigned char BSGraphics_gRenderer[];
extern "C" void BSGraphics_Renderer_DestroyShader_VertexShader(void*, void*);
extern "C" void BSGraphics_Renderer_DestroyShader_HullShader(void*, void*);
extern "C" void BSGraphics_Renderer_DestroyShader_DomainShader(void*, void*);
extern "C" void BSGraphics_Renderer_DestroyShader_PixelShader(void*, void*);
extern "C" void BSGraphics_Renderer_DestroyShader_ComputeShader(void*, void*);

void BSShader::DeleteShaders()
{
    Object2* value2 = VertexShaderMap_pTable;
    int value3 = 0;
    if (value2 != 0)
    {
        int value4 = VertexShaderMap_uiSize;
        if (value4 != 0)
        {
            do
            {
                value4--;
                if (value2->m8 != 0)
                {
                    BSGraphics_Renderer_DestroyShader_VertexShader(&BSGraphics_gRenderer, value2->m0);
                    (&value2->m8)[0] = 0;
                }
                value2 = (Object2*)((uint8_t*)value2 + 0x10);
            } while (value4 != 0);
        }
    }
    else
    {
        (&VertexShaderMap_uiSize)[0] = value3;
    }
    int value5 = VertexShaderMap_uiSize;
    (&VertexShaderMap_uiFree)[0] = value5;
    (&VertexShaderMap_uiLastFree)[0] = value5;
    if (HullShaderMap_pTable != 0)
    {
        int value7 = HullShaderMap_uiSize;
        if (value7 != 0)
        {
            Object3* value6 = (Object3*)((uint8_t*)HullShaderMap_pTable + 0x10);
            do
            {
                value7--;
                if (((void**)value6)[0] != 0)
                {
                    BSGraphics_Renderer_DestroyShader_HullShader(&BSGraphics_gRenderer, ((void**)value6)[-1]);
                    ((void**)value6)[0] = 0;
                }
                value6 = (Object3*)((uint8_t*)value6 + 0x18);
            } while (value7 != 0);
        }
    }
    else
    {
        (&HullShaderMap_uiSize)[0] = value3;
    }
    int value8 = HullShaderMap_uiSize;
    (&HullShaderMap_uiFree)[0] = value8;
    (&HullShaderMap_uiLastFree)[0] = value8;
    if (DomainShaderMap_pTable != 0)
    {
        int value10 = DomainShaderMap_uiSize;
        if (value10 != 0)
        {
            Object4* value9 = (Object4*)((uint8_t*)DomainShaderMap_pTable + 0x10);
            do
            {
                value10--;
                if (((void**)value9)[0] != 0)
                {
                    BSGraphics_Renderer_DestroyShader_DomainShader(&BSGraphics_gRenderer, ((void**)value9)[-1]);
                    ((void**)value9)[0] = 0;
                }
                value9 = (Object4*)((uint8_t*)value9 + 0x18);
            } while (value10 != 0);
        }
    }
    else
    {
        (&DomainShaderMap_uiSize)[0] = value3;
    }
    int value11 = DomainShaderMap_uiSize;
    (&DomainShaderMap_uiFree)[0] = value11;
    (&DomainShaderMap_uiLastFree)[0] = value11;
    if (PixelShaderMap_pTable != 0)
    {
        int value13 = PixelShaderMap_uiSize;
        if (value13 != 0)
        {
            Object5* value12 = PixelShaderMap_pTable;
            do
            {
                value13--;
                if (value12->m8 != 0)
                {
                    BSGraphics_Renderer_DestroyShader_PixelShader(&BSGraphics_gRenderer, value12->m0);
                    (&value12->m8)[0] = 0;
                }
                value12 = (Object5*)((uint8_t*)value12 + 0x10);
            } while (value13 != 0);
        }
    }
    else
    {
        (&PixelShaderMap_uiSize)[0] = value3;
    }
    int value14 = PixelShaderMap_uiSize;
    (&PixelShaderMap_uiFree)[0] = value14;
    (&PixelShaderMap_uiLastFree)[0] = value14;
    if (ComputeShaderMap_pTable != 0)
    {
        int value16 = ComputeShaderMap_uiSize;
        if (value16 != 0)
        {
            Object6* value15 = ComputeShaderMap_pTable;
            do
            {
                value16--;
                if (value15->m8 != 0)
                {
                    BSGraphics_Renderer_DestroyShader_ComputeShader(&BSGraphics_gRenderer, value15->m0);
                    (&value15->m8)[0] = 0;
                }
                value15 = (Object6*)((uint8_t*)value15 + 0x10);
            } while (value16 != 0);
        }
    }
    else
    {
        (&ComputeShaderMap_uiSize)[0] = value3;
    }
    int value17 = ComputeShaderMap_uiSize;
    (&ComputeShaderMap_uiFree)[0] = value17;
    (&ComputeShaderMap_uiLastFree)[0] = value17;
}
}   // namespace ns_BSShader_DeleteShaders

// @f4 0x142891db0  bsshader/BSShader.cpp:811
namespace ns_BSShader_BeginTechnique {
extern unsigned char BSGraphics_gRenderer[];
extern unsigned char BSShader_pCurrentVertexShader[];
extern unsigned char BSShader_pCurrentHullShader[];
extern unsigned char BSShader_pCurrentDomainShader[];
extern unsigned char BSShader_pCurrentPixelShader[];
unsigned char BSGraphics_Renderer_SetShaders(__int64, __int64, __int64, __int64, __int64);

unsigned char BSShader_BeginTechnique(__int64 self, unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1016;
    unsigned char v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    unsigned int v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    unsigned int v1034;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    unsigned char v1040;
    __int64 v1041;
    __int64 v1044;
    __int64 v1045;
    __int64 v1046;
    unsigned char setShaders;
    unsigned char v1060;
    unsigned char v1062;
    __int64 t11;
    __int64 t12;
    __int64 t20;
    __int64 t21;
    uint64_t hsFound;
    uint64_t dsFound;
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 72));
    v1006 = (unsigned int)((unsigned int)0);
    v1007 = (__int64)((__int64)(self));
    v1008 = (unsigned int)((unsigned int)(auiDsID));
    v1009 = (unsigned int)((unsigned int)(v1006));
    hsFound = v1006;
    dsFound = v1006;
    if (v1005 != (__int64)0) {
        v1010 = (unsigned int)(*(int*)((char*)(v1007) + 44));
        v1011 = (unsigned int)((unsigned int)(auiVsID));
        v1012 = (unsigned int)(v1010 - (unsigned int)1);
        v1013 = (__int64)(v1012 & v1011);
        v1014 = (__int64)(v1013 << (unsigned char)4);
        v1015 = (__int64)(v1014 + v1005);
        if (v1015 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1015) + 8) != v1009) {
                LocalL:;
                v1016 = (__int64)(*(__int64*)((char*)(v1015)));
                if ((int)*(int*)((char*)(v1016)) != (int)((unsigned int)(auiVsID))) {
                    v1015 = (__int64)(*(__int64*)((char*)(v1015) + 8));
                    if (v1015 == (__int64)0) goto LCopy;
                    if (v1015 != (__int64)*(__int64*)((char*)(v1007) + 56)) goto LocalL;
                    goto LCopy;
                }
                v1009 = (__int64)(v1015);
            }
        }
    }
    LCopy:;
    v1017 = (unsigned char)(v1009 != (__int64)0);
    if (v1017 != (unsigned char)0) {
        v1018 = (__int64)(*(__int64*)((char*)(v1009)));
        *(__int64*)BSShader_pCurrentVertexShader = (__int64)(v1018);
    } else {
        v1018 = (__int64)((__int64)(*(__int64*)BSShader_pCurrentVertexShader));
    }
    if ((unsigned int)(auiHsID) != (unsigned int)0) {
        v1019 = (__int64)(*(__int64*)((char*)(v1007) + 120));
        if (v1019 != (__int64)0) {
            v1020 = (unsigned int)(*(int*)((char*)(v1007) + 92));
            v1021 = (unsigned int)((unsigned int)(auiHsID));
            v1022 = (unsigned int)(v1020 - (unsigned int)1);
            v1023 = (__int64)(v1022 & v1021);
            t11 = (__int64)(v1023 << (int)1);
            v1024 = (__int64)(v1023 + t11);
            t12 = (__int64)(v1024 << (int)3);
            v1009 = (__int64)(v1019 + t12);
            if (v1009 != (__int64)0) {
                if ((__int64)*(__int64*)((char*)(v1009) + 16) != v1006) {
                    LType:;
                    if ((int)*(int*)((char*)(v1009)) == (int)((unsigned int)(auiHsID))) {
                        hsFound = v1009;
                        goto L142891f1c;
                    }
                    v1009 = (__int64)(*(__int64*)((char*)(v1009) + 16));
                    if (v1009 != (__int64)0) {
                        if (v1009 != (__int64)*(__int64*)((char*)(v1007) + 104)) goto LType;
                    }
                }
            }
        }
    }
    L142891e78:;
    v1025 = (__int64)((__int64)(*(__int64*)BSShader_pCurrentHullShader));
    L142891e7f:;
    if ((unsigned int)(v1008) != (unsigned int)0) {
        v1026 = (__int64)(*(__int64*)((char*)(v1007) + 168));
        if (v1026 != (__int64)0) {
            v1027 = (unsigned int)(*(int*)((char*)(v1007) + 140));
            v1028 = (unsigned int)(v1027 - (unsigned int)1);
            v1029 = (__int64)(v1028 & v1008);
            t20 = (__int64)(v1029 << (int)1);
            v1030 = (__int64)(v1029 + t20);
            t21 = (__int64)(v1030 << (int)3);
            v1009 = (__int64)(v1026 + t21);
            if (v1009 != (__int64)0) {
                if ((__int64)*(__int64*)((char*)(v1009) + 16) != v1006) {
                    L142891eb0:;
                    if ((int)*(int*)((char*)(v1009)) == (int)((unsigned int)(v1008))) {
                        dsFound = v1009;
                        goto L142891f35;
                    }
                    v1009 = (__int64)(*(__int64*)((char*)(v1009) + 16));
                    if (v1009 != (__int64)0) {
                        if (v1009 != (__int64)*(__int64*)((char*)(v1007) + 152)) goto L142891eb0;
                    }
                }
            }
        }
    }
    L142891eca:;
    v1031 = (__int64)((__int64)(*(__int64*)BSShader_pCurrentDomainShader));
    L142891ed1:;
    v1032 = (__int64)(*(__int64*)((char*)(v1007) + 216));
    if (v1032 == (__int64)0) goto L142891f4a;
    v1034 = (unsigned int)(*(int*)((char*)(v1007) + 188));
    v1035 = (unsigned int)((int)(auiPsID));
    v1036 = (unsigned int)(v1034 - (unsigned int)1);
    v1037 = (__int64)(v1036 & v1035);
    v1038 = (__int64)(v1037 << (unsigned char)4);
    v1009 = (__int64)(v1038 + v1032);
    if (v1009 == (__int64)0) goto L142891f4a;
    if ((__int64)*(__int64*)((char*)(v1009) + 8) == v1006) goto L142891f4a;
    do {
        v1039 = (__int64)(*(__int64*)((char*)(v1009)));
        if ((int)*(int*)((char*)(v1039)) == (int)((unsigned int)(v1035))) goto L142891f47;
        v1009 = (__int64)(*(__int64*)((char*)(v1009) + 8));
        if (v1009 == (__int64)0) goto L142891f4a;
    } while (v1009 != (__int64)*(__int64*)((char*)(v1007) + 200));
    goto L142891f4a;
    L142891f1c:;
    if ((uint64_t)hsFound > (uint64_t)0) {
        goto L142891f1b;
    }
    goto L142891e78;
    L142891f1b:;
    v1025 = (__int64)(*(__int64*)((char*)(hsFound) + 8));
    *(__int64*)BSShader_pCurrentHullShader = (__int64)(v1025);
    goto L142891e7f;
    L142891f35:;
    if ((uint64_t)dsFound > (uint64_t)0) {
        goto L142891f34;
    }
    goto L142891eca;
    L142891f34:;
    v1031 = (__int64)(*(__int64*)((char*)(dsFound) + 8));
    *(__int64*)BSShader_pCurrentDomainShader = (__int64)(v1031);
    goto L142891ed1;
    L142891f47:;
    v1006 = (__int64)(v1009);
    L142891f4a:;
    v1040 = (unsigned char)(v1006 != (__int64)0);
    if (v1040 != (unsigned char)0) {
        v1041 = (__int64)(*(__int64*)((char*)(v1006)));
        *(__int64*)BSShader_pCurrentPixelShader = (__int64)(v1041);
    } else {
        v1041 = (__int64)((__int64)(*(__int64*)BSShader_pCurrentPixelShader));
    }
    if (v1017 != (unsigned char)0) {
        if (v1040 != (unsigned char)0) {
            v1044 = (__int64)((__int64)BSGraphics_gRenderer);
            v1045 = (__int64)(v1025);
            v1046 = (__int64)(v1018);
            setShaders = (unsigned char)BSGraphics_Renderer_SetShaders((__int64)(v1044), (__int64)(v1046), (__int64)(v1045), (__int64)(v1031), (__int64)(v1041));
            v1060 = (unsigned char)((unsigned char)1);
            return (unsigned char)(v1060);
        }
    }
    v1062 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1062);
}
}   // namespace ns_BSShader_BeginTechnique

// @f4 0x142891fb0  bsshader/BSShader.cpp:913
namespace ns_BSShader_BeginTechniqueCS {
struct HashEntry {
    uint32_t* key;
    HashEntry* next;
};

struct BSShader {
    uint8_t unk000[0xec];
    uint32_t ComputeShaderMap_uiSize;
    uint8_t unk0f0[0x08];
    HashEntry* ComputeShaderMap_pTerminator;
    uint8_t unk100[0x08];
    HashEntry* ComputeShaderMap_pTable;
    bool BeginTechniqueCS(uint32_t key);
};

extern uint32_t* BSShader_pCurrentComputeShader;

bool BSShader::BeginTechniqueCS(uint32_t auiCsID)
{
    HashEntry* found = 0;
    if (ComputeShaderMap_pTable != 0) {
        HashEntry* entry = &ComputeShaderMap_pTable[(ComputeShaderMap_uiSize - 1) & auiCsID];
        if (entry != 0 && entry->next != 0) {
            do {
                if (*entry->key == auiCsID) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != ComputeShaderMap_pTerminator);
        }
    }
    bool ok = found != 0;
    if (ok)
        BSShader_pCurrentComputeShader = found->key;
    return ok;
}
}   // namespace ns_BSShader_BeginTechniqueCS

// @f4 0x142892020  bsshader/BSShader.cpp:938
namespace ns_BSShader_EndTechnique {
extern void* BSShader_pCurrentVertexShader;
extern void* BSShader_pCurrentHullShader;
extern void* BSShader_pCurrentDomainShader;
extern void* BSShader_pCurrentPixelShader;
extern void* BSShader_pCurrentComputeShader;

int BSShader_EndTechnique()
{
    BSShader_pCurrentVertexShader = 0;
    BSShader_pCurrentHullShader = 0;
    BSShader_pCurrentDomainShader = 0;
    BSShader_pCurrentPixelShader = 0;
    BSShader_pCurrentComputeShader = 0;
    return 0;
}
}   // namespace ns_BSShader_EndTechnique

// @f4 0x142892050  bscore/bsthashmap.h:304
namespace ns_BSTHashMapBase_ClearEach_ComputeShader {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer(void*);

void BSTHashMapBase_ClearEach_ComputeShader(Object* apArg1)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_ClearEach_ComputeShader

// @f4 0x142892060  bscore/bsthashmap.h:304
namespace ns_BSTHashMapBase_ClearEach_DomainShader {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSContainer(void*);

void BSTHashMapBase_ClearEach_DomainShader(Object* apArg1)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSContainer(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_ClearEach_DomainShader

// @f4 0x142892070  bscore/bsthashmap.h:304
namespace ns_BSTHashMapBase_ClearEach_HullShader {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer(void*);

void BSTHashMapBase_ClearEach_HullShader(Object* apArg1)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_ClearEach_HullShader

// @f4 0x142892080  bscore/bsthashmap.h:304
namespace ns_BSTHashMapBase_ClearEach_PixelShader {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer(void*);

void BSTHashMapBase_ClearEach_PixelShader(Object* apArg1)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_ClearEach_PixelShader

// @f4 0x142892090  bscore/bsthashmap.h:304
namespace ns_BSTHashMapBase_ClearEach_VertexShader {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer(void*);

void BSTHashMapBase_ClearEach_VertexShader(Object* apArg1)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_ClearEach_VertexShader

// @f4 0x1428920a0  bscore/BSTScatterTable.h:1234
namespace ns_BSTScatterTableBase_ClearEachImpl_ComputeShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer();

void BSTScatterTableBase_ClearEachImpl_ComputeShader(void)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer();
    return;
}
}   // namespace ns_BSTScatterTableBase_ClearEachImpl_ComputeShader

// @f4 0x1428920b0  bscore/BSTScatterTable.h:1234
namespace ns_BSTScatterTableBase_ClearEachImpl_DomainShader {
// src: PC_PDB_2019 0x1428920b0
namespace BSGraphics {
    class DomainShader;
}

namespace BSContainer {
    template <class Key, class Value>
    class HashMapDeleter;
}

namespace BSShaderTechniqueIDMap {
    template <class Key, class Value>
    struct Traits;
}

template <class Traits>
class BSTScatterTableBase
{
protected:
    template <class Functor>
    void ClearEachImpl(Functor& aFunctor, bool abFreeMemory);

private:
    template <class Functor>
    void KillTable(Functor& aFunctor, bool abFreeMemory);
};

// src: PC_PDB_2019 0x1428920b0
template <>
template <>
void BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::DomainShader*> >::
    ClearEachImpl<BSContainer::HashMapDeleter<unsigned int, BSGraphics::DomainShader*> >(
        BSContainer::HashMapDeleter<unsigned int, BSGraphics::DomainShader*>& aFunctor, bool abFreeMemory)
{
    KillTable(aFunctor, abFreeMemory);
}
}   // namespace ns_BSTScatterTableBase_ClearEachImpl_DomainShader

// @f4 0x1428920c0  bscore/BSTScatterTable.h:1234
namespace ns_BSTScatterTableBase_ClearEachImpl_HullShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer();

void BSTScatterTableBase_ClearEachImpl_HullShader(void)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer();
    return;
}
}   // namespace ns_BSTScatterTableBase_ClearEachImpl_HullShader

// @f4 0x1428920d0  bscore/BSTScatterTable.h:1234
namespace ns_BSTScatterTableBase_ClearEachImpl_PixelShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer();

void BSTScatterTableBase_ClearEachImpl_PixelShader(void)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer();
    return;
}
}   // namespace ns_BSTScatterTableBase_ClearEachImpl_PixelShader

// @f4 0x1428920e0  bscore/BSTScatterTable.h:1234
namespace ns_BSTScatterTableBase_ClearEachImpl_VertexShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer();

void BSTScatterTableBase_ClearEachImpl_VertexShader(void)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer();
    return;
}
}   // namespace ns_BSTScatterTableBase_ClearEachImpl_VertexShader

// @f4 0x1428920f0  bscore/bsthashmaputils.h:49
namespace ns_BSContainer_ClearHashMap_ComputeShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void BSContainer_ClearHashMap_ComputeShader(__int64 aHashMap, unsigned char abFreeMemory)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, abFreeMemory, v1002, v1003, aHashMap);
      BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace ns_BSContainer_ClearHashMap_ComputeShader

// @f4 0x142892110  bscore/bsthashmaputils.h:49
namespace ns_BSContainer_ClearHashMap_DomainShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSContainer(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void BSContainer_ClearHashMap_DomainShader(__int64 aHashMap, unsigned char abFreeMemory)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, abFreeMemory, v1002, v1003, aHashMap);
      BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSContainer((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace ns_BSContainer_ClearHashMap_DomainShader

// @f4 0x142892130  bscore/bsthashmaputils.h:49
namespace ns_BSContainer_ClearHashMap_HullShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void BSContainer_ClearHashMap_HullShader(__int64 aHashMap, unsigned char abFreeMemory)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, abFreeMemory, v1002, v1003, aHashMap);
      BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace ns_BSContainer_ClearHashMap_HullShader

// @f4 0x142892150  bscore/bsthashmaputils.h:49
namespace ns_BSContainer_ClearHashMap_PixelShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void BSContainer_ClearHashMap_PixelShader(__int64 aHashMap, unsigned char abFreeMemory)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, abFreeMemory, v1002, v1003, aHashMap);
      BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace ns_BSContainer_ClearHashMap_PixelShader

// @f4 0x142892170  bscore/bsthashmaputils.h:49
namespace ns_BSContainer_ClearHashMap_VertexShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void BSContainer_ClearHashMap_VertexShader(__int64 aHashMap, unsigned char abFreeMemory)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, abFreeMemory, v1002, v1003, aHashMap);
      BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace ns_BSContainer_ClearHashMap_VertexShader

// @f4 0x142892190  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_ComputeShader {
struct HashEntry {
    uint32_t* key;
    HashEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry* end;
};

bool BSTScatterTableKernel_GetAt_ComputeShader(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, uint32_t* aKey, uint32_t** aValue)
{
    HashEntry* found = 0;
    if (apTable != 0) {
        HashEntry* entry = &apTable[(table->bucketCount - 1) & auiHashValue];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *aKey;
            do {
                if (*entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *aValue = found->key;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ComputeShader

// @f4 0x1428921f0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader {
struct HashEntry {
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable {
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint32_t& key) const
    {
        found = nullptr;
        if (buckets) {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader(HashEntry* buckets, uint32_t hash, const uint32_t& key, void*& value) const;
};

bool HashTable::BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader(HashEntry* apTable, uint32_t auiHashValue, const uint32_t& aKey, void*& aValue) const
{
    HashEntry* entry;
    Find(entry, apTable, auiHashValue, aKey);
    const bool found = entry != nullptr;
    if (found) {
        aValue = entry->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader

// @f4 0x142892260  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_2 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_2(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_2

// @f4 0x1428922d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSShader {

// One chained hash-table slot.  src: reasoned name
struct HashEntry {
	uint32_t* key;              // 00
	HashEntry* next;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	HashEntry* buckets; // 20
};

typedef void (*EntryCallback)(uint32_t* value, uint32_t** key);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Runs the callback on every chained node, optionally frees the bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSShader(HashTable* table, EntryCallback aFunctor, bool abFreeMemory)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				uint32_t* key = entry->key;
				uint32_t value = *key;
				aFunctor(&value, &key);
				entry->next = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSShader

// @f4 0x142892390  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSShader {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSShader(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSShader

// @f4 0x142892450  bscore/BSTScatterTable.h:962
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSShader(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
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

// @f4 0x142892510  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSShader {

// One chained hash-table slot.  src: reasoned name
struct HashEntry {
	uint32_t* key;              // 00
	HashEntry* next;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	HashEntry* buckets; // 20
};

typedef void (*EntryCallback)(uint32_t* value, uint32_t** key);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Runs the callback on every chained node, optionally frees the bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSShader(HashTable* table, EntryCallback aFunctor, bool abFreeMemory)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				uint32_t* key = entry->key;
				uint32_t value = *key;
				aFunctor(&value, &key);
				entry->next = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSShader

// @f4 0x1428925d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSShader {

// One chained hash-table slot.  src: reasoned name
struct HashEntry {
	uint32_t* key;              // 00
	HashEntry* next;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	HashEntry* buckets; // 20
};

typedef void (*EntryCallback)(uint32_t* value, uint32_t** key);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Runs the callback on every chained node, optionally frees the bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSShader(HashTable* table, EntryCallback aFunctor, bool abFreeMemory)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				uint32_t* key = entry->key;
				uint32_t value = *key;
				aFunctor(&value, &key);
				entry->next = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSShader

// @f4 0x142892690  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer {
struct ResourceKey;
struct KeyPool;
extern KeyPool BSGraphics_gRenderer;
void BSGraphics_Renderer_DestroyShader_ComputeShader(KeyPool* pool, ResourceKey* key);

struct ResourceEntry
{
    ResourceKey* key;
    void* occupancy;

    void Clear()
    {
        if (occupancy)
        {
            BSGraphics_Renderer_DestroyShader_ComputeShader(&BSGraphics_gRenderer, key);
            occupancy = 0;
        }
    }
};

struct ResourceTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t available;
    uint32_t nextFree;
    void* sentinel;
    void* allocator;
    ResourceEntry* entries;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer(ResourceTable* table, void* aFunctor, bool abFreeMemory)
{
    ResourceEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                entry->Clear();
                ++entry;
            }
            while (remaining);
        }

        if (abFreeMemory)
        {
            ResourceEntry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    table->available = table->capacity;
    table->nextFree = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer

// @f4 0x142892750  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSContainer {

// One chained hash-table slot.
struct HashEntry {
	void* key;                  // 00
	void* value;                // 08
	HashEntry* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	HashEntry* buckets; // 20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t BSGraphics_gRenderer;

void BSGraphics_Renderer_DestroyShader_DomainShader(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSContainer(HashTable* table, void* aFunctor, bool abFreeMemory)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				BSGraphics_Renderer_DestroyShader_DomainShader(&BSGraphics_gRenderer, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSContainer

// @f4 0x142892810  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer {

// One chained hash-table slot.
struct HashEntry {
	void* key;                  // 00
	void* value;                // 08
	HashEntry* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	HashEntry* buckets; // 20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t BSGraphics_gRenderer;

void BSGraphics_Renderer_DestroyShader_HullShader(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer(HashTable* table, void* aFunctor, bool abFreeMemory)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				BSGraphics_Renderer_DestroyShader_HullShader(&BSGraphics_gRenderer, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer

// @f4 0x1428928d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer {

// One chained hash-table slot.  src: reasoned name
struct HashEntry {
	void* key;                  // 00
	HashEntry* next;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	HashEntry* buckets; // 20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t BSGraphics_gRenderer;

void BSGraphics_Renderer_DestroyShader_PixelShader(uint8_t* owner, void* key);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer(HashTable* table, void* aFunctor, bool abFreeMemory)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				BSGraphics_Renderer_DestroyShader_PixelShader(&BSGraphics_gRenderer, entry->key);
				entry->next = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer

// @f4 0x142892990  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer {

// One chained hash-table slot.  src: reasoned name
struct HashEntry {
	void* key;                  // 00
	HashEntry* next;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	HashEntry* buckets; // 20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t BSGraphics_gRenderer;

void BSGraphics_Renderer_DestroyShader_VertexShader(uint8_t* owner, void* key);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer(HashTable* table, void* aFunctor, bool abFreeMemory)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				BSGraphics_Renderer_DestroyShader_VertexShader(&BSGraphics_gRenderer, entry->key);
				entry->next = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer

// @f4 0x142892a50  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_NoOpPreviousValueFunctor {
struct KeyObj {
    uint32_t key;
};

struct ScatterEntry {
    KeyObj* value;
    ScatterEntry* next;

    void Set(KeyObj* const& newValue, ScatterEntry* nextEntry) {
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ComputeShader(ScatterTable* table, ScatterEntry* entries);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert intrusive-key object pointer into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, KeyObj* const* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, KeyObj* const* aValue) {
    bool result = false;
    if (apTable) {
        ScatterEntry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->value->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ComputeShader(this, apTable);
                if (freeEntry) {
                    ScatterEntry* home = &apTable[entry->value->key & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        entry->Set(*aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_NoOpPreviousValueFunctor

// @f4 0x142892bc0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_DomainShader(ScatterTable* table, ScatterEntry* entries);

struct ScatterTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    static void SetEntry(ScatterEntry* entry, const uint32_t* key, const uint64_t* value, ScatterEntry* next) {
        entry->key = *key;
        entry->value = *value;
        entry->next = next;
    }

    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

// src: reasoned name (BSTScatterTable::InsertEntry identity-hash 24B entry)
bool ScatterTable::InsertEntry(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (apTable) {
        ScatterEntry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            SetEntry(entry, aKey, aValue, sentinel);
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
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_DomainShader(this, apTable);
                if (freeEntry) {
                    ScatterEntry* home = &apTable[entry->key & (capacity - 1)];
                    if (entry == home) {
                        SetEntry(freeEntry, aKey, aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != entry) {
                            prev = prev->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        prev->next = freeEntry;
                        SetEntry(entry, aKey, aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_NoOpPreviousValueFunctor

// @f4 0x142892d30  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_HullShader(ScatterTable* table, ScatterEntry* entries);

struct ScatterTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    static void SetEntry(ScatterEntry* entry, const uint32_t* key, const uint64_t* value, ScatterEntry* next) {
        entry->key = *key;
        entry->value = *value;
        entry->next = next;
    }

    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

// src: reasoned name (BSTScatterTable::InsertEntry identity-hash 24B entry)
bool ScatterTable::InsertEntry(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (apTable) {
        ScatterEntry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            SetEntry(entry, aKey, aValue, sentinel);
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
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_HullShader(this, apTable);
                if (freeEntry) {
                    ScatterEntry* home = &apTable[entry->key & (capacity - 1)];
                    if (entry == home) {
                        SetEntry(freeEntry, aKey, aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != entry) {
                            prev = prev->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        prev->next = freeEntry;
                        SetEntry(entry, aKey, aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_NoOpPreviousValueFunctor

// @f4 0x142892ea0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_NoOpPreviousValueFunctor {
struct KeyObj {
    uint32_t key;
};

struct ScatterEntry {
    KeyObj* value;
    ScatterEntry* next;

    void Set(KeyObj* const& newValue, ScatterEntry* nextEntry) {
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PixelShader(ScatterTable* table, ScatterEntry* entries);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert intrusive-key object pointer into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, KeyObj* const* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, KeyObj* const* aValue) {
    bool result = false;
    if (apTable) {
        ScatterEntry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->value->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PixelShader(this, apTable);
                if (freeEntry) {
                    ScatterEntry* home = &apTable[entry->value->key & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        entry->Set(*aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_NoOpPreviousValueFunctor

// @f4 0x142893010  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_NoOpPreviousValueFunctor {
struct KeyObj {
    uint32_t key;
};

struct ScatterEntry {
    KeyObj* value;
    ScatterEntry* next;

    void Set(KeyObj* const& newValue, ScatterEntry* nextEntry) {
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_VertexShader(ScatterTable* table, ScatterEntry* entries);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert intrusive-key object pointer into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, KeyObj* const* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, KeyObj* const* aValue) {
    bool result = false;
    if (apTable) {
        ScatterEntry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->value->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_VertexShader(this, apTable);
                if (freeEntry) {
                    ScatterEntry* home = &apTable[entry->value->key & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        entry->Set(*aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_NoOpPreviousValueFunctor

// @f4 0x142893180  bscore/BSTScatterTable.h:1058
// Reasoned: a hash table that grows until an insert succeeds.
struct BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSTScatterTableKernel_Table
{
    bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_NoOpPreviousValueFunctor(void* entries, uint32_t hash, const uint32_t* key, void* value, void* extra); // tries to insert
    void BSTScatterTableBase_Rehash_ComputeShader();                                                                         // grows
    void BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSTScatterTableKernel(const uint32_t* key, void* value, void* extra);

    uint8_t unk00[0x20];
    void*   entries; // 0x20
};

void BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSTScatterTableKernel_Table::BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSTScatterTableKernel(const uint32_t* key, void* value, void* extra)
{
    uint32_t hash = *key;
    while (!BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_NoOpPreviousValueFunctor(entries, hash, key, value, extra))
        BSTScatterTableBase_Rehash_ComputeShader();
}

// @f4 0x142893210  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSTScatterTableKernel {
struct Table
{
    uint8_t pad[0x20];
    void* data;
};

bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_NoOpPreviousValueFunctor(Table* table, void* data, uint32_t hash, uint32_t* key, void* a, void* b);
void BSTScatterTableBase_Rehash_DomainShader(Table* table);

bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSTScatterTableKernel(Table* table, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hash = *aKey;
    bool inserted = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_NoOpPreviousValueFunctor(table, table->data, hash, aKey, aValue, arPreviousValue);
    while (!inserted)
    {
        BSTScatterTableBase_Rehash_DomainShader(table);
        inserted = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_NoOpPreviousValueFunctor(table, table->data, hash, aKey, aValue, arPreviousValue);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSTScatterTableKernel

// @f4 0x1428932a0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSTScatterTableKernel {
struct SearchTable {
    uint8_t unk_00[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_NoOpPreviousValueFunctor(SearchTable* table, void* entries, int key, const int* keyRef, void* first, void* second);
void BSTScatterTableBase_Rehash_HullShader(SearchTable* table);

// BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSTScatterTableKernel: probes the table, refreshing it until the probe succeeds.
bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSTScatterTableKernel(SearchTable* table, const int* aKey, void* aValue, void* arPreviousValue)
{
    int key = *aKey;
    bool found = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_NoOpPreviousValueFunctor(table, table->entries, key, aKey, aValue, arPreviousValue);
    while (!found) {
        BSTScatterTableBase_Rehash_HullShader(table);
        found = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_NoOpPreviousValueFunctor(table, table->entries, key, aKey, aValue, arPreviousValue);
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSTScatterTableKernel

// @f4 0x142893330  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSTScatterTableKernel {
struct SearchTable {
    uint8_t unk_00[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_NoOpPreviousValueFunctor(SearchTable* table, void* entries, int key, const int* keyRef, void* first, void* second);
void BSTScatterTableBase_Rehash_PixelShader(SearchTable* table);

// BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSTScatterTableKernel: probes the table, refreshing it until the probe succeeds.
bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSTScatterTableKernel(SearchTable* table, const int* aKey, void* aValue, void* arPreviousValue)
{
    int key = *aKey;
    bool found = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_NoOpPreviousValueFunctor(table, table->entries, key, aKey, aValue, arPreviousValue);
    while (!found) {
        BSTScatterTableBase_Rehash_PixelShader(table);
        found = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_NoOpPreviousValueFunctor(table, table->entries, key, aKey, aValue, arPreviousValue);
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSTScatterTableKernel

// @f4 0x1428933c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSTScatterTableKernel {
struct SearchTable {
    uint8_t unk_00[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_NoOpPreviousValueFunctor(SearchTable* table, void* entries, int key, const int* keyRef, void* first, void* second);
void BSTScatterTableBase_Rehash_VertexShader(SearchTable* table);

// BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSTScatterTableKernel: probes the table, refreshing it until the probe succeeds.
bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSTScatterTableKernel(SearchTable* table, const int* aKey, void* aValue, void* arPreviousValue)
{
    int key = *aKey;
    bool found = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_NoOpPreviousValueFunctor(table, table->entries, key, aKey, aValue, arPreviousValue);
    while (!found) {
        BSTScatterTableBase_Rehash_VertexShader(table);
        found = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_NoOpPreviousValueFunctor(table, table->entries, key, aKey, aValue, arPreviousValue);
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSTScatterTableKernel

// @f4 0x1428939d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ComputeShader {
extern "C" void BSTScatterTableKernel_NoOpFunctor_ComputeShader(void* a, void* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[4];
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* ptr20;
};

struct Node {
    void* unk00;
    void* unk08;
};

extern "C" void BSTScatterTableBase_dtor_ComputeShader(Cls* self)
{
    Node* node = static_cast<Node*>(self->ptr20);
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->unk08 != nullptr) {
                    void* p = node->unk00;
                    uint32_t val = *reinterpret_cast<uint32_t*>(p);
                    BSTScatterTableKernel_NoOpFunctor_ComputeShader(&val, &p);
                    node->unk08 = nullptr;
                }
                node = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(node) + 0x10);
            } while (count != 0);
        }
        void* p20 = self->ptr20;
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p20, false);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->ptr20 = nullptr;
        self->unk0c = 0;
    } else {
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_ComputeShader

// @f4 0x142893a80  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_DomainShader {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_DomainShader(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_DomainShader(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_DomainShader(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_DomainShader

// @f4 0x142893b40  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_HullShader {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_HullShader(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_HullShader(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_HullShader(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_HullShader

// @f4 0x142893c00  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_PixelShader {
extern "C" void BSTScatterTableKernel_NoOpFunctor_PixelShader(void* a, void* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[4];
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* ptr20;
};

struct Node {
    void* unk00;
    void* unk08;
};

extern "C" void BSTScatterTableBase_dtor_PixelShader(Cls* self)
{
    Node* node = static_cast<Node*>(self->ptr20);
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->unk08 != nullptr) {
                    void* p = node->unk00;
                    uint32_t val = *reinterpret_cast<uint32_t*>(p);
                    BSTScatterTableKernel_NoOpFunctor_PixelShader(&val, &p);
                    node->unk08 = nullptr;
                }
                node = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(node) + 0x10);
            } while (count != 0);
        }
        void* p20 = self->ptr20;
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p20, false);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->ptr20 = nullptr;
        self->unk0c = 0;
    } else {
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_PixelShader

// @f4 0x142893cb0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_VertexShader {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

inline void Free(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
}

struct VertexShader
{
    uint32_t uiID;
};

struct Entry
{
    VertexShader* key;     // 0x00
    void* value;            // 0x08
};

void BSTScatterTableKernel_NoOpFunctor_VertexShader(VertexShader* copy, VertexShader** source);

struct Table
{
    char pad00[4];
    uint32_t count;         // 0x04
    uint32_t pad08;
    uint32_t pad0c;
    char pad10[0x10];
    Entry* entries;   // 0x20

    void BSTScatterTableBase_dtor_VertexShader();
};

void Table::BSTScatterTableBase_dtor_VertexShader()
{
    Entry* it = entries;
    if (it)
    {
        uint32_t n = count;
        while (n)
        {
            --n;
            if (it->value)
            {
                VertexShader* source = it->key;
                VertexShader copy;
                copy.uiID = source->uiID;
                BSTScatterTableKernel_NoOpFunctor_VertexShader(&copy, &source);
                it->value = 0;
            }
            ++it;
        }
        Entry* block = entries;
        Free(block);
        count = 0;
        pad08 = 0;
        entries = 0;
        pad0c = 0;
    }
    else
    {
        count = 0;
        pad08 = 0;
        pad0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_VertexShader

// @f4 0x142893f40  bsshader/BSShader.cpp:724
namespace ns_BSContainer_HashMapDeleter_operator_call_ComputeShader {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DestroyShader_ComputeShader(void*, void*, void*);

int BSContainer_HashMapDeleter_operator_call_ComputeShader(void* apArg1, void* apArg2, void* apItem)
{
    BSGraphics_Renderer_DestroyShader_ComputeShader(BSGraphics_gRenderer, apItem, apItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_ComputeShader

// @f4 0x142893f60  bsshader/BSShader.cpp:702
namespace ns_BSContainer_HashMapDeleter_operator_call_DomainShader {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DestroyShader_DomainShader(void*, void*, void*);

int BSContainer_HashMapDeleter_operator_call_DomainShader(void* apArg1, void* apArg2, void* apItem)
{
    BSGraphics_Renderer_DestroyShader_DomainShader(BSGraphics_gRenderer, apItem, apItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_DomainShader

// @f4 0x142893f80  bsshader/BSShader.cpp:691
namespace ns_BSContainer_HashMapDeleter_operator_call_HullShader {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DestroyShader_HullShader(void*, void*, void*);

int BSContainer_HashMapDeleter_operator_call_HullShader(void* apArg1, void* apArg2, void* apItem)
{
    BSGraphics_Renderer_DestroyShader_HullShader(BSGraphics_gRenderer, apItem, apItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_HullShader

// @f4 0x142893fa0  bsshader/BSShader.cpp:713
namespace ns_BSContainer_HashMapDeleter_operator_call_PixelShader {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DestroyShader_PixelShader(void*, void*, void*);

int BSContainer_HashMapDeleter_operator_call_PixelShader(void* apArg1, void* apArg2, void* apItem)
{
    BSGraphics_Renderer_DestroyShader_PixelShader(BSGraphics_gRenderer, apItem, apItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_PixelShader

// @f4 0x142893fc0  bsshader/BSShader.cpp:680
namespace ns_BSContainer_HashMapDeleter_operator_call_VertexShader {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DestroyShader_VertexShader(void*, void*, void*);

int BSContainer_HashMapDeleter_operator_call_VertexShader(void* apArg1, void* apArg2, void* apItem)
{
    BSGraphics_Renderer_DestroyShader_VertexShader(BSGraphics_gRenderer, apItem, apItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_VertexShader

// @f4 0x142893fe0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ComputeShader {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_ComputeShader(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ComputeShader

// @f4 0x142894030
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_DomainShader {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_DomainShader(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_DomainShader(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_DomainShader

// @f4 0x142894080
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_HullShader {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_HullShader(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_HullShader

// @f4 0x1428940d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PixelShader {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_PixelShader(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PixelShader

// @f4 0x142894120
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_VertexShader {
struct MemoryManager;
struct ResourceLink {
    void* owner;
    void* resource;
};

extern "C" {
    extern int32_t MemoryManager_Instance_uiinitFence;
    extern MemoryManager MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
    void MemoryManager_Deallocate(MemoryManager*, void*, bool);
}

ResourceLink* BSTScatterTableEntry_scalar_deleting_dtor_VertexShader(ResourceLink* link, unsigned flags)
{
    link->resource = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, link, false);
    }
    return link;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_VertexShader

// @f4 0x142894170
namespace ns_BSShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShader_dtor(void*, int);

void* BSShader_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSShader_scalar_deleting_dtor

// @f4 0x1428941d0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ComputeShader {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_ComputeShader(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ComputeShader

// @f4 0x142894220  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_DomainShader {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_DomainShader(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_DomainShader

// @f4 0x142894270  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_HullShader {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_HullShader(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_HullShader

// @f4 0x1428942c0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_PixelShader {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PixelShader(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PixelShader

// @f4 0x142894310  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_VertexShader {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_VertexShader(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_VertexShader

// @f4 0x142894400  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ComputeShader {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ComputeShader(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ComputeShader

// @f4 0x142894440  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_DomainShader {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_DomainShader(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_DomainShader

// @f4 0x142894480  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_HullShader {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_HullShader(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_HullShader

// @f4 0x1428944c0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_PixelShader {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_PixelShader(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_PixelShader

// @f4 0x142894500  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_VertexShader {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_VertexShader(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_VertexShader

// @f4 0x142894700  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_3 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_3(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_3(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_3

// @f4 0x142894760  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_4 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_4(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_4(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_4

// @f4 0x1428948e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ComputeShader {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_ComputeShader(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ComputeShader

// @f4 0x142894930  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_DomainShader {
// BSTScatterTableEntry<uint, BSGraphics::DomainShader*>: one slot of the hash table.
struct UintBSGraphics_DomainShaderEntry {
    uint32_t key;
    void* value;
    UintBSGraphics_DomainShaderEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSGraphics::DomainShader*: the counts of a hash table.
struct UintBSGraphics_DomainShaderEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSGraphics_DomainShaderEntry* GetNewEntry(UintBSGraphics_DomainShaderEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSGraphics_DomainShaderEntry* UintBSGraphics_DomainShaderEntryKernel::GetNewEntry(UintBSGraphics_DomainShaderEntry* apTable)
{
    UintBSGraphics_DomainShaderEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_DomainShader

// @f4 0x142894990  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_HullShader {
// BSTScatterTableEntry<uint, BSGraphics::HullShader*>: one slot of the hash table.
struct UintBSGraphics_HullShaderEntry {
    uint32_t key;
    void* value;
    UintBSGraphics_HullShaderEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSGraphics::HullShader*: the counts of a hash table.
struct UintBSGraphics_HullShaderEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSGraphics_HullShaderEntry* GetNewEntry(UintBSGraphics_HullShaderEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSGraphics_HullShaderEntry* UintBSGraphics_HullShaderEntryKernel::GetNewEntry(UintBSGraphics_HullShaderEntry* apTable)
{
    UintBSGraphics_HullShaderEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_HullShader

// @f4 0x1428949f0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_PixelShader {
struct HashEntry
{
    void* value;
    HashEntry* next;
};


HashEntry* BSTScatterTableKernel_GetNewEntry_PixelShader(HashTable* table, HashEntry* apTable)
{
    HashEntry* freeEntry = 0;
    uint32_t freeCount = table->freeCount;
    if (freeCount)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &apTable[index];
            freeEntry = entry->next == 0 ? entry : freeEntry;
        }
        while (!freeEntry);
        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PixelShader

// @f4 0x142894a40  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_VertexShader {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_VertexShader(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_VertexShader

// @f4 0x142894a90  bsgraphics/win32/BSGraphicsRenderer.inl:1491
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    int value;
};

// Reads the value through the second argument.
int BSGraphics_Renderer_GetShaderID_ComputeShader(void*, Owner* p)
{
    return p->value;
}

// @f4 0x142894aa0  bsgraphics/win32/BSGraphicsRenderer.inl:1473
int BSGraphics_Renderer_GetShaderID_DomainShader(void* self, int* value)
{
    return *value;
}

// @f4 0x142894ab0  bsgraphics/win32/BSGraphicsRenderer.inl:1464
int BSGraphics_Renderer_GetShaderID_HullShader(void* self, int* value)
{
    return *value;
}

// @f4 0x142894ac0  bsshader/BSShader.h:97
void BSsprintf_char_uint64(void* buffer, uint32_t size, const char* format, uint32_t value);

// Writes "BSShader - Unspecified: <value>" into the buffer.
void BSShader_GetTechniqueName(void* unused, uint32_t value, void* buffer, uint32_t size)
{
    BSsprintf_char_uint64(buffer, size, "BSShader - Unspecified: %u", value);
}

// @f4 0x142894ae0  bscore/BSTScatterTable.h:217
void *BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader(const void *object, void *base, uint32_t mask) {
  const char *bytes = static_cast<const char *>(object);
  uint64_t index = (*reinterpret_cast<const uint32_t *>(bytes + 4) - 1) & mask;
  return static_cast<char *>(base) + index * 16;
}

// @f4 0x142894b00  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}

// @f4 0x142894b20  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_3(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x142894b40  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_4(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x142894b60  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_5 {
// Scatter table bookkeeping (BSTScatterTable layout).
struct ScatterTable
{
    uint32_t pad;
    uint32_t capacity;  // 0x04

    ScatterEntry* BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_5(ScatterEntry* entries, uint32_t hash) const;
};

// The home slot of a hash.
ScatterEntry* ScatterTable::BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_5(ScatterEntry* apTable, uint32_t auiHashValue) const
{
    return &apTable[auiHashValue & (capacity - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_5

// @f4 0x142894b80  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_6 {

struct HashTable
{
    uint32_t size;
    uint32_t capacity;

    HashEntry* BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_6(HashEntry* entries, uint32_t hash) const;
};

HashEntry* HashTable::BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_6(HashEntry* apTable, uint32_t auiHashValue) const
{
    const size_t mask = capacity - 1;
    const size_t bucket = mask & static_cast<size_t>(auiHashValue);
    return &apTable[bucket];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_6

// @f4 0x142894ba0  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_PixelShader(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}

// @f4 0x142894bc0  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_VertexShader(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}

// @f4 0x142894be0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_ComputeShader(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x142894bf0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_DomainShader(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x142894c00  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_HullShader(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x142894c10  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_ComputeShader {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots(ScatterTableHeader* table, ScatterTableSlot16* apTable)
{
    if (apTable)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++apTable)
            apTable->next = 0;
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_ComputeShader

// @f4 0x142894c30  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_DomainShader(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x142894c50  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_HullShader {
// BSTScatterTableKernel_InitializeTable_HullShader: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_HullShader(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_HullShader(Entry* apTable)
{
    if (apTable) {
        for (uint32_t n = count; n; --n, ++apTable) {
            apTable->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_HullShader

// @f4 0x142894c70  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_PixelShader {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots(ScatterTableHeader* table, ScatterTableSlot16* apTable)
{
    if (apTable)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++apTable)
            apTable->next = 0;
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_PixelShader

// @f4 0x142894c90  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_VertexShader {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots(ScatterTableHeader* table, ScatterTableSlot16* apTable)
{
    if (apTable)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++apTable)
            apTable->next = 0;
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_VertexShader

// @f4 0x142894cb0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ComputeShader {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ComputeShader()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ComputeShader

// @f4 0x142894cc0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_DomainShader {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_DomainShader()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_DomainShader

// @f4 0x142894cd0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_HullShader {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_HullShader()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_HullShader

// @f4 0x142894ce0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_PixelShader {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_PixelShader()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_PixelShader

// @f4 0x142894cf0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_VertexShader {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_VertexShader()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_VertexShader

// @f4 0x142894d00  bscore/BSTScatterTable.h:1615
// BSTScatterTableDefaultKVStorage_QKey_BSGraphics: hands its argument back unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_BSGraphics(void* self)
{
    return self;
}

// @f4 0x142894d10  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_unsigned_int_BSGraphics_HullShader_QKey(void* self) {
    return self;
}

// @f4 0x142894d20  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_ComputeShader {
struct Self {
    int* ptr;
};

// src: reasoned - reads the dword behind the pointer field
int BSTScatterTableEntry_QKey_ComputeShader(Self* self)
{
    return *self->ptr;
}
}   // namespace ns_BSTScatterTableEntry_QKey_ComputeShader

// @f4 0x142894d30  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_DomainShader(void* self) {
    return self;
}

// @f4 0x142894d40  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_HullShader(void* self) {
    return self;
}

// @f4 0x142894d50  bsshader/bsshadertechniqueidmap.h:64
namespace ns_BSShaderTechniqueIDMap_StoragePolicy_QKey {
struct Self {
    int* ptr;
};

// src: reasoned - reads the dword behind the pointer field
int BSShaderTechniqueIDMap_StoragePolicy_QKey(Self* self)
{
    return *self->ptr;
}
}   // namespace ns_BSShaderTechniqueIDMap_StoragePolicy_QKey

// @f4 0x142894d60  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_ComputeShader {
extern char BSTScatterTableKernel_deadbeef_ComputeShader;

char *BSTScatterTableKernel_QTerminatorAddr_ComputeShader() { return &BSTScatterTableKernel_deadbeef_ComputeShader; }
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_ComputeShader

// @f4 0x142894d70  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_DomainShader {
extern char BSTScatterTableKernel_deadbeef_DomainShader;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_DomainShader() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_DomainShader() const
{
    return &BSTScatterTableKernel_deadbeef_DomainShader;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_DomainShader

// @f4 0x142894d80  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_HullShader {
extern char BSTScatterTableKernel_deadbeef_HullShader;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_HullShader() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_HullShader() const
{
    return &BSTScatterTableKernel_deadbeef_HullShader;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_HullShader

// @f4 0x142894d90  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_PixelShader {
extern char BSTScatterTableKernel_deadbeef_PixelShader;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_PixelShader() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_PixelShader() const
{
    return &BSTScatterTableKernel_deadbeef_PixelShader;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_PixelShader

// @f4 0x142894da0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_VertexShader {
extern char BSTScatterTableKernel_deadbeef_VertexShader;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_VertexShader() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_VertexShader() const
{
    return &BSTScatterTableKernel_deadbeef_VertexShader;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_VertexShader

// @f4 0x142894db0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_DomainShader {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_DomainShader(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_DomainShader

// @f4 0x142894dc0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_HullShader {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_HullShader(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_HullShader

// @f4 0x142894dd0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_ComputeShader {
struct UnkObject {
    void* unk00;
};

void* BSTScatterTableEntry_QValue_ComputeShader(UnkObject* self) {
    return self->unk00;
}
}   // namespace ns_BSTScatterTableEntry_QValue_ComputeShader

// @f4 0x142894de0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_DomainShader {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_DomainShader(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_DomainShader

// @f4 0x142894df0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_HullShader {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_HullShader(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_HullShader

// @f4 0x142894e00  bsshader/bsshadertechniqueidmap.h:66
namespace ns_BSShaderTechniqueIDMap_StoragePolicy_QValue {
struct UnkObject {
    void* unk00;
};

void* BSShaderTechniqueIDMap_StoragePolicy_QValue(UnkObject* self) {
    return self->unk00;
}
}   // namespace ns_BSShaderTechniqueIDMap_StoragePolicy_QValue

// @f4 0x142894e10  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ComputeShader {
extern unsigned int MemoryManager_Instance_uiinitFence;      // pool state word
extern unsigned char MemoryManager_Instance_cbuffer[];   // pool lock storage

// Private stand-ins (Q5 debt): intrusive hash chain cells.
struct ComputeShader {
    unsigned int hash;
};

struct MapBucket {
    ComputeShader* entry;
    MapBucket* next;
};

// Private stand-in (Q5 debt): hash table header with the bucket array.
struct HashMap {
    char pad0000[4];
    unsigned int bucketCount;   // 0x04
    unsigned int field8;        // 0x08
    unsigned int growAt;        // 0x0C
    char pad0010[0x10];
    MapBucket* buckets;         // 0x20
};

void  MemoryManager_UpdateInitState(void* lock, void* state);
void* MemoryManager_Allocate(void* lock, unsigned long long size, void* a3, void* a4);
void  MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);
void  BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_StoragePolicy(HashMap* self, MapBucket* table, unsigned int hash,
                    MapBucket* bucket);

// Doubles the bucket table (minimum 8 slots), taking it from the guarded
// pool, clears the chain links, re-inserts the still-linked buckets of the
// old table into the new one, then hands the old block back to the pool.
void BSTScatterTableBase_Rehash_ComputeShader(HashMap* self)
{
    unsigned int oldCount = self->bucketCount;
    MapBucket* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    MapBucket* newTable = (MapBucket*)MemoryManager_Allocate(
        &MemoryManager_Instance_cbuffer, static_cast<unsigned long long>(newCount) << 4, NULL,
        NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        MapBucket* slot = newTable;
        do {
            slot->next = NULL;
            ++slot;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        MapBucket* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_StoragePolicy(self, self->buckets, s->entry->hash, s);
                }
                ++s;
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldTable, 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ComputeShader

// @f4 0x142894f10  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_DomainShader {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

struct Entry_BSTScatterTableBase_Rehash_DomainShader
{
    unsigned int key;
    unsigned int pad04;
    void* value[1];
    Entry_BSTScatterTableBase_Rehash_DomainShader* next;
};

struct Table_BSTScatterTableBase_Rehash_DomainShader
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_DomainShader* entries;
};

void BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_BSTScatterTableDefaultKVStorage(Table_BSTScatterTableBase_Rehash_DomainShader* table, Entry_BSTScatterTableBase_Rehash_DomainShader* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_DomainShader* source);

void BSTScatterTableBase_Rehash_DomainShader(Table_BSTScatterTableBase_Rehash_DomainShader* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_DomainShader* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_DomainShader* entries = (Entry_BSTScatterTableBase_Rehash_DomainShader*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_DomainShader), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_DomainShader* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_BSTScatterTableDefaultKVStorage(table, table->entries, e->key, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_DomainShader

// @f4 0x142895010  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_HullShader {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Allocates memory from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}


struct HashMap
{
    uint32_t pad00;
    uint32_t capacity;    // 0x04
    uint32_t freeCount;   // 0x08
    uint32_t freeOffset;  // 0x0c
    uint8_t pad10[0x10];
    MapEntry* entries;    // 0x20

    void BSTScatterTableBase_Rehash_HullShader();
};

void BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_BSTScatterTableDefaultKVStorage(HashMap* map, MapEntry* entries, uint32_t key, MapEntry* source);

// Doubles the table (eight slots to start) and re-inserts every used slot.
void HashMap::BSTScatterTableBase_Rehash_HullShader()
{
    uint32_t oldCapacity = capacity;
    MapEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    MapEntry* newEntries = (MapEntry*)GameHeapAllocate(sizeof(MapEntry) * newCapacity);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeOffset = newCapacity;
    if (newEntries)
    {
        for (uint32_t i = newCapacity; i != 0; --i)
        {
            newEntries->next = 0;
            ++newEntries;
        }
    }

    if (oldEntries)
    {
        MapEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
                BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_BSTScatterTableDefaultKVStorage(this, entries, entry->key, entry);
            ++entry;
        }
        GameHeapFree(oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_HullShader

// @f4 0x142895110  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_PixelShader {
extern unsigned int MemoryManager_Instance_uiinitFence;      // pool state word
extern unsigned char MemoryManager_Instance_cbuffer[];   // pool lock storage

// Private stand-ins (Q5 debt): intrusive hash chain cells.
struct PixelShader {
    unsigned int uiID;
};

struct MapBucket {
    PixelShader* entry;
    MapBucket* next;
};

// Private stand-in (Q5 debt): hash table header with the bucket array.
struct HashMap {
    char pad0000[4];
    unsigned int bucketCount;   // 0x04
    unsigned int field8;        // 0x08
    unsigned int growAt;        // 0x0C
    char pad0010[0x10];
    MapBucket* buckets;         // 0x20
};

void  MemoryManager_UpdateInitState(void* lock, void* state);
void* MemoryManager_Allocate(void* lock, unsigned long long size, void* a3, void* a4);
void  MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);
void  BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_StoragePolicy(HashMap* self, MapBucket* table, unsigned int hash,
                    MapBucket* bucket);

// Doubles the bucket table (minimum 8 slots), taking it from the guarded
// pool, clears the chain links, re-inserts the still-linked buckets of the
// old table into the new one, then hands the old block back to the pool.
void BSTScatterTableBase_Rehash_PixelShader(HashMap* self)
{
    unsigned int oldCount = self->bucketCount;
    MapBucket* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    MapBucket* newTable = (MapBucket*)MemoryManager_Allocate(
        &MemoryManager_Instance_cbuffer, static_cast<unsigned long long>(newCount) << 4, NULL,
        NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        MapBucket* slot = newTable;
        do {
            slot->next = NULL;
            ++slot;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        MapBucket* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_StoragePolicy(self, self->buckets, s->entry->uiID, s);
                }
                ++s;
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldTable, 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PixelShader

// @f4 0x142895210  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_VertexShader {
extern unsigned int MemoryManager_Instance_uiinitFence;      // pool state word
extern unsigned char MemoryManager_Instance_cbuffer[];   // pool lock storage

// Private stand-ins (Q5 debt): intrusive hash chain cells.
struct VertexShader {
    unsigned int uiID;
};

struct MapBucket {
    VertexShader* entry;
    MapBucket* next;
};

// Private stand-in (Q5 debt): hash table header with the bucket array.
struct HashMap {
    char pad0000[4];
    unsigned int bucketCount;   // 0x04
    unsigned int field8;        // 0x08
    unsigned int growAt;        // 0x0C
    char pad0010[0x10];
    MapBucket* buckets;         // 0x20
};

void  MemoryManager_UpdateInitState(void* lock, void* state);
void* MemoryManager_Allocate(void* lock, unsigned long long size, void* a3, void* a4);
void  MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);
void  BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_StoragePolicy(HashMap* self, MapBucket* table, unsigned int hash,
                    MapBucket* bucket);

// Doubles the bucket table (minimum 8 slots), taking it from the guarded
// pool, clears the chain links, re-inserts the still-linked buckets of the
// old table into the new one, then hands the old block back to the pool.
void BSTScatterTableBase_Rehash_VertexShader(HashMap* self)
{
    unsigned int oldCount = self->bucketCount;
    MapBucket* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    MapBucket* newTable = (MapBucket*)MemoryManager_Allocate(
        &MemoryManager_Instance_cbuffer, static_cast<unsigned long long>(newCount) << 4, NULL,
        NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        MapBucket* slot = newTable;
        do {
            slot->next = NULL;
            ++slot;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        MapBucket* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_StoragePolicy(self, self->buckets, s->entry->uiID, s);
                }
                ++s;
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldTable, 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_VertexShader

// @f4 0x142895360  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_StoragePolicy {
namespace BSGraphics
{
    class ComputeShader
    {
    public:
        uint32_t uiTechniqueID;     // 0x00: the map key
    };
}

namespace BSShaderTechniqueIDMap
{
    template <class K, class V>
    struct Traits
    {
    };

    struct StoragePolicy
    {
    };
}

template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K GetKey() const { return value->uiTechniqueID; }

    V value;                        // 0x00
    BSTScatterTableEntry* pNext;    // 0x08: null when the slot is free
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef BSTScatterTableEntry<unsigned int, BSGraphics::ComputeShader*, BSShaderTechniqueIDMap::StoragePolicy> Entry;

    bool SetAt(Entry* apTable, unsigned int auiHashValue, Entry* apEntry);

    Entry* GetFreeEntry(Entry* apTable)
    {
        Entry* pFree = 0;
        if (uiFree)
        {
            do
            {
                uiLastFree = (uiLastFree - 1) & (uiSize - 1);
                Entry* pEntry = &apTable[uiLastFree];
                if (!pEntry->pNext)
                    pFree = pEntry;
            } while (!pFree);
            --uiFree;
        }
        return pFree;
    }

    uint32_t uiPad00;           // 0x00
    uint32_t uiSize;            // 0x04
    uint32_t uiFree;            // 0x08
    uint32_t uiLastFree;        // 0x0c
    Entry* pEntryEnd;           // 0x10: chain terminator
};

// src: PC_PDB_2019 0x142895360
template <>
bool BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::ComputeShader*> >::SetAt(Entry* apTable, unsigned int auiHashValue, Entry* apEntry)
{
    if (apTable)
    {
        Entry* pBucket = &apTable[auiHashValue & (uiSize - 1)];
        if (!pBucket->pNext)
        {
            memcpy_s(pBucket, sizeof(Entry), apEntry, sizeof(Entry));
            pBucket->pNext = pEntryEnd;
            --uiFree;
            return true;
        }

        Entry* pFree = GetFreeEntry(apTable);
        Entry* pHome = &apTable[pBucket->GetKey() & (uiSize - 1)];
        if (pBucket == pHome)
        {
            memcpy_s(pFree, sizeof(Entry), apEntry, sizeof(Entry));
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            while (pHome->pNext != pBucket)
                pHome = pHome->pNext;
            memcpy_s(pFree, sizeof(Entry), pBucket, sizeof(Entry));
            pHome->pNext = pFree;
            memcpy_s(pBucket, sizeof(Entry), apEntry, sizeof(Entry));
            pBucket->pNext = pEntryEnd;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_StoragePolicy

// @f4 0x1428954f0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_BSTScatterTableDefaultKVStorage {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_DomainShader(HashTable* table);

// Inserts an entry into a chained scatter table using the supplied hash.
bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_BSTScatterTableDefaultKVStorage(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (apTable) {
        HashEntry* bucket = &apTable[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_DomainShader(table);
            HashEntry* home = &apTable[size_t(bucket->key) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_BSTScatterTableDefaultKVStorage

// @f4 0x142895640  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_BSTScatterTableDefaultKVStorage {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_HullShader(HashTable* table);

// Inserts an entry into a chained scatter table using the supplied hash.
bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_BSTScatterTableDefaultKVStorage(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (apTable) {
        HashEntry* bucket = &apTable[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_HullShader(table);
            HashEntry* home = &apTable[size_t(bucket->key) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_BSTScatterTableDefaultKVStorage

// @f4 0x142895790  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_StoragePolicy {
struct PixelShader
{
    uint32_t uiID;
};

struct Entry
{
    PixelShader* key;
    Entry* next;
};

struct Table
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;

    bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_StoragePolicy(Entry* entries, uint32_t hash, const Entry* value);
};

extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

bool Table::BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_StoragePolicy(Entry* apTable, uint32_t auiHashValue, const Entry* apEntry)
{
    if (apTable)
    {
        uint32_t mask = capacity - 1;
        Entry* entry = &apTable[auiHashValue & mask];
        if (!entry->next)
        {
            memcpy_s(entry, 0x10, apEntry, 0x10);
            entry->next = sentinel;
            --freeCount;
            return true;
        }

        Entry* freeEntry = 0;
        if (freeCount)
        {
            do
            {
                freeIndex = (freeIndex - 1) & mask;
                Entry* candidate = &apTable[freeIndex];
                if (!candidate->next)
                    freeEntry = candidate;
            } while (!freeEntry);
            --freeCount;
        }

        Entry* home = &apTable[entry->key->uiID & mask];
        if (entry == home)
        {
            memcpy_s(freeEntry, 0x10, apEntry, 0x10);
            freeEntry->next = entry->next;
            entry->next = freeEntry;
            goto tail_p2;
        }

        Entry* prev = home;
        while (prev->next != entry)
            prev = prev->next;
        memcpy_s(freeEntry, 0x10, entry, 0x10);
        prev->next = freeEntry;
        memcpy_s(entry, 0x10, apEntry, 0x10);
        entry->next = sentinel;
        tail_p2:
        return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_StoragePolicy

// @f4 0x142895920  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_StoragePolicy {
struct VertexShader
{
    uint32_t uiID;
};

struct Entry
{
    VertexShader* key;
    Entry* next;
};

struct Table
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;

    bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_StoragePolicy(Entry* entries, uint32_t hash, const Entry* value);
};

extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

bool Table::BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_StoragePolicy(Entry* apTable, uint32_t auiHashValue, const Entry* apEntry)
{
    if (apTable)
    {
        uint32_t mask = capacity - 1;
        Entry* entry = &apTable[auiHashValue & mask];
        if (!entry->next)
        {
            memcpy_s(entry, 0x10, apEntry, 0x10);
            entry->next = sentinel;
            --freeCount;
            return true;
        }

        Entry* freeEntry = 0;
        if (freeCount)
        {
            do
            {
                freeIndex = (freeIndex - 1) & mask;
                Entry* candidate = &apTable[freeIndex];
                if (!candidate->next)
                    freeEntry = candidate;
            } while (!freeEntry);
            --freeCount;
        }

        Entry* home = &apTable[entry->key->uiID & mask];
        if (entry == home)
        {
            memcpy_s(freeEntry, 0x10, apEntry, 0x10);
            freeEntry->next = entry->next;
            entry->next = freeEntry;
            goto tail_p2;
        }

        Entry* prev = home;
        while (prev->next != entry)
            prev = prev->next;
        memcpy_s(freeEntry, 0x10, entry, 0x10);
        prev->next = freeEntry;
        memcpy_s(entry, 0x10, apEntry, 0x10);
        entry->next = sentinel;
        tail_p2:
        return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_StoragePolicy

// @f4 0x142895ab0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSShader {
struct Map {
    char pad00[0x20];
    void* entries;  // 20
};
bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_NoOpPreviousValueFunctor(Map* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void BSTScatterTableBase_Rehash_ComputeShader(Map* map);

// Inserts the value under the key, growing the map (BSTScatterTableBase_Rehash_ComputeShader) until BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_NoOpPreviousValueFunctor succeeds.
bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSShader(Map* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = *aKey;
    void* result;
    bool inserted;
    while (!(inserted = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &result))) {
        BSTScatterTableBase_Rehash_ComputeShader(map);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSShader

// @f4 0x142895b40  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSShader {
struct Map {
    char pad00[0x20];
    void* entries;  // 20
};
bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_NoOpPreviousValueFunctor(Map* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void BSTScatterTableBase_Rehash_DomainShader(Map* map);

// Inserts the value under the key, growing the map (BSTScatterTableBase_Rehash_DomainShader) until BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_NoOpPreviousValueFunctor succeeds.
bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSShader(Map* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = *aKey;
    void* result;
    bool inserted;
    while (!(inserted = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &result))) {
        BSTScatterTableBase_Rehash_DomainShader(map);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSShader

// @f4 0x142895bd0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSShader {
struct Map {
    char pad00[0x20];
    void* entries;  // 20
};
bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_NoOpPreviousValueFunctor(Map* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void BSTScatterTableBase_Rehash_HullShader(Map* map);

// Inserts the value under the key, growing the map (BSTScatterTableBase_Rehash_HullShader) until BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_NoOpPreviousValueFunctor succeeds.
bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSShader(Map* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = *aKey;
    void* result;
    bool inserted;
    while (!(inserted = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &result))) {
        BSTScatterTableBase_Rehash_HullShader(map);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSShader

// @f4 0x142895c60  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSShader {
struct Map {
    char pad00[0x20];
    void* entries;  // 20
};
bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_NoOpPreviousValueFunctor(Map* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void BSTScatterTableBase_Rehash_PixelShader(Map* map);

// Inserts the value under the key, growing the map (BSTScatterTableBase_Rehash_PixelShader) until BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_NoOpPreviousValueFunctor succeeds.
bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSShader(Map* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = *aKey;
    void* result;
    bool inserted;
    while (!(inserted = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &result))) {
        BSTScatterTableBase_Rehash_PixelShader(map);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSShader

// @f4 0x142895cf0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSShader {
struct Map {
    char pad00[0x20];
    void* entries;  // 20
};
bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_NoOpPreviousValueFunctor(Map* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void BSTScatterTableBase_Rehash_VertexShader(Map* map);

// Inserts the value under the key, growing the map (BSTScatterTableBase_Rehash_VertexShader) until BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_NoOpPreviousValueFunctor succeeds.
bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSShader(Map* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = *aKey;
    void* result;
    bool inserted;
    while (!(inserted = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &result))) {
        BSTScatterTableBase_Rehash_VertexShader(map);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSShader
