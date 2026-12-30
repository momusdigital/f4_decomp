// Functions of bsshader/ShadowSceneNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <utility>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "types/BSLight.h"
#include "types/BSFogProperty.h"
#include "types/BSShadowLight.h"
#include "types/NiNode.h"
#include "shared/NiColor.h"
#include "types/BSBitFieldHeapAllocator.h"
#include "types/BSOcclusionPlane.h"
#include "types/BSOcclusionShape.h"

// @f4 0x14280ebb0  bsshader/ShadowSceneNode.cpp:286
namespace ns_ShadowSceneNode_dtor {
class BSShadowDirectionalLight : public BSLight {};
class NiTexture : public NiRefObject {};
namespace BSDeferredDecal { class BSDFDecal : public NiRefObject {}; }
template<class T, class A = BSTArrayHeapAllocator> class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray();
    void Clear() {
        T *entries = static_cast<T *>(data);
        if (entries) {
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                entries[i].~T();
            Deallocate();
            size = 0;
        }
    }
};
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self);
template<> inline BSTArray<BSShadowLight *>::~BSTArray() {
    Clear();
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
class ShadowSceneNode : public NiNode {
public:
    char visibleLightCounts[0x18];
    BSTArray<NiPointer<BSLight> > lLightList, lShadowLightList, lAmbientLightList, lLightQueueAdd, lLightQueueRemove;
    BSSpinLock SSNLightQueueCrit;
    BSTArray<NiPointer<BSDeferredDecal::BSDFDecal> > DecalList;
    unsigned __int64 DecalListLock;
    BSLight *pSunLight, *pCloudSunLight;
    BSShadowDirectionalLight *pSunShadowLight;
    BSLight *pLocalSunLight;
    float AverageLightPos[3];
    unsigned char cSceneGraphIndex;
    char lightSettings[11];
    NiPointer<BSFogProperty> spFog;
    class BSPortalGraph *pBSPortalGraph;
    BSTArray<BSShadowLight *> lShadowLightAccum;
    char lightingState[0x320 - 0x258];
    NiPointer<NiTexture> spWetnessEnvMap;
    float fWindMagnitude;
    virtual ~ShadowSceneNode();
};
extern ShadowSceneNode *BSShaderManager_St[];
extern void BSShaderManager_SetShadowSceneNode(int aiIndex, ShadowSceneNode *apSSN);
extern void ShadowSceneNode_RemoveAllLights(ShadowSceneNode *self);

// src: PC_PDB_2019 0x14280ebb0
ShadowSceneNode::~ShadowSceneNode() {
    if (BSShaderManager_St[cSceneGraphIndex] == this)
        BSShaderManager_SetShadowSceneNode(cSceneGraphIndex, 0);
    ShadowSceneNode_RemoveAllLights(this);
    delete pSunLight;
    delete pSunShadowLight;
    lLightQueueAdd.Clear();
    lLightQueueRemove.Clear();
    pBSPortalGraph = 0;
}
}   // namespace ns_ShadowSceneNode_dtor

// @f4 0x142811840  bsshader/ShadowSceneNode.cpp:2565
namespace ns_ShadowSceneNode_GetLuminanceAtPoint {
union AlignedPoint {
    NiPoint3 point;
    __m128 packed;
};


class NiLight {
public:
    char avObject[0x120];
    NiColor m_kAmb, m_kDiff, m_kSpec;
    float m_fDimmer;
};

class BSLight : public NiRefObject {
public:
    char shapeAndBounds[0xa8];
    NiLight *spLight;
    float GetLuminanceAtPoint(const NiPoint3 &apPoint, NiLight *apIgnore);
};

struct LightArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase storage;

    struct IteratorBase { ~IteratorBase() {} };
    struct Iterator : IteratorBase {
        BSLight **current;
        Iterator(BSLight **slot) : current(slot) {}
        BSLight *operator*() const { return *current; }
        Iterator &operator++() { ++current; return *this; }
        bool operator!=(const Iterator &other) const { return current != other.current; }
    };
    BSLight **data() const { return static_cast<BSLight **>(allocator.data); }
    Iterator begin() const { return Iterator(!storage.size ? 0 : data()); }
    Iterator end() const { return Iterator(!storage.size ? 0 : data() + storage.size); }
};

