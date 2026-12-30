// Functions of bsshader/BSShaderUtil in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <math.h>
#include <new>
#include "Setting.h"
#include "BSTArray.h"
#include "NiBound.h"
#include "shared/NiColorA.h"
#include "shared/NiColor.h"
#include "types/NiCamera.h"
#include "types/BSCuller.h"
#include "types/BSCompoundFrustum.h"
#include "types/BSGeometry.h"
#include "types/BSShaderUtil.h"
#include "types/BSTriShape.h"
#include "types/NiShadeProperty.h"
#include "types/NiRTTI.h"
#include "types/BSShaderMaterial.h"
#include "types/BSShaderManager.h"

// @f4 0x14281ade0  bsshader/BSShaderUtil.cpp:1449
namespace ns_BSShaderUtil_AccumulateScene {
class NiNode;
class BSShaderAccumulator;
namespace CullingJob { struct SubGroup; }

extern NiRTTI BSParabolicCullingProcess_ms_RTTI;
extern NiRTTI BSShaderAccumulator_ms_RTTI;

class NiPlane {
public:
    NiPlane();
    NiPlane& operator=(const NiPlane& k) { m_kNormal[0]=k.m_kNormal[0]; m_kNormal[1]=k.m_kNormal[1]; m_kNormal[2]=k.m_kNormal[2]; m_fConstant=k.m_fConstant; return *this; }
    float m_kNormal[3];
    float m_fConstant;
};

class NiFrustumPlanes {
public:
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlanes(0x3f) {}
    void Set(const NiCamera& kCam);
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlanes;
};

class NiAVObject {
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual NiNode* IsNode();
    uint8_t pad08[0xa8];
    uint8_t m_kWorldBound[0x58];
    uint64_t m_uFlags;
    bool GetAppCulled() const { return (m_uFlags & 1) != 0; }
    const NiBound& GetWorldBound() const { return *(const NiBound*)m_kWorldBound; }
};

class NiNode : public NiAVObject {
public:
    uint8_t pad110[0x18];
    NiAVObject** m_pChildren;
    uint16_t m_usMax;
    uint16_t m_usSize;
    unsigned int GetArrayCount() const { return m_usSize; }
    NiAVObject* GetAt(unsigned int i) const { return m_pChildren[i]; }
};

class NiAccumulator {
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    uint32_t m_uiRefCount;
};

class BSShaderAccumulator : public NiAccumulator {
public:
    const NiCamera* m_pkCamera;
    uint8_t pad18[0x548];
    int eRenderMode;
};

class NiCullingProcess {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void v01(); virtual void v02(); virtual void IsSwitchNode(); virtual void IsFadeNode();
    virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape();
    virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem();
    virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void v24();
    virtual void v25();
    virtual void Process(NiCamera* apCamera, NiAVObject* apScene, void* apVisibleSet);
    void SetCustomCullPlanes(const NiFrustumPlanes& akPlanes);
    uint8_t pad08[0xa4];
    NiFrustumPlanes m_kCustomCullPlanes;
    uint8_t pad114[0xb];
    bool m_bCustomCullPlanes;
};

class BSCullingProcess : public NiCullingProcess {
public:
    uint8_t pad120[0x70];
    NiAccumulator* spAccumulator;
};

template <class T, class A, unsigned int N>
class BSTObjectArena {
public:
    BSTObjectArena() : pHead(0), ppTail(&pHead), pLast(0), pFree(0), pBegin(0), pCur(0), uiCount(0) {}
    ~BSTObjectArena();
    void* pHead;
    void** ppTail;
    void* pLast;
    void* pFree;
    void* pBegin;
    void* pCur;
    uint32_t uiCount;
};

class BSCullingGroup {
public:
    struct CullerArenaAlloc;
    BSCullingGroup(bool abFadeNodeOnVisible)
        : p0(0), p1(0), p2(0), p3(0), p4(0), b0(false), b2(false) { bFadeNodeOnVisible = abFadeNodeOnVisible; }
    ~BSCullingGroup() { Cleanup(true, true); }
    void StartAdding(const NiCamera* apCamera);
    void SetClipPlanes(const NiFrustumPlanes& akPlanes);
    void Add(NiAVObject* apObj, const NiBound& akBound, unsigned int auiFlags);
    void Process(bool abFirst);
    void AccumulatePasses(BSShaderAccumulator* apAccumulator) const;
    void Cleanup(bool a, bool b);

