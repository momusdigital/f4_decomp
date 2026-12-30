// Functions of bsshader/shaders/BSEffectShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "shared/Color.h"
#include "shared/NiBinaryStream.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "shared/NiColorA.h"
#include "types/BSRenderPass.h"
#include "types/ScrapHeap.h"
#include "types/BSShaderMaterial.h"
#include "enums/BSVisit.h"

// @f4 0x1427ca350  bsshader/shaders/BSEffectShaderProperty.cpp:323
namespace ns_BSEffectShaderProperty_CreateClone {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Property;

Property* BSEffectShaderProperty_ctor(void* memory) throw();
void BSShaderProperty_CopyMembers(Property* self, Property* copy, void* arg) throw();

Property* BSEffectShaderProperty_CreateClone(Property* self, void* arCloneData)
{
    ScopedMemoryContext scope(0x1c);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x88, 0, false);
    Property* copy = memory ? BSEffectShaderProperty_ctor(memory) : 0;
    {
        ScopedMemoryContext inner(0x1c);
        BSShaderProperty_CopyMembers(self, copy, arCloneData);
    }
    return copy;
}
}   // namespace ns_BSEffectShaderProperty_CreateClone

// @f4 0x1427ca420  bsshader/shaders/BSEffectShaderProperty.cpp:335
namespace ns_BSEffectShaderProperty_CopyMembers {
struct SceneObject;
struct CloneContext;
extern __declspec(thread) int32_t etMemContextS;

void BSShaderProperty_CopyMembers(const SceneObject* source, SceneObject* destination, CloneContext* context);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void BSEffectShaderProperty_CopyMembers(const SceneObject* source, SceneObject* pDest, CloneContext* arCloneData)
{
    AllocationContextScope scope;
    scope.Enter(0x1c);
    BSShaderProperty_CopyMembers(source, pDest, arCloneData);
    scope.Leave();
}
}   // namespace ns_BSEffectShaderProperty_CopyMembers

// @f4 0x1427ca470  bsshader/shaders/BSEffectShaderProperty.cpp:46
namespace ns_BSEffectShaderProperty_LoadBinary {
struct Object;



struct NiBinaryStream {
    virtual void unk00();
    virtual void unk08();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(void* dst, uint32_t size);
    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream {
    uint8_t unk00[8];
    uint32_t m_BSStreamHeader_uiVersion;
    uint8_t unk0c[0x38c];
    NiBinaryStream* m_pkIstr;

    void Read(void* dst, uint32_t size) {
        NiBinaryStream* streamReader = m_pkIstr;
        uint64_t count = streamReader->DoRead(dst, size);
        streamReader->m_uiAbsoluteCurrentPos += count;
    }
};

struct Material {
    uint8_t unk00[0x38];
    uint8_t unk38[0x10];
    NiColorA color;
    uint8_t unk58[0x28];
    uint32_t unk80;
    uint32_t unk84;
    BSFixedString unk88;
    BSFixedString unk90;
    BSFixedString unk98;
    BSFixedString unkA0;
    BSFixedString unkA8;
    float unkB0;
    uint8_t unkB4;
    uint8_t unkB5;
    uint8_t unkB6;
};

struct BSEffectShaderProperty {
    uint8_t unk00[0x58];
    Material* pMaterial;
};

extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern int BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern uint64_t atexit_BSFixedString_QEmptyString_empty;

Object* MemoryManager_GetThreadScrapHeap(uint64_t* manager);
void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void* ScrapHeap_Allocate(Object* heap, uint64_t size, uint64_t alignment);
Material* BSEffectShaderMaterial_ctor(void* memory);
void BSShaderProperty_SetMaterial(BSEffectShaderProperty* property, void* material, bool flag);
void BSShaderProperty_LoadBinary_BSShaderMaterial(BSEffectShaderProperty* property, NiStream* stream, Material* material);
void NiStream_LoadCStringAsFixedString(NiStream* stream, BSFixedString* str);
void NiColorA_LoadBinary(NiColorA* color, NiStream* stream);
BSFixedString& BSFixedString_operator_assign(BSFixedString* dest, const BSFixedString& src);
void BSFixedString_ctor_char(BSFixedString* self, const char* text);
void atexit_atonexit(void* target);
}

static inline void EnsureEmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }
}

void BSEffectShaderProperty_LoadBinary(BSEffectShaderProperty* property, NiStream& kStream)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Object* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* memory = ScrapHeap_Allocate(heap, 0xb8, 8);
    Material* material = memory ? BSEffectShaderMaterial_ctor(memory) : 0;

    BSShaderProperty_SetMaterial(property, 0, false);
    property->pMaterial = material;
    BSShaderProperty_LoadBinary_BSShaderMaterial(property, &kStream, material);

    NiStream_LoadCStringAsFixedString(&kStream, &material->unk88);

    uint32_t colorBits;
    kStream.Read(&colorBits, 4);
    material->unkB4 = static_cast<uint8_t>(colorBits);
    uint8_t green = static_cast<uint8_t>(colorBits >> 8);
    if (green != 0)
        material->unkB5 = green;
    material->unkB6 = static_cast<uint8_t>(colorBits >> 16);

    kStream.Read(&material->unk38, 0x10);
    NiColorA_LoadBinary(&material->color, &kStream);

    kStream.Read(&material->unk84, 4);
    kStream.Read(&material->unk80, 4);
    NiStream_LoadCStringAsFixedString(&kStream, &material->unk90);

    if (kStream.m_BSStreamHeader_uiVersion >= 0x6c)
    {
        NiStream_LoadCStringAsFixedString(&kStream, &material->unk98);
        NiStream_LoadCStringAsFixedString(&kStream, &material->unkA8);
    }
    else
    {
        EnsureEmptyString();
        BSFixedString_operator_assign(&material->unk98, BSFixedString_QEmptyString_empty);
        EnsureEmptyString();
        BSFixedString_operator_assign(&material->unkA8, BSFixedString_QEmptyString_empty);
    }

    if (kStream.m_BSStreamHeader_uiVersion >= 0x6e)
    {
        NiStream_LoadCStringAsFixedString(&kStream, &material->unkA0);
        kStream.Read(&material->unkB0, 4);
    }
    else
    {
        EnsureEmptyString();
        BSFixedString_operator_assign(&material->unkA0, BSFixedString_QEmptyString_empty);
        material->unkB0 = 1.0f;
    }
}
}   // namespace ns_BSEffectShaderProperty_LoadBinary