template<class Allocator>
class BSBitField {
public:
    Allocator *allocator;
    union { unsigned local; unsigned *words; };
    unsigned size;

    bool test(unsigned bit) const {
        unsigned group = bit >> 5;
        unsigned word = group < size ? (size == 1 ? local : words[group]) : 0;
        return (word & (1u << (bit & 31))) != 0;
    }
};

class ShadowSceneNode {
public:
    char nodeAndVisibility[0x158];
    LightArray lLightList, lShadowLightList;
    char queuesAndDecals[0x70];
    BSLight *pSunLight, *pCloudSunLight, *pSunShadowLight, *pLocalSunLight;

    float GetLuminanceAtPoint(NiPoint3, int &, float &, float &, NiLight *, const BSBitField<BSBitFieldHeapAllocator> *);
};

extern NiTransform BSShaderManager_St_LocalDirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x, BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
extern void *BSShaderManager_St_spClipVolumeGeom_m_pObject;
extern const NiPoint3 NiPoint3_UNIT_Y;

// src: PC_PDB_2019 0x142811840
float ShadowSceneNode::GetLuminanceAtPoint(NiPoint3 apPoint, int &inumberlights,
    float &afAmbientLum, float &afDirectionalLum, NiLight *apIgnore,
    const BSBitField<BSBitFieldHeapAllocator> *apShadowLightMask)
{
    float total = 0;
    for (BSLight *light : lLightList) {
        if (light) {
            light->IncRefCount();
            total += light->GetLuminanceAtPoint(apPoint, apIgnore);
            if (total > 0)
                ++inumberlights;
            light->DecRefCount();
        }
    }

    unsigned index = 0;
    for (BSLight *light : lShadowLightList) {
        if (light)
            light->IncRefCount();
        if (light && (!apShadowLightMask || apShadowLightMask->test(index))) {
            total += light->GetLuminanceAtPoint(apPoint, apIgnore);
            if (total > 0)
                ++inumberlights;
        }
        ++index;
        if (light)
            light->DecRefCount();
    }

    const NiPoint3 axis = NiPoint3_UNIT_Y;
    const NiTransform &transform = BSShaderManager_St_spClipVolumeGeom_m_pObject && pLocalSunLight ? BSShaderManager_St_LocalDirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x : BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
    BSLight *sun = BSShaderManager_St_spClipVolumeGeom_m_pObject && pLocalSunLight ? pLocalSunLight : pSunLight;
    __m128 scale = _mm_set1_ps(transform.m_fScale);
    AlignedPoint offset;
    offset.point.x = transform.m_Translate.x;
    offset.point.y = transform.m_Translate.y;
    offset.point.z = transform.m_Translate.z;
    AlignedPoint rotated;
    rotated.packed.m128_f32[0] =
        transform.m_Rotate.m_pEntry[0].m_pt[0] * axis.x +
        transform.m_Rotate.m_pEntry[1].m_pt[0] * axis.y +
        transform.m_Rotate.m_pEntry[2].m_pt[0] * axis.z;
    rotated.packed.m128_f32[1] =
        transform.m_Rotate.m_pEntry[0].m_pt[1] * axis.x +
        transform.m_Rotate.m_pEntry[1].m_pt[1] * axis.y +
        transform.m_Rotate.m_pEntry[2].m_pt[1] * axis.z;
    rotated.packed.m128_f32[2] =
        transform.m_Rotate.m_pEntry[0].m_pt[2] * axis.x +
        transform.m_Rotate.m_pEntry[1].m_pt[2] * axis.y +
        transform.m_Rotate.m_pEntry[2].m_pt[2] * axis.z;
    offset.packed = _mm_add_ps(offset.packed, _mm_mul_ps(rotated.packed, scale));
    const NiPoint3 &dir = offset.point;
    afAmbientLum = (dir.x + dir.y + dir.z) * (1.0f / 3.0f);
    if (sun) {
        float intensity = pSunLight->spLight->m_fDimmer;
        NiColor color = sun->spLight->m_kDiff;
        color.r *= intensity;
        color.g *= intensity;
        color.b *= intensity;
        afDirectionalLum = (color.r + color.g + color.b) * (1.0f / 3.0f);
    } else {
        afDirectionalLum = 0;
    }
    return total;
}
}   // namespace ns_ShadowSceneNode_GetLuminanceAtPoint