    uint8_t pad00[0x60];
    BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kSubGroups;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kCullers0;
    BSCuller* p0;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kCullers1;
    BSCuller* p1;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kCullers2;
    BSCuller* p2;
    BSCompoundFrustum* p3;
    NiCamera* p4;
    bool b0;
    bool bFadeNodeOnVisible;
    bool b2;
};

class BSShaderUtil {
public:
    static void AccumulateScene(NiCamera* apCamera, NiAVObject* apScene, BSCullingProcess& aCuller, bool abFadeNodeOnVisible);
};

// src: PC_PDB_2019 0x14281ade0
void BSShaderUtil::AccumulateScene(NiCamera* apCamera, NiAVObject* apScene, BSCullingProcess& aCuller, bool abFadeNodeOnVisible)
{
    if (apCamera && apScene) {
        BSCullingProcess* pCuller = &aCuller;
        if (pCuller && pCuller->GetRTTI() == &BSParabolicCullingProcess_ms_RTTI) {
            aCuller.Process(apCamera, apScene, 0);
        } else {
        BSCullingGroup kculler(abFadeNodeOnVisible);
        kculler.StartAdding(apCamera);
        NiAccumulator* pAcc = aCuller.spAccumulator;
        BSShaderAccumulator* pShaderAcc = 0;
        if (pAcc && pAcc->GetRTTI() == &BSShaderAccumulator_ms_RTTI)
            pShaderAcc = (BSShaderAccumulator*)pAcc;
        if (pShaderAcc && pShaderAcc->eRenderMode == BSShaderManager::BSSM_RENDER_OCCLUSION_MAP) {
            NiFrustumPlanes ktempplanes;
            ktempplanes.Set(*apCamera);
            ktempplanes.m_akCullingPlanes[0] = ktempplanes.m_akCullingPlanes[1];
            aCuller.SetCustomCullPlanes(ktempplanes);
            aCuller.m_bCustomCullPlanes = true;
            kculler.SetClipPlanes(ktempplanes);
        }
        if (aCuller.m_bCustomCullPlanes)
            kculler.SetClipPlanes(aCuller.m_kCustomCullPlanes);
        NiNode* pNode = apScene->IsNode();
        if (pNode) {
            for (unsigned int i = 0; i < pNode->GetArrayCount(); i++) {
                NiAVObject* pChild = pNode->GetAt(i);
                if (pChild && !pChild->GetAppCulled())
                    kculler.Add(pChild, pChild->GetWorldBound(), 0);
            }
        } else {
            kculler.Add(apScene, apScene->GetWorldBound(), 0);
        }
        kculler.Process(false);
        if (pShaderAcc) {
            pShaderAcc->m_pkCamera = apCamera;
            kculler.AccumulatePasses(pShaderAcc);
        }
        kculler.Cleanup(true, true);
        }
    }
}
}   // namespace ns_BSShaderUtil_AccumulateScene