// @f4 0x1427ca730  bsshader/shaders/BSEffectShaderProperty.cpp:122
namespace ns_BSEffectShaderProperty_LinkObject {
// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// Brings the memory manager up and returns blocks to its scrap heap.
// src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern "C" void ScrapHeap_Deallocate(void* heap, void* block);

// Refreshes the property, rebuilds its render material and configures the new
// material.  src: reasoned name
extern "C" void BSShaderProperty_LinkObject(void* self);
extern "C" void BSShaderProperty_SetMaterial(void* self, void* material, bool flag);
extern "C" int BSFixedString_QLength(void* value);
extern "C" void BSEffectShaderMaterial_LoadTextures(void* material, bool flag);


// The engine heap, whose per-thread scrap heap serves the material blocks.
// src: symbol (?GetThreadScrapHeap@MemoryManager@@QEAAPEAVScrapHeap@@XZ)
typedef class
{
public:
    ScrapHeap* GetThreadScrapHeap();
} MemoryManager;


// The property that owns the render material.  src: reasoned name
struct BSEffectShaderProperty
{
    uint8_t m_auGap00[0x10];
    void* m_kName;        // 0x10
    uint8_t m_auGap18[0x40];
    BSShaderMaterial* pMaterial; // 0x58
};

// The render state the caller passes in.  src: reasoned name
struct NiStream
{
    uint8_t m_auGap000[0x3d6];
    uint8_t m_uiFlags;     // 0x3d6
};


// src: reasoned name — rebuilds the property's material and sets it up.
void BSEffectShaderProperty_LinkObject(BSEffectShaderProperty* self, NiStream& kStream)
{
    BSShaderProperty_LinkObject(self);

    BSShaderMaterial* material = self->pMaterial;
    self->pMaterial = NULL;
    BSShaderProperty_SetMaterial(self, material, false);

    if (material != NULL)
    {
        material->~BSShaderMaterial();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(((MemoryManager*)MemoryManager_Instance_cbuffer)->GetThreadScrapHeap(), material);
    }

    BSShaderMaterial* created = self->pMaterial;
    if (created != NULL)
    {
        bool alternate = (kStream.m_uiFlags & 1) != 0;
        BSEffectShaderMaterial_LoadTextures(created, (BSFixedString_QLength(&self->m_kName) == 0) & alternate);
    }
}
}   // namespace ns_BSEffectShaderProperty_LinkObject

// @f4 0x1427ca800  bsshader/shaders/BSEffectShaderProperty.cpp:154
void BSShaderProperty_RegisterStreamables();

void BSEffectShaderProperty_RegisterStreamables(void)
{
    BSShaderProperty_RegisterStreamables();
    return;
}

// @f4 0x1427ca810  bsshader/shaders/BSEffectShaderProperty.cpp:163
namespace ns_BSEffectShaderProperty_SaveBinary {

struct NiBinaryStream
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void Seek() = 0;
    virtual void GetPosition() = 0;
    virtual void GetBufferInfo() = 0;
    virtual void DoRead() = 0;
    virtual uint64_t DoWrite(const void* data, uint32_t size) = 0;

    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream
{
    uint8_t unk00[0x3a0];
    NiBinaryStream* m_pkOstr;
};

struct EffectData
{
    uint8_t unk00[0x38];
    uint8_t unk38[0x10];
    Color unk48;
    uint8_t unk54[0x2c];
    float unk80;
    float unk84;
    BSFixedString unk88;
    BSFixedString unk90;
    BSFixedString unk98;
    BSFixedString unkA0;
    BSFixedString unkA8;
    uint32_t unkB0;
    uint8_t unkB4;
    uint8_t unkB5;
    uint8_t unkB6;
};

struct BSEffectShaderProperty
{
    uint8_t unk00[0x58];
    EffectData* pMaterial;
};

void BSShaderProperty_SaveBinary(BSEffectShaderProperty* self, NiStream* stream);
const char* BSFixedString_QString(const BSFixedString* text);
void NiStream_SaveCString(NiStream* stream, const char* text);
void NiColorA_SaveBinary(Color* color, NiStream* stream);

static inline void SaveString(BSFixedString* text, NiStream* stream)
{
    NiStream_SaveCString(stream, BSFixedString_QString(text));
}

static inline void WriteRaw(NiBinaryStream* writer, void* data, uint32_t size)
{
    writer->m_uiAbsoluteCurrentPos += writer->DoWrite(data, size);
}

static inline void WriteFloat(NiBinaryStream* writer, float value)
{
    WriteRaw(writer, &value, 4);
}

void BSEffectShaderProperty_SaveBinary(BSEffectShaderProperty* self, NiStream& kStream)
{
    BSShaderProperty_SaveBinary(self, &kStream);

    EffectData* data = self->pMaterial;
    SaveString(&data->unk88, &kStream);

    EffectData* packedData = self->pMaterial;
    uint32_t color = ((packedData->unkB5 | uint32_t(packedData->unkB6) << 8) << 8) | packedData->unkB4;
    WriteRaw(kStream.m_pkOstr, &color, 4);

    WriteRaw(kStream.m_pkOstr, &self->pMaterial->unk38, 0x10);

    NiColorA_SaveBinary(&self->pMaterial->unk48, &kStream);

    WriteFloat(kStream.m_pkOstr, self->pMaterial->unk84);
    WriteFloat(kStream.m_pkOstr, self->pMaterial->unk80);

    SaveString(&self->pMaterial->unk90, &kStream);
    SaveString(&self->pMaterial->unk98, &kStream);
    SaveString(&self->pMaterial->unkA8, &kStream);
    SaveString(&self->pMaterial->unkA0, &kStream);

    WriteRaw(kStream.m_pkOstr, &self->pMaterial->unkB0, 4);
}
}   // namespace ns_BSEffectShaderProperty_SaveBinary

// @f4 0x1427ca9d0  bsshader/shaders/BSEffectShaderProperty.cpp:185
void BSShaderProperty_IsEqual();

void BSEffectShaderProperty_IsEqual(void)
{
    BSShaderProperty_IsEqual();
    return;
}