// @f4 0x142811e30  bsshader/ShadowSceneNode.cpp:2939
namespace ns_ShadowSceneNode_UpdateRoomAndPortalVisibility {
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    __forceinline MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    __forceinline ~MemoryContext() { etMemContextS = previous; }
};

struct ScrapFunctor {
    const void* const* vtable;
    void* allocator;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    void Deallocate();
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);

template <class T>
struct BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
    __forceinline BSScrapArray() {
        allocator = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    __forceinline ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    __forceinline T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    __forceinline void Add(const T& value) {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            T* slot = &static_cast<T*>(data)[index];
            if (slot)
                *slot = value;
        }
    }
    __forceinline void Push(const T& value) {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        if (index != 0xffffffff) {
            T* slot = &static_cast<T*>(data)[index];
            if (slot)
                *slot = value;
        }
    }
    __forceinline void PushDefault() {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
#ifdef __clang__
        // AddUninitialized can allocate the first buffer or move an existing one.
        const uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        if (index != 0xffffffff)
            static_cast<T*>(data)[index] = 0;
#else
        T* slot = &static_cast<T*>(data)[AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T))];
        if (slot)
            *slot = 0;
#endif
    }
    __forceinline void RemoveFirst() {
        if (size == 1) {
            size = 0;
        } else {
            MoveItems(data, 0, 1, size - 1, sizeof(T));
            --size;
        }
    }
};

template <class T>
struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
struct NiTPointerList {
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned m_uiCount;
    bool IsEmpty() const { return m_uiCount == 0; }
    NiTListItem<T>* GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListItem<T>*& pos) const {
        T& element = pos->m_element;
        pos = pos->m_pkNext;
        return element;
    }
};

class NiCamera;
class NiFrustumPlanes;
class BSMultiBoundRoom;
class BSPortal;
class BSCompoundFrustum;
class BSPortalGraphEntry;

extern void BSCompoundFrustum_SetCamera(BSCompoundFrustum* self, const NiCamera* apCamera);
extern void BSCompoundFrustum_AddOcclusionShapeIfBaseVisible(BSCompoundFrustum* self, BSOcclusionShape* apShape, const NiFrustumPlanes& aViewPlanes, bool& abAddIntersection);
extern void BSCompoundFrustum_EndGroup(BSCompoundFrustum* self);
extern BSCompoundFrustum* BSCompoundFrustum_Allocate();
extern void BSPortalGraphEntry_AddVisibilityToMap(BSPortalGraphEntry* self, void* apSpace, BSCompoundFrustum* apCompoundFrustum);
extern void BSPortalGraphEntry_AddRoomToAccumList(BSPortalGraphEntry* self, BSMultiBoundRoom* apRoom);
extern BSCompoundFrustum* BSPortalGraphEntry_GetVisibilityFromMap(const BSPortalGraphEntry* self, const void* apSpace);
extern void BSCompoundFrustum_PrethreadOpList(BSCompoundFrustum* self);
extern bool BSCompoundFrustum_ProcessPlane(BSCompoundFrustum* self, BSOcclusionPlane* apPlane);
extern void BSCompoundFrustum_MakeIntoUnion(BSCompoundFrustum* self);
extern void BSCompoundFrustum_StartGroupIntersection(BSCompoundFrustum* self);
extern void BSCompoundFrustum_AddCompoundFrustum(BSCompoundFrustum* self, BSCompoundFrustum* apFrustum);
extern void BSCompoundFrustum_AddPortal(BSCompoundFrustum* self, BSPortal* apPortal, bool);
extern void BSCompoundFrustum_AddOcclusionShapeIfVisible(BSCompoundFrustum* self, BSOcclusionShape* apShape, BSCompoundFrustum* apCompoundFrustum);
extern void BSCompoundFrustum_Reset(BSCompoundFrustum* self);
extern void BSCompoundFrustum_BuildForPortal(BSCompoundFrustum* self, BSCompoundFrustum* apExistingFrustum, BSPortal* apPortal);