// @f4 0x14281df50  bsshader/BSShaderUtil.cpp:441
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSShaderUtil_GenerateEllipsoid {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS


class BSTriShape;
struct NiProperty;
struct NiPropertyMethods
{
    void* destructor;
    void (*deleteThis)(NiProperty*);
    void* inherited[40];
    void (*attach)(NiProperty*, BSTriShape*);
};
struct NiObjectNET
{
    const NiPropertyMethods* methods;
    long refCount;
    const char* name;
    struct NiTimeController* controllers;
    struct NiExtraDataContainer* extra;
};
struct NiProperty : NiObjectNET
{
};
class BSShaderProperty : public NiProperty
{
  public:
    void SetFlag(unsigned int aiFlag, bool abSetFlag);
};
class BSEffectShaderProperty : public BSShaderProperty
{
};
template <class T, class Owner> struct NiTFlags
{
    T flags;
    explicit NiTFlags(T value) : flags(value) {}
    NiTFlags& operator=(const NiTFlags& rhs)
    {
        flags = rhs.flags;
        return *this;
    }
};
struct NiAlphaProperty : NiProperty
{
    NiTFlags<unsigned short, NiProperty> flags;
    signed char threshold;
};
extern const NiPropertyMethods NiAlphaProperty_vftable;
extern void NiObjectNET_ctor(NiProperty*);
extern BSEffectShaderProperty* BSEffectShaderProperty_ctor(void*);

struct BSTriShapeMethods
{
    void* inherited[42];
    void (*attach)(BSTriShape*, NiProperty*);
};
class BSGeometry
{
};
class BSTriShape : public BSGeometry
{
  public:
    const BSTriShapeMethods* methods;
    char geometryData[0x128];
    NiProperty* properties[2];
};
namespace BSGraphics
{
namespace Utility
{
BSTriShape* CreateTriShape(unsigned int auiNumTriangles, unsigned short* apIndices,
                           unsigned int auiNumVertices, class NiPoint3* apPositions,
                           class NiPoint2* apTexCoords0, class NiColorA* apTexCoords1,
                           class NiPoint3* apNormals, class NiPoint3* apBinormals, class NiPoint3* apTangents,
                           class NiColorA* apColors, class NiColorA* apSkinBoneWeights,
                           unsigned char* apSkinBoneIndices, class NiColorA* apLandscapeData1,
                           class NiColorA* apLandscapeData2, float* apEyeData, bool aGeneratePositionData);
}
}

class BSShaderUtil
{
  public:
    static BSGeometry* GenerateEllipsoid(const NiPoint3& aRadius);
};

static const int ellipsoidSegments = 15;

static inline NiPoint3 ringPoint(int longitude, float ringSin, float ringCos, const NiPoint3& radius)
{
    float angle = longitude * (6.28318530718f / ellipsoidSegments);
    return NiPoint3(cosf(angle) * ringSin * radius.x, sinf(angle) * ringSin * radius.y, ringCos * radius.z);
}

// src: PC_PDB_2019 0x14281df50
BSGeometry* BSShaderUtil::GenerateEllipsoid(const NiPoint3& aRadius)
{
    MemoryManager::AutoScrapBuffer tribuff(
        ellipsoidSegments * (ellipsoidSegments + 1) * 3 * 3 * sizeof(unsigned short), 8);
    unsigned short* indices = static_cast<unsigned short*>(tribuff.pPtr);
    MemoryManager::AutoScrapBuffer vertbuff(
        ellipsoidSegments * (ellipsoidSegments - 1) * 6 * sizeof(NiPoint3), 8);
    NiPoint3* points = static_cast<NiPoint3*>(vertbuff.pPtr);

    const float step = 3.14159265359f / ellipsoidSegments;
    float ringCos = cosf(step);
    float previousCos = ringCos;
    float ringSin = sinf(step);
    float previousSin = ringSin;
    float scale = 1.0f / ringCos;
    NiPoint3 radius(aRadius.x * scale, aRadius.y * scale, aRadius.z * scale);

    int triangles = 0;
    for (int i = ellipsoidSegments; i > 0; --i)
    {
        NiPoint3* face = points + triangles * 3;
        face[0] = NiPoint3(0, 0, radius.z);
        face[2] = ringPoint(i, previousSin, previousCos, radius);
        face[1] = ringPoint(i - 1, previousSin, previousCos, radius);
        ++triangles;
    }

    for (int ring = 1; ring < ellipsoidSegments - 1; ++ring)
    {
        previousCos = ringCos;
        ringCos = cosf((ring + 1) * step);
        previousSin = ringSin;
        ringSin = sinf((ring + 1) * step);
        const float lowerZ = ringCos * radius.z;
        const float upperZ = previousCos * radius.z;
        for (int i = 0; i < ellipsoidSegments; ++i)
        {
            const float angle = i * (6.28318530718f / ellipsoidSegments);
            const float cosine = cosf(angle);
            NiPoint3 lower;
            lower.x = cosine * ringSin * radius.x;
            const float sine = sinf(angle);
            lower.y = sine * ringSin * radius.y;
            lower.z = lowerZ;
            const NiPoint3 upper(cosine * previousSin * radius.x, sine * previousSin * radius.y, upperZ);
            points[triangles * 3] = lower;
            points[triangles * 3 + 2] = upper;

            const float nextAngle = (i + 1) * (6.28318530718f / ellipsoidSegments);
            const float nextCosine = cosf(nextAngle);
            NiPoint3 nextLower;
            nextLower.x = nextCosine * ringSin * radius.x;
            const float nextSine = sinf(nextAngle);
            nextLower.y = nextSine * ringSin * radius.y;
            nextLower.z = lowerZ;
            const NiPoint3 nextUpper(nextCosine * previousSin * radius.x, nextSine * previousSin * radius.y,
                                     upperZ);
            points[triangles * 3 + 1] = nextLower;
            ++triangles;
            points[triangles * 3] = nextUpper;
            points[triangles * 3 + 2] = nextLower;
            points[triangles * 3 + 1] = upper;
            ++triangles;
        }
    }

    const ptrdiff_t firstBottomTriangle = triangles;
    for (int i = 0; i < ellipsoidSegments; ++i)
    {
        NiPoint3* face = points + (firstBottomTriangle + i) * 3;
        face[0] = NiPoint3(0, 0, -radius.z);
        face[2] = ringPoint(i - 1, ringSin, ringCos, radius);
        face[1] = ringPoint(i, ringSin, ringCos, radius);
        ++triangles;
    }

    const int vertices = triangles * 3;
    for (int i = 0; i < vertices; ++i)
        indices[i] = static_cast<unsigned short>(i);
    BSTriShape* mesh = BSGraphics::Utility::CreateTriShape(triangles, indices, vertices, points, 0, 0, 0, 0,
                                                           0, 0, 0, 0, 0, 0, 0, false);
    NiAlphaProperty* alpha =
        static_cast<NiAlphaProperty*>(MemoryManager::Instance().Allocate(sizeof(NiAlphaProperty), 0, false));
    if (alpha)
    {
        NiObjectNET_ctor(alpha);
        alpha->methods = &NiAlphaProperty_vftable;
        alpha->flags = NiTFlags<unsigned short, NiProperty>(0xec);
        alpha->threshold = 0;
    }
    else
        alpha = 0;
    alpha->flags.flags |= 1;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e) | 12;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e0) | 0xe0;
    mesh->methods->attach(mesh, alpha);
    void* storage = MemoryManager::Instance().Allocate(0x88, 0, false);
    BSEffectShaderProperty* property = storage ? BSEffectShaderProperty_ctor(storage) : 0;
    property->SetFlag(3, true);
    property->SetFlag(31, true);
    property->SetFlag(32, false);
    if (property)
        property->methods->attach(property, mesh);
    NiProperty* old = mesh->properties[1];
    if (old != property)
    {
        if (property)
            _InterlockedIncrement(&property->refCount);
        mesh->properties[1] = property;
        if (old)
        {
            long remaining = _InterlockedDecrement(&old->refCount);
            if (!remaining)
                old->methods->deleteThis(old);
        }
    }
    return mesh;
}
}   // namespace ns_BSShaderUtil_GenerateEllipsoid
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142821d20  bsshader/BSShaderUtil.cpp:3936
namespace ns_BSShaderUtil_CombineObjectsTint {
struct CanMergeStruct;
namespace BSCRC32 { void GenerateCRC(unsigned int &, void const *__restrict, unsigned int, unsigned int); }
namespace BSCRC32 { void GenerateCRC(unsigned int &, unsigned int, unsigned int); }
namespace BSGraphics { void FillCanMergeStruct(CanMergeStruct &, BSTriShape const &); }
void BSShaderUtil_CombineObjectsTint(uint8_t **apGeoms, uint32_t auiCount, bool abUndo);


extern uint8_t BSTScatterTableKernel_deadbeef;
extern NiColorA NiColorA_WHITE;
extern NiColorA NiColorA_RED;
extern NiColorA NiColorA_GREEN;
extern NiColorA NiColorA_BLUE;
extern NiColorA NiColorA_YELLOW;
extern NiColorA NiColorA_PURPLE;
extern NiColorA NiColorA_CYAN;

struct Entry { uint32_t key; uint32_t value; Entry *next; };
struct NoOp { };

void BSShaderUtil_TintGeometry(uint8_t *, const NiColorA &, bool);

void *ScatterAlloc(size_t);
void ScatterFree(void *);

struct BucketMap;
void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(BucketMap *m);
struct BucketMap {
    uint32_t pad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry *pSentinel;
    uint64_t pad18;
    Entry *pTable;
};

static Entry *GetFreeEntry(BucketMap *m)
{
    if (m->uiFree == 0) return 0;
    for (;;) {
        m->uiLastFree = (m->uiLastFree + 1) & (m->uiCapacity - 1);
        Entry *e = &m->pTable[m->uiLastFree];
        if (!e->next) return e;
    }
}

bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(BucketMap *m, Entry *table, uint32_t hash, const uint32_t &key, const uint32_t &value, NoOp &op)
{
    __try {
    if (!table) return false;
    Entry *e = &table[hash & (m->uiCapacity - 1)];
    if (!e->next) {
        if (m->uiFree == 0) return false;
        --m->uiFree;
        e->key = key;
        e->value = value;
        e->next = m->pSentinel;
        return true;
    }
    Entry *p = e;
    do {
        if (p->key == key) { p->value = value; return true; }
        p = p->next;
    } while (p != m->pSentinel);
    Entry *f = GetFreeEntry(m);
    if (!f) return false;
    --m->uiFree;
    f->key = key;
    f->value = value;
    f->next = e->next;
    e->next = f;
    return true;
    } __finally { }
}

void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(BucketMap *m)
{
    __try {
    uint32_t oldCap = m->uiCapacity;
    Entry *oldTable = m->pTable;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry *t = (Entry *)ScatterAlloc(newCap * sizeof(Entry));
    for (uint32_t i = 0; i < newCap; i++) t[i].next = 0;
    m->pTable = t;
    m->uiCapacity = newCap;
    m->uiFree = newCap;
    m->uiLastFree = 0;
    if (oldTable) {
        for (uint32_t i = 0; i < oldCap; i++) {
            if (oldTable[i].next) {
                uint32_t h;
                NoOp op;
                BSCRC32::GenerateCRC(h, oldTable[i].key, 0);
                BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(m, m->pTable, h, oldTable[i].key, oldTable[i].value, op);
            }
        }
        ScatterFree(oldTable);
    }
    } __finally { }
}

void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(BucketMap *m)
{
    if (m->pTable) {
        __try { ScatterFree(m->pTable); } __finally { }
        m->pTable = 0;
        m->uiCapacity = 0;
        m->uiFree = 0;
    }
}

struct BSTHashMap {
    uint64_t pad00;
    BucketMap kTable;
    BSTHashMap() { kTable.uiCapacity = 0; kTable.uiFree = 0; kTable.uiLastFree = 0; kTable.pSentinel = (Entry *)&BSTScatterTableKernel_deadbeef; kTable.pTable = 0; }
    ~BSTHashMap() { BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(&kTable); }

