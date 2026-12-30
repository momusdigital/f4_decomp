// src: PC_PDB_2019 0x14040a860
#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "OBJ_REFR.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern const float real_41200000;
extern const __declspec(align(16)) float xmm_0000000000000000000000003f800000[4];
extern const float real_3f800000;
extern float fBS2HkScaleSC_TESObjectREFR;
extern const hkSimdFloat32 xmm_3a83126f3a83126f3a83126f3a83126f;
extern const hkVector4f xmm_000000003c23d70a3c23d70a3c23d70a;
extern const hkTransformf g_vectorfConstants_29_m128_f32_0;
extern void* BSXFlags_TagS;
extern __declspec(thread) int etMemContextS;
struct Record;
void* GetOptionalEmbeddedMember(Record* record);
void* AllocateDefaultAlignedBytes(size_t size);
void ProcessForwardableRequest(void* target, void* request);
class BSTextureSet;
class NiNode;
class bhkWorld;
struct BSXFlags
{
    bool pad_00[0x18];
    uint32_t flags;
};
class NiAVObject;
extern "C" BSXFlags* NiObjectNET_GetOrCreateExtraData_lambda_be24b7a4(NiAVObject* object, void* key, uint8_t* created);
class NiUpdateData;
class NiAVObject : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void vf_02();
    virtual NiNode* IsNode();
    void Update(NiUpdateData& arData);
    NiNode* m_parent;
    NiTimeController* m_name;
    NiExtraDataContainer* m_controllers;
    NiNode* m_extra;
    NiTransform m_local;
};
class NiNode : public NiAVObject
{
public:
    // src: PC_PDB_2019, inferred slot 62
    inline void DetachChildAt(int32_t index, NiPointer<NiAVObject>& outChild) {
        typedef void (*Detach)(NiNode*,unsigned int,NiPointer<NiAVObject>&);
        (*reinterpret_cast<Detach**>(this))[62](this,index,outChild);
    }
};
class NiCamera;
class NiUpdateData
{
public:
    // Q14: SSE zero value used so the constructor emits unhoisted xorps; movss instead of an integer zero store, matching the game
    NiUpdateData() : fTime(_mm_cvtss_f32(_mm_xor_ps(_mm_setzero_ps(), _mm_setzero_ps()))), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
    float fTime;
    NiCamera* pCamera;
    unsigned int uiFlags;
    unsigned int uiRenderObjects;
    unsigned int uiFadeNodeDepth;
};
class NiColor {
public:
    NiColor(float rr, float gg, float bb) : r(rr),g(gg),b(bb) {}
    float r,g,b;
};
namespace BSProceduralGeometry
{
namespace BendableSpline
{
struct GenerationParams
{
    GenerationParams()
        : m_start(NiPoint3(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z)),
          m_end(NiPoint3(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z)),
          m_bEndDetached(false),
          Color(0.1f,0.1f,0.1f)
    {
        m_fThickness = real_41200000;
        // Q14: the zero length and the four-float block are stored through SSE values, as the game does
        _mm_store_ss(&m_fSegmentLength, _mm_setzero_ps());
        _mm_store_ps(&m_fSegmentLengthMult, _mm_load_ps(xmm_0000000000000000000000003f800000));
        m_fNumTiles = real_3f800000;
        usNumSlices = 4;
        ucBendAxis = 0xff;
        bScaleTextureCoords = true;
    }
    NiPoint3 m_start;
    NiPoint3 m_end;
    float m_fThickness;
    float m_fSegmentLength;
    float m_fSegmentLengthMult;
    float m_fSlack;
    float m_fFlexibility;
    float m_fWindSensibility;
    bool m_bEndDetached;
    float m_fNumTiles;
    NiColor Color;
    unsigned short usNumSlices;
    unsigned char ucBendAxis;
    bool bScaleTextureCoords;
};
static_assert(sizeof(GenerationParams)==72,"spline");
void CreateInstance(NiNode* node, const GenerationParams& params, BSTextureSet* textureSet, bool flag1, bool flag2);
void GetMidpoint(const GenerationParams& params, NiPoint3& outMidpoint);
}
}
class bhkWorld
{
public:
    static bool RemoveObjects(NiAVObject* object, bool recurse, bool immediate);
};
class hknpShape : public hkReferencedObject
{
};
class hknpCapsuleShape : public hknpShape
{
public:
    static hknpCapsuleShape* createCapsuleShape(const hkVector4f& a, const hkVector4f& b, float radius);
};
__declspec(align(16)) struct hknpShapeInstance
{
    // Q14: HK_FORCE_INLINE as the Havok SDK declares the shape-instance constructor
    __forceinline hknpShapeInstance()
        : m_transform(g_vectorfConstants_29_m128_f32_0)
        , m_scale(hkVector4f::getConstant<HK_QUADREAL_1>())
        , m_shape(0)
        , m_shapeTagAndDestruction(0xffffffff)
    {
        m_transform.getColumn(0).setInt24W(0x40);
        hkString::memSet(m_padding, 0, sizeof(m_padding));
    }
    void setShape(const hknpShape* shape);
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    uint32_t m_shapeTagAndDestruction;
    uint8_t m_padding[0x1e];
};
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    // Q14: HK_FORCE_INLINE as the Havok SDK declares hkLocalArray's members
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = hkAllocateStack<T>(capacity, "hkLocalArray");
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
        {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }
protected:
    T* m_localMemory;
    int m_initialCapacity;
};
struct hknpCompoundShapeCinfo
{
    hknpCompoundShapeCinfo();
    const hknpShapeInstance* m_instances;
    int m_numInstances;
    int m_capacity;
    hkBool m_isMutable;
    const void* m_massConfig;
    void* m_instanceIdsOut;
};
class hknpDynamicCompoundShape : public hknpShape
{
public:
    hknpDynamicCompoundShape(const hknpCompoundShapeCinfo& cinfo);
    uint8_t pad_10[0xc0];
    hknpDynamicCompoundShape& operator=(const hknpDynamicCompoundShape& rhs_) { hknpShape::operator=(rhs_); memcpy(pad_10, rhs_.pad_10, sizeof(pad_10)); return *this; }
};
struct hknpMaterial
{
    hknpMaterial();
    void synchronizeFlags();
    uint8_t pad_00[0x10];
    uint8_t m_triggerType;
    uint8_t pad_11[0x3f];
};
struct hknpMaterialId
{
    explicit hknpMaterialId(uint16_t value) : m_value(value) {}
    uint16_t m_value;
};
struct hknpBodyCinfo
{
    hknpBodyCinfo();
    const hknpShape* m_shape;
    uint32_t m_reservedBodyId;
    uint32_t m_motionId;
    int16_t m_qualityId;
    hknpMaterialId m_materialId;
    uint32_t m_collisionFilterInfo;
    hkFlags<uint32_t, uint32_t> m_flags;
    uint8_t pad_1c[0x44];
};
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    hknpPhysicsSystemData();
    hkArray<hknpMaterial> m_materials;
    uint8_t pad_20[0x20];
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    uint8_t pad_50[0x10];
    hkArray<hkRefPtr<const hkReferencedObject> > m_referencedObjects;
    void* m_name;
};
class bhkPhysicsSystem
{
public:
    static void* operator new(size_t size)
    {
        return AllocateDefaultAlignedBytes(size);
    }
    static void operator delete(void*) {}
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    uint8_t pad_00[0x28];
};
class bhkNPCollisionObject
{
public:
    static void* operator new(size_t size)
    {
        return AllocateDefaultAlignedBytes(size);
    }
    static void operator delete(void*) {}
    bhkNPCollisionObject(unsigned int flags, bhkPhysicsSystem& system);
    void* vftable;
    inline void SetSceneObject(NiAVObject* obj) {
        typedef void (*SetScene)(bhkNPCollisionObject*,NiAVObject*);
        reinterpret_cast<SetScene*>(vftable)[40](this,obj);
    }
    inline void AddToWorld(bhkWorld* world) {
        typedef void (*Add)(bhkNPCollisionObject*,bhkWorld*);
        reinterpret_cast<Add*>(vftable)[46](this,world);
    }
    uint8_t pad_08[0x28];
};
class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};
class TESBoundObject
{
public:
    uint8_t pad_00[0x1a];
    uint8_t m_formType;
    uint8_t pad_1b[0x69];
    Record* m_pTextureSet;
};
// Q14: own scope object for the thread's memory-pool tag
struct AllocationTagScope
{
    int m_previousTag;
    inline AllocationTagScope(int tag)
    {
        m_previousTag = etMemContextS;
        etMemContextS = tag;
    }
    inline ~AllocationTagScope()
    {
        etMemContextS = m_previousTag;
    }
};
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    void RebuildBendableSpline(bool abCreatePhysics, NiAVObject* apObj);
    uint8_t pad_08[0xb0];
    TESObjectCELL* pParentCell;  // 0xb8
    OBJ_REFR data;               // 0xc0
};
// The shared TESObjectREFR declaration lacks the two spline members and Get3D.
void TESObjectREFR_GetSplineGenerationParams(TESObjectREFR* ref, BSProceduralGeometry::BendableSpline::GenerationParams& params);
// Q14: own accessor for the reference's 3D (virtual slot 140)
static inline NiAVObject* Get3D(TESObjectREFR* ref) {
    typedef NiAVObject* (*Lookup)(TESObjectREFR*);
    return (*reinterpret_cast<Lookup**>(ref))[140](ref);
}
// Q14: own helper, scales an engine point into a Havok vector with a zero w
static inline void SetScaledVector(hkVector4f& outVec, const NiPoint3& pt)
{
    outVec(0) = pt.x * fBS2HkScaleSC_TESObjectREFR;
    outVec(1) = pt.y * fBS2HkScaleSC_TESObjectREFR;
    outVec(2) = pt.z * fBS2HkScaleSC_TESObjectREFR;
    outVec(3) = 0.0f;
}
static_assert(sizeof(hknpShapeInstance)==128 && sizeof(hknpCompoundShapeCinfo)==40,"shape");
static_assert(sizeof(hknpDynamicCompoundShape)==208 && sizeof(hknpPhysicsSystemData)==120,"system");
static_assert(sizeof(bhkPhysicsSystem)==40 && sizeof(bhkNPCollisionObject)==48,"bhk");
static_assert(sizeof(hknpMaterial)==80 && sizeof(hknpBodyCinfo)==96,"body");
// src: PC_PDB_2019 0x14040a860
void TESObjectREFR::RebuildBendableSpline(bool abCreatePhysics, NiAVObject* apObj)
{
    TESBoundObject* pBase = data.pObjectReference;
    // Q14: inverted byte-cast guard kept as written for the exact branch layout
    if (!(uint8_t)((!pBase || pBase->m_formType != 0x35))) {
      BSProceduralGeometry::BendableSpline::GenerationParams params;
      TESObjectREFR_GetSplineGenerationParams(this, params);
      if (apObj == 0)
      {
          apObj = Get3D(this);
      }
      if (!apObj || params.m_start == params.m_end)
      {
          return;
      }
      NiNode* pNode = apObj->IsNode();
      if (!pNode)
      {
      } else {
        NiPointer<NiAVObject> spobj;
        pNode->DetachChildAt(0, spobj);
        spobj = 0;
        BSTextureSet* pTexSet = pBase->m_pTextureSet
            ? static_cast<BSTextureSet*>(GetOptionalEmbeddedMember(pBase->m_pTextureSet))
            : 0;
        BSProceduralGeometry::BendableSpline::CreateInstance(pNode, params, pTexSet, false, false);
        pNode->m_local.m_Translate = data.Location;
        if (abCreatePhysics)
        {
            bhkWorld::RemoveObjects(apObj, true, true);
            hkVector4f start;
            hkVector4f midpointHK;
            hkVector4f end;
            SetScaledVector(start, params.m_start);
            SetScaledVector(end, params.m_end);
            if (start.allEqual<3>(end, xmm_3a83126f3a83126f3a83126f3a83126f))
            {
                start.add(xmm_000000003c23d70a3c23d70a3c23d70a);
            }
            NiPoint3 midpoint;
            BSProceduralGeometry::BendableSpline::GetMidpoint(params, midpoint);
            SetScaledVector(midpointHK, midpoint);
            // Q14: SSE zero stored to vMid.w (distinct from _mm_xor_ps in NiUpdateData) to emit the game's unhoisted xorps; movss without CSE
            midpointHK(3) = _mm_cvtss_f32(_mm_set1_ps(0.0f));
            hknpCapsuleShape* pCap1;
            pCap1 = hknpCapsuleShape::createCapsuleShape(start, midpointHK, (params.m_fThickness + params.m_fSlack) * fBS2HkScaleSC_TESObjectREFR);
            hknpCapsuleShape* pCap2 = hknpCapsuleShape::createCapsuleShape(midpointHK, end, (params.m_fSlack + params.m_fThickness) * fBS2HkScaleSC_TESObjectREFR);
            hkLocalArray<hknpShapeInstance> shapeInstanceA(2);
            shapeInstanceA.expandOne().setShape(pCap1);
            pCap1->removeReference();
            shapeInstanceA.expandOne().setShape(pCap2);
            pCap2->removeReference();
            hknpCompoundShapeCinfo csInfo;
            csInfo.m_instances = shapeInstanceA.begin();
            csInfo.m_numInstances = shapeInstanceA.getSize();
            csInfo.m_capacity = shapeInstanceA.getSize();
            hknpDynamicCompoundShape* pCompound = new hknpDynamicCompoundShape(csInfo);
            hknpPhysicsSystemData* pSystemData = new hknpPhysicsSystemData();
            hknpBodyCinfo& bodyInfo = pSystemData->m_bodyCinfos.expandOne();
            bodyInfo.m_collisionFilterInfo = 0x30001;
            bodyInfo.m_motionId = 0x7fffffff;
            bodyInfo.m_shape = pCompound;
            bodyInfo.m_materialId = hknpMaterialId(static_cast<uint16_t>(pSystemData->m_materials.getSize()));
            bodyInfo.m_flags.orWith(0x100);
            hknpMaterial& mat = pSystemData->m_materials.expandOne();
            mat.m_triggerType = 2;
            mat.synchronizeFlags();
            pSystemData->m_referencedObjects.pushBack(hkRefPtr<const hkReferencedObject>(pCompound));
            pCompound->removeReference();
            bhkPhysicsSystem* pPhysSys = new bhkPhysicsSystem(*pSystemData);
            pSystemData->removeReference();
            uint8_t bCreated;
            (NiObjectNET_GetOrCreateExtraData_lambda_be24b7a4(apObj, &BSXFlags_TagS, &bCreated))->flags |= 2;
            {
                AllocationTagScope tagScope(0x41);
                bhkNPCollisionObject* pCollision = new bhkNPCollisionObject(0, *pPhysSys);
                pCollision->SetSceneObject(apObj);
                {
                  NiUpdateData UpdateData;
                  pNode->Update(UpdateData);
                }
                if (pParentCell)
                {
                    bhkWorld* pWorld = pParentCell->GetHavokWorld();
                    if (pWorld)
                    {
                        pCollision->AddToWorld(pWorld);
                    }
                }
            }
        }
        NiUpdateData UpdateData;
        pNode->Update(UpdateData);
      }
    } else {
        return;
    }
}
