// Functions of bsshader/BSPackedCombinedGeomDataExtra in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "NiTransform.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <xmmintrin.h>
#include "NiObject.h"
#include "shared/NiColorA.h"
#include "types/BSFadeNode.h"
#include "types/NiRTTI.h"
#include "types/ScrapHeap.h"
#include "types/BSLightingShaderMaterialBase.h"

// @f4 0x142843460  bsshader/BSPackedCombinedGeomDataExtra.cpp:163
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSPackedCombinedGeomDataExtra_BuildTriShapeData {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// Rebuilds a geometry's packed vertex buffer from the builder's per-vertex data: unpacks positions,
// normals, tangents and colours to float arrays, runs two visitors over the vertex map, recentres
// the positions on the bound, packs everything back and hands the new buffer to the renderer.

extern __declspec(thread) uint32_t etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(uint32_t context) : iOldMemContext(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }
    uint32_t iOldMemContext;
};

class NiBound
{
public:
    NiBound()
    {
        center = NiPoint3::ZERO;
        radiusAsInt = 0;
    }
    NiPoint3 center;
    union
    {
        float radius;
        int radiusAsInt;
    };
};

extern NiColorA NiColorA_WHITE;
extern char BSLightingShaderProperty_ms_RTTI;
extern BSFixedString BSPackedCombinedGeomDataExtra_TagS;

class BSMeshCombinerUtility
{
public:
    static void* TryScrapAlloc(uint32_t size);
    static void TryScrapFree(void* block);
};

class BSShaderMaterial
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t uiUniqueCode;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    float emitScale;
};

class BSShaderProperty
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual const void* GetRTTI();
    virtual void v03(); virtual void v04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom();
    virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone();
    virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup();
    virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void Type(); virtual void Update(); virtual void SetupGeometry();
    virtual void GetRenderPasses(); virtual void GetRenderPasses_ShadowMapOrMask(); virtual void GetRenderPasses_LocalMap(); virtual void CreateVatsMaskRenderPass(); virtual void GetNumberofPasses();
    virtual void GetRenderDepthPass(); virtual void CanMerge(); virtual void SetMaterialAlpha(); virtual void QMaterialAlpha(); virtual void GetRootName();
    virtual void ForEachTexture();
    virtual int QShader();

    void SetFlag(uint32_t flag, bool set);
    void SetMaterial(BSShaderMaterial* material, bool flag);

    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t flags;
    uint64_t kRenderPassList_pPassList;
    uint64_t kDebugRenderPassList_pPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    BSShaderMaterial* material;
};

namespace BSGraphics
{
    class Buffer;

    class TriShape
    {
    public:
        uint64_t unk00;
        Buffer* stream08;
        Buffer* stream10;
    };

    class Renderer
    {
    public:
        TriShape* CreateTriShape(uint32_t& size, void* vertices, uint64_t desc, uint16_t* indices, uint32_t indexCount);
    };

    extern Renderer gRenderer;

    void WaitBufferUntilReady(const Buffer* stream, bool flag);

    namespace Utility
    {
        void ConvertUByteToFloatStream(float* dst, uint32_t dstStride, const uint8_t* src, uint32_t srcStride, uint32_t count, float scale, float bias, uint16_t* unused);
        void ConvertFloatToUByteStream(uint8_t* dst, uint32_t dstStride, float* src, uint32_t srcStride, uint32_t count, float scale, float bias, uint16_t* unused);
        uint64_t InsertVertexColors(const uint8_t* src, uint64_t desc, uint32_t count, const NiColorA* colors, uint8_t* dst);
    }
}

namespace DirectX
{
    namespace PackedVector
    {
        float* XMConvertHalfToFloatStream(float* dst, size_t dstStride, const uint16_t* src, size_t srcStride, size_t count);
        uint16_t* XMConvertFloatToHalfStream(uint16_t* dst, size_t dstStride, const float* src, size_t srcStride, size_t count);
    }
}

class NiObjectNET
{
public:
    bool RemoveExtraData(const BSFixedString& name);
};

class BSGeometry : public NiObjectNET
{
public:
    uint64_t GetVertexDesc() const;
    uint32_t GetVertexAttributeOffset(uint32_t attribute) const { return (uint32_t)((vertexDesc >> (4 * attribute + 2)) & 0x3C); }
    void SetRendererData(BSGraphics::TriShape* data);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    NiPoint3 translate;
    uint32_t m_kLocal_m_fScale;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t flags;
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    uint32_t kModelBound_m_kCenter_z;
    float radius;
    uint64_t unk130;
    BSShaderProperty* shaderProperty;
    uint64_t spSkinInstance_m_pObject;
    uint64_t pRendererData;
    uint64_t vertexDesc;
    uint64_t unk158;
};

class BSTriShape : public BSGeometry
{
public:
    uint32_t TriangleCount;
    uint16_t VertexCount;
};


static inline uint32_t VertexSize(const BSGeometry* geom) { return (uint32_t)(geom->vertexDesc << 2) & 0x3C; }
static inline uint32_t AttributeOffset(uint64_t desc, uint32_t shift) { return (uint32_t)(desc >> shift) & 0x3C; }

static inline int PrecisionState(uint64_t desc)
{
    uint64_t bits = desc & 0x40100000000000ULL;
    return (bits == 0x40100000000000ULL || bits == 0) ? 1 : 0;
}

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();

    uint64_t pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
    void* Allocate(uint32_t size) const;
    void Deallocate(void* block) const;
};

struct MeshOffsetsEntry
{
    const void* key;
    uint16_t value;
    uint16_t pad0A;
    uint32_t pad0C;
};

template <class K, class T, class E, class A, int N, bool M>
class BSTBTreePolicy : public A
{
public:
    struct NoOpFunctor {};
    struct Node
    {
        E entries[4];
        Node* children[5];
        uint32_t count;
        uint32_t pad6C;
    };

    BSTBTreePolicy()
    {
        entryCount = 0;
        usedSize = 4;
        root = 0;
        freeList = 0;
        Node* first = (Node*)this->Allocate(N);
        first->count = 0;
        first->children[0] = 0;
        root = first;
    }

    ~BSTBTreePolicy()
    {
        NoOpFunctor noop;
        Node* block = root;
        if (block) {
            uint32_t n = block->count;
            if (n) {
                Node** slot = &block->children[0];
                do {
                    ClearNode(slot, noop, true);
                    ++slot;
                } while (--n);
                ClearNode(slot, noop, true);
            }
            this->Deallocate(block);
            usedSize -= 4;
        }
        Node* rest = freeList;
        root = 0;
        while (rest) {
            Node* dead = rest;
            rest = rest->children[0];
            this->Deallocate(dead);
        }
        entryCount = 0;
    }

private:
    template <class F>
    void ClearNode(Node** slot, F& functor, bool recursive);

public:
    uint32_t entryCount;
    uint32_t usedSize;
    Node* root;
    Node* freeList;
};

typedef BSTBTreePolicy<const void*, uint16_t, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, false> MeshOffsetsTree;

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