    static uint32_t CalcHash(const uint32_t &key) { uint32_t h; BSCRC32::GenerateCRC(h, key, 0); return h; }
    Entry *Find(const uint32_t &key) const {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        Entry *result = 0;
        if (kTable.pTable) {
            Entry *e = &kTable.pTable[hash & (kTable.uiCapacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != kTable.pSentinel);
            }
        }
        return result;
    }
    bool GetAt(const uint32_t &key, uint32_t &value) const {
        Entry *e = Find(key);
        bool found = e != 0;
        if (found) { value = e->value; }
        return found;
    }
    void SetAt(const uint32_t &key, const uint32_t &value) {
        uint32_t hash = CalcHash(key);
        NoOp op;
        while (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(&kTable, kTable.pTable, hash, key, value, op)) {
            BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(&kTable);
        }
    }
};

class BSShaderProperty {
public:
    virtual void f00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void f03(); virtual void f04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void Type(); virtual void Update(); virtual void SetupGeometry(); virtual void GetRenderPasses(); virtual void GetRenderPasses_ShadowMapOrMask(); virtual void GetRenderPasses_LocalMap(); virtual void CreateVatsMaskRenderPass(); virtual void GetNumberofPasses();
    virtual void GetRenderDepthPass(); virtual void CanMerge(); virtual void SetMaterialAlpha(); virtual void QMaterialAlpha(); virtual void GetRootName(); virtual void ForEachTexture();
    virtual int GetType();
};

void BSShaderUtil_CombineObjectsTint(uint8_t **apGeoms, uint32_t auiCount, bool abUndo)
{
    uint32_t uicrc;
    uint32_t uinumBuckets = 1;
    BSTHashMap bucketmap;
    NiColorA TintColors[19] = {
        NiColorA_WHITE, NiColorA_RED, NiColorA_GREEN, NiColorA_BLUE,
        NiColorA_YELLOW, NiColorA_PURPLE, NiColorA_CYAN,
        {0.5f, 0.0f, 0.0f, 1.0f},
        {0.0f, 0.5f, 0.0f, 1.0f},
        {0.0f, 0.0f, 0.5f, 1.0f},
        {0.5f, 0.5f, 0.0f, 1.0f},
        {0.0f, 0.5f, 0.5f, 1.0f},
        {0.5f, 0.0f, 0.5f, 1.0f},
        {1.0f, 0.5f, 0.0f, 1.0f},
        {1.0f, 0.0f, 0.5f, 1.0f},
        {0.5f, 1.0f, 0.0f, 1.0f},
        {0.0f, 1.0f, 0.5f, 1.0f},
        {0.5f, 0.0f, 1.0f, 1.0f},
        {0.0f, 0.5f, 1.0f, 1.0f},
    };
    auto ApplyTint = [&](uint8_t *pG, const NiColorA &kColor) {
        if (abUndo)
            BSShaderUtil::UndoTintGeometry((BSGeometry *)(pG));
        else
            BSShaderUtil_TintGeometry(pG, kColor, true);
    };
    for (uint32_t i = 0; i < auiCount; i++) {
        uint8_t *pGeom = apGeoms[i];
        if (pGeom && (*(BSShaderProperty **)(pGeom + 0x138))->GetType() == 8) {
            uint8_t cm[80];
            BSGraphics::FillCanMergeStruct(*(CanMergeStruct *)(cm), *(BSTriShape const *)(pGeom));

            BSCRC32::GenerateCRC(uicrc, (void const *__restrict)(cm), 0x50, 0);
            uint32_t uiBucket;
            if (!bucketmap.GetAt(uicrc, uiBucket)) {
                bucketmap.SetAt(uicrc, uinumBuckets);
                uiBucket = uinumBuckets++;
            }
            ApplyTint(pGeom, TintColors[uiBucket]);
        } else {
            ApplyTint(pGeom, TintColors[0]);
        }
    }

}
}   // namespace ns_BSShaderUtil_CombineObjectsTint