class BSCompoundFrustum {
public:
    char pad00[0xc4];
    int iFreeOp;
    int padC8;
    bool bPrethreaded;
};

extern BSCompoundFrustum kTempFrustum;

class BSPortalGraphEntry {
public:
    char pad00[0x68];
    BSCompoundFrustum QBCompoundFrustum;
    bool bExteriorVisible;
};

class BSPortalGraph {
public:
    char pad00[0x10];
    NiTPointerList<BSOcclusionShape*> QOccluderList;
    NiTPointerList<BSPortal*> QPortalList;
};

class BSPortalSharedNode;
class BSPortal {
public:
    char pad00[0x108];
    bool bVertexInside[4];
    char pad10c[0x130 - 0x10c];
    BSMultiBoundRoom* pRooms[2];
    BSPortalSharedNode* pKey;
    __forceinline bool AllOutside() const {
        return ((((((bVertexInside[3] == 0) << 1) | (bVertexInside[2] == 0)) << 1 | (bVertexInside[1] == 0)) << 1) |
                (bVertexInside[0] == 0)) == 0xf;
    }
};

class BSMultiBoundRoom {
public:
    char pad00[0x150];
    NiTPointerList<BSPortal*> PortalList;
    NiTPointerList<BSOcclusionShape*> OccluderList;
};

class NiVisibleArray;
class BSCullingProcess {
public:
    virtual void GetRTTI();
    virtual void v01();
    virtual void v02();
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
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void AppendVirtual();
    virtual void AppendNonAccum();
    virtual void v1d();
    virtual bool TestBaseVisibility(BSPortal* apPortal);
    void* pad08;
    NiVisibleArray* pad10;
    NiCamera* m_pkCamera;
    char pad20[0x150 - 0x20];
    BSPortalGraphEntry* pPortalGraphEntry;
};

class ShadowSceneNode {
public:
    char pad00[0x238];
    BSPortalGraph* pBSPortalGraph;
    void UpdateRoomAndPortalVisibility(BSMultiBoundRoom* apRoom, BSCullingProcess* apCullProc, const NiFrustumPlanes& apPlanes, bool abFirstRoom, bool abSimple);
};