struct VertexEntry
{
    uint64_t key;
    uint32_t value;
    VertexEntry* next;
};

struct VertexRecord
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

static inline bool IsEmptySlot(const VertexEntry* cur, const VertexEntry* end) { return cur < end && !cur->next; }

struct VertexIter
{
    VertexIter(VertexEntry* entries, uint32_t capacity) : cur(0), end(0)
    {
        if (entries) {
            cur = entries;
            end = entries + capacity;
            while (IsEmptySlot(cur, end))
                ++cur;
        }
    }
    void Next()
    {
        do
            ++cur;
        while (cur < end && !cur->next);
    }

    VertexEntry* cur;
    VertexEntry* end;
};

class BSPackedCombinedGeomDataExtra;

struct PackVisitor
{
    int BSPackedCombinedGeomDataExtra_lambda_5b59a855_operator_call(uint64_t key, VertexRecord* record) const;
    PackVisitor(uint32_t* a, MeshOffsetsTree* b, uint16_t* c, uint32_t* d, uint32_t* e, bool* f, uint8_t** g, uint32_t* h, uint32_t* i, uint16_t** j)
        : pass(a), pool(b), nextIndex(c), packedStride(d), stride(e), fullPrecision(f), vertexOut(g), positionOffset(h), indexCount(i), indexOut(j) {}

    uint32_t* pass;
    MeshOffsetsTree* pool;
    uint16_t* nextIndex;
    uint32_t* packedStride;
    uint32_t* stride;
    bool* fullPrecision;
    uint8_t** vertexOut;
    uint32_t* positionOffset;
    uint32_t* indexCount;
    uint16_t** indexOut;
};

struct UnpackVisitor
{
    int BSPackedCombinedGeomDataExtra_lambda_53e3c4f4_operator_call(uint64_t key, uint32_t index) const;
    UnpackVisitor(const BSPackedCombinedGeomDataExtra* a, uint32_t* b, BSScrapArray<bool>* c, uint8_t* d, NiBound* e, BSFadeNode** f, NiPoint3** g, uint32_t* h, NiPoint3** i, bool* j, NiColorA** k)
        : builder(a), pass(b), done(c), found(d), bound(e), extra(f), positions(g), count(h), normals(i), hasColor(j), colors(k) {}

    const BSPackedCombinedGeomDataExtra* builder;
    uint32_t* pass;
    BSScrapArray<bool>* done;
    uint8_t* found;
    NiBound* bound;
    BSFadeNode** extra;
    NiPoint3** positions;
    uint32_t* count;
    NiPoint3** normals;
    bool* hasColor;
    NiColorA** colors;
};

class BSPackedCombinedGeomDataExtra
{
public:
    void BuildTriShapeData(BSTriShape& arShape, BSFadeNode* apFadeNode) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t capacity;
    uint64_t unk28;
    uint64_t DataMap_pTerminator;
    uint64_t unk38;
    VertexEntry* entries;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t SrcDataMap_pTerminator;
    uint64_t unk68;
    uint64_t SrcDataMap_pTable;
    VertexRecord* records;
    uint64_t unk80;
    uint32_t vertexSlots;
    uint32_t unk8C;
    uint64_t uiVertexDesc;
    uint32_t uiTotalVerts;
    uint32_t uiTotalPrims;
    template <class F>
    void ForEach1(const F& f) const {
        VertexIter it(entries, capacity);
        VertexEntry* last = entries ? entries + capacity : 0;
        int result = 1;
        while (it.cur != last && result == 1) {
            uint32_t idx = it.cur->value;
            VertexRecord* pRec = records;
            uint64_t k = it.cur->key;
            result = f.BSPackedCombinedGeomDataExtra_lambda_5b59a855_operator_call(k, pRec + idx);
            it.Next();
        }
    }
    template <class F>
    void ForEach2(const F& f) const {
        VertexIter it(entries, capacity);
        VertexEntry* last = entries ? entries + capacity : 0;
        int result = 1;
        while (it.cur != last && result == 1) {
            result = f.BSPackedCombinedGeomDataExtra_lambda_53e3c4f4_operator_call(it.cur->key, it.cur->value);
            it.Next();
        }
    }
};

