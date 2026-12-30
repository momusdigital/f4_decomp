// Functions of bsshader/BSShaderResourceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiTransform.h"
#include <windows.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include "BSSpinLock.h"
#include <type_traits>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <emmintrin.h>
#include <float.h>
#include <stddef.h>
#include <math.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "shared/HandleOwner.h"
#include "NiExtraData.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "types/IRendererResourceManager.h"
#include "types/BSShaderProperty.h"
#include "types/NiCloningProcess.h"
#include "types/NiDefaultAVObjectPalette.h"
#include "types/NiCollisionObject.h"

// @f4 0x1428e0740  bsshader/BSShaderResourceManager.cpp:40
namespace ns_BSShaderResourceManager_CreateTriShape_NiStream {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_CreateTriShape_NiStream(void*);

void* BSShaderResourceManager_CreateTriShape_NiStream(void) {
    return BSGraphics_Renderer_CreateTriShape_NiStream(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_CreateTriShape_NiStream

// @f4 0x1428e0760  bsshader/BSShaderResourceManager.cpp:46
namespace ns_BSShaderResourceManager_CreateTriShape_NiPoint3_NiPoint2 {
void BSGraphics_Utility_CreateTriShape(unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void BSShaderResourceManager_CreateTriShape_NiPoint3_NiPoint2(void*, unsigned int auiNumTriangles, unsigned __int64 auiNumVertices, unsigned __int64 apPositions, unsigned __int64 apTexCoords, unsigned __int64 apColors, unsigned __int64 apIndices)
{
	BSGraphics_Utility_CreateTriShape((unsigned int)auiNumTriangles, apIndices, auiNumVertices, apPositions, apTexCoords, 0, 0, 0, 0, apColors, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_BSShaderResourceManager_CreateTriShape_NiPoint3_NiPoint2

// @f4 0x1428e07d0  bsshader/BSShaderResourceManager.cpp:53
namespace ns_BSShaderResourceManager_CreateTriShape_uchar {
class BSTriShape;
class NiColorA;
class NiPoint2;
class NiPoint3;
class BSShaderResourceManager;

void* BSGraphics_Utility_CreateTriShape(uint32_t a, void* b, uint32_t c, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11, void* p12, void* p13, void* p14, void* p15, bool p16);  // the renderer's creation call behind this slot

// src: RTTI (slot 1 of BSShaderResourceManager's vtable); the function's name is not known. It forwards all its
// arguments to BSGraphics_Utility_CreateTriShape unchanged.
void* BSShaderResourceManager_CreateTriShape_uchar(BSShaderResourceManager* manager, uint32_t auiNumTriangles, void* apIndices, uint32_t auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals, NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, void* apSkinBoneIndices, NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, void* apEyeData, bool aGeneratePositionData)
{
    return BSGraphics_Utility_CreateTriShape(auiNumTriangles, apIndices, auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors, apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, aGeneratePositionData);
}
}   // namespace ns_BSShaderResourceManager_CreateTriShape_uchar

// @f4 0x1428e08a0  bsshader/BSShaderResourceManager.cpp:59
namespace ns_BSShaderResourceManager_CreateTriShapeRendererData {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_CreateTriShape_VertexBuffer_ushort(void*);

void* BSShaderResourceManager_CreateTriShapeRendererData(void) {
    return BSGraphics_Renderer_CreateTriShape_VertexBuffer_ushort(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_CreateTriShapeRendererData

// @f4 0x1428e08c0  bsshader/BSShaderResourceManager.cpp:66
void BSGraphics_Utility_CreateSubIndexTriShape(int a, int b, void* c, int d, void* e, void* f, void* g, void* h, void* i, void* j, void* k,
                   void* l, void* m, void* n, void* o, void* p);

// src: reasoned name (forwards every argument but the first to the worker)
void BSShaderResourceManager_CreateSubIndexTriShape(void* owner, int a, int b, void* c, int d, void* e, void* f, void* g, void* h, void* i, void* j,
                   void* k, void* l, void* m, void* n, void* o, void* p)
{
    BSGraphics_Utility_CreateSubIndexTriShape(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p);
}

// @f4 0x1428e0990  bsshader/BSShaderResourceManager.cpp:72
namespace ns_BSShaderResourceManager_IncRefTriShape {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_IncRef_TriShape(void*);

void* BSShaderResourceManager_IncRefTriShape(void) {
    return BSGraphics_Renderer_IncRef_TriShape(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_IncRefTriShape

// @f4 0x1428e09b0  bsshader/BSShaderResourceManager.cpp:78
namespace ns_BSShaderResourceManager_DecRefTriShape {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DecRef_TriShape(void*);

void* BSShaderResourceManager_DecRefTriShape(void) {
    return BSGraphics_Renderer_DecRef_TriShape(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_DecRefTriShape

// @f4 0x1428e09d0  bsshader/BSShaderResourceManager.cpp:84
class BSShaderResourceManager;

void* BSGraphics_Utility_CreateDynamicTriShape(uint32_t a, uint32_t b, void* c, void* d, void* e, void* f, void* g, void* h, void* i, void* j, void* k,
                    void* l, void* m, void* n, void* o, void* p);  // the renderer's creation call behind this slot

// src: RTTI (slot 9 of BSShaderResourceManager's vtable); the function's name is not known. It forwards its
// arguments to BSGraphics_Utility_CreateDynamicTriShape in that call's order, with the parameters this slot does not take left at 0.
void* BSShaderResourceManager_CreateDynamicTriShape(BSShaderResourceManager* manager, uint32_t a, uint32_t b, void* d, void* e, void* f, void* k, void* c)
{
    return BSGraphics_Utility_CreateDynamicTriShape(a, b, c, d, e, f, 0, 0, 0, 0, k, 0, 0, 0, 0, 0);
}

// @f4 0x1428e0a60  bsshader/BSShaderResourceManager.cpp:91
namespace ns_BSShaderResourceManager_CreateDynamicTriShape_uchar {
// The worker that performs the operation with the forwarded arguments.
void BSGraphics_Utility_CreateDynamicTriShape(uint32_t a1, uint32_t a2, void* a3, uint32_t a4,
                   uint64_t a5, uint64_t a6, uint64_t a7, uint64_t a8,
                   uint64_t a9, uint64_t a10, uint64_t a11, uint64_t a12,
                   uint64_t a13, uint64_t a14, uint64_t a15, uint64_t a16);

// Forwards the operation's arguments to the worker.
void BSShaderResourceManager_CreateDynamicTriShape_uchar(uint32_t self, uint32_t auiDynamicFlags, uint32_t auiNumTriangles, void* apIndices,
                   uint32_t auiNumVertices,
                   uint64_t apPositions, uint64_t apTexCoords0, uint64_t apTexCoords1, uint64_t apNormals,
                   uint64_t apBinormals, uint64_t apTangents, uint64_t apColors, uint64_t apSkinBoneWeights,
                   uint64_t apSkinBoneIndices, uint64_t apLandscapeData1, uint64_t apLandscapeData2, uint64_t apEyeData)
{
    BSGraphics_Utility_CreateDynamicTriShape(auiDynamicFlags, auiNumTriangles, apIndices, auiNumVertices,
                  apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors, apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData);
}
}   // namespace ns_BSShaderResourceManager_CreateDynamicTriShape_uchar

// @f4 0x1428e0b30  bsshader/BSShaderResourceManager.cpp:97
namespace ns_BSShaderResourceManager_IncRefDynamicTriShape {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_IncRef_DynamicTriShape(void*);

void* BSShaderResourceManager_IncRefDynamicTriShape(void) {
    return BSGraphics_Renderer_IncRef_DynamicTriShape(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_IncRefDynamicTriShape

// @f4 0x1428e0b50  bsshader/BSShaderResourceManager.cpp:103
namespace ns_BSShaderResourceManager_DecRefDynamicTriShape {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DecRef_DynamicTriShape(void*);

void* BSShaderResourceManager_DecRefDynamicTriShape(void) {
    return BSGraphics_Renderer_DecRef_DynamicTriShape(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_DecRefDynamicTriShape

// @f4 0x1428e0b70  bsshader/BSShaderResourceManager.cpp:115
namespace ns_BSShaderResourceManager_ConvertBSTriShapeToBSDynamicTriShape {
struct NiNode;
struct BSTriShape;

class NiObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual NiNode* unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual BSTriShape* IsTriShape();
};

struct NiNode {
    uint8_t unk00[0x128];
    NiObject** m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
};

struct BSTriShape {
    uint8_t unk00[0x140];
    void* spSkinInstance;
};

class BSShaderResourceManager {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void CreateTriShapeRendererData();
    virtual void CreateSubIndexTriShape();
    virtual void IncRefTriShape();
    virtual void DecRefTriShape();
    virtual void unk40();
    virtual void unk48();
    virtual void IncRefDynamicTriShape();
    virtual void DecRefDynamicTriShape();
    virtual void ConvertBSTriShapeToBSDynamicTriShape(NiNode* node, void* arg);
};

void* BSGraphics_Utility_ConvertBSTriShapeToBSDynamicTriShape(BSTriShape* leaf, void* arg);

void BSShaderResourceManager_ConvertBSTriShapeToBSDynamicTriShape(BSShaderResourceManager* visitor, NiNode* apRoot, NiDefaultAVObjectPalette* apObjectPal)
{
    for (uint32_t i = 0; i < apRoot->m_kChildren_m_usSize; ++i) {
        NiObject* child = apRoot->m_kChildren_m_pBase[i];
        if (!child)
            continue;

        NiNode* childNode = child->unk20();
        BSTriShape* childLeaf = child->IsTriShape();

        if (childNode) {
            visitor->ConvertBSTriShapeToBSDynamicTriShape(childNode, apObjectPal);
        } else if (childLeaf && childLeaf->spSkinInstance != 0) {
            void** vtable = *(void***)apRoot;
            void* result = BSGraphics_Utility_ConvertBSTriShapeToBSDynamicTriShape(childLeaf, apObjectPal);
            ((void (*)(NiNode*, uint32_t, void*))vtable[0x208 / 8])(apRoot, i, result);
        }
    }
}
}   // namespace ns_BSShaderResourceManager_ConvertBSTriShapeToBSDynamicTriShape

// @f4 0x1428e0c40  bsshader/BSShaderResourceManager.cpp:134
// src: PC_PDB_2019 BSShaderResourceManager::ApplyMaterials (bsshaderresourcemanager.cpp)
// src: Forwards the root to BSShaderData_ApplyMaterials.
extern void BSShaderData_ApplyMaterials(void* value);

void BSShaderResourceManager_ApplyMaterials(void*, void* value)
{
    BSShaderData_ApplyMaterials(value);
}

// @f4 0x1428e0c50  bsshader/BSShaderResourceManager.cpp:139
namespace ns_BSShaderResourceManager_SetTriShapeStreamDynamicFlags {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_SetTriShapeStreamDynamicFlags(void*);

void* BSShaderResourceManager_SetTriShapeStreamDynamicFlags(void) {
    return BSGraphics_Renderer_SetTriShapeStreamDynamicFlags(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_SetTriShapeStreamDynamicFlags

// @f4 0x1428e0c70  bsshader/BSShaderResourceManager.cpp:148
namespace ns_BSShaderResourceManager_CreateParticleShape {
class BSShaderResourceManager;

int BSShaderResourceManager_CreateParticleShape(const BSShaderResourceManager*)
{
    return 0;
}
}   // namespace ns_BSShaderResourceManager_CreateParticleShape

// @f4 0x1428e0c80  bsshader/BSShaderResourceManager.cpp:153
namespace ns_BSShaderResourceManager_IncRefParticleShape {
class BSShaderResourceManager;

void BSShaderResourceManager_IncRefParticleShape(BSShaderResourceManager*)
{
}
}   // namespace ns_BSShaderResourceManager_IncRefParticleShape

// @f4 0x1428e0c90  bsshader/BSShaderResourceManager.cpp:157
class BSShaderResourceManager;

void BSShaderResourceManager_DecRefParticleShape(BSShaderResourceManager*)
{
}

// @f4 0x1428e0ca0  bsshader/BSShaderResourceManager.cpp:165
namespace ns_BSShaderResourceManager_CreateLineShape {
class BSLines;
class NiColorA;
class NiPoint2;
class NiPoint3;
class BSShaderResourceManager;

void* BSGraphics_Utility_CreateLineShape(uint32_t a, void* b, uint32_t c, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11, void* p12, void* p13, void* p14, void* p15);  // the renderer's creation call behind this slot

// src: RTTI (slot 18 of BSShaderResourceManager's vtable); the function's name is not known. It forwards all its
// arguments to BSGraphics_Utility_CreateLineShape unchanged.
void* BSShaderResourceManager_CreateLineShape(BSShaderResourceManager* manager, uint32_t auiNumLines, void* apIndices, uint32_t auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals, NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, void* apSkinBoneIndices, NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, void* apEyeData)
{
    return BSGraphics_Utility_CreateLineShape(auiNumLines, apIndices, auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors, apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData);
}
}   // namespace ns_BSShaderResourceManager_CreateLineShape

// @f4 0x1428e0d70  bsshader/BSShaderResourceManager.cpp:172
namespace ns_BSShaderResourceManager_CreateDynamicLineShape_uchar {
// The worker that performs the operation with the forwarded arguments.
void BSGraphics_Utility_CreateDynamicLineShape(uint32_t a1, uint32_t a2, void* a3, uint32_t a4,
                   uint64_t a5, uint64_t a6, uint64_t a7, uint64_t a8,
                   uint64_t a9, uint64_t a10, uint64_t a11, uint64_t a12,
                   uint64_t a13, uint64_t a14, uint64_t a15, uint64_t a16);

// Forwards the operation's arguments to the worker.
void BSShaderResourceManager_CreateDynamicLineShape_uchar(uint32_t self, uint32_t auiDynamicFlags, uint32_t auiNumLines, void* apIndices,
                   uint32_t auiNumVertices,
                   uint64_t apPositions, uint64_t apTexCoords0, uint64_t apTexCoords1, uint64_t apNormals,
                   uint64_t apBinormals, uint64_t apTangents, uint64_t apColors, uint64_t apSkinBoneWeights,
                   uint64_t apSkinBoneIndices, uint64_t apLandscapeData1, uint64_t apLandscapeData2, uint64_t apEyeData)
{
    BSGraphics_Utility_CreateDynamicLineShape(auiDynamicFlags, auiNumLines, apIndices, auiNumVertices,
                  apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors, apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData);
}
}   // namespace ns_BSShaderResourceManager_CreateDynamicLineShape_uchar

// @f4 0x1428e0e40  bsshader/BSShaderResourceManager.cpp:178
namespace ns_BSShaderResourceManager_CreateDynamicLineShape_NiStream {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_CreateDynamicLineShape(void*);

void* BSShaderResourceManager_CreateDynamicLineShape_NiStream(void) {
    return BSGraphics_Renderer_CreateDynamicLineShape(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_CreateDynamicLineShape_NiStream

// @f4 0x1428e0e60  bsshader/BSShaderResourceManager.cpp:184
namespace ns_BSShaderResourceManager_CreateDynamicLineShape_NiPoint3_NiPoint2 {
class BSDynamicLines;
class NiColorA;
class NiPoint2;
class NiPoint3;
class BSShaderResourceManager;

void* BSGraphics_Utility_CreateDynamicLineShape(uint32_t a, uint32_t b, void* c, void* d, void* e, void* f, void* g, void* h, void* i, void* j, void* k,
                    void* l, void* m, void* n, void* o, void* p);  // the renderer's creation call behind this slot

// src: RTTI (slot 19 of BSShaderResourceManager's vtable); the function's name is not known. It forwards its
// arguments to BSGraphics_Utility_CreateDynamicLineShape in that call's order, with the parameters this slot does not take left at 0.
void* BSShaderResourceManager_CreateDynamicLineShape_NiPoint3_NiPoint2(BSShaderResourceManager* manager, uint32_t auiDynamicFlags, uint32_t auiNumLines, void* auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords, NiColorA* apColors, void* apIndices)
{
    return BSGraphics_Utility_CreateDynamicLineShape(auiDynamicFlags, auiNumLines, apIndices, auiNumVertices, apPositions, apTexCoords, 0, 0, 0, 0, apColors, 0, 0, 0, 0, 0);
}
}   // namespace ns_BSShaderResourceManager_CreateDynamicLineShape_NiPoint3_NiPoint2

// @f4 0x1428e0ef0  bsshader/BSShaderResourceManager.cpp:202
namespace ns_BSShaderResourceManager_IncRefLines {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_IncRef_LineShape(void*);

void* BSShaderResourceManager_IncRefLines(void) {
    return BSGraphics_Renderer_IncRef_LineShape(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_IncRefLines

// @f4 0x1428e0f10  bsshader/BSShaderResourceManager.cpp:208
namespace ns_BSShaderResourceManager_DecRefLines {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DecRef_LineShape(void*);

void* BSShaderResourceManager_DecRefLines(void) {
    return BSGraphics_Renderer_DecRef_LineShape(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_DecRefLines

// @f4 0x1428e0f30  bsshader/BSShaderResourceManager.cpp:190
namespace ns_BSShaderResourceManager_IncRefDynamicLines {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_IncRef_DynamicLineShape(void*);

void* BSShaderResourceManager_IncRefDynamicLines(void) {
    return BSGraphics_Renderer_IncRef_DynamicLineShape(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_IncRefDynamicLines

// @f4 0x1428e0f50  bsshader/BSShaderResourceManager.cpp:196
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DecRef_DynamicLineShape(void*);

void* BSShaderResourceManager_DecRefDynamicLines(void) {
    return BSGraphics_Renderer_DecRef_DynamicLineShape(&BSGraphics_gRenderer);
}

// @f4 0x1428e0f70  bsshader/BSShaderResourceManager.cpp:214
namespace ns_BSShaderResourceManager_LoadTexture {
struct Texture
{
    char pad00[0x3d];
    uint8_t value;              // 0x3d
};

struct NiTexture
{
    char pad00[0x18];
    uint32_t uiFlags;             // 0x18
    char pad1c[0x30 - 0x1c];
    char name[8];               // 0x30
    Texture* pRendererTexture; // 0x38
    uint8_t DesiredDegradeLevel;           // 0x40
    uint8_t SavedDegradeLevel;
    uint8_t options;            // 0x42

    bool IsPinned() const { return (uiFlags >> 6) & 1; }
};

struct Temp_BSResourceNiBinaryStream_dtor;
Temp_BSResourceNiBinaryStream_dtor* BSResourceNiBinaryStream_ctor_BSTSmartPointer(Temp_BSResourceNiBinaryStream_dtor* self, void* name, bool flag, void* extra) throw();

// A temporary object; its destructor is BSResourceNiBinaryStream_dtor.
struct Temp_BSResourceNiBinaryStream_dtor
{
    ~Temp_BSResourceNiBinaryStream_dtor() throw();

    char data[0x30];
};

extern char BSGraphics_gRenderer;
void BSGraphics_Renderer_SetTextureLoadLevel(void* manager, uint8_t value) throw();
Texture* BSGraphics_Renderer_CreateTextureFromStream(void* manager, Temp_BSResourceNiBinaryStream_dtor* temp, bool a, bool b, bool c) throw();
bool BSGraphics_Renderer_CanTextureDegrade(void* manager, Texture* resource) throw();

class BSShaderResourceManager
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void CreateTriShapeRendererData();
    virtual void CreateSubIndexTriShape(); virtual void IncRefTriShape(); virtual void DecRefTriShape(); virtual void v8(); virtual void v9();
    virtual void IncRefDynamicTriShape(); virtual void DecRefDynamicTriShape(); virtual void ConvertBSTriShapeToBSDynamicTriShape(); virtual void ApplyMaterials(); virtual void SetTriShapeStreamDynamicFlags();
    virtual void CreateParticleShape(); virtual void IncRefParticleShape(); virtual void DecRefParticleShape(); virtual void CreateLineShape(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void IncRefLines(); virtual void DecRefLines(); virtual void IncRefDynamicLines();
    virtual void DecRefDynamicLines();
    virtual void LoadTexture(NiTexture* request);     // slot 26
};

void BSShaderResourceManager::LoadTexture(NiTexture* apTexture)
{
    Temp_BSResourceNiBinaryStream_dtor stream;
    BSResourceNiBinaryStream_ctor_BSTSmartPointer(&stream, apTexture->name, true, 0);
    BSGraphics_Renderer_SetTextureLoadLevel(&BSGraphics_gRenderer, apTexture->DesiredDegradeLevel);
    bool pinned = apTexture->IsPinned();
    Texture* resource = BSGraphics_Renderer_CreateTextureFromStream(&BSGraphics_gRenderer, &stream, apTexture->options & 1, (apTexture->options >> 1) & 1, pinned);
    apTexture->pRendererTexture = resource;
    if (resource)
    {
        if (apTexture->IsPinned() && BSGraphics_Renderer_CanTextureDegrade(&BSGraphics_gRenderer, resource))
            apTexture->uiFlags |= 0x40;
        else
            apTexture->uiFlags &= ~0x40;
        apTexture->DesiredDegradeLevel = resource->value;
        BSGraphics_Renderer_SetTextureLoadLevel(&BSGraphics_gRenderer, 0);
    }
}
}   // namespace ns_BSShaderResourceManager_LoadTexture

// @f4 0x1428e1040  bsshader/BSShaderResourceManager.cpp:228
namespace ns_BSShaderResourceManager_CreateStreamingTexture {
class BSShaderResourceManager;

extern char BSGraphics_gRenderer;  // the renderer the data is registered with

// src: reasoned layout from this function: a BSGeometry (its flags at +0x18, renderer data at +0x38, the bytes at +0x40/+0x42)
struct NiTexture {
    uint8_t unk00[0x18];
    uint32_t uiFlags;          // 18
    uint8_t unk1C[0x38 - 0x1c];
    void* pRendererTexture;      // 38
    uint8_t DesiredDegradeLevel;           // 40
    uint8_t SavedDegradeLevel;
    uint8_t option0 : 1;     // 42 bit 0
    uint8_t option1 : 1;     // 42 bit 1
    uint8_t unk42 : 6;

    bool HasFlag40() const
    {
        return ((uiFlags >> 6) & 1) != 0;
    }
};

void BSGraphics_Renderer_SetTextureLoadLevel(void* renderer, uint8_t state);  // switches the renderer's resource state
void* BSGraphics_Renderer_CreateStreamingTexture(void* renderer, void* vertices, bool option0, bool option1, void* indices, bool flag40);  // creates the renderer data

// src: RTTI (slot 27 of BSShaderResourceManager's vtable); the function's name is not known. Creates the geometry's
// renderer data from the two buffers it is given, under the geometry's resource state.
void BSShaderResourceManager_CreateStreamingTexture(BSShaderResourceManager* manager, NiTexture* apTexture, void* apUserDataIn, void* apUserDataOut)
{
    BSGraphics_Renderer_SetTextureLoadLevel(&BSGraphics_gRenderer, apTexture->DesiredDegradeLevel);
    apTexture->pRendererTexture = BSGraphics_Renderer_CreateStreamingTexture(&BSGraphics_gRenderer, apUserDataIn, apTexture->option0, apTexture->option1, apUserDataOut, apTexture->HasFlag40());
    BSGraphics_Renderer_SetTextureLoadLevel(&BSGraphics_gRenderer, 0);
}
}   // namespace ns_BSShaderResourceManager_CreateStreamingTexture

// @f4 0x1428e10d0  bsshader/BSShaderResourceManager.cpp:258
namespace ns_BSShaderResourceManager_ReadStreamingTextureData {
struct NiTexture
{
    uint8_t unknown000[0x38];
    void* pRendererTexture;
};

extern unsigned char BSGraphics_gRenderer[];

extern "C" bool BSGraphics_Renderer_ReadStreamingTextureData(void* data, void* item);

bool BSShaderResourceManager_ReadStreamingTextureData(void* context, NiTexture* apTexture)
{
    void* item = apTexture->pRendererTexture;
    if (item != nullptr)
        return BSGraphics_Renderer_ReadStreamingTextureData(BSGraphics_gRenderer, item);
    return false;
}
}   // namespace ns_BSShaderResourceManager_ReadStreamingTextureData

// @f4 0x1428e10f0  bsshader/BSShaderResourceManager.cpp:269
namespace ns_BSShaderResourceManager_CreateStreamingTextureArraySlice {
class BSShaderResourceManager;
class BSRenderState;

// src: reasoned layout from this function: the geometry (its render data at +0x38, a mode byte at +0x40)
struct NiTexture {
    uint8_t unk00[0x38];
    void* pRendererTexture;   // 38
    uint8_t DesiredDegradeLevel;       // 40
};

extern BSRenderState BSGraphics_gRenderer;   // the shared render state
void BSGraphics_Renderer_SetTextureLoadLevel(BSRenderState* state, uint8_t mode);                                                   // sets the state's mode
bool BSGraphics_Renderer_CreateStreamingTextureArraySlice(BSRenderState* state, void* renderData, void* a, void* b, uint32_t c);              // the work under that mode

// src: RTTI (slot 29 of BSShaderResourceManager's vtable); the function's name is not known. With render data, runs
// the work under the geometry's mode on the shared render state, then resets the mode; false without render data.
bool BSShaderResourceManager_CreateStreamingTextureArraySlice(BSShaderResourceManager* manager, NiTexture* apTexture, void* apUserDataIn, void* apUserDataOut, uint32_t auiSlice)
{
    void* renderData = apTexture->pRendererTexture;
    if (renderData) {
        BSGraphics_Renderer_SetTextureLoadLevel(&BSGraphics_gRenderer, apTexture->DesiredDegradeLevel);
        bool result = BSGraphics_Renderer_CreateStreamingTextureArraySlice(&BSGraphics_gRenderer, renderData, apUserDataIn, apUserDataOut, auiSlice);
        BSGraphics_Renderer_SetTextureLoadLevel(&BSGraphics_gRenderer, 0);
        return result;
    }
    return false;
}
}   // namespace ns_BSShaderResourceManager_CreateStreamingTextureArraySlice

// @f4 0x1428e1180  bsshader/BSShaderResourceManager.cpp:285
namespace ns_BSShaderResourceManager_ReadStreamingTextureDataToArraySlice {
extern uint8_t BSGraphics_gRenderer[]; // the shared registry

bool BSGraphics_Renderer_ReadStreamingTextureDataToArraySlice(void* registry, void* key);

struct NiTexture
{
    uint8_t unk00[0x38];
    void*   pRendererTexture; // 0x38
};

// Reasoned: looks the item's key up in the shared registry (the owner is not used).
struct BSShaderResourceManager
{
    bool BSShaderResourceManager_ReadStreamingTextureDataToArraySlice(const NiTexture* item) const;
};

bool BSShaderResourceManager::BSShaderResourceManager_ReadStreamingTextureDataToArraySlice(const NiTexture* apTexture) const
{
    void* key = apTexture->pRendererTexture;
    if (key)
        return BSGraphics_Renderer_ReadStreamingTextureDataToArraySlice(BSGraphics_gRenderer, key);
    return false;
}
}   // namespace ns_BSShaderResourceManager_ReadStreamingTextureDataToArraySlice

// @f4 0x1428e11a0  bsshader/BSShaderResourceManager.cpp:297
namespace ns_BSShaderResourceManager_FinishStreamingTexture {
class BSShaderResourceManager;

// src: reasoned layout from this function: the geometry's renderer data (a byte at +0x3D)
struct Texture {
    uint8_t unk00[0x3d];
    uint8_t unk3D;  // 3D
};

extern char BSGraphics_gRenderer;  // the renderer the data is registered with

void BSGraphics_Renderer_FinishStreamingTexture(void* renderer, Texture* data);  // refreshes the renderer data
bool BSGraphics_Renderer_CanTextureDegrade(void* renderer, Texture* data);  // whether the data keeps the bit-6 state

// src: reasoned layout from this function: a BSGeometry (its flags at +0x18, renderer data at +0x38)
struct NiTexture {
    uint8_t unk00[0x18];
    uint32_t uiFlags;                     // 18
    uint8_t unk1C[0x38 - 0x1c];
    Texture* pRendererTexture;   // 38
    uint8_t DesiredDegradeLevel;                      // 40

    bool HasFlag40() const
    {
        return ((uiFlags >> 6) & 1) != 0;
    }
};

// src: RTTI (slot 31 of BSShaderResourceManager's vtable); the function's name is not known. Refreshes the geometry's
// renderer data and recomputes the geometry flags that follow from it.
void BSShaderResourceManager_FinishStreamingTexture(BSShaderResourceManager* manager, NiTexture* apTexture)
{
    Texture* data = apTexture->pRendererTexture;
    if (data) {
        BSGraphics_Renderer_FinishStreamingTexture(&BSGraphics_gRenderer, data);
        if (apTexture->HasFlag40() && BSGraphics_Renderer_CanTextureDegrade(&BSGraphics_gRenderer, data)) {
            apTexture->uiFlags |= 0x40;
        } else {
            apTexture->uiFlags &= ~0x40u;
        }
        uint8_t value = data->unk3D;
        apTexture->uiFlags &= ~0x400u;
        apTexture->DesiredDegradeLevel = value;
    }
}
}   // namespace ns_BSShaderResourceManager_FinishStreamingTexture

// @f4 0x1428e1210  bsshader/BSShaderResourceManager.cpp:309
namespace ns_BSShaderResourceManager_IncRefTexture {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_IncRef_Texture(void*);

void* BSShaderResourceManager_IncRefTexture(void) {
    return BSGraphics_Renderer_IncRef_Texture(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_IncRefTexture

// @f4 0x1428e1230  bsshader/BSShaderResourceManager.cpp:315
namespace ns_BSShaderResourceManager_DecRefTexture {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DecRef_Texture(void*);

void* BSShaderResourceManager_DecRefTexture(void) {
    return BSGraphics_Renderer_DecRef_Texture(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_DecRefTexture

// @f4 0x1428e1250  bsshader/BSShaderResourceManager.cpp:321
namespace ns_BSShaderResourceManager_GetTextureWidthHeight {
// name: vtable BSShaderResourceManager slot 34

extern char BSGraphics_gRenderer;

void BSGraphics_Renderer_GetTextureDimensions_BSGraphicsRenderer(void* target, void* source);

// src: reasoned name (resolves a form from a reference; clears two out-params when the reference is null)
void BSShaderResourceManager_ForwardRendererData(void* unused, void* apTexture, uint32_t* auiWidth, uint32_t* auiHeight)
{
    void* form = *(void**)((char*)apTexture + 0x38);
    if (form) {
        BSGraphics_Renderer_GetTextureDimensions_BSGraphicsRenderer(&BSGraphics_gRenderer, form);
        return;
    }
    *auiWidth = 0;
    *auiHeight = 0;
}
}   // namespace ns_BSShaderResourceManager_GetTextureWidthHeight

// @f4 0x1428e1280  bsshader/BSShaderResourceManager.cpp:332
namespace ns_BSShaderResourceManager_GetTextureFormat {
extern uint8_t BSGraphics_gRenderer[]; // the shared registry

uint32_t BSGraphics_Renderer_GetTextureFormat(void* registry, void* key);

struct NiTexture
{
    uint8_t unk00[0x38];
    void*   pRendererTexture; // 0x38
};

// Reasoned: looks the item's key up in the shared registry (the owner is not used).
struct BSShaderResourceManager
{
    uint32_t BSShaderResourceManager_GetTextureFormat(NiTexture* item) const;
};

uint32_t BSShaderResourceManager::BSShaderResourceManager_GetTextureFormat(NiTexture* apTexture) const
{
    void* key = apTexture->pRendererTexture;
    if (key)
        return BSGraphics_Renderer_GetTextureFormat(BSGraphics_gRenderer, key);
    return 0;
}
}   // namespace ns_BSShaderResourceManager_GetTextureFormat

// @f4 0x1428e12a0  bsshader/BSShaderResourceManager.cpp:336
namespace ns_BSShaderResourceManager_UpdateTextureToDesiredMipLevel {
// src: reasoned name; a virtual method of BSShaderResourceManager (RTTI). Its own name is not known yet.
struct BSShaderResourceManager;

// Holder object referenced by a resource entry. Only the level byte is named; the other fields are unnamed
// scalars that keep the members in place.
struct Texture {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint8_t unk3c;
    uint8_t level;
};

// Resource entry passed by the caller. Its flags word carries a one-shot marker that is consumed here.
struct NiTexture {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint32_t uiFlags;
    uint32_t unk1c;
    uint64_t m_pkPrev;
    uint64_t m_pkNext;
    uint64_t spStream;
    Texture* pRendererTexture;
    uint8_t DesiredDegradeLevel;
};

// Global spin lock that guards the holder switch.
extern BSSpinLock BSGraphics_gRenderer;

// Placeholder callees (names not known yet); their parameter types are inferred from the uses below.
bool BSGraphics_Renderer_TextureUpgrade(BSSpinLock* lock, Texture* holder, uint32_t wanted, bool keep,
                   Texture** replacement);
void BSGraphics_Renderer_DecRef_Texture(BSSpinLock* lock, Texture* holder);
Texture* BSGraphics_Renderer_TextureDegrade(BSSpinLock* lock, Texture* holder, uint32_t wanted, bool keep);

bool BSShaderResourceManager_UpdateTextureToDesiredMipLevel(BSShaderResourceManager* self, NiTexture* entry, unsigned int& aruiOldLevel) {
    uint32_t* out = &aruiOldLevel;
    Texture* holder = entry->pRendererTexture;
    uint8_t wanted = entry->DesiredDegradeLevel;
    uint32_t level = holder->level;
    bool result;
    if (level > wanted) {
        Texture* replacement = nullptr;
        result = BSGraphics_Renderer_TextureUpgrade(&BSGraphics_gRenderer, holder, wanted, (entry->uiFlags >> 7) & 1, &replacement);
        entry->uiFlags &= ~0x80u;
        if (replacement != holder) {
            entry->pRendererTexture = replacement;
            BSGraphics_Renderer_DecRef_Texture(&BSGraphics_gRenderer, holder);
        }
        if (!result) {
            entry->uiFlags &= ~0x10u;
        }
    } else if (level < wanted) {
        Texture* replacement = BSGraphics_Renderer_TextureDegrade(&BSGraphics_gRenderer, holder, wanted, false);
        if (replacement != holder) {
            entry->pRendererTexture = replacement;
            BSGraphics_Renderer_DecRef_Texture(&BSGraphics_gRenderer, holder);
        }
        entry->uiFlags &= ~0x10u;
        result = true;
    } else {
        result = false;
    }
    *out = level;
    return result;
}
}   // namespace ns_BSShaderResourceManager_UpdateTextureToDesiredMipLevel

// @f4 0x1428e13a0  bsshader/BSShaderResourceManager.cpp:376
namespace ns_BSShaderResourceManager_LoadUpgradeTextureData {
struct ResourceStream;
struct ShaderRegistry;
struct ShaderEntry;

struct StreamRef
{
    ResourceStream* stream;
};

struct ShaderResource
{
    std::aligned_storage<0x18, 8>::type header;
    uint32_t flags;
    std::aligned_storage<0x14, 4>::type resourceSettings;
    StreamRef backingStream;
    ShaderEntry* registryEntry;
};

struct BSResourceNiBinaryStream
{
    std::aligned_storage<0x30, 8>::type streamState;
};

extern ShaderRegistry BSGraphics_gRenderer;

void BSResourceNiBinaryStream_ctor_BSTSmartPointer(BSResourceNiBinaryStream* stream, const StreamRef& source, bool read, bool buffered);
void BSGraphics_Renderer_LoadUpgradeTextureDataFromStream(ShaderRegistry* registry, ShaderEntry* entry, BSResourceNiBinaryStream* stream);
void BSResourceNiBinaryStream_dtor(BSResourceNiBinaryStream* stream);

struct ShaderResourceManager;

void BSShaderResourceManager_LoadUpgradeTextureData(ShaderResourceManager*, ShaderResource* apTexture)
{
    const StreamRef& source = apTexture->backingStream;
    if (source.stream)
    {
        BSResourceNiBinaryStream stream;
        BSResourceNiBinaryStream_ctor_BSTSmartPointer(&stream, source, true, false);
        BSGraphics_Renderer_LoadUpgradeTextureDataFromStream(&BSGraphics_gRenderer, apTexture->registryEntry, &stream);
        BSResourceNiBinaryStream_dtor(&stream);
    }
    apTexture->flags &= ~0x10u;
}
}   // namespace ns_BSShaderResourceManager_LoadUpgradeTextureData

// @f4 0x1428e1400  bsshader/BSShaderResourceManager.cpp:389
namespace ns_BSShaderResourceManager_UpdateStreamingTextureToDesiredMipLevel {
class BSTSmartPointerIntrusiveRefCount;
template<class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer { T* pPtr; };
namespace BSResource { class Stream; }

namespace BSTextureStreamer {
    struct ChunkDesc;
    struct ChunkReadDesc;
}

namespace BSGraphics {
    class Texture {
    public:
        unsigned __int64 uiUnknown00;  // meaning unknown
        unsigned __int64 uiUnknown08;  // meaning unknown
        unsigned __int64 uiUnknown10;  // meaning unknown
        unsigned __int64 uiUnknown18;  // meaning unknown
        unsigned __int64 uiUnknown20;  // meaning unknown
        unsigned __int64 uiUnknown28;  // meaning unknown
        unsigned __int64 uiUnknown30;  // meaning unknown
        unsigned int uiUnknown38;      // meaning unknown
        unsigned char ucUnknown3C;     // meaning unknown
        unsigned char ucDegradeLevel;  // guess: current mip degrade level
    };

    class Renderer {
    public:
        bool StreamingTextureUpgrade(Texture* apTexture, unsigned int auiLevel, bool abSRGB,  // guess: parameter names
            Texture*& arpNewTexture, BSTextureStreamer::ChunkDesc* apChunkDesc,
            BSTextureStreamer::ChunkReadDesc& arChunkReadDesc);
        Texture* TextureDegrade(Texture* apTexture, unsigned int auiLevel, bool abFlag);  // meaning unknown
        void DecRef(Texture* apTexture);
    };
}

// The renderer singleton (not bound in the symbol map).
extern BSGraphics::Renderer BSGraphics_gRenderer;

class NiTexture : public NiObject {
public:
    enum {
        STREAMING_PENDING = 0x10   // guess: texture still needs a level change
    };

    BSFixedString m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    BSTSmartPointer<BSResource::Stream> spStream;
    BSGraphics::Texture* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
};


class BSShaderResourceManager : public IRendererResourceManager {
    virtual bool UpdateStreamingTextureToDesiredMipLevel(NiTexture* apTexture,
        unsigned int& aruiOldLevel, void* apUserData0, void* apUserData1);
};

// src: PC_PDB_2019 0x1428e1400
bool BSShaderResourceManager::UpdateStreamingTextureToDesiredMipLevel(NiTexture* apTexture,
    unsigned int& aruiOldLevel, void* apUserData0, void* apUserData1)
{
    BSGraphics::Texture* pOldTexture = apTexture->pRendererTexture;
    unsigned int uiDesiredLevel = apTexture->DesiredDegradeLevel;
    unsigned int uiOldLevel = pOldTexture->ucDegradeLevel;
    bool bDone = false;

    if (uiOldLevel > uiDesiredLevel) {
        BSGraphics::Texture* pnewbsgtex = NULL;
        bDone = BSGraphics_gRenderer.StreamingTextureUpgrade(pOldTexture, uiDesiredLevel,
            ((apTexture->uiFlags >> 7) & 1) != 0, pnewbsgtex,
            (BSTextureStreamer::ChunkDesc*)apUserData0,
            *(BSTextureStreamer::ChunkReadDesc*)apUserData1);
        apTexture->uiFlags &= ~0x80;  // meaning unknown
        if (pnewbsgtex != pOldTexture) {
            apTexture->pRendererTexture = pnewbsgtex;
            BSGraphics_gRenderer.DecRef(pOldTexture);
        }
        if (!bDone)
            apTexture->uiFlags &= ~NiTexture::STREAMING_PENDING;
    } else if (uiOldLevel < uiDesiredLevel) {
        BSGraphics::Texture* pnewbsgtex = BSGraphics_gRenderer.TextureDegrade(pOldTexture, uiDesiredLevel, false);
        if (pnewbsgtex != pOldTexture) {
            apTexture->pRendererTexture = pnewbsgtex;
            BSGraphics_gRenderer.DecRef(pOldTexture);
        }
        bDone = pOldTexture->ucDegradeLevel == uiDesiredLevel;
        if (!bDone)
            apTexture->uiFlags |= NiTexture::STREAMING_PENDING;
        else
            apTexture->uiFlags &= ~NiTexture::STREAMING_PENDING;
    }

    aruiOldLevel = uiOldLevel;
    return bDone;
}
}   // namespace ns_BSShaderResourceManager_UpdateStreamingTextureToDesiredMipLevel

// @f4 0x1428e1510  bsshader/BSShaderResourceManager.cpp:434
namespace ns_BSShaderResourceManager_FinishStreamingTextureUpgade {
uint64_t BSGraphics_Renderer_FinishStreamingTextureUpgrade(uint64_t, uint64_t);

extern unsigned char BSGraphics_gRenderer[];

void BSShaderResourceManager_FinishStreamingTextureUpgade(uint64_t self, uint64_t apTexture)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apTexture + 0x38);
    if (value1 == 0) {
        *reinterpret_cast<uint32_t*>(apTexture + 0x18) = (*reinterpret_cast<const uint32_t*>(apTexture + 0x18) & 0xffffffefu);
        return;
    }
    BSGraphics_Renderer_FinishStreamingTextureUpgrade(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer), value1);
    *reinterpret_cast<uint32_t*>(apTexture + 0x18) = (*reinterpret_cast<const uint32_t*>(apTexture + 0x18) & 0xffffffefu);
    return;
}
}   // namespace ns_BSShaderResourceManager_FinishStreamingTextureUpgade

// @f4 0x1428e1540  bsshader/BSShaderResourceManager.cpp:444
namespace ns_BSShaderResourceManager_CreateVertexBuffer {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_CreateVertexBuffer(void*);

void* BSShaderResourceManager_CreateVertexBuffer(void) {
    return BSGraphics_Renderer_CreateVertexBuffer(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_CreateVertexBuffer

// @f4 0x1428e1560  bsshader/BSShaderResourceManager.cpp:450
namespace ns_BSShaderResourceManager_DecRefVertexBuffer {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DecRef_VertexBuffer(void*);

void* BSShaderResourceManager_DecRefVertexBuffer(void) {
    return BSGraphics_Renderer_DecRef_VertexBuffer(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_DecRefVertexBuffer

// @f4 0x1428e1580  bsshader/BSShaderResourceManager.cpp:456
namespace ns_BSShaderResourceManager_CreateDefaultEffectShaderProperty {
class BSShaderResourceManager;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool a, bool b);
extern "C" void* BSEffectShaderProperty_ctor(void* self);
extern "C" void BSShaderProperty_SetFlag(void* self, uint32_t flag, uint8_t value);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void* BSShaderResourceManager_CreateDefaultEffectShaderProperty(BSShaderResourceManager* self, bool abVertexColors, bool abSkinned)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x88, false, false);
    void* obj;
    if (mem != nullptr) {
        obj = BSEffectShaderProperty_ctor(mem);
    } else {
        obj = nullptr;
    }
    BSShaderProperty_SetFlag(obj, 0x1f, 1);
    BSShaderProperty_SetFlag(obj, 0x20, 1);
    BSShaderProperty_SetFlag(obj, 0x25, abVertexColors);
    BSShaderProperty_SetFlag(obj, 1, abSkinned);
    return obj;
}
}   // namespace ns_BSShaderResourceManager_CreateDefaultEffectShaderProperty

// @f4 0x1428e1640  bsshader/BSShaderResourceManager.cpp:466
namespace ns_BSShaderResourceManager_CreateMeshLODTriShape_BSTriShape {
namespace BSGraphics
{
class TriShape;

class Renderer
{
public:
    void IncRef(TriShape* shape); // src: PC_PDB_2019 0x141d0c5c0
};
}

class NiTimeController;
class NiNode;
class NiShadeProperty;
class NiSkinInstance;

struct NiBound
{
    NiPoint3 center;
    float radius;
};




class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    NiShadeProperty* alphaProperty;
    BSShaderProperty* shaderProperty;
    NiSkinInstance* skinInstance;
    BSGraphics::TriShape* rendererData;
    uint64_t vertexDesc;
    unsigned char geometryType;
};

// src: PC_PDB_2019 0x1428e1640
class BSTriShape : public BSGeometry
{
public:
    unsigned int TriangleCount;
    unsigned short VertexCount;
};

class BSMeshLODTriShape : public BSTriShape
{
public:
    explicit BSMeshLODTriShape(BSTriShape* shape) throw(); // src: PC_PDB_2019 0x1428e1b40

    unsigned int uiNumPrimitivesA[3];
};

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned); // src: PC_PDB_2019 0x141b0efd0

    static MemoryManager* GetSingleton() // src: reasoned from the initialization fence
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence); // src: PC_PDB_2019 0x141b0f450
};

// src: PC_PDB_2019 0x1428e1640
class __declspec(novtable) IRendererResourceManager
{
};

class __declspec(novtable) BSShaderResourceManager : public IRendererResourceManager
{
private:
    virtual BSMeshLODTriShape* CreateMeshLODTriShape(
        BSTriShape* apTriShape, unsigned int* apLevels, unsigned int auiNumLevels);
};

// src: PC_PDB_2019 0x1428e1640
BSMeshLODTriShape* BSShaderResourceManager::CreateMeshLODTriShape(
    BSTriShape* apTriShape, unsigned int* apLevels, unsigned int auiNumLevels)
{
    BSGraphics_gRenderer.IncRef(apTriShape->rendererData);

    MemoryManager* memoryManager = MemoryManager::GetSingleton();
    void* storage = memoryManager->Allocate(sizeof(BSMeshLODTriShape), 16, true);
    BSMeshLODTriShape* mesh = storage ? new (storage) BSMeshLODTriShape(apTriShape) : nullptr;

    for (unsigned int level = 0; level < auiNumLevels; ++level)
        mesh->uiNumPrimitivesA[level] = apLevels[level];

    float radius = apTriShape->modelBound.radius;
    mesh->modelBound.center = apTriShape->modelBound.center;
    mesh->modelBound.radius = radius;
    return mesh;
}
}   // namespace ns_BSShaderResourceManager_CreateMeshLODTriShape_BSTriShape

// @f4 0x1428e1740  bsshader/BSShaderResourceManager.cpp:476
namespace ns_BSShaderResourceManager_CreateMeshLODTriShape_uint64 {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager
{
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager& GetSingleton() // src: reasoned name for the shared allocator
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence); // src: PC_PDB_2019 0x141b0f450
};


// src: RTTI
class NiAVObject
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& cloning);

protected:
    // src: reasoned names for the scene object state and flags
    std::aligned_storage<0x100, 8>::type sceneObjectState;
    unsigned __int64 flags;
    std::aligned_storage<0x10, 8>::type updateState;
};

// src: RTTI
class BSGeometry : public NiAVObject
{
protected:
    enum GeometryType : unsigned char // src: reasoned name for the geometry discriminator
    {
        kMeshLOD = 5
    };

    std::aligned_storage<0x38, 8>::type geometryState; // src: reasoned name for the geometry data
    GeometryType geometryType;
};

// src: PC_PDB_2019 0x141bb65f0
class BSTriShape : public BSGeometry
{
public:
    BSTriShape(void* rendererData, unsigned __int64 vertexDesc, unsigned int vertexCount, unsigned int triangleCount)
        throw();
    NiObject* CreateClone(NiCloningProcess& cloning); // src: PC_PDB_2019 0x141bb5fa0

protected:
    std::aligned_storage<0x10, 8>::type triangleState; // src: reasoned name for the triangle data
};

// src: PC_PDB_2019 0x1428e1bd0
class BSMeshLODTriShape : public BSTriShape
{
public:
    BSMeshLODTriShape(void* rendererData, unsigned __int64 vertexDesc, unsigned int vertexCount,
                      unsigned int triangleCount) throw()
        : BSTriShape(rendererData, vertexDesc, vertexCount, triangleCount)
    {
        geometryType = kMeshLOD;
    }

    void InitializeLOD() // src: reasoned name for the LOD count initialization
    {
        flags |= kHasLOD;
        memset(uiNumPrimitivesA, 0, sizeof(uiNumPrimitivesA));
    }

    NiObject* CreateClone(NiCloningProcess& cloning); // src: PC_PDB_2019 0x1428bcdf0

    unsigned int uiNumPrimitivesA[3]; // src: PC_PDB_2019 0x1428e1740

private:
    enum // src: reasoned names for the mesh LOD type and flag
    {
        kHasLOD = 0x1000
    };
};

static_assert(sizeof(BSMeshLODTriShape) == 0x180, "BSMeshLODTriShape size");

// src: PC_PDB_2019 0x1428e1740
class BSShaderResourceManager
{
    virtual BSMeshLODTriShape* CreateMeshLODTriShape(unsigned int* apLevels, unsigned int auiNumLevels,
                                                   unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
                                                   unsigned int auiTriangleCount, void* apRendererData);
};

// src: PC_PDB_2019 0x1428e1740
BSMeshLODTriShape* BSShaderResourceManager::CreateMeshLODTriShape(
    unsigned int* apLevels, unsigned int auiNumLevels, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
    unsigned int auiTriangleCount, void* apRendererData)
{
    void* storage = MemoryManager::GetSingleton().Allocate(sizeof(BSMeshLODTriShape), 16, true);
    BSMeshLODTriShape* shape;
    if (storage)
    {
        shape = new (storage) BSMeshLODTriShape(apRendererData, auiVertexDesc, auiVertexCount, auiTriangleCount);
        shape->InitializeLOD();
    }
    else
    {
        shape = nullptr;
    }
    for (unsigned int level = 0; level < auiNumLevels;)
    {
        unsigned int primitiveCount = apLevels[level];
        shape->uiNumPrimitivesA[level++] = primitiveCount;
    }
    return shape;
}
}   // namespace ns_BSShaderResourceManager_CreateMeshLODTriShape_uint64

// @f4 0x1428e1830  bsshader/BSShaderResourceManager.cpp:483
namespace ns_BSShaderResourceManager_CreateTangentSpace {
class NiPoint2;
class NiPoint3;
// BSShaderResourceManager virtual function slot 47: forwards to the renderer's implementation BSGraphics_Utility_CreateTangentSpace.
// src: RTTI (owner class)

void* BSGraphics_Utility_CreateTangentSpace(uint32_t a_first, void* a_second, uint32_t a_third, void* a_fourth, void* a_fifth, void* a_sixth,
                    void* a_seventh, void* a_eighth);

class BSShaderResourceManager  // src: RTTI
{
public:
	void* CreateTangentSpace(uint32_t a_first, void* a_second, uint32_t a_third, NiPoint3* a_fourth, NiPoint2* a_fifth,
	                    NiPoint3* a_sixth, NiPoint3* a_seventh, NiPoint3* a_eighth);
};

void* BSShaderResourceManager::CreateTangentSpace(uint32_t auiNumTriangles, void* apIndices, uint32_t auiNumVertices, NiPoint3* apPositions,
                                             NiPoint2* apTexCoords, NiPoint3* apNormals, NiPoint3* apBinormals_out, NiPoint3* apTangents_out)
{
	return BSGraphics_Utility_CreateTangentSpace(auiNumTriangles, apIndices, auiNumVertices, apPositions, apTexCoords, apNormals, apBinormals_out, apTangents_out);
}
}   // namespace ns_BSShaderResourceManager_CreateTangentSpace

// @f4 0x1428e1890  bsshader/BSShaderResourceManager.cpp:489
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_UpdateIndexBufferForInstancing(void*);

void* BSShaderResourceManager_UpdateIndexBufferForInstancing(void) {
    return BSGraphics_Renderer_UpdateIndexBufferForInstancing(&BSGraphics_gRenderer);
}

// @f4 0x1428e18b0  bsshader/BSShaderResourceManager.cpp:495
void* BSGraphics_Utility_FindIntersectionsTriShapeFastPath(void* a, void* b, void* c, void* d);

// Calls BSGraphics_Utility_FindIntersectionsTriShapeFastPath with the arguments rotated (the first one dropped).
void* BSShaderResourceManager_FindIntersectionsTriShapeFastPath(void* unused, void* a, void* b, void* c, void* d)
{
    return BSGraphics_Utility_FindIntersectionsTriShapeFastPath(a, b, c, d);
}

// @f4 0x1428e18d0  bsshader/BSShaderResourceManager.cpp:501
extern float BSShaderManager_St_fTimerValues_4;

float BSShaderResourceManager_GetShaderFrameCount()
{
    return BSShaderManager_St_fTimerValues_4;
}

// @f4 0x1428e18e0  bsshader/BSShaderResourceManager.cpp:507
extern float BSShaderManager_St_fTimerValues_1;

float BSShaderResourceManager_GetShaderTimerDelta()
{
    return BSShaderManager_St_fTimerValues_1;
}

// @f4 0x1428e18f0  bsshader/BSShaderResourceManager.cpp:513
namespace ns_BSShaderResourceManager_GetFadeNodeSettings {
extern char BSFadeNode_pfFadeOutMultiplierA;   // the start of the first block handed out
extern char BSFadeNode_fMeshLODLevel1Fade;
extern char BSFadeNode_fMeshLODLevel2Fade;
extern float BSFadeNode_fFadeInTime;
extern float BSFadeNode_fFadeOutTime;
extern float BSFadeNode_fFadeInAlphaThreshold;
extern float BSFadeNode_fFadeOutAlphaThreshold;
extern float BSFadeNode_fMeshLODFadeTime;
extern float BSFadeNode_fMeshLODFadeBound;
extern float BSFadeNode_fMeshLODFadePercent;
extern float BSFadeNode_fDistanceMultiplier;
extern float BSFadeNode_maxFadeIncrement;
extern float BSFadeNode_fActorAlphaFadeSeconds;
extern uint32_t BSFadeNode_iFadeCounter;
extern bool BSFadeNode_bFadeEnabled;
extern bool BSFadeNode_bDrawFadingEnabled;

// src: reasoned layout. The settings record the renderer asks the shader resource manager for.
struct ShaderManagerSettings {
    void* block0;        // 00
    void* block1;        // 08
    void* block2;        // 10
    float value18;      // 18
    float value1c;      // 1C
    float value20;      // 20
    float value24;      // 24
    float value28;      // 28
    float value2c;      // 2C
    float value30;      // 30
    float value34;      // 34
    float value38;      // 38
    float value3c;      // 3C
    uint32_t value40;    // 40
    uint32_t flag44;     // 44
    uint32_t flag48;     // 48
};

class BSShaderResourceManager;

// src: RTTI (slot 50 of BSShaderResourceManager's vtable) and a reasoned name. Copies the current renderer settings,
// three of the manager's tables and its global parameters, into settings.
void GetSettings(BSShaderResourceManager* manager, ShaderManagerSettings* aSettings)
{
    aSettings->block0 = &BSFadeNode_pfFadeOutMultiplierA;
    aSettings->block1 = &BSFadeNode_fMeshLODLevel1Fade;
    aSettings->block2 = &BSFadeNode_fMeshLODLevel2Fade;
    aSettings->value18 = BSFadeNode_fDistanceMultiplier;
    aSettings->value1c = BSFadeNode_fMeshLODFadePercent;
    aSettings->value20 = BSFadeNode_fMeshLODFadeTime;
    aSettings->value24 = BSFadeNode_fFadeOutAlphaThreshold;
    aSettings->value28 = BSFadeNode_fFadeInAlphaThreshold;
    aSettings->value2c = BSFadeNode_maxFadeIncrement;
    aSettings->value30 = BSFadeNode_fActorAlphaFadeSeconds;
    aSettings->value34 = BSFadeNode_fFadeInTime;
    aSettings->value38 = BSFadeNode_fFadeOutTime;
    aSettings->value3c = BSFadeNode_fMeshLODFadeBound;
    aSettings->value40 = BSFadeNode_iFadeCounter;
    aSettings->flag44 = BSFadeNode_bFadeEnabled;
    aSettings->flag48 = BSFadeNode_bDrawFadingEnabled;
}
}   // namespace ns_BSShaderResourceManager_GetFadeNodeSettings

// @f4 0x1428e19c0  bsshader/BSShaderResourceManager.cpp:533
namespace ns_BSShaderResourceManager_GetCameraVectors {
// src: modding community (NiPoint3)
struct NiPoint3 {
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x;
    float y;
    float z;
};

// src: reasoned layout. Part of the renderer's shared state: three direction vectors, 16 bytes apart.
struct ShaderRendererState {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    float unk48;
    float unk4C;
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    float unk60;
    float unk64;
    float unk68;
    float unk6C;
    float vector70[4];  // 70
    float vector80[4];  // 80
    float vector90[4];  // 90
};

extern ShaderRendererState* BSShaderManager_spMainCamera;  // the renderer state

class BSShaderResourceManager;

// src: RTTI (slot 51 of BSShaderResourceManager's vtable) and a reasoned name. Copies three of the renderer's vectors
// out to the caller.
void GetRendererVectors(BSShaderResourceManager* manager, NiPoint3& arUp, NiPoint3& arRight, NiPoint3& arDir)
{
    arUp = NiPoint3(BSShaderManager_spMainCamera->vector80[0], BSShaderManager_spMainCamera->vector80[1], BSShaderManager_spMainCamera->vector80[2]);
    arRight = NiPoint3(BSShaderManager_spMainCamera->vector90[0], BSShaderManager_spMainCamera->vector90[1], BSShaderManager_spMainCamera->vector90[2]);
    arDir = NiPoint3(BSShaderManager_spMainCamera->vector70[0], BSShaderManager_spMainCamera->vector70[1], BSShaderManager_spMainCamera->vector70[2]);
}
}   // namespace ns_BSShaderResourceManager_GetCameraVectors

// @f4 0x1428e1a50  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSShaderResourceManager_lambda_ebb22b8b_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1428e1a60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSShaderResourceManager_lambda_ebb22b8b_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSShaderResourceManager_lambda_ebb22b8b_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSShaderResourceManager_lambda_ebb22b8b_operator_call

// @f4 0x1428e1af0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderResourceManager_lambda_8eb7cd8f_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSShaderResourceManager_lambda_8eb7cd8f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSShaderResourceManager_lambda_8eb7cd8f_operator_call

// @f4 0x1428e1b10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderResourceManager_lambda_8eb7cd8f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShaderResourceManager_lambda_8eb7cd8f_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSShaderResourceManager_lambda_8eb7cd8f_helper_func_cdecl

// @f4 0x1428e1b40  bsshader/BSMeshLODTriShape.h:48
// src: RTTI (vftable ??_7BSMeshLODTriShape@@6B@) plus the executable's symbol map:
// the copy constructor of BSMeshLODTriShape, built on the engine's base copy helper.
class BSMeshLODTriShape;

// The base copy constructor and the mesh-lookup helper, bound by address.
extern "C" void* BSGeometry_GetVertexDesc(const void* obj);
extern "C" void* BSTriShape_ctor_uint64(void* self, void* mesh, void* meshData, uint32_t state, uint32_t count);

// Inline base initializer: copies the geometry fields through the engine's
// BSTriShape copy constructor and installs the derived render state.
struct CopyHelper {
    CopyHelper(BSMeshLODTriShape* self, void* helper, void* mesh, uint32_t aux, uint32_t count);
};

// src: RTTI plus the class layout shared with BSTriShape/BSGeometry.
// The eight leading bytes hold the vftable pointer, so declared offsets are
// eight less than their positions in the complete object.
class BSMeshLODTriShape : public CopyHelper {
public:
    BSMeshLODTriShape(const BSMeshLODTriShape& other);
    virtual void Unk00();

    char pad0[0x100];
    volatile uint64_t flags;          // 0x108
    char pad1[0x140 - 0x108];
    void* mesh;              // 0x148
    void* meshData;          // 0x150
    uint8_t renderState;     // 0x158
    char pad3[0x158 - 0x151];
    uint32_t count;          // 0x160
    uint16_t aux;            // 0x164
    char pad4[0x168 - 0x15e];
    volatile uint64_t field170;       // 0x170
    volatile uint32_t field178;       // 0x178
};

inline CopyHelper::CopyHelper(BSMeshLODTriShape* self, void* helper, void* mesh, uint32_t aux, uint32_t count)
{
    BSTriShape_ctor_uint64(self, mesh, helper, aux, count);
}

BSMeshLODTriShape::BSMeshLODTriShape(const BSMeshLODTriShape& other)
    : CopyHelper(this, BSGeometry_GetVertexDesc(&other), other.mesh, other.aux, other.count)
{
    renderState = 5;
    flags |= 0x1000;
    field170 = 0;
    field178 = 0;
}

// @f4 0x1428e1bd0  bsshader/BSMeshLODTriShape.h:42
namespace ns_BSMeshLODTriShape_ctor_uint64 {
template <class T, class C>
class NiTFlags
{
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }

    T m_uFlags;
};


class BSTriShape
{
public:
    BSTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);
    virtual ~BSTriShape();

    char pad008[0x108 - 8];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;  // 0x108
    char pad110[0x158 - 0x110];
    unsigned char ucType;                             // 0x158
    char pad159[0x170 - 0x159];
};

// src: RTTI (class name)
class BSMeshLODTriShape : public BSTriShape
{
public:
    BSMeshLODTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);
    virtual ~BSMeshLODTriShape();

    unsigned int uiNumPrimitivesA[3];  // 0x170
};

// src: PC_PDB_2019 0x1428e1bd0
BSMeshLODTriShape::BSMeshLODTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount)
    : BSTriShape(apRendererData, auiVertexDesc, auiVertexCount, auiTriangleCount)
{
    ucType = 5;
    m_uFlags.SetBit(true, 0x1000);
    memset(uiNumPrimitivesA, 0, sizeof(uiNumPrimitivesA));
}
}   // namespace ns_BSMeshLODTriShape_ctor_uint64

// @f4 0x1428e1c50
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IRendererResourceManager_dtor(void*, int);

void* BSShaderResourceManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IRendererResourceManager_dtor(apArg1, apArg2);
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

// @f4 0x1428e20f0
// Clears the bits in [first, last) of a packed bit array.
void ClearBitRange(uint32_t* bits, int first, int last)
{
    int remaining = last - first;
    uint32_t* word = bits + (first >> 5);
    int shift = first & 0x1f;
    uint32_t mask = ~((1u << shift) - 1);
    if (mask != 0xffffffffu && ((first ^ last) & 0xffffffe0) != 0)
    {
        *word++ &= ~mask;
        remaining += shift - 0x20;
        mask = 0xffffffffu;
    }
    if (remaining >= 0x20)
    {
        uint64_t count = (uint32_t)remaining >> 5;
        __stosd((unsigned long*)word, 0, count);
        word += count;
        remaining -= (int)count * 0x20;
    }
    if (remaining != 0)
        *word &= ~(((1u << (last & 0x1f)) - 1) & mask);
}

// @f4 0x1428e4610
// The count bits starting at bit index of the word array (the field may span two words).
uint32_t ReadBits(const uint32_t* words, int index, uint32_t count)
{
    uint32_t word = index >> 5;
    uint32_t shift = index & 0x1F;
    return ((~((1 << (0x1F - shift)) - 1) & (words[word + 1] << (0x20 - shift))) | (words[word] >> shift)) & ((1 << count) - 1);
}

// @f4 0x1428e4ca0
namespace f4m_1428e4ca0 {
// src: REASONED exchanges the selected fields after reading both values.
void ExchangeDwordFieldsAt0And0(uint32_t* a, uint32_t* b) {
    const uint32_t first = b[0];
    const uint32_t second = a[0];
    a[0] = first;
    b[0] = second;
}
}   // namespace f4m_1428e4ca0

// @f4 0x1428e9370
// Does nothing (an empty override or callback).
void DoNothingCallback()
{
}

// @f4 0x1428ea360
namespace f4m_1428ea360 {
// Static helper at 0x1428ea3d0 (ProjectPointToGrid): keeping its internal-linkage definition
// in the same translation unit preserves intra-unit register analysis across the call.
static __int64* ProjectPointToGrid_2(__int64* apOut, const float* apFaceRect, const float* apBounds, int aiAxisU, int aiAxisV);

// src: reasoned name (selects the two tangent axes of a box face and quantizes the 2D face rectangle onto the 16-bit grid)
__int64* ProjectFaceRectToGrid(__int64* apOut, const float* apFaceRect, const float* apBounds, int aiFace)
{
    int axis = (aiFace >> 1) & 3;
    ProjectPointToGrid_2(apOut, apFaceRect, apBounds, (axis + 1) % 3, (axis + 2) % 3);
    return apOut;
}

static __int64* ProjectPointToGrid_2(__int64* apOut, const float* apFaceRect, const float* apBounds, int aiAxisU, int aiAxisV)
{
    float extents[3];
    extents[0] = apBounds[3] - apBounds[0];
    extents[1] = apBounds[4] - apBounds[1];
    extents[2] = apBounds[5] - apBounds[2];

    int gridRect[4];
    gridRect[0] = static_cast<int>(((apFaceRect[0] - apBounds[aiAxisU]) / extents[aiAxisU]) * 65535.0f);
    gridRect[1] = static_cast<int>(((apFaceRect[1] - apBounds[aiAxisV]) / extents[aiAxisV]) * 65535.0f);
    gridRect[2] = static_cast<int>(((apFaceRect[2] - apBounds[aiAxisU]) / extents[aiAxisU]) * 65535.0f);
    gridRect[3] = static_cast<int>(((apFaceRect[3] - apBounds[aiAxisV]) / extents[aiAxisV]) * 65535.0f);
    apOut[0] = reinterpret_cast<const __int64*>(gridRect)[0];
    apOut[1] = reinterpret_cast<const __int64*>(gridRect)[1];
    return apOut;
}
}   // namespace f4m_1428ea360

// @f4 0x1428ea3d0
extern const float real_477fff00;

// Maps a point's coordinates into 16-bit integers over the selected bounds range.
// src: reasoned
__int64* ProjectPointToGrid(__int64* result, const float* point, const float* bounds, int axisX, int axisY)
{
    float span[3];
    span[0] = bounds[3] - bounds[0];
    span[1] = bounds[4] - bounds[1];
    span[2] = bounds[5] - bounds[2];

    float originX = bounds[axisX];
    float spanX = span[axisX];
    float firstCoord = point[0];

    __int64 high;
    reinterpret_cast<int*>(&high)[0] = (int)((point[2] - originX) / spanX * real_477fff00);

    float originY = bounds[axisY];
    float spanY = span[axisY];
    reinterpret_cast<int*>(&high)[1] = (int)((point[3] - originY) / spanY * real_477fff00);

    __int64 low;
    reinterpret_cast<int*>(&low)[0] = (int)((firstCoord - originX) / spanX * real_477fff00);
    reinterpret_cast<int*>(&low)[1] = (int)((point[1] - originY) / spanY * real_477fff00);

    result[0] = low;
    result[1] = high;
    return result;
}

// @f4 0x1428efb40
struct Point2i {
  int x, y;
  __m128i vector() const { return _mm_setr_epi32(x, y, 0, 0); }
};

struct Int4 {
  int x, y, z, w;
  Int4() : x(0), y(0), z(0), w(0) {}
};

static inline __m128i selectLanes(const __m128i &mask, const __m128i &yes,
                                  const __m128i &no) {
  return _mm_or_si128(_mm_andnot_si128(mask, no), _mm_and_si128(yes, mask));
}
static inline __m128i minLanes(__m128i a, __m128i b) {
  return selectLanes(_mm_cmpgt_epi32(a, b), b, a);
}
static inline __m128i maxLanes(__m128i a, __m128i b) {
  return selectLanes(_mm_cmpgt_epi32(a, b), a, b);
}

struct Bounds2i {
  Point2i low, high;
  void set(const __m128i &lower, const __m128i &upper) {
    Int4 lowerLanes, upperLanes;
    _mm_storeu_si128(reinterpret_cast<__m128i *>(&upperLanes), upper);
    _mm_storeu_si128(reinterpret_cast<__m128i *>(&lowerLanes), lower);
    Point2i highPoint = {upperLanes.x, upperLanes.y};
    Point2i lowPoint = {lowerLanes.x, lowerLanes.y};
    low = lowPoint;
    high = highPoint;
  }
};

struct TaggedRect {
  int group, layer;
  Bounds2i bounds;
  int next;
  bool matches(int wantedGroup, int wantedLayer) const {
    return group == wantedGroup && layer == wantedLayer;
  }
};

struct RectList {
  void *allocator;
  TaggedRect *entries;
  int capacity, count;

  TaggedRect &linked(int link) {
    return entries[static_cast<ptrdiff_t>(link) - 1];
  }
};

bool Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_pushBack(RectList *, const TaggedRect &);

// src: list traversal, two tag comparisons and the union of overlapping bounds
void MergeLinkedRectangles(RectList &list, int &head, int stop, int group,
                           int layer, __m128i &low, __m128i &high) {
  int index = head;
  while (index != stop) {
    if (list.linked(index).matches(group, layer)) {
      const Bounds2i &rect = list.entries[index - 1].bounds;
      __m128i entryLow = rect.low.vector(), entryHigh = rect.high.vector();
      __m128i left = maxLanes(low, entryLow), right = minLanes(high, entryHigh);
      if (!_mm_movemask_epi8(_mm_cmpgt_epi32(left, right))) {
        low = minLanes(low, entryLow);
        high = maxLanes(high, entryHigh);
        break;
      }
    }
    index = list.linked(index).next;
  }
  if (index == stop) {
    TaggedRect entry;
    entry.group = group;
    entry.layer = layer;
    entry.bounds.set(low, high);
    entry.next = head;
    Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_pushBack(&list, entry);
    head = list.count;
    return;
  }
  list.entries[index - 1].bounds.set(low, high);
  // Restart at the head after a merge. The enlarged bounds can reach an earlier
  // entry.
  bool merged;
  do {
    merged = false;
    int *link = &head;
    while (*link != stop) {
      int other = *link;
      if (index != other && list.linked(other).matches(group, layer)) {
        const Bounds2i &rect = list.entries[other - 1].bounds;
        __m128i entryLow = rect.low.vector(), entryHigh = rect.high.vector();
        __m128i left = maxLanes(low, entryLow),
                right = minLanes(high, entryHigh);
        if (!_mm_movemask_epi8(_mm_cmpgt_epi32(left, right))) {
          low = minLanes(low, entryLow);
          high = maxLanes(high, entryHigh);
          list.entries[index - 1].bounds.set(low, high);
          *link = list.linked(other).next;
          merged = true;
          break;
        }
      }
      link = &list.entries[other - 1].next;
    }
  } while (merged);
}

// @f4 0x1428f4ce0
namespace f4m_1428f4ce0 {
namespace Umbra {

class Vector2i {
public:
    int i;
    int j;

    Vector2i(int x, int y) : i(x), j(y) {}
};

class AABB2i {
public:
    Vector2i m_mn;
    Vector2i m_mx;

    void set(const Vector2i& mn, const Vector2i& mx) {
        m_mn = mn;
        m_mx = mx;
    }
};

// src: reasoned (Umbra unit alphabetical order between split and testBit, inverse of load at 0x1428edfb0; inlined in 0x1428eeea0 and 0x1428efb40)
void store(AABB2i& dst, const __m128i& mn, const __m128i& mx) {
    __declspec(align(16)) int lo[4] = { 0, 0, 0, 0 };
    __declspec(align(16)) int hi[4] = { 0, 0, 0, 0 };
    _mm_store_si128(reinterpret_cast<__m128i*>(lo), mn);
    _mm_store_si128(reinterpret_cast<__m128i*>(hi), mx);
    dst.set(Vector2i(lo[0], lo[1]), Vector2i(hi[0], hi[1]));
}

} // namespace Umbra
}   // namespace f4m_1428f4ce0

// @f4 0x1428f4d50
namespace f4m_1428f4d50 {
static inline __m128i SimdMaxEpi32(__m128i a, __m128i b)
{
    __m128i mask = _mm_cmpgt_epi32(a, b);
    return _mm_or_si128(_mm_and_si128(mask, a), _mm_andnot_si128(mask, b));
}

static inline __m128i SimdMinEpi32(__m128i a, __m128i b)
{
    __m128i mask = _mm_cmpgt_epi32(a, b);
    return _mm_or_si128(_mm_and_si128(mask, b), _mm_andnot_si128(mask, a));
}

// src: reasoned name
bool BoxesOverlapI32(__m128i aMin, __m128i aMax, __m128i bMin, __m128i bMax)
{
    __m128i lo = SimdMaxEpi32(aMin, bMin);
    __m128i hi = SimdMinEpi32(aMax, bMax);
    return _mm_movemask_epi8(_mm_cmpgt_epi32(lo, hi)) == 0;
}
}   // namespace f4m_1428f4d50

// @f4 0x1428f4f60
// The count bits starting at bit index of the word array (the field may span two words).
uint32_t ReadBitsUnionFind(const uint32_t* words, int index, uint32_t count)
{
    uint32_t word = index >> 5;
    uint32_t shift = index & 0x1F;
    return ((~((1 << (0x1F - shift)) - 1) & (words[word + 1] << (0x20 - shift))) | (words[word] >> shift)) & ((1 << count) - 1);
}

// @f4 0x1428fbbc0
// Returns the one of the two with the larger value (the first on a tie).
const float* MaxFloatRef(const float* a, const float* b)
{
    return *a >= *b ? a : b;
}

// @f4 0x1428fbbd0
// Returns the one of the two with the smaller value (the first on a tie).
const int32_t* MinIntRefQuad(const int32_t* a, const int32_t* b)
{
    return *a <= *b ? a : b;
}

// @f4 0x1428fbbe0
// Returns the one of the two with the smaller value (the first on a tie).
const float* MinFloatRef(const float* a, const float* b)
{
    return *b >= *a ? a : b;
}

// @f4 0x1428fc7f0
struct Pair
{
    uint32_t first;
    uint32_t second;
};

Pair* FindSmallestGrid(Pair* result, int value)
{
    result->first = 1;
    result->second = 1;
    Pair* current = result;
    int square = value * value;
    for (int outer = 1; outer <= 4; ++outer)
    {
        int inner = 2;
        int other = outer - 2;
        int candidate = other * outer - value;
        for (; inner >= 0; --inner)
        {
            if (candidate >= 0 && candidate < square)
            {
                Pair values;
                values.first = outer;
                values.second = other;
                *current = values;
                square = candidate;
                if (candidate == 0)
                    return current;
            }
            ++other;
            candidate += outer;
        }
    }
    return current;
}

// @f4 0x142b50300  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderResourceManager {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderResourceManager;

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderResourceManager()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderResourceManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderResourceManager

// @f4 0x142b50310  bsshader/BSShaderResourceManager.cpp:28
namespace ns_init_gShaderResourceManagerInstance {
void atexit_atonexit(void (*)());
void atexit_gShaderResourceManagerInstance();

void init_gShaderResourceManagerInstance()
{
    atexit_atonexit(atexit_gShaderResourceManagerInstance);
}
}   // namespace ns_init_gShaderResourceManagerInstance

// @f4 0x142b50320
namespace ns_init_Umbra_g_intScale {
extern __m128 xmm_37800080378000803780008037800080;
extern __m128 Umbra_g_intScale;

// src: REASONED; Copies the static scalar value.
void init_Umbra_g_intScale() {
    Umbra_g_intScale = xmm_37800080378000803780008037800080;
}
}   // namespace ns_init_Umbra_g_intScale

// @f4 0x142b50330
extern const __m128i xmm_0000ffff0000ffff0000ffff0000ffff;
extern __m128i Umbra_RuntimeTomeGenerator_generatePortals_data;

// Copies the 16-byte constant at 0x1430a0b80 into 0x146733720.
void init_Umbra_generatePortals_mask()
{
    Umbra_RuntimeTomeGenerator_generatePortals_data = xmm_0000ffff0000ffff0000ffff0000ffff;
}

// @f4 0x142b50350
namespace ns_init_Umbra_copyLeafPortals_scale {
extern __m128 xmm_37800080378000803780008037800080;
extern __m128 Umbra_RuntimeTomeGenerator_copyLeafPortals_data;

// src: REASONED; Copies the static scalar value.
void init_Umbra_copyLeafPortals_scale() {
    Umbra_RuntimeTomeGenerator_copyLeafPortals_data = xmm_37800080378000803780008037800080;
}
}   // namespace ns_init_Umbra_copyLeafPortals_scale

// @f4 0x142b50360
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// init_Umbra_shrinkBoxMask_z: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 Umbra_Transformer_frustumShrinkBox_data;

void init_Umbra_shrinkBoxMask_z()
{
    Umbra_Transformer_frustumShrinkBox_data = _mm_castsi128_ps(_mm_set_epi32(0, -1, 0, 0));
}

// @f4 0x142b50370
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// init_Umbra_shrinkBoxMask_y: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 Umbra_Transformer_frustumShrinkBox_data_4;

void init_Umbra_shrinkBoxMask_y()
{
    Umbra_Transformer_frustumShrinkBox_data_4 = _mm_castsi128_ps(_mm_set_epi32(0, 0, -1, 0));
}

// @f4 0x142b50380
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// init_Umbra_shrinkBoxMask_yz: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 Umbra_Transformer_frustumShrinkBox_data_3;

void init_Umbra_shrinkBoxMask_yz()
{
    Umbra_Transformer_frustumShrinkBox_data_3 = _mm_castsi128_ps(_mm_set_epi32(0, -1, -1, 0));
}

// @f4 0x142b50390
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// init_Umbra_shrinkBoxMask_x: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 Umbra_Transformer_frustumShrinkBox_data_2;

void init_Umbra_shrinkBoxMask_x()
{
    Umbra_Transformer_frustumShrinkBox_data_2 = _mm_castsi128_ps(_mm_set_epi32(0, 0, 0, -1));
}

// @f4 0x142b503a0
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// init_Umbra_shrinkBoxMask_xz: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 Umbra_Transformer_frustumShrinkBox_data_6;

void init_Umbra_shrinkBoxMask_xz()
{
    Umbra_Transformer_frustumShrinkBox_data_6 = _mm_castsi128_ps(_mm_set_epi32(0, -1, 0, -1));
}

// @f4 0x142c0bc30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderResourceManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderResourceManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderResourceManager

// @f4 0x142c0bc40
namespace ns_atexit_gShaderResourceManagerInstance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char gShaderResourceManagerInstance;
void IRendererResourceManager_dtor(void *object);

void atexit_gShaderResourceManagerInstance() { IRendererResourceManager_dtor(&gShaderResourceManagerInstance); }
}   // namespace ns_atexit_gShaderResourceManagerInstance