// @f4 0x142822030  bsshader/BSShaderUtil.cpp:3845
namespace ns_BSShaderUtil_TintGeometry {
class NiColorA {
public:
  float r, g, b, a;
  NiColor rgb() const {
    NiColor result = {r, g, b};
    return result;
  }
};
class BSFixedString {
public:
  const char *data;
  BSFixedString(const char *);
  BSFixedString &operator=(BSFixedString &&);
  ~BSFixedString();
};
class RefObject;
class BSShaderProperty;
struct ObjectMethods {
  void *destructor;
  void (*deleteThis)(RefObject *);
  const void *(*getRTTI)(RefObject *);
  void *objectMethods[54];
  RefObject *(*getTexture)(BSShaderProperty *);
};
class RefObject {
public:
  ObjectMethods *methods;
  long refCount;
  void inc() { _InterlockedIncrement(&refCount); }
  void dec() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (count == 0)
      methods->deleteThis(this);
  }
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *value = other.ptr;
    if (old != value) {
      if (value)
        value->inc();
      ptr = value;
      if (old)
        old->dec();
    }
    return *this;
  }
  NiPointer &operator=(T *value) {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        value->inc();
      ptr = value;
      if (old)
        old->dec();
    }
    return *this;
  }
};
class NiTexture;
struct BSLightingShaderMaterialBase : BSShaderMaterial {
  char textureState[0x48 - 0x38];
  NiPointer<RefObject> spDiffuseTexture, spNormalTexture;
  NiTexture* otherMap;
  NiPointer<RefObject> spSmoothnessSpecMaskTexture;
};
class BSShaderProperty : public RefObject {
public:
  char propertyState[0x58 - 0x10];
  BSLightingShaderMaterialBase *material;
  char shaderFlags[0x10];
};
class BSEffectShaderProperty : public BSShaderProperty {
public:
  char effectState[0x18];
  BSEffectShaderProperty();
};
class BSLightingShaderProperty : public BSShaderProperty {
public:
  char lightingState[0xb8 - 0x70];
  NiColor *pEmitColor;
  char lightingParameters[0xe8 - 0xc0];
  BSLightingShaderProperty();
};
class BSEffectShaderMaterial : public BSShaderMaterial {
public:
  char effectState[0x48 - 0x38];
  NiColorA kBaseColor;
  NiPointer<RefObject> spBaseTexture;
  char textureState[0x28];
  BSFixedString strTextureFilename;
  char parameters[0x28];
  BSEffectShaderMaterial();
  ~BSEffectShaderMaterial();
};
class BSGeometry {
public:
  char geometryState[0x138];
  NiPointer<BSShaderProperty> shader;
};
struct NiBinaryExtraData {
  const void *vtable;
  char namedObject[16];
  BSShaderProperty *m_pcBinaryData;
  unsigned m_uiSize;
  NiBinaryExtraData(BSShaderProperty *);
};
extern const char str_tex_p[];
extern const char NiBinaryExtraData_vftable[], BSEffectShaderProperty_ms_RTTI[], BSLightingShaderProperty_ms_RTTI[];
extern BSFixedString UndoTintExtraTag;
extern NiPointer<RefObject> BSGraphics_gState_pDefaultTextureBlack_m_pObject, BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);
extern void *operator_new(size_t);
extern void NiExtraData_ctor(NiBinaryExtraData *);
extern NiBinaryExtraData *NiObjectNET_GetExtraData(BSGeometry *, const BSFixedString &);
extern bool NiObjectNET_AddExtraData_BSFixedString(BSGeometry *, const BSFixedString &,
                          NiBinaryExtraData *);