// @f4 0x1427ca9e0  bsshader/shaders/BSEffectShaderProperty.cpp:38
namespace ns_BSEffectShaderProperty_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* BSEffectShaderProperty_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag {
    uint32_t prev;

    AutoTag(uint32_t v)
    {
        prev = etMemContextS;
        etMemContextS = v;
    }

    ~AutoTag()
    {
        etMemContextS = prev;
    }
};

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and constructs a 0x88-byte object under TLS tag 0x3b.
// src: reasoned name
void* AllocWithTag()
{
    AutoTag guard(0x3b);
    void* obj = MemoryManager_Allocate(GetMemMgr(), 0x88, 0, false);
    if (obj) {
        return BSEffectShaderProperty_ctor(obj);
    }
    return 0;
}
}   // namespace ns_BSEffectShaderProperty_CreateObject

// @f4 0x1427caa70  bsshader/shaders/BSEffectShaderProperty.cpp:192
struct BSEffectShaderProperty;
struct NiStream;

extern __declspec(thread) unsigned int etMemContextS;
void BSShaderProperty_PostLinkObject(BSEffectShaderProperty* property, NiStream* stream) throw();

void BSEffectShaderProperty_PostLinkObject(BSEffectShaderProperty* property, NiStream* stream) {
    const unsigned int kShaderPropertyContext = 0x1C;
    const unsigned int previousContext = etMemContextS;
    etMemContextS = kShaderPropertyContext;
    BSShaderProperty_PostLinkObject(property, stream);
    etMemContextS = previousContext;
}

// @f4 0x1427caac0  bsshader/shaders/BSEffectShaderProperty.cpp:205
namespace ns_BSEffectShaderProperty_ctor {
extern "C" void BSShaderProperty_ctor(void* self);
extern "C" void BSShaderProperty_SetMaterial(void* self, void* arg, uint32_t flags);
extern "C" void BSShaderProperty_SetFlag(void* self, int index, bool flag);
extern "C" void* BSEffectShaderProperty_vftable;
extern "C" void* BSEffectShaderMaterial_pEffectDefault;

class BSParticleShaderCubeEmitter;
class NiColor;
struct BSEffectShaderProperty {
    void* vtable;
    uint8_t unk08[0x68];
    BSParticleShaderCubeEmitter* pEnvCubeEmitter;
    NiColor* pExternalEmitColor;
};

extern "C" BSEffectShaderProperty* BSEffectShaderProperty_ctor(BSEffectShaderProperty* self)
{
    BSShaderProperty_ctor(self);
    self->vtable = &BSEffectShaderProperty_vftable;
    self->pEnvCubeEmitter = nullptr;
    self->pExternalEmitColor = nullptr;
    BSShaderProperty_SetMaterial(self, BSEffectShaderMaterial_pEffectDefault, 0);
    BSShaderProperty_SetFlag(self, 0x1f, true);
    BSShaderProperty_SetFlag(self, 0x20, true);
    return self;
}
}   // namespace ns_BSEffectShaderProperty_ctor

// @f4 0x1427cab50  bsshader/shaders/BSEffectShaderProperty.cpp:224
class BSEffectShaderProperty;

int BSEffectShaderProperty_QShader(const BSEffectShaderProperty*)
{
    return 0;
}

// @f4 0x1427cab60  bsshader/shaders/BSEffectShaderProperty.cpp:350
namespace ns_BSEffectShaderProperty_SetupGeometry {
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    void restore() const { etMemContextS = previous; }
};

struct Texture;
struct TextureMethods {
    void* destructor;
    void (*deleteThis)(Texture*);
};
struct Texture {
    TextureMethods* methods;
    long references;
};

struct TextureRef {
    Texture* value;

    void operator=(const TextureRef& other) {
        Texture* previous = value;
        Texture* replacement = other.value;
        if (previous != replacement) {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            value = replacement;
            if (previous) {
                long remaining = _InterlockedDecrement(&previous->references);
                if (remaining == 0)
                    previous->methods->deleteThis(previous);
            }
        }
    }
};

extern TextureRef BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject, BSGraphics_gState_pDefaultTextureBlack_m_pObject, BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject, BSGraphics_gState_pDefaultTextureNormalMap_m_pObject, BSGraphics_gState_pDefaultTextureWhite_m_pObject;
struct TextureName { const char* text; };
extern unsigned BSFixedString_QLength(const TextureName*);

struct EffectMaterial {
    char surfaceParameters[0x58];
    TextureRef textures[6];
    TextureName names[5];
    char textureSettings[5];
    unsigned char lightingInfluence;
};

struct SceneObject;
struct SceneMethods {
    void* baseMethods[6];
    void* (*asFadeNode)(SceneObject*);
    void* objectMethods[10];
    void* (*asParticlesGeometry)(SceneObject*);
};
struct SceneObject {
    SceneMethods* methods;
    char objectData[0x20];
    SceneObject* parent;
    char transform[0xd8];
    uint64_t flags;
    bool isFadeBoundary() const { return ((flags >> 14) & 1) != 0; }
};

struct BSGeometry : SceneObject {
    char geometryData[0x40];
    uint64_t uiVertexDesc;
    unsigned attributeOffset(unsigned index) const {
        return static_cast<unsigned>((uiVertexDesc >> (4 * index + 2)) & 0x3c);
    }
};

struct BSEffectShaderProperty {
    char propertyData[0x30];
    uint64_t flags;
    char renderData[0x20];
    EffectMaterial* material;
};
extern void BSShaderProperty_SetFlag(BSEffectShaderProperty*, unsigned, bool);

