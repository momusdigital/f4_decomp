// Functions of shared/tempeffects/BSTempEffectGeometryDecal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/BSTriShape.h"
#include "types/BSTempEffect.h"
#include "types/NiNode.h"
#include "types/NiCamera.h"
#include "types/SkinnedDecalCSData.h"

// @f4 0x140730ab0  shared/tempeffects/BSTempEffectGeometryDecal.cpp:966
namespace ns_BSTempEffectGeometryDecal_dtor {
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *apEntry);
extern void BSResource_EntryQueue_Push_NiTexture(void *self, void *apEntry);

template<class T> class NiPointer;
class NiTexture;
namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
    template<class T, class Args> class Entry;
    template<class Traits> class EntryDB {
    public:
        struct ReleaseQueue { size_t lock; void* head; void** tail; };
        struct EntryBucketQueue {
            ReleaseQueue buckets[64];
            volatile unsigned step;
            template<class T> void enqueue(T* entry, unsigned bucket) {
                BSResource_EntryQueue_Push_NiTexture(&buckets[bucket % 64], entry);
            }
            template<class T> void release(T* entry) { enqueue(entry, step + 63); }
        };
        unsigned char state[0x22700];
        EntryBucketQueue releaseQueue;
    };
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template<class T, class DB> class RHandleType {
    public:
        T* entry;
        ~RHandleType();
    };
}
typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;
extern TextureDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

template<> inline TextureHandle::~RHandleType() {
    if (entry) {
        TextureDB* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        TextureEntry* released = entry;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
            db->releaseQueue.release(released);
    }
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (!newRefCount) DeleteThis();
    }
};

class NiTexture : public NiRefObject {};
template<class T> class NiPointer {
public:
    T* m_pObject;
    explicit NiPointer(T *value) : m_pObject(value) { if (value) _InterlockedIncrement(&value->m_uiRefCount); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    void reset() {
        T* old = m_pObject;
        if (old) {
            m_pObject = 0;
            old->DecRefCount();
        }
    }
};

class NiNode;
class NiAVObject : public NiRefObject {
public:
    char objectState[0x18];
    NiNode *parent;
    NiNode *GetParent() const { return parent; }
};
class BSGeometry : public NiAVObject {};
class NiNode : public NiAVObject {
public:
    void RemoveChild(NiAVObject *child) {
        struct Dispatch {
            void *beforeRemove[0x3d];
            void (*RemoveChild)(NiNode *, NiAVObject *);
        };
        (*reinterpret_cast<Dispatch **>(this))->RemoveChild(this, child);
    }
};
class BSFadeNode : public NiNode {
public:
    char nodeState[0xd8];
    unsigned __int64 flags;
};
class BSTempEffectGeometryDecal : public BSTempEffect {
public:
    virtual ~BSTempEffectGeometryDecal();
    class SkinnedDecalCSData *pCSData;
    TextureHandle hBaseTexture;
    NiPointer<BSGeometry> spDecalGeometry;
    NiPointer<BSTriShape> spGeometry;
    unsigned short *pOldIndex;
    NiPointer<NiNode> spParent, spDecalParent;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(etMemContextS) { etMemContextS = 0x3b; }
    ~MemoryContext() { etMemContextS = previous; }
};
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern BSFadeNode *BSFadeNode_FindParentFadeNode(NiAVObject *apObject);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 0x140730ab0
BSTempEffectGeometryDecal::~BSTempEffectGeometryDecal()
{
    MemoryContext context;
    if (spDecalGeometry.m_pObject) {
        if (spDecalGeometry.m_pObject->parent) {
            spDecalGeometry.m_pObject->parent->RemoveChild(spDecalGeometry.m_pObject);
            NiNode *parentAfterDetach = spDecalGeometry.m_pObject->parent;
            NiPointer<BSFadeNode> fade(BSFadeNode_FindParentFadeNode(parentAfterDetach));
            if (fade.m_pObject)
                fade.m_pObject->flags &= ~(1ull << 30);
        }
        spDecalGeometry.reset();
    }
    unsigned short *indices = pOldIndex;
    if (indices) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), indices, false);
    }
    spGeometry.reset();
    spParent.reset();
}
}   // namespace ns_BSTempEffectGeometryDecal_dtor