// src: PC_PDB_2019 0x142843460
void BSPackedCombinedGeomDataExtra::BuildTriShapeData(BSTriShape& arShape, BSFadeNode* apFadeNode) const
{
    AutoMemContext memContext(0x2C);
    uint64_t desc = arShape.GetVertexDesc();
    bool b32bitPositions = PrecisionState(desc) == 1;
    uint32_t uidstVertSize = VertexSize(&arShape);
    uint32_t uivertSizeIncrease = b32bitPositions ? 8 : 0;
    uint32_t uivertSize = uidstVertSize - uivertSizeIncrease;
    uint8_t* pvb_current = (uint8_t*)BSMeshCombinerUtility::TryScrapAlloc(uiTotalVerts * uidstVertSize);
    uint16_t* pib_current = (uint16_t*)BSMeshCombinerUtility::TryScrapAlloc(uiTotalPrims * 3 * 2);
    uint32_t uitotalIndexCount = 0;
    {
        MeshOffsetsTree mesh_offsets;
        uint16_t usindexOffset = 0;
        uint8_t* vertexOut = pvb_current;
        uint16_t* indexOut = pib_current;
        for (uint32_t l = 0; l < 3; ++l) {
            ForEach1(PackVisitor(&l, &mesh_offsets, &usindexOffset, &uivertSize, &uidstVertSize, &b32bitPositions, &vertexOut, &uivertSizeIncrease, &uitotalIndexCount, &indexOut));
        }
    }

    NiPoint3* ppos = (NiPoint3*)BSMeshCombinerUtility::TryScrapAlloc(uiTotalVerts * 3 * 4);
    NiPoint3* pnbt = (NiPoint3*)BSMeshCombinerUtility::TryScrapAlloc(uiTotalVerts * 9 * 4);
    uint8_t* src = pvb_current + uivertSizeIncrease;
    DirectX::PackedVector::XMConvertHalfToFloatStream(&ppos[0].x, 12, (const uint16_t*)src, uidstVertSize, uiTotalVerts);
    DirectX::PackedVector::XMConvertHalfToFloatStream(&ppos[0].y, 12, (const uint16_t*)(src + 2), uidstVertSize, uiTotalVerts);
    DirectX::PackedVector::XMConvertHalfToFloatStream(&ppos[0].z, 12, (const uint16_t*)(src + 4), uidstVertSize, uiTotalVerts);
    DirectX::PackedVector::XMConvertHalfToFloatStream(&pnbt[2 * uiTotalVerts].x, 12, (const uint16_t*)(src + 6), uidstVertSize, uiTotalVerts);

    if (desc & 0x200800000000000ULL) {
        uint32_t n = arShape.GetVertexAttributeOffset(3);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnbt[0].x, 3, pvb_current + n, uidstVertSize, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnbt[0].y, 3, pvb_current + n + 1, uidstVertSize, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnbt[0].z, 3, pvb_current + n + 2, uidstVertSize, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnbt[2 * uiTotalVerts].y, 3, pvb_current + n + 3, uidstVertSize, uiTotalVerts, -1.0f, 1.0f, 0);
    }
    if (desc & 0x401000000000000ULL) {
        uint32_t t = arShape.GetVertexAttributeOffset(4);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnbt[uiTotalVerts].x, 3, pvb_current + t, uidstVertSize, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnbt[uiTotalVerts].y, 3, pvb_current + t + 1, uidstVertSize, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnbt[uiTotalVerts].z, 3, pvb_current + t + 2, uidstVertSize, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnbt[2 * uiTotalVerts].z, 3, pvb_current + t + 3, uidstVertSize, uiTotalVerts, -1.0f, 1.0f, 0);
    }

    BSShaderProperty* property = arShape.shaderProperty;
    NiColorA* pcolors = (NiColorA*)BSMeshCombinerUtility::TryScrapAlloc(uiTotalVerts << 4);
    bool doColorRemap;
    if (property && property->GetRTTI() == &BSLightingShaderProperty_ms_RTTI && ((property->flags & 0x10) > 0 || (property->flags & 0x20) > 0)) {
        doColorRemap = true;
        if (desc & 0x802000000000000ULL) {
            uint32_t c = arShape.GetVertexAttributeOffset(5);
            BSGraphics::Utility::ConvertUByteToFloatStream(&pcolors[0].r, 4, pvb_current + c, uidstVertSize, uiTotalVerts, 0.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertUByteToFloatStream(&pcolors[0].g, 4, pvb_current + c + 1, uidstVertSize, uiTotalVerts, 0.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertUByteToFloatStream(&pcolors[0].b, 4, pvb_current + c + 2, uidstVertSize, uiTotalVerts, 0.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertUByteToFloatStream(&pcolors[0].a, 4, pvb_current + c + 3, uidstVertSize, uiTotalVerts, 0.0f, 1.0f, 0);
        } else {
            for (uint32_t i = 0; i < uiTotalVerts; ++i)
                pcolors[i] = NiColorA_WHITE;
        }
    } else {
        doColorRemap = false;
    }

    NiBound b;
    {
        uint32_t slots = vertexSlots;
        BSScrapArray<bool> added;
        if (added.InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&added), slots, 1)) {
            if (added.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&added), added.capacity, added.size + slots, 1)) {
                uint8_t* p = (uint8_t*)added.data + added.size;
                for (uint32_t k = 0; k < slots; ++k) {
                    if (p)
                        *p = 0;
                    ++p;
                }
                added.size += slots;
            }
        }
        uint8_t bfirstBoundMerged = 0;
        uint32_t l = 0;
        uint32_t uivertOffset = 0;
        for (; l < 3; ++l) {
            ForEach2(UnpackVisitor(this, &l, &added, &bfirstBoundMerged, &b, &apFadeNode, &ppos, &uivertOffset, &pnbt, &doColorRemap, &pcolors));
        }
    }

    for (uint32_t i = 0; i < uiTotalVerts; ++i)
        ppos[i] -= b.center;

    if (b32bitPositions) {
        NiPoint3* bitangents = &pnbt[2 * uiTotalVerts];
        uint8_t* out = pvb_current;
        for (uint32_t i = 0; i < uiTotalVerts; ++i) {
            float* f = (float*)out;
            NiPoint3& p = ppos[i];
            f[0] = p.x;
            f[1] = p.y;
            f[2] = p.z;
            f[3] = bitangents[i].x;
            out += uidstVertSize;
        }
    } else {
        DirectX::PackedVector::XMConvertFloatToHalfStream((uint16_t*)pvb_current, uivertSize, &ppos[0].x, 12, uiTotalVerts);
        DirectX::PackedVector::XMConvertFloatToHalfStream((uint16_t*)(pvb_current + 2), uivertSize, &ppos[0].y, 12, uiTotalVerts);
        DirectX::PackedVector::XMConvertFloatToHalfStream((uint16_t*)(pvb_current + 4), uivertSize, &ppos[0].z, 12, uiTotalVerts);
        DirectX::PackedVector::XMConvertFloatToHalfStream((uint16_t*)(pvb_current + 6), uivertSize, &pnbt[2 * uiTotalVerts].x, 12, uiTotalVerts);
    }

    if (desc & 0x200800000000000ULL) {
        uint8_t* n = pvb_current + AttributeOffset(desc, 14);
        BSGraphics::Utility::ConvertFloatToUByteStream(n, uidstVertSize, &pnbt[0].x, 12, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertFloatToUByteStream(n + 1, uidstVertSize, &pnbt[0].y, 12, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertFloatToUByteStream(n + 2, uidstVertSize, &pnbt[0].z, 12, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertFloatToUByteStream(n + 3, uidstVertSize, &pnbt[2 * uiTotalVerts].y, 12, uiTotalVerts, -1.0f, 1.0f, 0);
    }
    if (desc & 0x401000000000000ULL) {
        uint8_t* t = pvb_current + AttributeOffset(desc, 18);
        BSGraphics::Utility::ConvertFloatToUByteStream(t, uidstVertSize, &pnbt[uiTotalVerts].x, 12, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertFloatToUByteStream(t + 1, uidstVertSize, &pnbt[uiTotalVerts].y, 12, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertFloatToUByteStream(t + 2, uidstVertSize, &pnbt[uiTotalVerts].z, 12, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertFloatToUByteStream(t + 3, uidstVertSize, &pnbt[2 * uiTotalVerts].z, 12, uiTotalVerts, -1.0f, 1.0f, 0);
    }
    if (doColorRemap) {
        if (desc & 0x802000000000000ULL) {
            uint8_t* c = pvb_current + AttributeOffset(desc, 22);
            BSGraphics::Utility::ConvertFloatToUByteStream(c, uidstVertSize, &pcolors[0].r, 16, uiTotalVerts, 0.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(c + 1, uidstVertSize, &pcolors[0].g, 16, uiTotalVerts, 0.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(c + 2, uidstVertSize, &pcolors[0].b, 16, uiTotalVerts, 0.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(c + 3, uidstVertSize, &pcolors[0].a, 16, uiTotalVerts, 0.0f, 1.0f, 0);
        } else {
            uidstVertSize += 4;
            uint8_t* withColor = (uint8_t*)BSMeshCombinerUtility::TryScrapAlloc(uiTotalVerts * uidstVertSize);
            desc = BSGraphics::Utility::InsertVertexColors(pvb_current, desc, uiTotalVerts, pcolors, withColor);
            BSMeshCombinerUtility::TryScrapFree(pvb_current);
            pvb_current = withColor;
            property->SetFlag(0x25, true);
        }
    }

    uint32_t uitotalSize = uiTotalVerts * uidstVertSize;
    BSGraphics::TriShape* data = BSGraphics::gRenderer.CreateTriShape(uitotalSize, pvb_current, desc, pib_current, uitotalIndexCount);
    arShape.TriangleCount = uiTotalPrims;
    BSMeshCombinerUtility::TryScrapFree(ppos);
    BSMeshCombinerUtility::TryScrapFree(pnbt);
    BSMeshCombinerUtility::TryScrapFree(pvb_current);
    BSMeshCombinerUtility::TryScrapFree(pib_current);
    BSMeshCombinerUtility::TryScrapFree(pcolors);
    if (doColorRemap && property->QShader() == 8) {
        if (property->material->uiUniqueCode == 0)
            property->SetMaterial(property->material, true);
        property->material->emitScale = 1.0f;
    }
    arShape.radius = b.radius;
    arShape.translate = b.center;
    BSGraphics::WaitBufferUntilReady(data->stream10, false);
    BSGraphics::WaitBufferUntilReady(data->stream08, false);
    arShape.SetRendererData(data);
    arShape.flags &= ~0x200ULL;
    arShape.RemoveExtraData(BSPackedCombinedGeomDataExtra_TagS);
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_BuildTriShapeData
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1428444a0  bsshader/BSPackedCombinedGeomDataExtra.cpp:476
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSPackedCombinedGeomDataExtra_BuildMergeInstancedTriShapeData {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSFadeNode;
class BSMergeInstancedTriShape;
class BSPackedCombinedGeomDataExtra;

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};

// Bounding sphere for the merged geometry.
struct NiBound {
    NiPoint3 kCenter;
    union {
        float fRadius;
        int iRadiusAsInt;
    };
};


class BSShaderMaterial {
  public:
    char pad00[0x30];
    int iRefCount;
    char pad34[0x84];
    float fLookupScale;
};

class BSShaderProperty {
  public:
    struct VTable {
        const void *beforeRTTI[2];
        const NiRTTI *(*GetRTTI)(const BSShaderProperty *);
        const void *beforeMaterialType[51];
        int (*GetMaterialType)(const BSShaderProperty *);
    };
    const VTable *vtable;
    const NiRTTI *GetRTTI() const { return vtable->GetRTTI(this); }
    int GetMaterialType() const { return vtable->GetMaterialType(this); }
    char pad08[0x28];
    unsigned __int64 uiFlags; // 0x30
    char pad38[0x20];
    BSShaderMaterial *pMaterial; // 0x58

    bool GetFlag(unsigned __int64 auiMask) const { return (uiFlags & auiMask) > 0; }
};

struct TriShape {
    unsigned __int64 uiVertexDesc; // 0x0
    void *pVB;                     // 0x8
    void *pIB;                     // 0x10
};

class BSStaticTriShapeDB {
  public:
    struct CpuBuffer;
};

typedef BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator AlignedAllocator;

// SetAllocSize receives the aligned allocator's functor and the current capacity.
extern const void *BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
struct AlignedAllocatorFunctor {
    const void **vtable;
    BSTAlignedHeapArrayAllocatorBase *allocator;
};
struct BoundsArray {
    AlignedAllocator allocator;
    BSTArrayBase kBase;
    void SetAllocSize(unsigned auiSize) {
        AlignedAllocatorFunctor functor = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, &allocator};
        kBase.SetAllocSize(reinterpret_cast<const BSTArrayBase::IAllocatorFunctor &>(functor), allocator.iAllocSize,
                           auiSize, sizeof(NiBound));
    }
};

class BSFadeNode {
  public:
    char pad000[0x180];
    BoundsArray MergedGeomBounds; // 0x180
};

// Both descriptor calls receive the shape unchanged at its geometry base.
extern unsigned __int64 BSGeometry_GetVertexDesc(const BSMergeInstancedTriShape *self); // BSGeometry::GetVertexDesc
extern void BSGeometry_SetVertexDesc(BSMergeInstancedTriShape *self,
                          unsigned __int64 auiVertexDesc);                    // BSGeometry::SetVertexDesc
extern unsigned int BSPackedCombinedGeomDataExtra_CalculateBestIndexAlignment(const BSPackedCombinedGeomDataExtra *self); // CalculateBestIndexAlignment
extern void *BSMeshCombinerUtility_TryScrapAlloc(unsigned int auiSize); // BSMeshCombinerUtility::TryScrapAlloc
extern void BSMeshCombinerUtility_TryScrapFree(void *apMem);           // BSMeshCombinerUtility::TryScrapFree
extern unsigned __int64 BSGraphics_Utility_InsertSameVertexColorForAllVertices(const unsigned char *apSource, unsigned __int64 aDesc, unsigned int aNumVerts,
                                      const NiColorA &arColorC, unsigned char *apDest);
extern void BSShaderProperty_SetFlag(BSShaderProperty *self, unsigned int aiFlag, bool abSetFlag);
// The result supplies the descriptor and both buffer pointers.
extern TriShape *BSGraphics_Renderer_CreateTriShape_uint_ushort(void *self, unsigned int &arDataSize, void *apVertexData,
                                           unsigned __int64 auiVertexDesc, unsigned short *apIndices,
                                           unsigned int auiIndexCount);
extern void BSMergeInstancedTriShape_SetupShapeDataBuffer(BSMergeInstancedTriShape *self, void *apShapeData, unsigned int aShapeCount);
extern void BSMergeInstancedTriShape_SetupShapeIdLookupTable(BSMergeInstancedTriShape *self, void *apLookupTableData, unsigned int aDataSize);
extern void BSShaderProperty_SetMaterial(BSShaderProperty *self, BSShaderMaterial *apMaterial, bool abUnique);
extern void BSGraphics_Renderer_CreateBufferSR_VertexBuffer(void *self, void *apBuffer);
extern void BSGraphics_Renderer_CreateBufferSR_IndexBuffer(void *self, void *apBuffer);
extern void BSMergeInstancedTriShape_SetupVertexShaderConstants(BSMergeInstancedTriShape *self, unsigned __int64 aVertexDesc,
                          unsigned int aIndexAlignment);
extern void BSGraphics_WaitBufferUntilReady_bool(void *apBuffer, bool aShouldEscalateRequest);
// The second argument is the newly created renderer object. The shape is passed without a base adjustment.
extern void BSGeometry_SetRendererData(BSMergeInstancedTriShape *self, TriShape *apData);
// The object base for RemoveExtraData has the same address as the shape.
extern bool NiObjectNET_RemoveExtraData(BSMergeInstancedTriShape *self, const BSFixedString &kKey);

extern char BSGraphics_gRenderer[]; // BSGraphics::Renderer instance
extern const NiColorA NiColorA_WHITE;
extern const BSFixedString BSPackedCombinedGeomDataExtra_TagS;
extern const NiRTTI BSLightingShaderProperty_ms_RTTI;
extern const NiPoint3 NiPoint3_ZERO;

struct BSTObjectArenaScrapAllocBase {
    ScrapHeap* pArena;
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void *Allocate(unsigned int auiSize) const;
    void Deallocate(void *apBlock) const;
};

extern void BSTBTreePolicy_ClearNode_MeshOffsetsEntry(void *self, void *appNode, void *arFunctor,
                          bool abFreeMemory); // BSTBTreePolicy::ClearNode<NoOpFunctor>

// Mesh offsets are stored in a tree with 128-byte nodes.
struct MeshOffsetsTree {
    struct Node {
        struct Entry {
            const void *source;
            unsigned short offset;
        };
        Entry kEntries[4];
        Node *pChildren[5]; // 0x40
        unsigned uiCount;   // 0x68
        char pad6c[0x14];
    };
    struct NoOpFunctor {};

    BSTObjectArenaScrapAlloc kAlloc; // 0x0
    unsigned uiSize;                 // 0x8
    unsigned uiCapacity;             // 0xc
    Node *pRoot;                     // 0x10
    Node *pFree;                     // 0x18

    Node *NewNode() {
        Node *pnode = static_cast<Node *>(kAlloc.Allocate(sizeof(Node)));
        pnode->uiCount = 0;
        pnode->pChildren[0] = 0;
        return pnode;
    }

    MeshOffsetsTree() : uiSize(0), uiCapacity(4), pRoot(0), pFree(0) { pRoot = NewNode(); }

    ~MeshOffsetsTree() {
        Node *proot = pRoot;
        if (proot) {
            NoOpFunctor functor;
            unsigned uicount = proot->uiCount;
            if (uicount) {
                Node **ppchild = proot->pChildren;
                do {
                    BSTBTreePolicy_ClearNode_MeshOffsetsEntry(this, ppchild, &functor, true);
                    ++ppchild;
                } while (--uicount);
                BSTBTreePolicy_ClearNode_MeshOffsetsEntry(this, ppchild, &functor, true);
            }
            kAlloc.Deallocate(proot);
            uiCapacity -= 4;
        }
        Node *pfree = pFree;
        pRoot = 0;
        while (pfree) {
            Node *pblock = pfree;
            pfree = pfree->pChildren[0];
            kAlloc.Deallocate(pblock);
        }
        uiSize = 0;
    }
};

class BSMergeInstancedTriShape {
  public:
    struct ShapeData {
        NiTransform transform;
        float color;
    };

    char pad000[0x60];
    NiPoint3 kLocalTranslate; // 0x60
    char pad06c[0x9c];
    unsigned __int64 uiFlags; // 0x108
    char pad110[0x1c];
    float fWorldBoundRadius; // 0x12c
    char pad130[0x8];
    BSShaderProperty *pShaderProperty; // 0x138
    char pad140[0x10];
    unsigned __int64 uiVertexDesc; // 0x150
    char pad158[0x8];
    unsigned int uiTotalAlignedTris; // 0x160
    unsigned short usNumVerts;       // 0x164
    char pad166[0x3a];
    unsigned int uiLODTris[3]; // 0x1a0

    unsigned int GetVertexSize() const { return static_cast<unsigned int>(uiVertexDesc << 2) & 0x3c; }
};

static __forceinline unsigned int GetAttributeOffset(unsigned __int64 auiDesc, unsigned int auiAttribute) {
    return static_cast<unsigned int>(auiDesc >> (auiAttribute * 4 - 2)) & 0x3c;
}

static __forceinline void SetAttributeOffset(unsigned __int64 &aruiDesc, unsigned int auiAttribute,
                                             unsigned int auiOffset) {
    aruiDesc = (aruiDesc & ~(0xfui64 << (auiAttribute * 4))) |
               (static_cast<unsigned __int64>(auiOffset) << (auiAttribute * 4 - 2));
}

static __forceinline bool HasAttribute(unsigned __int64 auiDesc, unsigned int auiAttribute) {
    return (auiDesc & (0x401ui64 << (auiAttribute + 43))) != 0;
}

static __forceinline void ShiftAttribute(unsigned __int64 &aruiNewDesc, unsigned __int64 auiDesc,
                                         unsigned int auiAttribute) {
    if (HasAttribute(auiDesc, auiAttribute))
        SetAttributeOffset(aruiNewDesc, auiAttribute, GetAttributeOffset(auiDesc, auiAttribute) - 8);
}

class BSPackedCombinedGeomDataExtra {
  public:
    struct GeomData {
        NiTransform transform;
        NiBound bound;
        float color;
    };

    struct ShapeData {
        const BSTArray<GeomData, AlignedAllocator> *instances;
        unsigned int uiLODTris[3];
        unsigned int startIndex[3];
        unsigned int uiNumVerts;
    };

    struct ShapeArray : BSTArray<ShapeData, BSTArrayHeapAllocator> {
        const ShapeData *items() const { return static_cast<const ShapeData *>(data); }
        const ShapeData &operator[](unsigned index) const { return items()[index]; }
        bool empty() const { return size == 0; }
        struct iterator {
            const ShapeData *p;
            iterator(const ShapeData *a) : p(a) {}
            const ShapeData *operator->() const { return p; }
            iterator &operator++() {
                ++p;
                return *this;
            }
            bool operator!=(const iterator &other) const { return p != other.p; }
        };
        iterator begin() const { return empty() ? 0 : items(); }
        iterator end() const { return empty() ? 0 : items() + size; }
    };

    struct MapEntry {
        const BSStaticTriShapeDB::CpuBuffer *pKey; // 0x0
        unsigned int uiValue;                      // 0x8
        MapEntry *pNext;                           // 0x10
    };

    struct MapIterator {
        MapEntry *pEntry;
        MapEntry *pEnd;
        MapIterator(MapEntry *first, unsigned capacity) : pEntry(0), pEnd(0) {
            if (first) {
                pEntry = first;
                pEnd = first + capacity;
                while (atEmpty())
                    ++pEntry;
            }
        }
        explicit MapIterator(MapEntry *last) : pEntry(last), pEnd(last) {}
        bool atEmpty() const { return pEntry < pEnd && !pEntry->pNext; }
        MapIterator &operator++() {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const MapIterator &arOther) const { return pEntry != arOther.pEntry; }
    };

    struct Map {
        void *pHashPolicy;
        unsigned int uiTraits;
        unsigned int uiCapacity; // 0xc
        unsigned int uiFree;
        unsigned int uiGood;
        MapEntry *pSentinel; // 0x18
        void *pAllocator;
        MapEntry *pEntries; // 0x28

        template <class F> __forceinline void ForEach(const F &func, const ShapeArray &shapes) const {
            MapIterator it = begin();
            MapIterator itEnd = end();
            unsigned iresult = 1;
            while (it != itEnd && iresult == 1) {
                iresult = func.Visit(it.pEntry->pKey, it.pEntry->uiValue, shapes);
                ++it;
            }
        }
        MapIterator begin() const { return MapIterator(pEntries, uiCapacity); }
        MapIterator end() const { return MapIterator(pEntries ? pEntries + uiCapacity : 0); }
    };

    // Each buffer contributes to the same running vertex and index totals.
    struct MergeFunctor {
        unsigned int &lodIndex;
        MeshOffsetsTree &meshOffsets;
        unsigned short &currentShapeIndex;
        unsigned int &vertexSize;
        unsigned char *&pvertexBuffer_current;
        unsigned int &bestIndexAlignment;
        unsigned short *&pindexBuffer_current;
        unsigned int &totalIndexBeingCopied;
        unsigned short *&pCurrentShapeId;
        unsigned int &indexOffset;
        bool &firstBoundToMerge;
        NiBound &mergedObjectBounds;
        BSFadeNode *&apFadeNode;
        BSMergeInstancedTriShape::ShapeData *&pshapeDatas;
        bool &doColor;
        template <class Array>
        unsigned Visit(const BSStaticTriShapeDB::CpuBuffer *buffer, unsigned index, const Array &array) const {
            return BSPackedCombinedGeomDataExtra_lambda_68707ef3_operator_call(this, buffer, array[index]);
        }
    };

    char pad00[0x18];
    Map DataMap; // 0x18
    char pad48[0x30];
    ShapeArray ShapeDataA; // 0x78

    void BuildMergeInstancedTriShapeData(BSMergeInstancedTriShape &arShape, BSFadeNode *apFadeNode) const;
};

extern unsigned BSPackedCombinedGeomDataExtra_lambda_68707ef3_operator_call(const BSPackedCombinedGeomDataExtra::MergeFunctor *self,
                              const BSStaticTriShapeDB::CpuBuffer *apRendererData,
                              const BSPackedCombinedGeomDataExtra::ShapeData &arShapeData);

// src: PC_PDB_2019 0x1428444a0
void BSPackedCombinedGeomDataExtra::BuildMergeInstancedTriShapeData(BSMergeInstancedTriShape &arShape,
                                                                    BSFadeNode *apFadeNode) const {
    MemoryContext context(0x2c);
    unsigned __int64 uidesc = BSGeometry_GetVertexDesc(&arShape);
    unsigned int vertexSize = arShape.GetVertexSize();
    unsigned __int64 uiprecision = uidesc & 0x40100000000000ui64;
    // A compact position frees eight bytes before the remaining vertex attributes.
    if (uiprecision == 0x40100000000000ui64 || !uiprecision) {
        unsigned __int64 uinewDesc = uidesc & ~0x40000000000000ui64;
        ShiftAttribute(uinewDesc, uidesc, 2);
        ShiftAttribute(uinewDesc, uidesc, 3);
        ShiftAttribute(uinewDesc, uidesc, 4);
        ShiftAttribute(uinewDesc, uidesc, 5);
        ShiftAttribute(uinewDesc, uidesc, 6);
        ShiftAttribute(uinewDesc, uidesc, 7);
        ShiftAttribute(uinewDesc, uidesc, 8);
        ShiftAttribute(uinewDesc, uidesc, 9);
        ShiftAttribute(uinewDesc, uidesc, 10);
        vertexSize -= 8;
        uinewDesc = (uinewDesc & ~0xfui64) | (((static_cast<unsigned int>(uidesc << 2) & 0x3c) - 8 + 3) >> 2);
        uidesc = uinewDesc;
        BSGeometry_SetVertexDesc(&arShape, uidesc);
    }

    const unsigned initialVertexSize = vertexSize;
    unsigned int uitotalIndices = 0;
    unsigned int uishapeCount = 0;
    unsigned int uitotalTris = 0;
    unsigned int uitotalVerts = 0;
    unsigned int bestIndexAlignment = BSPackedCombinedGeomDataExtra_CalculateBestIndexAlignment(this);
    // Each level has its own index range. All levels share the vertex buffer.
    for (unsigned int uilod = 0; uilod < 3; ++uilod) {
        unsigned int uilodTris = 0;
        for (ShapeArray::iterator pshape = ShapeDataA.begin(), pend = ShapeDataA.end(); pshape != pend; ++pshape) {
            if (uilod == 0)
                uitotalVerts += pshape->uiNumVerts;
            unsigned int uitris = pshape->uiLODTris[uilod];
            if (uitris) {
                const unsigned int uiinstances = pshape->instances->size;
                const unsigned int padded = ((uitris - 1) / bestIndexAlignment + 1) * bestIndexAlignment;
                const unsigned int uialigned = padded * uiinstances;
                uishapeCount += uiinstances;
                uilodTris += uialigned;
                uitotalIndices += padded * 3 * uiinstances;
            }
        }
        uitotalTris += uilodTris;
        arShape.uiLODTris[uilod] = uilodTris;
    }

    unsigned char *pvertexBuffer = static_cast<unsigned char *>(BSMeshCombinerUtility_TryScrapAlloc(uitotalVerts * initialVertexSize));
    unsigned short *pindexBuffer = static_cast<unsigned short *>(BSMeshCombinerUtility_TryScrapAlloc(uitotalIndices * 2));
    unsigned int uishapeIdSize = uitotalTris / bestIndexAlignment * 2;
    if (uishapeIdSize & 3)
        uishapeIdSize += 2;
    unsigned short *pshapeIds = static_cast<unsigned short *>(BSMeshCombinerUtility_TryScrapAlloc(uishapeIdSize));

    unsigned int totalIndexBeingCopied = 0;
    unsigned short indexOffset = 0;
    unsigned char *pvertexBuffer_current = pvertexBuffer;
    unsigned short *pindexBuffer_current = pindexBuffer;
    MeshOffsetsTree meshOffsets;

    if (apFadeNode)
        apFadeNode->MergedGeomBounds.SetAllocSize(uishapeCount);

    NiBound mergedObjectBounds;
    mergedObjectBounds.kCenter = NiPoint3_ZERO;
    mergedObjectBounds.iRadiusAsInt = 0;
    bool firstBoundToMerge = true;
    BSShaderProperty *pproperty = arShape.pShaderProperty;
    bool doColor = pproperty && pproperty->GetRTTI() == &BSLightingShaderProperty_ms_RTTI &&
                   (pproperty->GetFlag(0x10) || pproperty->GetFlag(0x20));

    BSMergeInstancedTriShape::ShapeData *pshapeDatas = static_cast<BSMergeInstancedTriShape::ShapeData *>(
        BSMeshCombinerUtility_TryScrapAlloc(uishapeCount * sizeof(BSMergeInstancedTriShape::ShapeData)));
    unsigned int currentShapeIndex = 0;
    unsigned short *pCurrentShapeId = pshapeIds;
    for (unsigned int lodIndex = 0; lodIndex < 3; ++lodIndex) {
        MergeFunctor functor = {lodIndex,
                                meshOffsets,
                                indexOffset,
                                vertexSize,
                                pvertexBuffer_current,
                                bestIndexAlignment,
                                pindexBuffer_current,
                                totalIndexBeingCopied,
                                pCurrentShapeId,
                                currentShapeIndex,
                                firstBoundToMerge,
                                mergedObjectBounds,
                                apFadeNode,
                                pshapeDatas,
                                doColor};
        DataMap.ForEach(functor, ShapeDataA);
    }

    for (unsigned int uishape = 0; uishape < uishapeCount; ++uishape)
        pshapeDatas[uishape].transform.m_Translate -= mergedObjectBounds.kCenter;

    if (doColor && !HasAttribute(uidesc, 6)) {
        vertexSize += 4;
        unsigned char *pcolored = static_cast<unsigned char *>(BSMeshCombinerUtility_TryScrapAlloc(uitotalVerts * vertexSize));
        uidesc = BSGraphics_Utility_InsertSameVertexColorForAllVertices(pvertexBuffer, uidesc, uitotalVerts, NiColorA_WHITE, pcolored);
        BSMeshCombinerUtility_TryScrapFree(pvertexBuffer);
        pvertexBuffer = pcolored;
        BSShaderProperty_SetFlag(pproperty, 0x25, true);
    }

    unsigned int uitotalSize = uitotalVerts * vertexSize;
    TriShape *ptriShape =
        BSGraphics_Renderer_CreateTriShape_uint_ushort(BSGraphics_gRenderer, uitotalSize, pvertexBuffer, uidesc, pindexBuffer, uitotalIndices);
    arShape.usNumVerts = static_cast<unsigned short>(uitotalVerts);
    arShape.uiTotalAlignedTris = uitotalTris;
    BSMergeInstancedTriShape_SetupShapeDataBuffer(&arShape, pshapeDatas, uishapeCount);
    BSMergeInstancedTriShape_SetupShapeIdLookupTable(&arShape, pshapeIds, uishapeIdSize);
    BSMeshCombinerUtility_TryScrapFree(pvertexBuffer);
    BSMeshCombinerUtility_TryScrapFree(pindexBuffer);
    BSMeshCombinerUtility_TryScrapFree(pshapeIds);
    BSMeshCombinerUtility_TryScrapFree(pshapeDatas);

    if (doColor && pproperty->GetMaterialType() == 8) {
        if (pproperty->pMaterial->iRefCount == 0)
            BSShaderProperty_SetMaterial(pproperty, pproperty->pMaterial, true);
        pproperty->pMaterial->fLookupScale = 1.0f;
    }

    arShape.fWorldBoundRadius = mergedObjectBounds.fRadius;
    arShape.kLocalTranslate = mergedObjectBounds.kCenter;
    BSGraphics_Renderer_CreateBufferSR_VertexBuffer(BSGraphics_gRenderer, ptriShape->pVB);
    BSGraphics_Renderer_CreateBufferSR_IndexBuffer(BSGraphics_gRenderer, ptriShape->pIB);
    BSMergeInstancedTriShape_SetupVertexShaderConstants(&arShape, ptriShape->uiVertexDesc, bestIndexAlignment);
    BSGraphics_WaitBufferUntilReady_bool(ptriShape->pIB, false);
    BSGraphics_WaitBufferUntilReady_bool(ptriShape->pVB, false);
    BSGeometry_SetRendererData(&arShape, ptriShape);
    arShape.uiFlags &= ~0x200ui64;
    NiObjectNET_RemoveExtraData(&arShape, BSPackedCombinedGeomDataExtra_TagS);
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_BuildMergeInstancedTriShapeData
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x142844f40  bsshader/BSPackedCombinedGeomDataExtra.cpp:1306
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPackedCombinedGeomDataExtra_AddShape {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

namespace BSCRC32 {
void GenerateCRC(unsigned &, uint64_t, unsigned);
}
struct BufferTable;
// Rehash receives the table kernel after the hash policy.
extern void BSTScatterTableBase_Rehash_TriShape(BufferTable *);
namespace BSGraphics {
class TriShape;
}
struct NiBound {
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
};
struct BSShaderProperty {
  char propertyData[0x58];
  BSLightingShaderMaterialBase *pMaterial;
};
class BSTriShape {
public:
  char sceneObject[0x70];
  NiTransform m_kWorld;
  NiBound m_kWorldBound;
  char geometryState[0x138 - 0xc0];
  BSShaderProperty *shaderProperty;
  void *skin;
  BSGraphics::TriShape *pRendererData;
  uint64_t vertexDesc;
  unsigned char ucType;
  char registration[7];
  unsigned TriangleCount;
  unsigned short VertexCount;
};
class BSMeshLODTriShape : public BSTriShape {
public:
  unsigned uiNumPrimitivesA[3];
};
extern void BSTAlignedHeapArrayAllocatorBase_ctor(BSTAlignedHeapArrayAllocatorBase *);
struct GeomAllocator
    : BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator {
  GeomAllocator() { BSTAlignedHeapArrayAllocatorBase_ctor(this); }
};
extern const void *BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
// The aligned array passes the vtable and allocator without resetting the
// vtable.
struct GeomAllocatorFunctor {
  const void **vtable;
  GeomAllocator *allocator;
};
template <class K, class V> struct BSTScatterTableDefaultKVStorage {
  K Key;
  V Value;
  BSTScatterTableDefaultKVStorage(const K &key, const V &value)
      : Key(key), Value(value) {}
};
struct BufferTable {
  typedef BSTScatterTableDefaultKVStorage<BSGraphics::TriShape *, unsigned>
      Storage;
  struct Entry : Storage {
    Entry *pNext;
    Entry(BSGraphics::TriShape *key, unsigned value, Entry *next)
        : Storage(key, value), pNext(next) {}
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *bucket(unsigned value) const {
    return entries + (static_cast<size_t>(value) & (capacity - 1));
  }
  bool GetAt(BSGraphics::TriShape *key, unsigned &index) const {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
    Entry *found = 0;
    Entry *entry = entries ? bucket(crc) : 0;
    if (entry && entry->pNext) {
      do {
        if (entry->Key == key) {
          found = entry;
          break;
        }
        entry = entry->pNext;
      } while (entry && entry != sentinel);
    }
    bool hasEntry = found != 0;
    if (hasEntry)
      index = found->Value;
    return hasEntry;
  }
  __forceinline bool Insert(Entry *cells, unsigned h, BSGraphics::TriShape *key,
                            const unsigned &value) {
    if (!cells)
      return false;
    unsigned mask = capacity - 1;
    Entry *home = bucket(h);
    if (!home->pNext) {
      new (home) Entry(key, value, sentinel);
      --freeCount;
      return true;
    }
    Entry *p = home;
    do {
      if (p->Key == key) {
        p->Value = value;
        return true;
      }
      p = p->pNext;
    } while (p != sentinel);
    Entry *slot = 0;
    unsigned freeEntries = freeCount;
    if (!freeEntries)
      return false;
    do {
      freeIndex = (freeIndex - 1) & mask;
      Entry *entry = cells + freeIndex;
      if (!entry->pNext)
        slot = entry;
    } while (!slot);
    freeCount = freeEntries - 1;
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(home->Key), 0);
    Entry *prev = cells + (size_t(crc) & (capacity - 1));
    if (home == prev) {
      new (slot) Entry(key, value, home->pNext);
      home->pNext = slot;
    } else {
      while (prev->pNext != home)
        prev = prev->pNext;
      memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
      prev->pNext = slot;
      new (home) Entry(key, value, sentinel);
    }
    return true;
  }
  __forceinline void SetAt(BSGraphics::TriShape *const &key,
                           const unsigned &value) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
    unsigned h = crc;
    while (!Insert(entries, h, key, value))
      BSTScatterTableBase_Rehash_TriShape(this);
  }
};

class BSPackedCombinedGeomDataExtra {
public:
  struct GeomData {
    NiTransform Transform;
    NiBound BoundingObject;
    float LookupScale;
    GeomData() {}
    GeomData(const GeomData &rhs) {
      _mm_store_ps(Transform.m_Rotate.m_pEntry[0].m_pt,
                   _mm_load_ps(rhs.Transform.m_Rotate.m_pEntry[0].m_pt));
      _mm_store_ps(Transform.m_Rotate.m_pEntry[1].m_pt,
                   _mm_load_ps(rhs.Transform.m_Rotate.m_pEntry[1].m_pt));
      _mm_store_ps(Transform.m_Rotate.m_pEntry[2].m_pt,
                   _mm_load_ps(rhs.Transform.m_Rotate.m_pEntry[2].m_pt));
      Transform.m_fScale = 1.0f;
      _mm_store_ps(&Transform.m_Translate.x,
                   _mm_load_ps(&rhs.Transform.m_Translate.x));
      BoundingObject.m_kCenter.x = rhs.BoundingObject.m_kCenter.x;
      BoundingObject.m_kCenter.y = rhs.BoundingObject.m_kCenter.y;
      BoundingObject.m_kCenter.z = rhs.BoundingObject.m_kCenter.z;
      BoundingObject.m_fRadius = rhs.BoundingObject.m_fRadius;
      BoundingObject.m_iRadiusAsInt = rhs.BoundingObject.m_iRadiusAsInt;
      LookupScale = rhs.LookupScale;
    }
  };
  struct GeomDataArray : GeomAllocator, BSTArrayBase {
    static void *operator new(size_t n) {
      return MemoryManager::Instance().Allocate(n, 0, false);
    }
    __forceinline void Add(const GeomData &value) {
      GeomAllocatorFunctor functor = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, this};
      unsigned index = AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
          iAllocSize, sizeof(GeomData));

      if (index != ~0u)
        new (static_cast<GeomData *>(pBuffer) + index) GeomData(value);
    }
  };
  struct ShapeData {
    GeomDataArray *pGeomDataA;
    unsigned uiPrims[3], uiOffsets[3], uiVerts;
  };
  struct ShapeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    ShapeData *Buffer() { return static_cast<ShapeData *>(data); }
    ShapeData &operator[](unsigned i) { return Buffer()[i]; }
    unsigned AddUninit() {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      return AddUninitialized(functor, capacity, sizeof(ShapeData));
    }
  };
  char extraData[0x18];
  char DataMap[0x30];
  struct HashPolicy {
    void *policy;
  };
  struct SourceMap : HashPolicy, BufferTable {};
  SourceMap SrcDataMap;
  ShapeArray ShapeDataA;
  uint64_t uiVertexDesc;
  unsigned uiTotalVerts, uiTotalPrims;
  float fExtraLeafAnimDatas[2];
  bool bOwnShapeData;
  void AddShape(BSTriShape *);
};
static_assert(sizeof(BSPackedCombinedGeomDataExtra) == 0xb0,
              "geometry data size");

// src: PC_PDB_2019 0x142844f40
void BSPackedCombinedGeomDataExtra::AddShape(BSTriShape *apShape) {
  bOwnShapeData = false;
  const NiBound &bound = apShape->m_kWorldBound;
  const NiTransform &world = apShape->m_kWorld;
  const NiPoint3 &translation = world.m_Translate;

  BSGraphics::TriShape *key = apShape->pRendererData;
  unsigned index;
  if (!SrcDataMap.GetAt(key, index)) {
    index = ShapeDataA.AddUninit();
    ShapeDataA[index].uiVerts = apShape->VertexCount;
    if (apShape->ucType == 5) {
      BSMeshLODTriShape *lod = static_cast<BSMeshLODTriShape *>(apShape);
      unsigned total = 0;
      for (unsigned i = 0; i < 3; ++i) {
        unsigned prims = lod->uiNumPrimitivesA[i];
        ShapeDataA[index].uiPrims[i] = prims;
        ShapeDataA[index].uiOffsets[i] = total * 3;
        total += prims;
      }
    } else {
      ShapeDataA[index].uiPrims[0] = apShape->TriangleCount;
      ShapeDataA[index].uiOffsets[0] = 0;
      for (unsigned lod = 1; lod < 3; ++lod) {
        ShapeDataA[index].uiPrims[lod] = 0;
        ShapeDataA[index].uiOffsets[lod] = 0;
      }
    }
    ShapeDataA[index].pGeomDataA = new GeomDataArray;
    SrcDataMap.SetAt(key, index);
  }
  GeomData gd;
  gd.BoundingObject.m_fRadius = bound.m_fRadius;
  for (unsigned row = 0; row < 3; ++row) {
    NiPoint4 &dest = gd.Transform.m_Rotate.m_pEntry[row];
    const NiPoint4 &from = world.m_Rotate.m_pEntry[row];
    dest.v.x = from.v.x;
    dest.v.y = from.v.y;
    dest.v.z = from.v.z;
    dest.v.w = from.v.w;
  }
  gd.Transform.m_Translate.x = translation.x;
  gd.Transform.m_Translate.y = translation.y;
  gd.Transform.m_Translate.z = translation.z;
  gd.Transform.m_fScale = world.m_fScale;
  gd.BoundingObject.m_kCenter.x = bound.m_kCenter.x;
  gd.BoundingObject.m_kCenter.y = bound.m_kCenter.y;
  gd.BoundingObject.m_kCenter.z = bound.m_kCenter.z;
  gd.LookupScale = apShape->shaderProperty->pMaterial->fLookupScale;

  ShapeDataA[index].pGeomDataA->Add(gd);
  uiTotalVerts += ShapeDataA[index].uiVerts;
  for (unsigned primCount : ShapeDataA[index].uiPrims)
    uiTotalPrims += primCount;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_AddShape
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142846380  bsshader/BSPackedCombinedGeomDataExtra.cpp:1637
namespace ns_BSPackedCombinedSharedGeomDataExtra_CreateObject {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
// src: RTTI
class BSPackedCombinedGeomDataExtra : public NiObject {
public:
    // BSPackedCombinedGeomDataExtra::BSPackedCombinedGeomDataExtra  // src: PC_PDB_2019 0x14283ff40
    BSPackedCombinedGeomDataExtra();
    uint8_t pad010[0xA0];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSPackedCombinedSharedGeomDataExtra : public BSPackedCombinedGeomDataExtra {
public:
    BSPackedCombinedSharedGeomDataExtra() : pGeomDataIDA(0) {}
    static NiObject* CreateObject();

    void* pGeomDataIDA;  // src: reasoned (+0xb0)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x142846380
NiObject* BSPackedCombinedSharedGeomDataExtra::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().Allocate(sizeof(BSPackedCombinedSharedGeomDataExtra), 0, false);
    if (memory) {
        return new (memory) BSPackedCombinedSharedGeomDataExtra;
    }
    return 0;
}
}   // namespace ns_BSPackedCombinedSharedGeomDataExtra_CreateObject