bool BSEffectShaderProperty_SetupGeometry(BSEffectShaderProperty* property, BSGeometry* apGeometry) {
    MemoryContext context(28);
    // The vertex-color attribute is present when its offset is nonzero.
    BSShaderProperty_SetFlag(property, 37, apGeometry->attributeOffset(5) != 0);
    if ((property->flags & (uint64_t(1) << 62)) > 0 &&
        !(property->material->lightingInfluence * (1.0f / 255.0f) > 0.0f))
        BSShaderProperty_SetFlag(property, 62, false);

    for (SceneObject* node = apGeometry; node->parent; node = node->parent) {
        if (node->isFadeBoundary() && node->methods->asFadeNode(node))
            break;
    }
    if ((property->flags & 128) > 0 && apGeometry->methods->asParticlesGeometry(apGeometry))
        BSShaderProperty_SetFlag(property, 7, false);

    if (BSFixedString_QLength(&property->material->names[0]) && !property->material->textures[0].value)
        property->material->textures[0] = BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
    if (BSFixedString_QLength(&property->material->names[1]) && !property->material->textures[1].value)
        property->material->textures[1] = BSGraphics_gState_pDefaultTextureBlack_m_pObject;
    if (BSFixedString_QLength(&property->material->names[2]) && !property->material->textures[2].value)
        property->material->textures[2] = BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
    if (BSFixedString_QLength(&property->material->names[4]) && !property->material->textures[4].value)
        property->material->textures[4] = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
    if (BSFixedString_QLength(&property->material->names[3]) && !property->material->textures[3].value)
        property->material->textures[3] = BSGraphics_gState_pDefaultTextureWhite_m_pObject;
    context.restore();
    return true;
}
}   // namespace ns_BSEffectShaderProperty_SetupGeometry

// @f4 0x1427cb450  bsshader/shaders/BSEffectShaderProperty.cpp:737
namespace ns_BSEffectShaderProperty_CreateVatsMaskRenderPass {
// src: PC_PDB_2019 0x1427cb450

struct BSEffectShaderData
{
    uint8_t unk00[0x58];
    void* link;
    uint8_t IsSegmentedTriShape[0x28];
    BSFixedString textureName;
};
struct BSShaderProperty
{
    uint8_t unk00[0x28];
    float alpha;
    uint64_t flags;
    uint8_t IsMultiBoundNode[0x20];
    BSEffectShaderData* data;
};
class BSGeometry
{
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    virtual void unk18();
    virtual void unk20();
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
    virtual void* IsParticlesGeom();
};
struct NiObject
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void* type();
};


extern uint8_t BSStripParticleSystem_ms_RTTI;
extern void* BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
extern void* BSUtilityShader_pInstance;

extern "C" uint32_t BSFixedString_QLength(BSFixedString* str);
extern "C" void* BSRenderPass_operator_new(uint64_t size);
extern "C" void* BSRenderPass_ctor_BSShader(void* pass, void* shader, void* property, void* geometry, uint32_t flags, uint8_t param, void** lights);

class BSEffectShaderProperty
{
public:
    // src: PC_PDB_2019 0x1427cb450
    virtual BSRenderPass* CreateVatsMaskRenderPass(BSGeometry* geometry);
};

BSRenderPass* BSEffectShaderProperty::CreateVatsMaskRenderPass(BSGeometry* apGeom)
{
    BSShaderProperty* property = (BSShaderProperty*)this;
    bool highFlag = (property->flags & 0x2000000000ULL) > 0;
    bool linked = BSFixedString_QLength(&property->data->textureName) != 0
        || (property->data->link != 0 && property->data->link != BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject);
    bool lowFlag = (property->flags & 2) > 0;

    bool differentType;
    if (apGeom != 0 && apGeom->IsParticlesGeom() != 0 && apGeom->GetRTTI() != &BSStripParticleSystem_ms_RTTI)
        differentType = true;
    else
        differentType = false;

    bool isTagType;
    if (apGeom == 0)
        isTagType = false;
    else
        isTagType = ((NiObject*)apGeom)->type() == &BSStripParticleSystem_ms_RTTI;

    if (differentType || isTagType || property->alpha <= 0.0f)
        return 0;

    uint32_t flags = 0x1000000;
    if (highFlag)
        flags = 0x1000001;
    if (linked)
        flags |= 2;
    if (lowFlag)
        flags |= 4;

    void* allocated = BSRenderPass_operator_new(0x58);
    void* result;
    if (allocated != 0)
    {
        result = BSRenderPass_ctor_BSShader(allocated, BSUtilityShader_pInstance, property, apGeom, flags | 8, 0, 0);
    }
    else
    {
        result = 0;
    }
    return (BSRenderPass*)result;
}
}   // namespace ns_BSEffectShaderProperty_CreateVatsMaskRenderPass

// @f4 0x1427cb710  bsshader/shaders/BSEffectShaderProperty.cpp:771
// Sink object whose second virtual slot receives one effect value.  src: vtable
struct EffectValueSink {
    virtual void firstSlot() = 0;
    virtual int consume(uint64_t value) = 0;
};

// Block of effect values carried by the shader property.  src: RTTI
struct EffectShaderData {
    char padding[0x58];
    uint64_t values[5];
};

// BSEffectShaderProperty, virtual function slot 53.  src: RTTI
struct EffectShaderProperty {
    char padding[0x58];
    EffectShaderData* data;
};

int BSEffectShaderProperty_ForEachTexture(EffectShaderProperty* property, EffectValueSink* sink) {
    uint64_t firstValue = property->data->values[0];
    int changed = sink->consume(firstValue);
    if (changed == 1) {
        sink->consume(property->data->values[1]);
        sink->consume(property->data->values[2]);
        sink->consume(property->data->values[3]);
        sink->consume(property->data->values[4]);
    }
    return changed;
}

// @f4 0x1427cb7a0  bsshader/shaders/BSEffectShaderProperty.cpp:794
namespace ns_BSEffectShaderProperty_LoadTextures {
struct Part;
void BSEffectShaderMaterial_LoadTextures(Part* part);

// An object with an optional part at +0x58.  src: reasoned name
struct BSEffectShaderProperty {
    char unknown000[0x58];
    Part* pMaterial;

    void BSEffectShaderProperty_LoadTextures();
};

// Hands the part on when there is one.
void BSEffectShaderProperty::BSEffectShaderProperty_LoadTextures()
{
    if (pMaterial)
        BSEffectShaderMaterial_LoadTextures(pMaterial);
}
}   // namespace ns_BSEffectShaderProperty_LoadTextures

// @f4 0x1427cb7c0  bsshader/shaders/BSEffectShaderProperty.cpp:838
// Second argument points at an 8-byte value the callee reads.
void BSVisit_TraverseScenegraphAVObjects_DoSetColor(void* owner, void* value);

void BSEffectShaderProperty_SetBaseColorRecurse(void* owner, void* value)
{
    void* saved = value;
    BSVisit_TraverseScenegraphAVObjects_DoSetColor(owner, &saved);
}

