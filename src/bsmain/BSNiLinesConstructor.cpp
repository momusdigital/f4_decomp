// Functions of bsmain/BSNiLinesConstructor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <string.h>
#include "shared/NiColorA.h"
#include "types/BSNiLinesConstructor.h"
#include "types/NiNode.h"

// @f4 0x141d03510  bsmain/BSNiLinesConstructor.cpp:25
namespace ns_BSNiLinesConstructor_ctor {
class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool zero);
    static void* AllocateChecked(size_t size);

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern "C" {
extern MemoryManager MemoryManager_Instance_cbuffer;  // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;  // uiinitFence
}


class NiNode {
public:
    void* vtable;
    volatile long uiRefCount;
};

struct NiPointerNode {
    NiNode* ptr;
    NiPointerNode(NiNode* node) : ptr(node) {
        if (node)
            _InterlockedIncrement(&node->uiRefCount);
    }
};

class BSNiLinesConstructor {
public:
    unsigned int uiVertexCount;
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    unsigned char* pBoolArray;
    NiPointerNode spParentNode;

    BSNiLinesConstructor(NiNode* apParent);  // src: PC_PDB_2019 0x141d03510
};

void* MemoryManager::AllocateChecked(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

static inline NiColorA* InitColors(NiColorA* colors) {
    NiColorA* color = colors;
    for (int i = 0xfffe; i >= 0; --i) {
        color->r = 0.0f;
        color->g = 0.0f;
        color->b = 0.0f;
        color->a = 0.0f;
        ++color;
    }
    return colors;
}

BSNiLinesConstructor::BSNiLinesConstructor(NiNode* apParent)
    : uiVertexCount(0),
      pVertexArray(nullptr),
      pColorArray(nullptr),
      pBoolArray(nullptr),
      spParentNode(apParent) {
    pVertexArray = static_cast<NiPoint3*>(MemoryManager::AllocateChecked(0xbfff4));
    NiColorA* colors = static_cast<NiColorA*>(MemoryManager::AllocateChecked(0xffff0));
    pColorArray = colors ? InitColors(colors) : nullptr;
    pBoolArray = static_cast<unsigned char*>(MemoryManager::AllocateChecked(0xffff));
}
}   // namespace ns_BSNiLinesConstructor_ctor

// @f4 0x141d03630  bsmain/BSNiLinesConstructor.cpp:34
namespace ns_BSNiLinesConstructor_dtor {
struct BSNiLinesConstructor;
struct NiNode;

class NiPoint3;
struct BSNiLinesConstructor
{
    uint8_t pad0[0x8];
    NiPoint3* pVertexArray; // +0x8
    NiColorA* pColorArray; // +0x10
    void* pBoolArray; // +0x18
    NiNode* spParentNode; // +0x20
};

struct NiNode
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSNiLinesConstructor_dtor(BSNiLinesConstructor* apArg1)
{
    void* value3 = apArg1->pVertexArray;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        void* value = apArg1->pVertexArray;
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        value3 = value;
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value3, 0);
    void* value7 = apArg1->pColorArray;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        void* value5 = apArg1->pColorArray;
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        value7 = value5;
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value7, 0);
    void* value11 = apArg1->pBoolArray;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        void* value9 = apArg1->pBoolArray;
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        value11 = value9;
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value11, 0);
    if (apArg1->spParentNode != 0)
    {
        NiNode* value13 = apArg1->spParentNode;
        long count0 = _InterlockedDecrement((long*)&apArg1->spParentNode->m_uiRefCount);
        if (count0 == 0)
        {
            value13->DeleteThis();
        }
    }
}
}   // namespace ns_BSNiLinesConstructor_dtor

// @f4 0x141d03700  bsmain/BSNiLinesConstructor.cpp:46


void BSNiLinesConstructor_Flush(BSNiLinesConstructor* aThis);  // src: PDB 1.10.155 (BSNiLinesConstructor::Flush)

// BSNiLinesConstructor::AddLine  // src: PDB 1.10.155
void BSNiLinesConstructor_AddLine(BSNiLinesConstructor* aThis, const NiPoint3* arStart, const NiPoint3* arEnd,
                   const NiColorA* arStartColor, const NiColorA* arEndColor)
{
    if (aThis->uiVertexCount + 2 > 0xFFFF)
        BSNiLinesConstructor_Flush(aThis);

    NiPoint3* vertexArray = aThis->pVertexArray;
    unsigned int vertexCount = aThis->uiVertexCount;
    vertexArray[vertexCount] = *arStart;

    NiPoint3* endVertexArray = aThis->pVertexArray;
    unsigned int endVertexIndex = aThis->uiVertexCount + 1;
    endVertexArray[endVertexIndex] = *arEnd;

    __int64 colorIndex = aThis->uiVertexCount;
    NiColorA* colorArray = aThis->pColorArray;
    colorArray[colorIndex].r = arStartColor->r;
    colorArray[colorIndex].g = arStartColor->g;
    colorArray[colorIndex].b = arStartColor->b;
    colorArray[colorIndex].a = arStartColor->a;

    aThis->pColorArray[aThis->uiVertexCount + 1] = *arEndColor;

    aThis->pBoolArray[aThis->uiVertexCount] = 1;
    aThis->pBoolArray[aThis->uiVertexCount + 1] = 0;

    aThis->uiVertexCount += 2;
}