// @f4 0x140730c90  shared/tempeffects/BSTempEffectGeometryDecal.cpp:246
namespace ns_BSTempEffectGeometryDecal_SkinningCS {
template <class T> class NiPointer {
public:
  T *m_pObject;
  T *operator->() const { return m_pObject; }
  void reset() {
    T *old = m_pObject;
    if (old) {
      m_pObject = 0;
      old->DecRefCount();
    }
  }
};

class BSGeometrySegmentData {
public:
  char pad00[0x34];
  unsigned int uiCount;
};
class BSSkinInstance;
class BSGeometry : public NiRefObject {
public:
  virtual void GetRTTI(); virtual void Slot3(); virtual void Slot4(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void UpdateControllers(); virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag(); virtual void SetAppCulled(); virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass(); virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound(); virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms(); virtual void PreAttachUpdate(); virtual void PostAttachUpdate(); virtual void OnVisible(); virtual void UpdatePropertyControllers();
  virtual BSGeometrySegmentData *GetSegmentData() const;
  char pad10[0x140 - 0x10];
  NiPointer<BSSkinInstance> spSkinInstance;
  char pad148[0x160 - 0x148];
};
class BSTriShape : public BSGeometry {
public:
  unsigned int uiRequiredCount;
};

class BSTempEffectGeometryDecal : public BSTempEffect {
public:
  virtual bool SkinningCS();
  SkinnedDecalCSData *pCSData;
  void *hBaseTexture;
  NiPointer<BSGeometry> spDecalGeometry;
  NiPointer<BSTriShape> spGeometry;
  unsigned short *pOldIndex;
  NiPointer<NiNode> spParent, spDecalParent;
};

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x3b; }
  ~MemoryContext() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x140730c90
bool BSTempEffectGeometryDecal::SkinningCS() {
  MemoryContext context;
  bool bResult = false;
  if (spParent.m_pObject && spGeometry.m_pObject &&
      spGeometry->spSkinInstance.m_pObject && spGeometry->GetSegmentData()) {
    BSGeometrySegmentData *pSegmentData = spGeometry->GetSegmentData();
    if (pSegmentData->uiCount <= spGeometry->uiRequiredCount) {
      if (!pCSData && spParent->GetRefCount() > 1) {
        if (spGeometry->GetRefCount() > 1)
          bResult = true;
      }
      bInitialized = true;
    } else {
      spParent.reset();
      spDecalGeometry.reset();
      spDecalParent.reset();
      spGeometry.reset();
    }
  }
  return bResult;
}
}   // namespace ns_BSTempEffectGeometryDecal_SkinningCS

// @f4 0x140731fc0  shared/tempeffects/BSTempEffectGeometryDecal.cpp:990
namespace ns_BSTempEffectGeometryDecal_Attach {
// src: PC_PDB_2019 0x140731fc0

extern __declspec(thread) int32_t etMemContextS;
extern uint64_t appTimer_uiLastTime;

class NiUpdateData
{
public:
    NiUpdateData(float afTime = 0.0f) : fTime(afTime), pCamera(0), uiFlags(0), uiUpdateMode(0) {}

    float fTime;
    NiCamera* pCamera;
    uint64_t uiFlags;
    uint32_t uiUpdateMode;
};

class NiNode;

class NiObject : public NiRefObject
{
};

class NiAVObject : public NiObject
{
public:
    void Update(NiUpdateData& arData);

    char pad10[0x28 - 0x10];
    NiNode* m_pParent;
    NiNode* GetParent() const { return m_pParent; }
    char pad30[0x108 - 0x30];
    uint64_t uiFlags;
};

class NiNode : public NiAVObject
{
public:
    virtual void GetRTTI(); virtual void V03(); virtual void V04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup();
    virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void UpdateControllers(); virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag(); virtual void SetAppCulled(); virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound(); virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms(); virtual void PreAttachUpdate();
    virtual void PostAttachUpdate(); virtual void OnVisible();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);
    virtual void InsertChildAt(); virtual void V60();
    virtual void DetachChild(NiAVObject* apChild);
};