// @f4 0x1427cb7e0  bsshader/shaders/BSEffectShaderProperty.cpp:879
extern "C" void BSVisit_TraverseScenegraphAVObjects_DoSetColorAlpha(void* self, float* vec);

extern "C" void BSEffectShaderProperty_SetBaseColorAlphaRecurse(void* self, float val)
{
    float vec[1];
    vec[0] = val;
    BSVisit_TraverseScenegraphAVObjects_DoSetColorAlpha(self, vec);
}

// @f4 0x1427cb800  bsshader/shaders/BSEffectShaderProperty.cpp:888
namespace ns_BSEffectShaderProperty_DetermineTechniqueID {
struct EffectTexture;
struct TextureNameEntry;
struct TextureName {
  const TextureNameEntry *entry;
};
extern unsigned BSFixedString_QLength(const TextureName *);
extern EffectTexture *BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
struct EffectMaterial {
  char baseMaterial[0x58];
  EffectTexture *baseTexture;
  char textureState[0x28];
  TextureName baseTextureName, paletteTextureName, normalTextureName,
      environmentTextureName, maskTextureName;
};
struct BSParticleShaderCubeEmitter {
  char state[0x18];
  unsigned short uiEmitterType;
};
struct BSEffectShaderProperty {
  char property[0x30];
  unsigned __int64 flags;
  char shaderData[0x20];
  EffectMaterial *material;
  char effectData[0x10];
  BSParticleShaderCubeEmitter *controller;
  bool has(unsigned bit) const { return (flags & (1ull << bit)) > 0; }
};
struct EffectType;
extern const EffectType BSStripParticleSystem_ms_RTTI; // RTTI for BSStripParticleSystem.
struct EffectParticleData {
  char layout[0x78];
  unsigned count;
};
struct EffectParticles;
struct BSGeometry {
  virtual ~BSGeometry();
  virtual void DeleteThis();
  virtual const EffectType *GetRTTI() const;
  virtual void *AsNode() const;
  virtual void *AsNode();
  virtual void *AsSwitchNode();
  virtual void *AsFadeNode();
  virtual void *AsMultiBoundNode();
  virtual void *AsGeometry();
  virtual void *AsTriStrips();
  virtual void *AsTriShape();
  virtual void *AsDynamicTriShape();
  virtual void *AsSegmentedTriShape();
  virtual void *AsSubIndexTriShape();
  virtual void *AsNiGeometry();
  virtual void *AsNiTriBasedGeom();
  virtual void *AsNiTriShape();
  virtual EffectParticles *AsParticles();
  char sceneData[0x158];
};
struct EffectParticles : BSGeometry {
  EffectParticleData *particleData;
};
struct NiAlphaProperty {
  enum BlendFunction {
    One = 0,
    SourceColor = 2,
    DestinationColor = 4,
    InverseSourceAlpha = 7
  };
  char property[0x28];
  unsigned short m_uFlags;
};

unsigned BSEffectShaderProperty_DetermineTechniqueID(const BSEffectShaderProperty* property,
                       BSGeometry *apGeom, NiAlphaProperty *apAlpha) {
  bool vertexColors = property->has(37);
  bool environment = property->has(7);
  bool textured = BSFixedString_QLength(&property->material->baseTextureName) ||
                  (property->material->baseTexture &&
                   property->material->baseTexture != BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject);
  bool skinned = property->has(1);
  bool falloff = property->has(6);
  bool rgbFalloff = property->has(8);
  bool ordinaryParticles = apGeom && apGeom->AsParticles() &&
                           apGeom->GetRTTI() != &BSStripParticleSystem_ms_RTTI;
  bool stripParticles;
  if (!apGeom)
    stripParticles = false;
  else
    stripParticles = apGeom->GetRTTI() == &BSStripParticleSystem_ms_RTTI;
  bool particleTexture = false;
  bool multiply = false;
  bool multiplyInverseAlpha = false;
  bool additive = false;
  bool effectLighting = property->has(62);
  bool projectedUV = property->has(23);
  bool softEffect = property->has(30);
  bool grayscaleColor = property->has(4) &&
                        BSFixedString_QLength(&property->material->paletteTextureName);
  bool grayscaleAlpha = property->has(5) &&
                        BSFixedString_QLength(&property->material->paletteTextureName);
  bool billboard = property->has(45);
  bool screenEffect =
      (property->has(60) && !property->has(61)) || property->has(55);
  bool reflection = ordinaryParticles &&
                    BSFixedString_QLength(&property->material->maskTextureName) &&
                    BSFixedString_QLength(&property->material->environmentTextureName);
  bool eyeReflect = property->has(17);
  bool controlled = false, animated = false;
  if (property->controller) {
    if (property->controller->uiEmitterType == 3)
      animated = true;
    else
      controlled = true;
  }
  if (ordinaryParticles) {
    falloff = false;
    rgbFalloff = false;
  }
  if (apGeom && apGeom->AsParticles())
    particleTexture =
        static_cast<EffectParticles *>(apGeom)->particleData->count > 0;
  if (apAlpha) {
    unsigned dest = (apAlpha->m_uFlags >> 5) & 15;
    unsigned source = (apAlpha->m_uFlags >> 1) & 15;
    if (dest == NiAlphaProperty::One)
      additive = true;
    if (source == NiAlphaProperty::DestinationColor &&
        dest == NiAlphaProperty::InverseSourceAlpha)
      multiplyInverseAlpha = true;
    else if (dest == NiAlphaProperty::SourceColor ||
             source == NiAlphaProperty::DestinationColor)
      multiply = true;
  }
  if (!textured)
    particleTexture = false;
  unsigned mask = 0;
  if (vertexColors)
    mask |= 1;
  if (textured)
    mask |= 4;
  if (particleTexture)
    mask |= 8;
  if (skinned)
    mask |= 2;
  if (falloff)
    mask |= 16;
  if (rgbFalloff)
    mask |= 1u << 21;
  if (ordinaryParticles)
    mask |= 1u << 7;
  if (stripParticles)
    mask |= 1u << 8;
  if (additive)
    mask |= 32;
  if (multiply)
    mask |= 64;
  if (multiplyInverseAlpha)
    mask |= 1u << 16;
  if (effectLighting)
    mask |= 1u << 10;
  if (projectedUV)
    mask |= 1u << 11;
  if (softEffect)
    mask |= 1u << 12;
  if (grayscaleColor)
    mask |= 1u << 13;
  if (grayscaleAlpha)
    mask |= 1u << 14;
  if (billboard)
    mask |= 1u << 18;
  if (environment)
    mask |= 1u << 19;
  if (screenEffect)
    mask |= 1u << 20;
  if (reflection)
    mask |= 1u << 22;
  if ((falloff || rgbFalloff || projectedUV || environment) && !controlled &&
      !animated)
    mask |= 1u << 23;
  if (controlled)
    mask |= 1u << 24;
  if (animated)
    mask |= 1u << 25;
  if (eyeReflect)
    mask |= 1u << 26;
  return mask;
}
}   // namespace ns_BSEffectShaderProperty_DetermineTechniqueID

