// Functions of bsshader/BSMultiIndexTriShapeUtils in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include "shared/HandleOwner.h"
#include "shared/Member38_Object.h"
#include "shared/Scratch.h"
#include "shared/NiColorA.h"
#include "types/NiCamera.h"
#include "types/BSFadeNode.h"
#include "types/NiRTTI.h"
#include "types/BSMultiIndexTriShape.h"
#include "NiObject.h"
#include "types/NiNode.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x142841790  bsshader/BSMultiIndexTriShapeUtils.cpp:373
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSMultiIndexTriShapeUtils_ProcessMultiIndexProjection {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


class NiTransform
{
public:
    NiTransform() {}
    // Q14: explicit assignment: rotation, then the scale default, then translation and scale as one 16-byte row
    NiTransform& operator=(NiTransform const& r) { m_Rotate = r.m_Rotate; m_fScale = 1.0f; _mm_store_ps(&m_Translate.x, _mm_load_ps(&r.m_Translate.x)); return *this; }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};


class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    uint32_t uiFlags;
    uint32_t uiRenderObjects;
    uint32_t uiFadeNodeDepth;
};

class NiAVObject
{
public:
    virtual void v00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03(); virtual void v04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void UpdateControllers(); virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag(); virtual void SetAppCulled(); virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass(); virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound(); virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds(NiUpdateData& aData);
};

class NiNode : public NiAVObject {};

namespace BSVisit
{
    enum BSVisitControl { BSVISIT_CONTINUE };

    template <class T>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* apObject, T& arVisitor);
}

namespace BSMultiIndexTriShapeUtils
{
    class DoProcessMultiIndexProjection
    {
    public:
        DoProcessMultiIndexProjection(NiPoint3 const& arWorldDirection, NiTransform const& aObjectWorldTrans, NiAVObject* apRoot)
        {
            // Q14: component-wise copy of the direction
            m_WorldDirection.x = arWorldDirection.x; m_WorldDirection.y = arWorldDirection.y; m_WorldDirection.z = arWorldDirection.z;
            m_ObjectWorldTrans = aObjectWorldTrans;
            m_pRoot = apRoot;
        }

        NiPoint3 m_WorldDirection;
        NiTransform m_ObjectWorldTrans;
        NiAVObject* m_pRoot;
    };

    void ProcessMultiIndexProjection(NiNode* apNode, NiPoint3 const& arWorldDirection, NiTransform const& aObjectWorldTrans);
}

// src: PC_PDB_2019 0x142841790
void BSMultiIndexTriShapeUtils::ProcessMultiIndexProjection(NiNode* apNode, NiPoint3 const& arWorldDirection, NiTransform const& aObjectWorldTrans)
{
    NiPoint3 kDirection = -arWorldDirection; // Q14: negated before the update call
    NiUpdateData updatedata;
    apNode->UpdateTransformAndBounds(updatedata);
    DoProcessMultiIndexProjection processMultiIndexProjFunctor(kDirection, aObjectWorldTrans, apNode);
    BSVisit::TraverseScenegraphGeometries(apNode, processMultiIndexProjFunctor);
}
}   // namespace ns_BSMultiIndexTriShapeUtils_ProcessMultiIndexProjection
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142841880  bsshader/BSMultiIndexTriShapeUtils.cpp:456
namespace ns_BSMultiIndexTriShapeUtils_ProcessMultiIndexShaderProperty {
class BSMaterialObject;
extern "C" void* BSFadeNode_FindParentFadeNode(void* self);
extern "C" void BSVisit_TraverseScenegraphGeometries_DoProcessShaderProperty(void* self, void* pair);


extern "C" void BSMultiIndexTriShapeUtils_ProcessMultiIndexShaderProperty(NiNode* apNode, BSMaterialObject* apMaterial)
{
    void* res = BSFadeNode_FindParentFadeNode(apNode);
    if (res != nullptr) {
        void* processShaderPropertyFunctor[2];
        processShaderPropertyFunctor[0] = apMaterial;
        processShaderPropertyFunctor[1] = res;
        BSVisit_TraverseScenegraphGeometries_DoProcessShaderProperty(apNode, processShaderPropertyFunctor);
    }
}
}   // namespace ns_BSMultiIndexTriShapeUtils_ProcessMultiIndexShaderProperty