extern void BSShaderProperty_SetFlag(BSShaderProperty *, unsigned, bool);
extern void BSShaderProperty_SetMaterial(BSShaderProperty *, BSShaderMaterial *, bool);
extern int BSsprintf_char_uint64(char *, size_t, const char *, ...);

__forceinline NiBinaryExtraData::NiBinaryExtraData(BSShaderProperty *property) {
  NiExtraData_ctor(this);
  m_uiSize = 0;
  m_pcBinaryData = property;
  vtable = NiBinaryExtraData_vftable;
}
static inline void *allocateObject(size_t size) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}
class BSShaderUtil {
public:
  static void TintGeometry(BSGeometry *apGeom, const NiColorA &arColor,
                           bool abKeepTexture);
};
// src: PC_PDB_2019 0x142822030
void BSShaderUtil::TintGeometry(BSGeometry *apGeom, const NiColorA &arColor,
                                bool abKeepTexture) {
  if (!apGeom)
    return;
  BSShaderProperty *shader = apGeom->shader.ptr;
  NiBinaryExtraData *extra = NiObjectNET_GetExtraData(apGeom, UndoTintExtraTag);
  if (!extra) {
    if (shader)
      shader->inc();
    extra = new (allocateObject(sizeof(NiBinaryExtraData)))
        NiBinaryExtraData(shader);
    NiObjectNET_AddExtraData_BSFixedString(apGeom, UndoTintExtraTag, extra);
    BSShaderProperty *replacement;
    if (abKeepTexture && shader) {
      replacement = new (operator_new(sizeof(BSEffectShaderProperty)))
          BSEffectShaderProperty;
      BSShaderProperty_SetFlag(replacement, 31, true);
      BSShaderProperty_SetFlag(replacement, 32, true);
      BSEffectShaderMaterial mat;
      mat.kBaseColor = arColor;
      mat.spBaseTexture = shader->methods->getTexture(shader);
      char buf[256];
      BSsprintf_char_uint64(buf, sizeof(buf), str_tex_p, mat.spBaseTexture.ptr);
      mat.strTextureFilename = BSFixedString(buf);
      BSShaderProperty_SetMaterial(replacement, &mat, false);
    } else {
      replacement = new (allocateObject(sizeof(BSLightingShaderProperty)))
          BSLightingShaderProperty;
      if (!replacement->material->uiUniqueCode)
        BSShaderProperty_SetMaterial(replacement, replacement->material, true);
      BSLightingShaderMaterialBase *material = replacement->material;
      material->spDiffuseTexture = BSGraphics_gState_pDefaultTextureBlack_m_pObject;
      material->spNormalTexture = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
      material->spSmoothnessSpecMaskTexture = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject.ptr;
      *static_cast<BSLightingShaderProperty *>(replacement)->pEmitColor =
          arColor.rgb();
    }
    apGeom->shader = replacement;
  } else if (shader) {
    if (shader->methods->getRTTI(shader) == BSEffectShaderProperty_ms_RTTI) {
      BSShaderProperty *source = extra->m_pcBinaryData;
      BSEffectShaderMaterial mat;
      mat.kBaseColor = arColor;
      mat.spBaseTexture = source->methods->getTexture(source);
      char buf[256];
      BSsprintf_char_uint64(buf, sizeof(buf), str_tex_p, mat.spBaseTexture.ptr);
      mat.strTextureFilename = BSFixedString(buf);
      BSShaderProperty_SetMaterial(shader, &mat, false);
    } else if (shader->methods->getRTTI(shader) == BSLightingShaderProperty_ms_RTTI)
      *static_cast<BSLightingShaderProperty *>(shader)->pEmitColor =
          arColor.rgb();
  }
}
}   // namespace ns_BSShaderUtil_TintGeometry