// @f4 0x1427cbbf0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_NiColorA {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};


// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& is, T* apValue, uint32_t auiNumEls)
{
    is.Read(apValue, auiNumEls * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamLoad<NiColorA>(NiBinaryStream& stream, NiColorA* values, uint32_t count)
{
    stream.Read(values, count * sizeof(NiColorA));
}
}   // namespace ns_NiBinaryStreamLoad_NiColorA

// @f4 0x1427cbc10  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
namespace ns_NiBinaryStreamSave_NiColorA {
class NiBinaryStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual size_t Write(const void* data, uint32_t size);  // slot 6
    size_t m_uiAbsoluteCurrentPos;  // 08
};

// Writes count 16-byte records and adds the bytes written to the total at +8.
void NiBinaryStreamSave_NiColorA(NiBinaryStream* os, const void* pValue, uint32_t uiNumEls)
{
    os->m_uiAbsoluteCurrentPos += os->Write(pValue, uiNumEls << 4);
}
}   // namespace ns_NiBinaryStreamSave_NiColorA

// @f4 0x1427cbc30  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_NiColorA {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};


// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads one value from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<NiColorA>(NiStream& stream, NiColorA& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}
}   // namespace ns_NiStreamLoadBinary_NiColorA

// @f4 0x1427cbc60  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_NiColorA {
// Binary output with a running byte position.
struct NiBinaryStream
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Write(const void* data, uint32_t size);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 0x08
};

// Stream that objects save themselves into.
struct NiStream
{
    uint8_t pad000[0x3a0];
    NiBinaryStream* writer;  // 0x3a0
};


// Writes the colour's 16 bytes to the stream.
void NiStreamSaveBinary_NiColorA(NiStream& kStream, const NiColorA& value)
{
    NiBinaryStream* writer = kStream.writer;
    writer->m_uiAbsoluteCurrentPos += writer->Write(&value, sizeof(NiColorA));
}
}   // namespace ns_NiStreamSaveBinary_NiColorA

// @f4 0x1427cbc90  bsmain/bsnodevisitation.h:394
struct TraversalVisitor;

int DoSetColor_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_DoSetColor(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = DoSetColor_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_DoSetColor(child, visitor);
                }
            }
        }
    }
    return result;
}

// @f4 0x1427cbd60  bsmain/bsnodevisitation.h:394
struct TraversalVisitor;

int DoSetColorAlpha_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_DoSetColorAlpha(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = DoSetColorAlpha_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_DoSetColorAlpha(child, visitor);
                }
            }
        }
    }
    return result;
}

// @f4 0x1427cbe60  bsshader/shaders/BSEffectShaderProperty.cpp:814
namespace ns_DoSetColor_operator_call {
class NiObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t IsGeometry() = 0;
};
class DispatchInterface_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t GetRTTI() = 0;
};
uint64_t BSShaderProperty_SetMaterial(uint64_t, uint64_t, uint8_t);

extern unsigned char BSEffectShaderProperty_ms_RTTI[];