// @f4 0x1428418d0  bsshader/BSMultiIndexTriShapeUtils.cpp:491
void* BSVisit_TraverseScenegraphGeometries_DoClearMultiIndexData(void* object, Scratch* scratch);

// Calls BSVisit_TraverseScenegraphGeometries_DoClearMultiIndexData with a scratch output it does not read back.
void* BSMultiIndexTriShapeUtils_ClearMultiIndexData(void* object)
{
    Scratch scratch;
    return BSVisit_TraverseScenegraphGeometries_DoClearMultiIndexData(object, &scratch);
}

// @f4 0x142841930  bsshader/BSMultiIndexTriShapeUtils.cpp:35
namespace ns_BSMaterialObject_dtor {
class NiProperty {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;     // 0x08
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() throw()
    {
        T* p = m_pObject;
        if (p && AtomicDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray() throw();
    void Clear() throw()
    {
        if (data)
        {
            uint32_t n = size;
            if (n != 0)
            {
                T* e = (T*)data;
                uint64_t i = n;
                do {
                    e->~T();
                    ++e;
                    --i;
                } while (i != 0);
            }
            Deallocate();
            size = 0;
        }
    }
};

class BSMaterialObject
{
public:
    virtual ~BSMaterialObject() throw();
    char DirectionalData[0x30];         // 0x08
    BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator> PropertyA;   // 0x38
};

// src: PC_PDB_2019 0x142841930
BSMaterialObject::~BSMaterialObject() throw()
{
    PropertyA.Clear();
}
}   // namespace ns_BSMaterialObject_dtor

// @f4 0x1428419b0  bsshader/BSMultiIndexTriShapeUtils.cpp:36
class BSMaterialObject;

void BSMaterialObject_EnsureLoaded(BSMaterialObject*)
{
}

// @f4 0x1428419c0  bsshader/BSMultiIndexTriShapeUtils.cpp:242
namespace ns_BSMultiIndexTriShapeUtils_VectorToHash {
namespace BSMultiIndexTriShapeUtils {

static inline float FastFloor(float value)
{
    float whole = static_cast<float>(static_cast<int>(value));
    if (!(value - whole >= 0.0f))
        whole -= 1.0f;
    return whole;
}

// src: PC_PDB_2019 0x1428419c0
unsigned int VectorToHash(const NiPoint3& arVector, float afThreshold)
{
    float fx = arVector.x * 0.5f + 0.5f;
    float fy = arVector.y * 0.5f + 0.5f;
    float fz = arVector.z * 0.5f + 0.5f;

    unsigned int x = static_cast<unsigned int>(static_cast<int>(FastFloor(fx * 63.0f)));
    unsigned int y = static_cast<unsigned int>(static_cast<int>(FastFloor(fy * 63.0f)));
    unsigned int z = static_cast<unsigned int>(static_cast<int>(FastFloor(fz * 63.0f)));
    unsigned int w = static_cast<unsigned int>(static_cast<int>(FastFloor(afThreshold)));

    return (((((w << 6) | z) << 6) | y) << 6) | x;
}

} // namespace BSMultiIndexTriShapeUtils
}   // namespace ns_BSMultiIndexTriShapeUtils_VectorToHash

// @f4 0x142841b60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSMultiIndexTriShapeUtils_lambda_f81ffd9b_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSMultiIndexTriShapeUtils_lambda_f81ffd9b_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSMultiIndexTriShapeUtils_lambda_f81ffd9b_operator_call

// @f4 0x142841bf0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSMultiIndexTriShapeUtils_lambda_5b987494_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x142841c10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMultiIndexTriShapeUtils_lambda_5b987494_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSMultiIndexTriShapeUtils_lambda_5b987494_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSMultiIndexTriShapeUtils_lambda_5b987494_helper_func_cdecl

// @f4 0x142841c40  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_NiProperty {
class BSShaderProperty
{
public:
    void SetFlag(uint32_t flag, bool value);