// @f4 0x142822560  bsshader/BSShaderUtil.cpp:4073
namespace ns_BSShaderUtil_AddNoLightingPropertyRecurse {
extern char MemoryManager_Instance_cbuffer;   // cbuffer
extern int MemoryManager_Instance_uiinitFence;    // uiinitFence

void MemoryManager_UpdateInitState(void* manager, int* state);   // MemoryManager::UpdateInitState

class NiNode;
class BSGeometry;

class BSEffectShaderProperty
{
public:
    BSEffectShaderProperty();
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};

class NiAVObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();               // 0x20
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();       // 0x40
};

class BSGeometry : public NiAVObject
{
public:
    void AttachProperty(NiShadeProperty* apProperty);
    char pad[0x138 - 8];
    NiShadeProperty* shaderProperty;        // 0x138
};

class NiNode : public NiAVObject
{
public:
    char pad[0x128 - 8];
    NiAVObject** children;                  // 0x128
    uint16_t pad130;
    uint16_t childCount;                    // 0x132
};

class BSShaderUtil
{
public:
    static void AddNoLightingPropertyRecurse(NiAVObject* apObject);
};

// src: PC_PDB_2019 0x142822560
void BSShaderUtil::AddNoLightingPropertyRecurse(NiAVObject* apObject)
{
    BSGeometry* geometry = apObject->IsGeometry();
    if (geometry && !geometry->shaderProperty)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x88, 0, false);
        BSEffectShaderProperty* property = memory ? new (memory) BSEffectShaderProperty() : 0;
        geometry->AttachProperty((NiShadeProperty*)property);
    }
    NiNode* node = apObject->IsNode();
    if (node)
    {
        for (uint32_t i = 0; i < node->childCount; ++i)
        {
            NiAVObject* child = node->children[i];
            if (child)
                AddNoLightingPropertyRecurse(child);
        }
    }
}
}   // namespace ns_BSShaderUtil_AddNoLightingPropertyRecurse

// @f4 0x142c09160
// src: PC_PDB_2019 0x142b4b7e0: fDefaultFOV. One definition, two functions: its dynamic initializer 0x142b4b7e0 and its atexit
// destructor 0x142c09160.
SettingT<INISettingCollection> fDefaultFOV("fDefaultFOV:Display", 80.0f);