class BSFadeNode : public NiNode
{
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* apObject);
};

class BSGeometry : public NiAVObject
{
};



class BSTempEffect : public NiObject
{
public:
    virtual void GetRTTI(); virtual void V03(); virtual void V04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup();
    virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void Initialize();
    virtual void Attach();
    virtual void Detach(); virtual void Update();
    virtual NiAVObject* Get3D();

    char pad10[0x30 - 0x10];
};

class BGSDecalNode : public NiNode
{
public:
    void AddDecal(BSTempEffect* apDecal);
};

class ProcessLists
{
public:
    void AddTempEffect(BSTempEffect* apEffect);
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;


class BSTempEffectGeometryDecal : public BSTempEffect
{
public:
    virtual void Attach();

    SkinnedDecalCSData* pCSData;
    void* hBaseTexture;
    NiPointer<BSGeometry> spDecalGeometry;
    NiPointer<BSTriShape> spGeometry;
    unsigned short* pOldIndex;
    NiPointer<NiNode> spParent;
    NiPointer<NiNode> spDecalParent;
    char pad68[0xbc - 0x68];
    int iNumVerts;
    unsigned int iBodyParts;
    float fDecalRotation;
    unsigned char SubTex;
    bool bDecalLoaded;
    bool bFading;
};

struct MemoryContextScope
{
    MemoryContextScope(int32_t aiContext) : iPrevious(etMemContextS) { etMemContextS = aiContext; }
    ~MemoryContextScope() { etMemContextS = iPrevious; }
    int32_t iPrevious;
};

void BSTempEffectGeometryDecal::Attach()
{
    if (!spParent)
        return;

    MemoryContextScope context(0x21);

    if (spParent->GetRefCount() == 1 || !spParent->m_pParent || !iNumVerts
        || (spDecalParent && !spDecalParent->m_pParent))
    {
        if (spDecalParent && spDecalParent->GetRefCount() == 2 && spDecalParent->m_pParent)
        {
            spDecalParent->m_pParent->DetachChild(spDecalParent);
            BSFadeNode* pFade = BSFadeNode::FindParentFadeNode(spDecalParent->GetParent());
            NiPointer<BSFadeNode> spFadeNode(pFade);
            if (pFade)
                pFade->uiFlags &= ~0x40000000ull;
        }
        spDecalParent = 0;
        spGeometry = 0;
        spParent = 0;
    }
    else if (spDecalParent)
    {
        BGSDecalNode* pDecalNode = static_cast<BGSDecalNode*>(spDecalParent->m_pParent);
        NiAVObject* p3D = Get3D();
        spDecalParent->AttachChild(p3D, true);
        pDecalNode->AddDecal(this);
        NiUpdateData UpdateData;
        pDecalNode->Update(UpdateData);
        if (!bDecalLoaded)
            BSTSingletonSDMBase_pinstanceS_ProcessLists->AddTempEffect(this);
        spParent = 0;
    }
    else
    {
        spParent->AttachChild(spDecalGeometry, true);
        NiUpdateData kData(appTimer_uiLastTime * 0.001f);
        spDecalGeometry->Update(kData);
        spParent = 0;
    }
}
}   // namespace ns_BSTempEffectGeometryDecal_Attach

// @f4 0x142a63f90  shared/tempeffects/BSTempEffectGeometryDecal.cpp:53
namespace ns_init_bBackgroundInitializeGeometryDecals {
// src: PC_PDB_2019 0x142a63f90: bBackgroundInitializeGeometryDecals. One definition, two functions: its dynamic initializer 0x142a63f90 and its atexit
// destructor 0x142bbd430.
SettingT<INISettingCollection> bBackgroundInitializeGeometryDecals("bBackgroundInitializeGeometryDecals:Decals", true);
}   // namespace ns_init_bBackgroundInitializeGeometryDecals

// @f4 0x142bbd430
// src: PC_PDB_2019 0x142a63f90: bBackgroundInitializeGeometryDecals. One definition, two functions: its dynamic initializer 0x142a63f90 and its atexit
// destructor 0x142bbd430.
SettingT<INISettingCollection> bBackgroundInitializeGeometryDecals("bBackgroundInitializeGeometryDecals:Decals", true);