// @f4 0x141d03800  bsmain/BSNiLinesConstructor.cpp:68


// src: PC_PDB_2019 0x141d03800
void BSNiLinesConstructor::AddLines(unsigned int auiVertexCount, const NiPoint3* apVertexArray, const NiColorA* apColorArray, const unsigned char* apBoolArray) {
    if (uiVertexCount + auiVertexCount > 0xffff)
        Flush();
    memcpy(&pVertexArray[uiVertexCount], apVertexArray, auiVertexCount * sizeof(NiPoint3));
    memcpy(&pColorArray[uiVertexCount], apColorArray, auiVertexCount * sizeof(NiColorA));
    memcpy(&pBoolArray[uiVertexCount], apBoolArray, auiVertexCount * sizeof(unsigned char));
    uiVertexCount += auiVertexCount;
}

// @f4 0x141d038b0  bsmain/BSNiLinesConstructor.cpp:89
namespace ns_BSNiLinesConstructor_AddLines_BSScrapArray {

template <typename T>
struct BSScrapArray
{
    uint8_t pad0[8];
    T* data;
    uint8_t pad10[8];
    uint32_t count;
    uint32_t pad1c;
};

class BSNiLinesConstructor
{
public:
    uint32_t uiVertexCount;
    uint8_t pad04[4];
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    uint8_t* pBoolArray;
    uint64_t spParentNode;

    void AddLines(BSScrapArray<NiPoint3> const& arVertexArray, BSScrapArray<NiColorA> const& arColorArray, BSScrapArray<unsigned char> const& arBoolArray);
    void Flush();
};

// src: PC_PDB_2019 0x141d038b0
void BSNiLinesConstructor::AddLines(BSScrapArray<NiPoint3> const& arVertexArray, BSScrapArray<NiColorA> const& arColorArray, BSScrapArray<unsigned char> const& arBoolArray)
{
    uint32_t total = uiVertexCount + arVertexArray.count;
    if (total > 0xffff)
        Flush();

    uint32_t index = 0;
    if (index < arVertexArray.count)
    {
        do
        {
            NiPoint3 const& srcVertex = arVertexArray.data[index];
            NiPoint3& dstVertex = pVertexArray[uiVertexCount];
            dstVertex.x = srcVertex.x;
            dstVertex.y = srcVertex.y;
            dstVertex.z = srcVertex.z;

            NiColorA* srcColor = arColorArray.data;
            NiColorA* dstColor = pColorArray;
            uint64_t colorIndex = index;
            uint64_t dstColorIndex = uiVertexCount;
            dstColor[dstColorIndex] = srcColor[colorIndex];

            uint8_t flag = arBoolArray.data[index];
            pBoolArray[uiVertexCount] = flag;
            ++index;
            ++uiVertexCount;
        } while (index < arVertexArray.count);
    }
}
}   // namespace ns_BSNiLinesConstructor_AddLines_BSScrapArray