// src: PC_PDB_2019 0x142811e30
void ShadowSceneNode::UpdateRoomAndPortalVisibility(BSMultiBoundRoom* apRoom, BSCullingProcess* apCullProc, const NiFrustumPlanes& apPlanes, bool abFirstRoom, bool abSimple)
{
    MemoryContext context(30);
    BSScrapArray<BSPortal*> lportalStack;
    BSScrapArray<BSMultiBoundRoom*> lroomQueue;
    NiCamera* pCamera = apCullProc->m_pkCamera;
    BSPortalGraphEntry* pEntry = apCullProc->pPortalGraphEntry;
    if (abFirstRoom)
        pEntry->bExteriorVisible = false;
    BSCompoundFrustum* pExterior = &pEntry->QBCompoundFrustum;
    BSCompoundFrustum_SetCamera(pExterior, pCamera);
    bool& bfirstocc = abFirstRoom;
    if (!apRoom) {
        if (!abSimple) {
            BSPortalGraph* pGraph = pBSPortalGraph;
            if (!pGraph->QOccluderList.IsEmpty()) {
                bfirstocc = true;
                NiTListItem<BSOcclusionShape*>* pos = pGraph->QOccluderList.GetHeadPos();
                while (pos) {
                    BSOcclusionShape* pShape = pGraph->QOccluderList.GetNext(pos);
                    if (pShape)
                        BSCompoundFrustum_AddOcclusionShapeIfBaseVisible(pExterior, pShape, apPlanes, bfirstocc);
                }
                if (!bfirstocc)
                    BSCompoundFrustum_EndGroup(pExterior);
            }
        }
        lroomQueue.PushDefault();
    } else {
        BSCompoundFrustum* pFrustum = BSCompoundFrustum_Allocate();
        BSCompoundFrustum_SetCamera(pFrustum, pCamera);
        bfirstocc = true;
        if (!abSimple && !apRoom->OccluderList.IsEmpty()) {
            NiTListItem<BSOcclusionShape*>* pos = apRoom->OccluderList.GetHeadPos();
            while (pos) {
                BSOcclusionShape* pShape = apRoom->OccluderList.GetNext(pos);
                if (pShape)
                    BSCompoundFrustum_AddOcclusionShapeIfBaseVisible(pFrustum, pShape, apPlanes, bfirstocc);
            }
            if (!bfirstocc)
                BSCompoundFrustum_EndGroup(pFrustum);
        }
        BSPortalGraphEntry_AddVisibilityToMap(pEntry, apRoom, pFrustum);
        lroomQueue.Push(apRoom);
    }
    while (lroomQueue.size) {
        BSMultiBoundRoom* pRoom = lroomQueue[0];
        lroomQueue.RemoveFirst();
        NiTPointerList<BSPortal*>* pPortals;
        BSCompoundFrustum* pRoomFrustum;
        if (pRoom) {
            BSPortalGraphEntry_AddRoomToAccumList(pEntry, pRoom);
            pPortals = &pRoom->PortalList;
            pRoomFrustum = BSPortalGraphEntry_GetVisibilityFromMap(pEntry, pRoom);
        } else {
            pEntry->bExteriorVisible = true;
            pRoomFrustum = pExterior;
            pPortals = &pBSPortalGraph->QPortalList;
        }
        BSCompoundFrustum_PrethreadOpList(pRoomFrustum);
        NiTListItem<BSPortal*>* portalPos = pPortals->GetHeadPos();
        while (portalPos) {
            BSPortal* pPortal = pPortals->GetNext(portalPos);
            if (!pPortal)
                continue;
            if (BSPortalGraphEntry_GetVisibilityFromMap(pEntry, pPortal->pKey))
                continue;
            if (!pRoomFrustum->bPrethreaded && !apCullProc->TestBaseVisibility(pPortal))
                continue;
            if (!abSimple && !BSCompoundFrustum_ProcessPlane(pRoomFrustum, (BSOcclusionPlane*)pPortal))
                continue;
            BSMultiBoundRoom* pOther = pPortal->pRooms[0];
            if (pOther == pRoom) {
                pOther = pPortal->pRooms[1];
                if (pOther == pRoom)
                    continue;
            }
            if (pOther != apRoom) {
                lroomQueue.Add(pOther);
                if (abSimple) {
                    if (pOther && !BSPortalGraphEntry_GetVisibilityFromMap(pEntry, pOther))
                        BSPortalGraphEntry_AddVisibilityToMap(pEntry, pOther, BSCompoundFrustum_Allocate());
                } else if (pOther) {
                    BSCompoundFrustum* pFrustum = BSPortalGraphEntry_GetVisibilityFromMap(pEntry, pOther);
                    if (pFrustum && pFrustum->iFreeOp) {
                        BSCompoundFrustum_MakeIntoUnion(pFrustum);
                        if (pRoomFrustum->iFreeOp || !pOther->OccluderList.IsEmpty()) {
                            BSCompoundFrustum_StartGroupIntersection(pFrustum);
                            if (pRoomFrustum->iFreeOp)
                                BSCompoundFrustum_AddCompoundFrustum(pFrustum, pRoomFrustum);
                        }
                        BSCompoundFrustum_AddPortal(pFrustum, pPortal, false);
                        NiTListItem<BSOcclusionShape*>* pos = pOther->OccluderList.GetHeadPos();
                        while (pos)
                            BSCompoundFrustum_AddOcclusionShapeIfVisible(pFrustum, pOther->OccluderList.GetNext(pos), pRoomFrustum);
                        BSCompoundFrustum_EndGroup(pFrustum);
                        if (pRoomFrustum->iFreeOp || !pOther->OccluderList.IsEmpty())
                            BSCompoundFrustum_EndGroup(pFrustum);
                    } else {
                        if (!pFrustum)
                            pFrustum = BSCompoundFrustum_Allocate();
                        BSCompoundFrustum_SetCamera(pFrustum, pCamera);
                        BSCompoundFrustum* pSavedFrustum = pRoomFrustum;
                        if (pRoomFrustum->iFreeOp > 25)
                            pRoomFrustum = 0;
                        if ((pRoomFrustum && pRoomFrustum->iFreeOp) || !pOther->OccluderList.IsEmpty()) {
                            BSCompoundFrustum_StartGroupIntersection(pFrustum);
                            if (pRoomFrustum && pRoomFrustum->iFreeOp) {
                                BSCompoundFrustum_Reset(&kTempFrustum);
                                BSCompoundFrustum_BuildForPortal(&kTempFrustum, pRoomFrustum, pPortal);
                                BSCompoundFrustum_AddCompoundFrustum(pFrustum, &kTempFrustum);
                            }
                        }
                        BSCompoundFrustum_AddPortal(pFrustum, pPortal, false);
                        NiTListItem<BSOcclusionShape*>* pos = pOther->OccluderList.GetHeadPos();
                        while (pos)
                            BSCompoundFrustum_AddOcclusionShapeIfVisible(pFrustum, pOther->OccluderList.GetNext(pos), pRoomFrustum);
                        if ((pRoomFrustum && pRoomFrustum->iFreeOp) || !pOther->OccluderList.IsEmpty()) {
                            if (pFrustum->iFreeOp == 1)
                                BSCompoundFrustum_SetCamera(pFrustum, pCamera);
                            else
                                BSCompoundFrustum_EndGroup(pFrustum);
                        }
                        if (!pRoomFrustum || pRoomFrustum->bPrethreaded || (!pRoomFrustum->iFreeOp && pPortal->AllOutside()))
                            pFrustum->bPrethreaded = true;
                        pRoomFrustum = pSavedFrustum;
                        if (!BSPortalGraphEntry_GetVisibilityFromMap(pEntry, pOther))
                            BSPortalGraphEntry_AddVisibilityToMap(pEntry, pOther, pFrustum);
                    }
                } else {
                    BSPortalGraph* pGraph = pBSPortalGraph;
                    if (!pExterior->iFreeOp) {
                        if (pRoomFrustum->iFreeOp || !pGraph->QOccluderList.IsEmpty()) {
                            BSCompoundFrustum_StartGroupIntersection(pExterior);
                            if (pRoomFrustum->iFreeOp) {
                                BSCompoundFrustum_Reset(&kTempFrustum);
                                BSCompoundFrustum_BuildForPortal(&kTempFrustum, pRoomFrustum, pPortal);
                                BSCompoundFrustum_AddCompoundFrustum(pExterior, &kTempFrustum);
                            }
                        }
                        BSCompoundFrustum_AddPortal(pExterior, pPortal, false);
                        NiTListItem<BSOcclusionShape*>* pos = pGraph->QOccluderList.GetHeadPos();
                        while (pos)
                            BSCompoundFrustum_AddOcclusionShapeIfVisible(pExterior, pGraph->QOccluderList.GetNext(pos), pRoomFrustum);
                        if (pRoomFrustum->iFreeOp || !pGraph->QOccluderList.IsEmpty())
                            BSCompoundFrustum_EndGroup(pExterior);
                        if (!pRoomFrustum->iFreeOp && pPortal->AllOutside())
                            pExterior->bPrethreaded = true;
                    } else {
                        BSCompoundFrustum_MakeIntoUnion(pExterior);
                        if (pRoomFrustum->iFreeOp || !pGraph->QOccluderList.IsEmpty()) {
                            BSCompoundFrustum_StartGroupIntersection(pExterior);
                            if (pRoomFrustum->iFreeOp)
                                BSCompoundFrustum_AddCompoundFrustum(pExterior, pRoomFrustum);
                        }
                        BSCompoundFrustum_AddPortal(pExterior, pPortal, false);
                        NiTListItem<BSOcclusionShape*>* pos = pGraph->QOccluderList.GetHeadPos();
                        while (pos)
                            BSCompoundFrustum_AddOcclusionShapeIfVisible(pExterior, pGraph->QOccluderList.GetNext(pos), pRoomFrustum);
                        BSCompoundFrustum_EndGroup(pExterior);
                        if (pRoomFrustum->iFreeOp || !pGraph->QOccluderList.IsEmpty())
                            BSCompoundFrustum_EndGroup(pExterior);
                    }
                }
            }
            BSPortalGraphEntry_AddVisibilityToMap(pEntry, pPortal->pKey, BSCompoundFrustum_Allocate());
        }
    }
}
}   // namespace ns_ShadowSceneNode_UpdateRoomAndPortalVisibility