uint32_t DoSetColor_operator_call(uint64_t arg1, uint64_t apAVObject)
{
    const uint64_t callResult221 = reinterpret_cast<NiObject*>(apAVObject)->IsGeometry();
    if (!(callResult221 == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(apAVObject + 0x138);
        if (!(value301 == 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value301);
            const uint64_t callResult451 = reinterpret_cast<DispatchInterface_2d*>(value301)->GetRTTI();
            if (!(callResult451 != reinterpret_cast<uintptr_t>(BSEffectShaderProperty_ms_RTTI))) {
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(apAVObject + 0x138);
                if (!(value601 == 0)) {
                    const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value601 + 0x58);
                    const uint32_t value761 = *reinterpret_cast<const uint32_t*>(value721 + 0x30);
                    if (!(value761 != 0)) {
                        BSShaderProperty_SetMaterial(value601, value721, 1);
                    }
                    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg1);
                    const uint64_t value961 = *reinterpret_cast<const uint64_t*>(value601 + 0x58);
                    const uint32_t value1001 = *reinterpret_cast<const uint32_t*>(value931);
                    *reinterpret_cast<uint32_t*>(value961 + 0x48) = value1001;
                    const uint32_t value1051 = *reinterpret_cast<const uint32_t*>(value931 + 0x4);
                    *reinterpret_cast<uint32_t*>(value961 + 0x4c) = value1051;
                    const uint32_t value1111 = *reinterpret_cast<const uint32_t*>(value931 + 0x8);
                    *reinterpret_cast<uint32_t*>(value961 + 0x50) = value1111;
                    const uint32_t value1171 = *reinterpret_cast<const uint32_t*>(value931 + 0xc);
                    *reinterpret_cast<uint32_t*>(value961 + 0x54) = value1171;
                }
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_DoSetColor_operator_call

// @f4 0x1427cbef0  bsshader/shaders/BSEffectShaderProperty.cpp:855
namespace ns_DoSetColorAlpha_operator_call {
class NiObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t IsGeometry() = 0;
};
class DispatchInterface_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t GetRTTI() = 0;
};
uint64_t BSShaderProperty_SetMaterial(uint64_t, uint64_t, uint8_t);

extern unsigned char BSEffectShaderProperty_ms_RTTI[];

uint32_t DoSetColorAlpha_operator_call(uint64_t arg1, uint64_t apAVObject)
{
    const uint64_t callResult221 = reinterpret_cast<NiObject*>(apAVObject)->IsGeometry();
    if (!(callResult221 == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(apAVObject + 0x138);
        if (!(value301 == 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value301);
            const uint64_t callResult451 = reinterpret_cast<DispatchInterface_2d*>(value301)->GetRTTI();
            if (!(callResult451 != reinterpret_cast<uintptr_t>(BSEffectShaderProperty_ms_RTTI))) {
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(apAVObject + 0x138);
                if (!(value601 == 0)) {
                    const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value601 + 0x58);
                    const uint32_t value761 = *reinterpret_cast<const uint32_t*>(value721 + 0x30);
                    if (!(value761 != 0)) {
                        BSShaderProperty_SetMaterial(value601, value721, 1);
                    }
                    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(value601 + 0x58);
                    const uint32_t value971 = *reinterpret_cast<const uint32_t*>(arg1);
                    *reinterpret_cast<uint32_t*>(value931 + 0x54) = value971;
                }
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_DoSetColorAlpha_operator_call

// @f4 0x1427cbf70
namespace ns_BSEffectShaderProperty_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSShaderProperty_dtor(void* object);

// src: RTTI (BSEffectShaderProperty, vtable slot 0 is its scalar deleting destructor)
class BSEffectShaderProperty
{
public:
	virtual ~BSEffectShaderProperty() { BSShaderProperty_dtor(this); }

	void* BSEffectShaderProperty_scalar_deleting_dtor(unsigned int flags);
};

void* BSEffectShaderProperty::BSEffectShaderProperty_scalar_deleting_dtor(unsigned int flags)
{
	this->BSEffectShaderProperty::~BSEffectShaderProperty();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSEffectShaderProperty_scalar_deleting_dtor

// @f4 0x1427cbfe0  bsshader/shaders/BSEffectShaderProperty.h:61
namespace ns_BSEffectShaderProperty_GetBaseTexture {
class NiTexture;
struct Inner
{
    uint8_t unk00[0x58];
    void* value; // 0x58
};

struct BSEffectShaderProperty
{
    void* BSEffectShaderProperty_GetBaseTexture() const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Returns the inner object's value.
void* BSEffectShaderProperty::BSEffectShaderProperty_GetBaseTexture() const
{
    return inner->value;
}
}   // namespace ns_BSEffectShaderProperty_GetBaseTexture

// @f4 0x1427cbff0  bsshader/BSShaderProperty.h:399
struct BSShaderProperty {
    char m_pad_0x0[0x48];
    char* pFadeNode;
    float GetFadeAlpha();
};

float BSShaderProperty::GetFadeAlpha() { return *(float*)(pFadeNode + 0x1a0); }

// @f4 0x1427cc000  bsshader/shaders/BSEffectShaderMaterial.h:82
extern float real_3b808081;
struct BSEffectShaderMaterial {
    char pad00[0xb5];
    uint8_t ucLightingInfluence;  // B5
    float GetLightingInfluence();
};

// The byte at +0xb5 as a float, scaled by the constant at 0x142c5b73c.
float BSEffectShaderMaterial::GetLightingInfluence()
{
    return static_cast<float>(ucLightingInfluence) * real_3b808081;
}

// @f4 0x1427cc020  bsshader/shaders/BSEffectShaderProperty.h:342
class BSEffectShaderProperty;

unsigned int BSEffectShaderProperty_GetMaterialType(const BSEffectShaderProperty*)
{
    return 1u;
}

// @f4 0x1427cc030  bsshader/shaders/BSEffectShaderProperty.h:42
namespace ns_BSEffectShaderProperty_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSEffectShaderProperty_ms_RTTI;

class BSEffectShaderProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSEffectShaderProperty::GetRTTI() const
{
    return &BSEffectShaderProperty_ms_RTTI;
}
}   // namespace ns_BSEffectShaderProperty_GetRTTI

// @f4 0x1427cc040  bsshader/BSShaderAccumulator.h:196
class ShadowSceneNode;
struct BSShaderAccumulator {
    char m_pad_0x0[0x558];
    ShadowSceneNode* pActiveShadowSceneNode;
    ShadowSceneNode* GetShadowSceneNode();
};

ShadowSceneNode* BSShaderAccumulator::GetShadowSceneNode() { return pActiveShadowSceneNode; }

// @f4 0x1427cc050  gamebryo/corelibs/nimain/NiParticles.inl:63
struct NiParticlesData {
    char pad00[0x78];
    uint32_t m_uiSubTextureOffsetCount;  // 78
};
struct NiParticles {
    char pad00[0x160];
    NiParticlesData* m_spModelData;  // 160
    uint32_t GetSubTextureOffsetCount();
};

// Returns the value at +0x78 of the object at +0x160.
uint32_t NiParticles::GetSubTextureOffsetCount()
{
    return m_spModelData->m_uiSubTextureOffsetCount;
}

// @f4 0x1427cc060  bsshader/BSShaderManager.h:641
// True for the values 13 to 17.
bool BSShaderManager_IsDepthRenderMode(uint32_t value)
{
    return value - 13 <= 4;
}

// @f4 0x1427cc070  gamebryo/corelibs/nimain/NiStream.h:152
namespace ns_NiStream_IsFlagSet {
struct NiStream {
    char pad00[0x3d6];
    uint16_t StreamFlags;  // 3D6
    bool IsFlagSet(uint32_t mask);
};

// True when any of the given bits are set in the flags at +0x3d6.
bool NiStream::IsFlagSet(uint32_t aFlags)
{
    return (aFlags & StreamFlags) != 0;
}
}   // namespace ns_NiStream_IsFlagSet

// @f4 0x1427cc080  bsshader/BSFadeNode.h:300
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t BSFadeNode_IsMeshLODLevelChanged() const;
};

// The 1-bit field at bit 31.
uint32_t Flags::BSFadeNode_IsMeshLODLevelChanged() const
{
    return (bits >> 31) & 1;
}

// @f4 0x1427cc090  bsshader/BSShaderAccumulator.h:144
uint32_t BSShaderAccumulator_Q1stPerson(const void* self)
{
    return *(static_cast<const unsigned char*>(self) + 0xb0);
}

// @f4 0x1427cc0a0  bsshader/shaders/BSEffectShaderProperty.h:173
namespace ns_BSEffectShaderProperty_QBaseColorScale {
struct BSEffectShaderProperty {
    char m_pad_0x0[0x58];
    char* pMaterial;
    float QBaseColorScale();
};

float BSEffectShaderProperty::QBaseColorScale() { return *(float*)(pMaterial + 0x84); }
}   // namespace ns_BSEffectShaderProperty_QBaseColorScale

// @f4 0x1427cc0b0  bsshader/shaders/BSEffectShaderProperty.h:67
namespace ns_BSEffectShaderProperty_QBaseTexture {
class NiTexture;
struct Inner
{
    uint8_t unk00[0x58];
    void* value; // 0x58
};

struct BSEffectShaderProperty
{
    void* BSEffectShaderProperty_QBaseTexture() const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Returns the inner object's value.
void* BSEffectShaderProperty::BSEffectShaderProperty_QBaseTexture() const
{
    return inner->value;
}
}   // namespace ns_BSEffectShaderProperty_QBaseTexture

// @f4 0x1427cc0c0  bsshader/shaders/BSEffectShaderProperty.h:77
namespace ns_BSEffectShaderProperty_QEnvMap {
class NiTexture;
struct Inner
{
    uint8_t unk00[0x68];
    void* value; // 0x68
};

struct BSEffectShaderProperty
{
    void* BSEffectShaderProperty_QEnvMap() const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Returns the inner object's value.
void* BSEffectShaderProperty::BSEffectShaderProperty_QEnvMap() const
{
    return inner->value;
}
}   // namespace ns_BSEffectShaderProperty_QEnvMap

// @f4 0x1427cc0d0  bsshader/shaders/BSEffectShaderProperty.h:81
namespace ns_BSEffectShaderProperty_QEnvMapMask {
class NiTexture;
struct Inner
{
    uint8_t unk00[0x70];
    void* value; // 0x70
};

struct BSEffectShaderProperty
{
    void* BSEffectShaderProperty_QEnvMapMask() const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Returns the inner object's value.
void* BSEffectShaderProperty::BSEffectShaderProperty_QEnvMapMask() const
{
    return inner->value;
}
}   // namespace ns_BSEffectShaderProperty_QEnvMapMask

// @f4 0x1427cc0e0  bsshader/shaders/BSEffectShaderProperty.h:126
namespace ns_BSEffectShaderProperty_QGrayscaleTexture {
class NiTexture;
struct Inner
{
    uint8_t unk00[0x60];
    void* value; // 0x60
};

struct BSEffectShaderProperty
{
    void* BSEffectShaderProperty_QGrayscaleTexture() const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Returns the inner object's value.
void* BSEffectShaderProperty::BSEffectShaderProperty_QGrayscaleTexture() const
{
    return inner->value;
}
}   // namespace ns_BSEffectShaderProperty_QGrayscaleTexture

// @f4 0x1427cc0f0  bsshader/BSRenderPass.h:56
namespace ns_BSRenderPass_QLights {
struct BSRenderPass {
    uint64_t pCommandBuffer;
    uint64_t pShader;
    uint64_t pShaderProperty;
    uint64_t pGeometry;
    uint64_t pInstanceGroupPass;
    uint64_t pDebrisInstanceGroupPass;
    void* ppSceneLights;
    void* QLights();
};

void* BSRenderPass::QLights() {
    return ppSceneLights;
}
}   // namespace ns_BSRenderPass_QLights

// @f4 0x1427cc100  bsshader/shaders/BSEffectShaderProperty.h:196
namespace ns_BSEffectShaderProperty_QMaterialAlpha {
struct Inner
{
    uint8_t unk00[0x54];
    float value; // 0x54
};

struct BSEffectShaderProperty
{
    float BSEffectShaderProperty_QMaterialAlpha() const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Returns the inner object's value.
float BSEffectShaderProperty::BSEffectShaderProperty_QMaterialAlpha() const
{
    return inner->value;
}
}   // namespace ns_BSEffectShaderProperty_QMaterialAlpha

// @f4 0x1427cc110  bsshader/shaders/BSEffectShaderProperty.h:110
namespace ns_BSEffectShaderProperty_QNormalMap {
class NiTexture;
struct Inner
{
    uint8_t unk00[0x78];
    void* value; // 0x78
};

struct BSEffectShaderProperty
{
    void* BSEffectShaderProperty_QNormalMap() const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Returns the inner object's value.
void* BSEffectShaderProperty::BSEffectShaderProperty_QNormalMap() const
{
    return inner->value;
}
}   // namespace ns_BSEffectShaderProperty_QNormalMap

// @f4 0x1427cc120  bsshader/BSRenderPass.h:57
struct Object;

uint8_t BSRenderPass_QNumLights(const Object *object)
{
    return *(reinterpret_cast<const char *>(object) + 0x50);
}

// @f4 0x1427cc130  bsshader/shaders/BSEffectShaderProperty.h:240
namespace ns_BSEffectShaderProperty_QSoftFalloffDepth {
struct Inner {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    long long unk50, unk58, unk60, unk68, unk70, unk78;
    float value; // 0x80
};

struct BSEffectShaderProperty {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    long long unk50;
    Inner* pMaterial; // 0x58
    float QSoftFalloffDepth();
};

// src: reasoned â€” reads a float at +0x80 of the object stored at +0x58.
float BSEffectShaderProperty::QSoftFalloffDepth()
{
    return pMaterial->value;
}
}   // namespace ns_BSEffectShaderProperty_QSoftFalloffDepth

// @f4 0x1427cc140  bsshader/shaders/BSParticleShaderEmitter.h:99
struct BSParticleShaderEmitter {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pProperty;
    uint16_t uiEmitterType;
    unsigned int QType();
};

unsigned int BSParticleShaderEmitter::QType() {
    return uiEmitterType;
}

// @f4 0x1427cc170  gamebryo/corelibs/nimain/NiStream.h:154
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskWordAt3D6By1(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[491]) & 0x1;
}

// @f4 0x142b49c50  bsshader/shaders/BSEffectShaderProperty.cpp:197
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSEffectShaderProperty_ms_RTTI;
extern TypeInfo BSShaderProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSEffectShaderProperty type by name.  src: STRING "BSEffectShaderProperty"
void init_BSEffectShaderProperty_ms_RTTI()
{
    NiRTTI_ctor(&BSEffectShaderProperty_ms_RTTI, "BSEffectShaderProperty", &BSShaderProperty_ms_RTTI);
}