// @f4 0x141d039a0  bsmain/BSNiLinesConstructor.cpp:110
namespace ns_BSNiLinesConstructor_Flush {
struct BSNiLinesConstructor;
struct IRendererResourceManager;
struct NiShadeProperty;
struct Object4;
struct NiRefObject;
struct NiNode;

class NiPoint3;
class NiColorA;
struct BSNiLinesConstructor
{
    uint32_t uiVertexCount;
    uint8_t pad4[0x4];
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    void* pBoolArray;
    NiNode* spParentNode;
    void Flush();
};

struct IRendererResourceManager
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void CreateTriShapeRendererData();
    virtual void CreateSubIndexTriShape();
    virtual void IncRefTriShape();
    virtual void DecRefTriShape();
    virtual void vf8();
    virtual void vf9();
    virtual void IncRefDynamicTriShape();
    virtual void DecRefDynamicTriShape();
    virtual void ConvertBSTriShapeToBSDynamicTriShape();
    virtual void ApplyMaterials();
    virtual void SetTriShapeStreamDynamicFlags();
    virtual void CreateParticleShape();
    virtual void IncRefParticleShape();
    virtual void DecRefParticleShape();
    virtual void* CreateLineShape(unsigned int, void*, int, void*, __int64, __int64, __int64, __int64, __int64, void*, __int64, __int64, __int64, __int64, __int64);
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void IncRefLines();
    virtual void DecRefLines();
    virtual void IncRefDynamicLines();
    virtual void DecRefDynamicLines();
    virtual void LoadTexture();
    virtual void CreateStreamingTexture();
    virtual void ReadStreamingTextureData();
    virtual void CreateStreamingTextureArraySlice();
    virtual void ReadStreamingTextureDataToArraySlice();
    virtual void FinishStreamingTexture();
    virtual void IncRefTexture();
    virtual void DecRefTexture();
    virtual void GetTextureWidthHeight();
    virtual void GetTextureFormat();
    virtual void UpdateTextureToDesiredMipLevel();
    virtual void LoadUpgradeTextureData();
    virtual void UpdateStreamingTextureToDesiredMipLevel();
    virtual void FinishStreamingTextureUpgade();
    virtual void CreateVertexBuffer();
    virtual void DecRefVertexBuffer();
    virtual NiShadeProperty* CreateDefaultEffectShaderProperty(unsigned char, int);
};

struct NiShadeProperty
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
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
    virtual void Type();
    virtual void Update();
    virtual void* SetupGeometry(Object4*);
    int m_uiRefCount;
};

struct Object4
{
    uint8_t pad0[0x138];
    NiRefObject* m138;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct NiNode
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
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
    virtual void* AttachChild(Object4*, unsigned char);
};

extern IRendererResourceManager* IRendererResourceManager_pInstance;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void* MemoryManager_UpdateInitState(void*, void*);
void* ScrapHeap_Allocate(void*, unsigned __int64, int);
void* ScrapHeap_Deallocate(void*, void*);

void BSNiLinesConstructor::Flush()
{
    if (uiVertexCount > 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
        void* vertices = ScrapHeap_Allocate(heap, (((unsigned __int64)(unsigned int)uiVertexCount) * 3) << 2, 8);
        void* normals = ScrapHeap_Allocate(heap, ((unsigned __int64)(unsigned int)uiVertexCount) << 4, 8);
        void* indices = ScrapHeap_Allocate(heap, ((unsigned __int64)(unsigned int)(uiVertexCount * 2 - 2)) + ((unsigned __int64)(unsigned int)(uiVertexCount * 2 - 2)), 8);
        int indexCount = 0;
        int srcIndex = 0;
        if (uiVertexCount > 0)
        {
            do
            {
                if (((unsigned char*)pBoolArray)[(unsigned int)srcIndex] != 0)
                {
                    ((unsigned short*)indices)[(unsigned int)indexCount] = srcIndex;
                    ((unsigned short*)indices)[(unsigned int)(indexCount + 1)] = srcIndex + 1;
                    indexCount += 2;
                }
                srcIndex++;
            } while (((unsigned int)srcIndex) < uiVertexCount);
        }
        memcpy(vertices, pVertexArray, (((unsigned __int64)(unsigned int)uiVertexCount) * 3) << 2);
        memcpy(normals, pColorArray, ((unsigned __int64)(unsigned int)uiVertexCount) << 4);
        Object4* meshData = (Object4*)IRendererResourceManager_pInstance->CreateLineShape((unsigned int)indexCount >> 1, indices, uiVertexCount, vertices, 0, 0, 0, 0, 0, normals, 0, 0, 0, 0, 0);
        NiShadeProperty* mesh = (NiShadeProperty*)(IRendererResourceManager_pInstance->CreateDefaultEffectShaderProperty(1, 0));
        if (mesh != 0)
        {
            mesh->SetupGeometry(meshData);
        }
        if (meshData->m138 != (void*)mesh)
        {
            NiRefObject* oldRef = meshData->m138;
            if (mesh != 0)
            {
                void* newRef = meshData->m138;
                _InterlockedIncrement((long*)&mesh->m_uiRefCount);
                oldRef = (NiRefObject*)newRef;
            }
            meshData->m138 = (NiRefObject*)mesh;
            if (oldRef != 0)
            {
                long fc_t1 = _InterlockedDecrement ( ( long * ) & oldRef -> m_uiRefCount ) ;
                if ( fc_t1 == 0 ) {
                    oldRef->DeleteThis();
                }
            }
        }
        spParentNode->AttachChild(meshData, 1);
        uiVertexCount = 0;
        ScrapHeap_Deallocate(heap, normals);
        ScrapHeap_Deallocate(heap, vertices);
        ScrapHeap_Deallocate(heap, indices);
    }
}
}   // namespace ns_BSNiLinesConstructor_Flush