    char pad00[0x48];
    void* extra;                // 0x48
};

struct BSMultiIndexTriShape
{
    char pad00[0x1c0];
    BSShaderProperty* property; // 0x1c0
};

struct DoSetShaderProperty
{
    BSMultiIndexTriShape* geometry;   // 0x00
    void* extra;                    // 0x08
};

class NiObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual const void* GetType();      // 0x10
};

extern char BSLightingShaderProperty_ms_RTTI[];
void BSMultiIndexTriShape_CloneAdditionalShaderProperty(BSMultiIndexTriShape* geometry, NiObject* item);

struct ItemArray
{
    NiObject** data;      // 0x00
    uint32_t pad08;
    uint32_t pad0c;
    uint32_t size;              // 0x10

    NiObject** begin() { return size == 0 ? 0 : data; }
    NiObject** end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_NiProperty(DoSetShaderProperty* ctx);
};

int ItemArray::BSTArray_ForEach_NiProperty(DoSetShaderProperty* functor)
{
    NiObject** it = begin();
    NiObject** last = end();
    for (; it != last; ++it)
    {
        NiObject* item = *it;
        if (item && item->GetType() == BSLightingShaderProperty_ms_RTTI)
        {
            BSMultiIndexTriShape_CloneAdditionalShaderProperty(functor->geometry, *it);
            functor->geometry->property->extra = functor->extra;
            functor->geometry->property->SetFlag(0x1a, true);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_NiProperty

// @f4 0x142841cf0  bsmain/BSMaterialObject.h:47
namespace ns_BSMaterialObject_ForEachProperty {
class BSMaterialObject;

class BSMaterialObject
{

public:
	virtual void V0();
	virtual void EnsureLoaded();
	char pad08[0x30];
	Member38_Object k38;
public:
    void ForEachProperty(unsigned __int64 auiArg1);
};

void BSTArray_ForEach_NiProperty(void*, unsigned __int64);

void BSMaterialObject::ForEachProperty(unsigned __int64 aFunc)
{
	EnsureLoaded();
	BSTArray_ForEach_NiProperty(&k38, aFunc);
}
}   // namespace ns_BSMaterialObject_ForEachProperty

// @f4 0x142841d20  bsmain/bsnodevisitation.h:468
namespace ns_BSVisit_TraverseScenegraphAVObjectsPostOrder_BSMultiIndexTriShapeUtils {
extern const NiRTTI BSTriShape_ms_RTTI, BSMultiIndexTriShape_ms_RTTI, BSMeshLODTriShape_ms_RTTI, BSLODMultiIndexTriShape_ms_RTTI,
    BSLightingShaderProperty_ms_RTTI;
// The enclosing geometry query selects this category.
enum MemoryCategory { Geometry = 0x24 };
extern __declspec(thread) MemoryCategory etMemContextS;
struct MemoryContextScope {
  MemoryCategory previous;
  MemoryContextScope(MemoryCategory id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};
struct NiNode;
struct BSTriShape;
struct NiObject {
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
};
struct NiAVObject : NiObject {
  virtual const NiNode *AsConstNode() const;
  virtual NiNode *AsNode();
  virtual void *AsSwitchNode();
  virtual void *AsFadeNode();
  virtual void *AsMultiBoundNode();
  virtual void *AsGeometry();
  virtual void *AsTriStrips();
  virtual BSTriShape *AsTriShape();
};
inline bool isType(const NiObject *p, const NiRTTI &t) {
  if (!p)
    return false;
  return p->GetRTTI() == &t;
}
struct NiNode : NiAVObject {
  char sceneData[0x120];
  NiAVObject **children;
  unsigned short capacity, size;
  NiAVObject *childAt(unsigned i) const { return children[i]; }
};
struct NiAlphaProperty {
  char property[0x28];
  unsigned short flags;
};
struct BSShaderProperty : NiObject {
  char propertyData[0x28];
  unsigned __int64 flags;
};
struct BSTriShape : NiAVObject {
  char geometry[0x128];
  NiAlphaProperty *alpha;
  BSShaderProperty *shader;
};

enum VisitResult { Continue, Stop };
struct DoProcessMultiIndexGeometry {
  float direction[3], cosine;
  bool *found;
  VisitResult operator()(NiAVObject *object) const {
    BSTriShape *shape = object->AsTriShape();
    bool tri = isType(shape, BSTriShape_ms_RTTI);
    bool multi = isType(shape, BSMultiIndexTriShape_ms_RTTI);
    bool lod = isType(shape, BSMeshLODTriShape_ms_RTTI);
    bool lodMulti = isType(shape, BSLODMultiIndexTriShape_ms_RTTI);
    bool decal = false, alphaTest = false, blend = false;
    if (shape && (tri || multi || lod || lodMulti)) {
      BSShaderProperty *shader = shape->shader;
      bool lighting = isType(shader, BSLightingShaderProperty_ms_RTTI);
      if ((shader->flags & (1ull << 26)) > 0)
        decal = true;
      NiAlphaProperty *alpha = shape->alpha;
      if (alpha) {
        alphaTest = ((alpha->flags >> 9) & 1) != 0;
        blend = (alpha->flags & 1) != 0;
      }
      if (lighting && !alphaTest && !blend && (!decal || multi)) {
        MemoryContextScope scope(Geometry);
        float threshold = cosine;
        (void)threshold;
      }
    }
    return Continue;
  }
};
// src: the geometry RTTI tests and the scene traversal virtuals.
VisitResult BSVisit_TraverseScenegraphAVObjectsPostOrder_BSMultiIndexTriShapeUtils(NiAVObject *apAVObject, DoProcessMultiIndexGeometry &visitor) {
  VisitResult result = Continue;
  if (apAVObject) {
    NiNode *node = apAVObject->AsNode();
    if (node) {
      unsigned count = node->size;
      for (unsigned i = 0; i < count && result != Stop; ++i)
        result = BSVisit_TraverseScenegraphAVObjectsPostOrder_BSMultiIndexTriShapeUtils(node->childAt(i), visitor);
    }
    if (result != Stop)
      result = visitor(apAVObject);
  }
  return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjectsPostOrder_BSMultiIndexTriShapeUtils

// @f4 0x142841f30  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_DoClearMultiIndexData {
extern "C" void BSMultiIndexTriShape_RemoveAdditionalTriList(void* p);

struct NiNode;
struct BSGeometry {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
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
    virtual void UpdatePropertyControllers();
    virtual void GetSegmentData();
    virtual void SetSegmentData();
    virtual void GetCustomIndexBuffer();
    virtual void IsBSCombinedTriShape();
    virtual void IsBSMergeInstancedTriShape();
    virtual void* GetMulti();
};
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {

    uint32_t operator()(BSGeometry* g) const {
        void* m = g->GetMulti();
        if (m) {
            BSMultiIndexTriShape_RemoveAdditionalTriList(m);
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x142841f30
uint32_t Traverse(NiAVObject* apAVObject, Functor& visitor) {
    uint32_t res = 0;
    if (apAVObject) {
        BSGeometry* geom = apAVObject->IsGeometry();
        if (geom) {
            res = visitor(geom);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, visitor);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_DoClearMultiIndexData

// @f4 0x142842000  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_DoProcessMultiIndexProjection {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSMultiIndexTriShapeUtils_DoProcessMultiIndexProjection_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_DoProcessMultiIndexProjection(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSMultiIndexTriShapeUtils_DoProcessMultiIndexProjection_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_DoProcessMultiIndexProjection(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_DoProcessMultiIndexProjection

// @f4 0x1428420c0  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_DoProcessShaderProperty {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSMultiIndexTriShapeUtils_DoProcessShaderProperty_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_DoProcessShaderProperty(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSMultiIndexTriShapeUtils_DoProcessShaderProperty_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_DoProcessShaderProperty(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_DoProcessShaderProperty

// @f4 0x1428422a0  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSMultiIndexTriShape_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x142842370  bsshader/BSMultiIndexTriShapeUtils.cpp:477
namespace ns_BSMultiIndexTriShapeUtils_DoClearMultiIndexData_operator_call {
class BSGeometry;

class BSGeometry
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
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
	virtual void UpdatePropertyControllers();
	virtual void GetSegmentData();
	virtual void SetSegmentData();
	virtual void GetCustomIndexBuffer();
	virtual void IsBSCombinedTriShape();
	virtual void IsBSMergeInstancedTriShape();
	virtual unsigned __int64 IsMultiIndexTriShape();
};

void BSMultiIndexTriShape_RemoveAdditionalTriList(unsigned __int64);

unsigned int BSMultiIndexTriShapeUtils_DoClearMultiIndexData_operator_call(void*, BSGeometry* apGeom)
{
	unsigned __int64 r0 = apGeom->IsMultiIndexTriShape();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	BSMultiIndexTriShape_RemoveAdditionalTriList(v0);
	}
	return BSVisit::Continue;
}
}   // namespace ns_BSMultiIndexTriShapeUtils_DoClearMultiIndexData_operator_call

// @f4 0x1428423a0  bsshader/BSMultiIndexTriShapeUtils.cpp:57
namespace ns_BSMultiIndexTriShapeUtils_DoProcessMultiIndexGeometry_operator_call {
class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

extern NiRTTI BSTriShape_ms_RTTI;
extern NiRTTI BSMultiIndexTriShape_ms_RTTI;
extern NiRTTI BSMeshLODTriShape_ms_RTTI;
extern NiRTTI BSLODMultiIndexTriShape_ms_RTTI;
extern NiRTTI BSLightingShaderProperty_ms_RTTI;

class BSGeometry;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void v18();
    virtual void v20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void v40();
    virtual void IsTriStrips();
    virtual BSGeometry* IsGeometry();
};

class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiCollisionObject;
class NiAVObject : public NiObject
{
public:
    void* unk08;
    void* m_kName_pData;
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    NiCollisionObject* m_spCollisionObject_m_pObject;
    void* m_uFlags_Flags;
    void* uiUserData;
    void* unk118;
};

class BSShaderProperty : public NiObject
{
public:
    void* unk08;
    void* m_kName_pData;
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    void* unk28;
    uint64_t m_uiFlags;
};

class NiAlphaProperty : public NiObject
{
public:
    void* unk08;
    void* m_kName_pData;
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    uint16_t m_uFlags;
};

class BSGeometry : public NiAVObject
{
public:
    void* unk120;
    void* unk128;
    NiAlphaProperty* m_spAlphaProperty;
    BSShaderProperty* m_spShaderProperty;
};

namespace BSVisit
{
    enum BSVisitControl
    {
        BS_VISIT_CONTINUE = 0,
        BS_VISIT_STOP = 1
    };
}


namespace BSMultiIndexTriShapeUtils
{
    class DoProcessMultiIndexGeometry
    {
    public:
        NiPoint3 vWorldDirection;
        float fThreshold;
        bool& bProcessed;
        BSVisit::BSVisitControl operator()(NiAVObject* apAVObject);
    };
}

// src: PC_PDB_2019 0x1428423a0
BSVisit::BSVisitControl BSMultiIndexTriShapeUtils::DoProcessMultiIndexGeometry::operator()(NiAVObject* apAVObject)
{
    BSGeometry* pGeometry = apAVObject->IsGeometry();
    bool bType0;
    bool bType1;
    bool bType2;
    bool bType3;
    if (!pGeometry)
    {
        bType0 = false;
        bType1 = false;
        bType2 = false;
        bType3 = false;
    }
    else
    {
        bType0 = pGeometry->GetRTTI() == &BSTriShape_ms_RTTI;
        bType1 = pGeometry->GetRTTI() == &BSMultiIndexTriShape_ms_RTTI;
        bType2 = pGeometry->GetRTTI() == &BSMeshLODTriShape_ms_RTTI;
        bType3 = pGeometry->GetRTTI() == &BSLODMultiIndexTriShape_ms_RTTI;
    }
    bool bFlag = false;
    bool bAlphaTest = false;
    bool bAlphaBlend = false;
    if (pGeometry && (bType0 || bType1 || bType2 || bType3))
    {
        BSShaderProperty* pShader = pGeometry->m_spShaderProperty;
        bool bLighting;
        if (!pShader)
            bLighting = false;
        else
            bLighting = pShader->GetRTTI() == &BSLightingShaderProperty_ms_RTTI;
        if ((pShader->m_uiFlags & 0x4000000) > 0)
            bFlag = true;
        NiAlphaProperty* pAlpha = pGeometry->m_spAlphaProperty;
        if (pAlpha)
        {
            bAlphaTest = (pAlpha->m_uFlags >> 9) & 1;
            bAlphaBlend = pAlpha->m_uFlags & 1;
        }
        if (bLighting && !bAlphaTest && !bAlphaBlend && (!bFlag || bType1))
        {
            const uint32_t previousContext = etMemContextS;
            etMemContextS = 0;
            float fTmp = this->fThreshold;
            (void)fTmp;
            etMemContextS = previousContext;
        }
    }
    return BSVisit::BS_VISIT_CONTINUE;
}
}   // namespace ns_BSMultiIndexTriShapeUtils_DoProcessMultiIndexGeometry_operator_call

// @f4 0x142842700  bsshader/BSMultiIndexTriShapeUtils.cpp:426
namespace ns_BSMultiIndexTriShapeUtils_DoProcessShaderProperty_operator_call {

void BSTArray_ForEach_NiProperty(void* array, void* functor);

struct BSGeometry;



struct BSGeometryVTbl {
    void* reserved[0x40];
    BSMultiIndexTriShape* (*IsMultiIndexTriShape)(BSGeometry*);
};

struct BSGeometry {
    BSGeometryVTbl* vftable;
};

struct BSMaterialObjectVTbl {
    void (*destructor)(void*);
    void (*EnsureLoaded)(void*);
};

struct BSMaterialObject {
    BSMaterialObjectVTbl* vftable;
    float fFalloffScale;
    float fFalloffBias;
    float fNoiseUVScale;
    float fMaterialUVScale;
    float projectionDir[3];
    float fNormalDampener;
    float fRed;
    float fGreen;
    float fBlue;
    int biSinglePass;
    BSTArrayBase PropertyA;
};

struct DoProcessShaderProperty {
    BSMaterialObject* pMaterial;
    BSFadeNode* pFadeNode;
};

struct DoSetShaderProperty {
    BSMultiIndexTriShape* pMITriShape;
    BSFadeNode* pFadeNode;
};

int BSMultiIndexTriShapeUtils_DoProcessShaderProperty_operator_call(DoProcessShaderProperty* self, BSGeometry* apGeometry)
{
    BSMultiIndexTriShape* tri = apGeometry->vftable->IsMultiIndexTriShape(apGeometry);
    if (tri)
    {
        BSFadeNode* fadeNode = self->pFadeNode;
        BSMaterialObject* material = self->pMaterial;
        {
            DoSetShaderProperty setShaderPropertyFunctor;
            setShaderPropertyFunctor.pFadeNode = fadeNode;
            setShaderPropertyFunctor.pMITriShape = tri;
            material->vftable->EnsureLoaded(material);
            BSTArray_ForEach_NiProperty(&material->PropertyA, &setShaderPropertyFunctor);
        }

        NiColorA params = tri->fMaterialParams;
        params.r = self->pMaterial->fFalloffScale;
        params.g = self->pMaterial->fFalloffBias;
        params.b = 1.0f / self->pMaterial->fNoiseUVScale;
        tri->fMaterialParams = params;
        float fScale = 0.0001f;
        if (1.0f / self->pMaterial->fMaterialUVScale >= fScale)
            fScale = 1.0f / self->pMaterial->fMaterialUVScale;
        tri->fMaterialScale = fScale;
        tri->fNormalDampener = self->pMaterial->fNormalDampener;
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSMultiIndexTriShapeUtils_DoProcessShaderProperty_operator_call

// @f4 0x142842800  bsshader/BSMultiIndexTriShapeUtils.cpp:396
namespace ns_BSMultiIndexTriShapeUtils_DoSetShaderProperty_operator_call {


// src: RTTI and the shader flag setter.
struct BSShaderProperty
{
    void SetFlag(unsigned int flag, bool enabled);

    uintptr_t unknown00, unknown08, unknown10, unknown18;
    uintptr_t unknown20, unknown28, unknown30, unknown38;
    uintptr_t unknown40;
    void* shaderData;
};

// src: reasoned from the shader property used while combining geometry.
struct CombinedGeometry
{
    uintptr_t unknown000, unknown008, unknown010, unknown018;
    uintptr_t unknown020, unknown028, unknown030, unknown038;
    uintptr_t unknown040, unknown048, unknown050, unknown058;
    uintptr_t unknown060, unknown068, unknown070, unknown078;
    uintptr_t unknown080, unknown088, unknown090, unknown098;
    uintptr_t unknown0A0, unknown0A8, unknown0B0, unknown0B8;
    uintptr_t unknown0C0, unknown0C8, unknown0D0, unknown0D8;
    uintptr_t unknown0E0, unknown0E8, unknown0F0, unknown0F8;
    uintptr_t unknown100, unknown108, unknown110, unknown118;
    uintptr_t unknown120, unknown128, unknown130, unknown138;
    uintptr_t unknown140, unknown148, unknown150, unknown158;
    uintptr_t unknown160, unknown168, unknown170, unknown178;
    uintptr_t unknown180, unknown188, unknown190, unknown198;
    uintptr_t unknown1A0, unknown1A8, unknown1B0, unknown1B8;
    BSShaderProperty* shaderProperty;
};

// src: reasoned from the callback's lighting property check and shader data assignment.
struct CombinedGeometryShaderVisitor
{
    CombinedGeometry* geometry;
    void* shaderData;

    int Visit(NiObject* const& property) const;
};

extern const NiRTTI BSLightingShaderProperty_ms_RTTI;
void BSMultiIndexTriShape_CloneAdditionalShaderProperty(CombinedGeometry* geometry, NiObject* property);

// src: reasoned from the callback's shader data assignment.
int CombinedGeometryShaderVisitor::Visit(NiObject* const& aspProp) const
{
    const auto hasLightingType = [](NiObject* candidate) {
        return candidate && candidate->GetRTTI() == &BSLightingShaderProperty_ms_RTTI;
    };
    if (aspProp && hasLightingType(aspProp)) {
        BSMultiIndexTriShape_CloneAdditionalShaderProperty(geometry, aspProp);
        geometry->shaderProperty->shaderData = shaderData;
        geometry->shaderProperty->SetFlag(26, true);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSMultiIndexTriShapeUtils_DoSetShaderProperty_operator_call
