// src/f4staging/f4blk_140680000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFaceGenAnimationData.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x14068e000
namespace f4m_14068e000 {
// MemoryManager singleton storage (cbuffer, initialized data) and its init fence (uiinitFence, bss).
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject) : m_pObject(pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiExtraData : public NiRefObject {
public:
    BSFixedString m_kName;

    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    void operator delete(void* p);
};

class NiIntegersExtraData : public NiExtraData {
public:
    NiIntegersExtraData(unsigned int uiSize, const int* piValue);

    unsigned int m_uiSize;
    int* m_piValue;
};

class NiObjectNET : public NiRefObject {
public:
    bool AddExtraData(const BSFixedString& kKey, NiExtraData* pkExtra);
    bool RemoveExtraData(const BSFixedString& kKey);
};

class BSShaderProperty {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    int iUnknown28;
    int iLastRenderPassState;
    uint64_t uiFlags;
};

class NiSkinInstance {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    unsigned int uiBoneCount;
};

class BSGeometry : public NiObjectNET {
public:
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    BSShaderProperty* pShaderProperty;
    NiSkinInstance* pSkinInstance;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
};

class BSTriShape : public BSGeometry {
public:
    unsigned int TriangleCount;
    unsigned short VertexCount;
};

namespace BSFaceGenUtils {
    void HighlightHair(BSTriShape* phair);
}

// Extra data key the highlight indices are stored under.
extern BSFixedString DAT_145a01298;

// src: PC_PDB_2019 0x14068e000
void BSFaceGenUtils::HighlightHair(BSTriShape* phair)
{
    if (phair) {
        BSShaderProperty* pProperty = phair->pShaderProperty;
        if (pProperty && (pProperty->uiFlags & 2) > 0) {
            phair->RemoveExtraData(DAT_145a01298);
            pProperty->iLastRenderPassState = 0x7FFFFFFF;
            int pindices[128];
            unsigned int uiCount = 0;
            const unsigned int uiBones = phair->pSkinInstance->uiBoneCount;
            for (unsigned int i = 0; i < uiBones; ++i) {
                pindices[uiCount++] = i;
            }
            if (uiCount) {
                NiPointer<NiIntegersExtraData> spData(new NiIntegersExtraData(uiCount, pindices));
                phair->AddExtraData(DAT_145a01298, spData);
                pProperty->iLastRenderPassState = 0x7FFFFFFF;
            }
        }
    }
}
}   // namespace f4m_14068e000

// @f4 0x14068e210
namespace f4m_14068e210 {
class AIProcess;
class Actor;
class BGSHeadPart;
class BSFaceGenNiNode;
class NiAVObject;
class NiNode;
class ScrapHeap;
class TESObjectREFR;

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

class __declspec(align(16)) NiTransform {
public:
    NiTransform() : scale(1.0f) {}

    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

class NiUpdateData {
public:
    NiUpdateData() : time(0.0f), updateTask(nullptr), traversalFlags(0), updatePass(0) {}

    float time;
    void* updateTask;
    uint64_t traversalFlags;
    uint32_t updatePass;
};

// Scene-object virtual layout: src: modding community (CommonLibF4).
class NiRTTI;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class PerformOpFunc;
class NiAlphaProperty;
class BSFixedString;
class NiCullingProcess;
template <class T> class NiPointer;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();
};

class NiObjectNET : public NiObject {
    unsigned char metadata[0x18];
};

class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData& update);
    virtual void PerformOp(PerformOpFunc& operation);
    virtual void AttachProperty(NiAlphaProperty* property);
    virtual void SetMaterialNeedsUpdate(bool needsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool needsUpdate);
    virtual void SetAppCulled(bool culled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& update, bool transforms, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& update, uint32_t flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& update, uint32_t flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& update, uint32_t flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* update);
    virtual void UpdateTransformAndBounds(NiUpdateData& update);
    virtual void UpdateTransforms(NiUpdateData& update);
    virtual void PreAttachUpdate(NiNode* parent, NiUpdateData& update);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess& culler);

    NiNode* parent;
    NiTransform local;

private:
    unsigned char worldAndCullData[0xb0];
};

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* child, bool firstAvailable);
    virtual void InsertChildAt(uint32_t index, NiAVObject* child);
    virtual void DetachChild(NiAVObject* child);
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& detached);
    virtual void DetachChildAt(uint32_t index);
    virtual void DetachChildAt(uint32_t index, NiPointer<NiAVObject>& detached);
    virtual void SetAt(uint32_t index, NiAVObject* child);
    virtual void SetAt(uint32_t index, NiAVObject* child, NiPointer<NiAVObject>& replaced);
    virtual void UpdateUpwardPass(NiUpdateData& update);

private:
    unsigned char childrenAndState[0x20];
};

static_assert(sizeof(NiAVObject) == 0x120, "Scene object layout");
static_assert(sizeof(NiNode) == 0x140, "Scene node layout");

class BSFaceGenNiNode : public NiNode {
public:
    enum FaceFlags {
        kUpdateMorphs = 0x04,
        kHeadAttached = 0x10
    };

    virtual void FixSkinInstances(NiNode* root, bool updateBounds);

    float baseRotation[3][4];
    BSFaceGenAnimationData* animationData;
    float lastMorphUpdate;
    uint16_t faceFlags;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase construction, initial reserve and destruction.
void FUN_141b10d00(BSTArrayBase*);
bool FUN_141b10d50(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);
void FUN_141b10fc0(BSTArrayBase*);

template <class T>
class BSScrapArray {
public:
    explicit BSScrapArray(uint32_t reserve)
    {
        FUN_141b10d00(&count);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        FUN_141b10d50(&count, functor, reserve, sizeof(T));
    }

    ~BSScrapArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            count.size = 0;
        }
        FUN_141b10fc0(&count);
    }

    T* data() const { return static_cast<T*>(allocator.data); }
    uint32_t size() const { return count.size; }

private:
    BSScrapArrayAllocator allocator;
    BSTArrayBase count;
};

class TESObject {};

class TESNPC : public TESObject {
public:
    void GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& parts) const;
};

class TESObjectREFR {
public:
    virtual NiAVObject* Get3D() const;
    void GetTransform(NiTransform& transform) const;
    void FixDisplayedHeadParts(BSFaceGenNiNode* head, bool removeHidden, bool updateHair);
};

class AIProcess {
public:
    void RefreshClothExtraDataCache(const Actor& actor);
};

class Actor : public TESObjectREFR {
public:
    void StoreHeadNodes(NiAVObject* root, BSFaceGenNiNode* head);

    unsigned char actorData[0x2f8];
    AIProcess* currentProcess;
};

namespace BGSBodyPartDefs {
enum LIMB_ENUM { kHead = 1 };
}

namespace ActorUtils {
NiAVObject* GetBodyPart3D(const TESObject& base, NiAVObject& root, const BGSBodyPartDefs::LIMB_ENUM& limb, bool useFirstPerson);

inline NiNode* GetHeadNode(const TESObject& base, NiAVObject* root)
{
    if (root) {
        const BGSBodyPartDefs::LIMB_ENUM limb = BGSBodyPartDefs::kHead;
        if (NiAVObject* part = GetBodyPart3D(base, *root, limb, false)) {
            return part->IsNode();
        }
    }
    return nullptr;
}
}

struct HeadPartClothVisitor {
    BSFaceGenNiNode*& head;
    const NiTransform& transform;
    NiAVObject*& model;
    TESObjectREFR*& reference;
};

enum HeadPartVisitResult { kStop = 0, kContinue = 1 };
HeadPartVisitResult FUN_1406907f0(const HeadPartClothVisitor* visitor, BGSHeadPart* part);

inline void VisitHeadParts(BSScrapArray<BGSHeadPart*>& parts, const HeadPartClothVisitor& visitor)
{
    BGSHeadPart** data = parts.data();
    const uint32_t count = parts.size();
    BGSHeadPart** part = data;
    if (!count) {
        part = nullptr;
    }
    BGSHeadPart** end = nullptr;
    if (count) {
        end = data + count;
    }
    while (part != end && FUN_1406907f0(&visitor, *part) == kContinue) {
        ++part;
    }
}

extern const NiPoint3 DAT_145c08da0;
void ProcessForwardableRequest(void* object, void* updateData);

namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x14068e210
void AttachHeadHelper(const TESNPC* npc, BSFaceGenNiNode* head, TESObjectREFR* reference, Actor* actor)
{
    NiAVObject* model = reference->TESObjectREFR::Get3D();
    NiNode* root;
    NiNode* headBone;
    if (model) {
        root = model->IsNode();
        headBone = ActorUtils::GetHeadNode(*npc, model);
    } else {
        root = nullptr;
        headBone = nullptr;
    }

    NiTransform transform;
    reference->GetTransform(transform);
    const HeadPartClothVisitor prepareCloth = {head, transform, model, reference};
    BSScrapArray<BGSHeadPart*> parts(32);
    npc->GenerateFlattenedHeadPartArray(parts);
    VisitHeadParts(parts, prepareCloth);

    if (headBone && root) {
        head->faceFlags |= BSFaceGenNiNode::kUpdateMorphs;
        head->faceFlags |= BSFaceGenNiNode::kHeadAttached;
        head->local.translation = DAT_145c08da0;
        root->AttachChild(head, true);
        head->FixSkinInstances(root, true);
        if (BSFaceGenAnimationData* animation = head->animationData) {
            animation->ResetCurrentMorphs(0.0f);
        }
        NiUpdateData update;
        ProcessForwardableRequest(root, &update);
        if (actor) {
            if (AIProcess* process = actor->currentProcess) {
                process->RefreshClothExtraDataCache(*actor);
            }
            actor->StoreHeadNodes(model, head);
        }
    }
    reference->FixDisplayedHeadParts(head, false, true);
}
}
}   // namespace f4m_14068e210

// @f4 0x14068e600
namespace f4m_14068e600 {
// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPointer)
    {
        T* pObject = arPointer.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiExtraData)
class NiExtraData : public NiRefObject
{
public:
    BSFixedString m_kName;
};

// src: PC_PDB_2019 (NiObjectNET)
class NiObjectNET : public NiRefObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

// src: PC_PDB_2019 (BSTriShape, 368 bytes)
class BSTriShape : public NiObjectNET
{
};

// src: PC_PDB_2019 (BSFaceGenModel)
class BSFaceGenModel : public NiRefObject
{
};

// The face-gen model extra data of a geometry: the model at 0x18.  src: PC_PDB_2019 (BSFaceGenModelExtraData)
class BSFaceGenModelExtraData : public NiExtraData
{
public:
    NiPointer<BSFaceGenModel> spModel;
};

extern const BSFixedString DAT_145a00ea0;   // the name of the face-gen model extra data

namespace
{
    // The face-gen model attached to the geometry, or null.
    // src: PC_PDB_2019 0x14068e600
    BSFaceGenModel* GetFaceGenModel(BSTriShape* apGeom)
    {
        BSFaceGenModelExtraData* pModelData = apGeom ? static_cast<BSFaceGenModelExtraData*>(apGeom->GetExtraData(DAT_145a00ea0)) : 0;
        return pModelData ? pModelData->spModel : NiPointer<BSFaceGenModel>();
    }
}
}   // namespace f4m_14068e600

// @f4 0x14068e6f0
namespace f4m_14068e6f0 {
class BGSHeadPart;
class TESNPC;
class NiCloningProcess;

class NiObject;
struct NiMethods {
  void (*destructor)(NiObject *);
  void (*deleteThis)(NiObject *);
  void (*basePad[8])();
  void *(*isTriShape)(NiObject *);
  void (*nodePad[47])();
  void (*attachChild)(NiObject *, NiObject *, bool);
};

class NiObject {
public:
  NiObject *Clone(NiCloningProcess &process);
  const NiMethods *methods;
  volatile long refCount;
};

template <class T> struct NiPointer {
  T *ptr;
  NiPointer(const NiPointer &other) {
    T *p = other.ptr;
    if (p)
      _InterlockedIncrement(&p->refCount);
    ptr = p;
  }
  ~NiPointer() {
    if (ptr) {
      long count = _InterlockedDecrement(&ptr->refCount);
      if (count == 0)
        ptr->methods->deleteThis(ptr);
    }
  }
  NiPointer &operator=(const NiPointer &other) {
    if (ptr != other.ptr) {
      T *p = other.ptr;
      T *old = ptr;
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old && !_InterlockedDecrement(&old->refCount))
        old->methods->deleteThis(old);
    }
    return *this;
  }
  NiPointer &operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old && !_InterlockedDecrement(&old->refCount))
        old->methods->deleteThis(old);
    }
    return *this;
  }
};

struct SkinInstance {
  char skinState[0x48];
  NiObject *rootParent;
};

struct BSTriShape : NiObject {
  char geometryState[0x130];
  SkinInstance *skin;
};

struct NiNode : NiObject {
  char nodeState[0x118];
  NiObject **children;
  unsigned short maxSize, eSize, numObjs;
};

struct ModelEntry {
  char entryState[0x20];
  NiPointer<NiNode> model;
};

struct ModelQueue {
  unsigned lock;
  ModelEntry *head, **tail;
};
extern void FUN_14000e6f0(void *, void *);
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    FUN_14000e6f0(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};

struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *DAT_1458cd0a0;
extern bool FUN_141b6e100(void *);

struct ModelHandle {
  ModelEntry *entry;
  ModelHandle() : entry(0) {}
  static void Release(ModelEntry *current) {
    if (current) {
      ModelDatabase *db = DAT_1458cd0a0;
      if (FUN_141b6e100(current))
        db->queue.Push(current, 511);
    }
  }
  ~ModelHandle() { Release(entry); }
  void Take(ModelHandle &other) {
    ModelEntry *incoming = other.entry;
    ModelEntry *old = entry;
    if (incoming != old) {
      other.entry = 0;
      entry = incoming;
      Release(old);
    }
  }
};

struct ModelArgs {
  unsigned lod, priority;
  unsigned char useLOD : 1, forceLoad : 1, loadTextures : 1, loadCollision : 1,
      background : 1, postProcess : 1;
  ModelArgs() : lod(0), priority(3) {
    useLOD = 0;
    forceLoad = 1;
    loadTextures = 0;
    loadCollision = 1;
    background = 0;
    postProcess = 1;
  }
};

class BSFaceGenNiNode : public NiNode {
public:
  void SetAnimationData(BSFaceGenAnimationData *data);
  char faceState[0x17c - sizeof(NiNode)];
  unsigned short flags;
  ModelHandle model;
  char tail[0x190 - 0x188];
};

class TESNPC {
public:
  bool QUsingAlternateHeadPartList() const;
  static BGSHeadPart **GetAlternateHeadPartList(const TESNPC *npc);
  static unsigned GetAlternateHeadPartListSize(const TESNPC *npc);

  char npcState[0x70];
  unsigned flags;
  bool IsPreprocessed() const { return (flags >> 20) & 1; }
  char npcState2[0x2d0 - 0x74];
  BGSHeadPart **headParts;
  char npcState3[0x2e8 - 0x2d8];
  unsigned char numHeadParts;
};

extern char DAT_1436d8ca8[], DAT_1436d8cac[];
extern unsigned DAT_145c08ea0;
extern unsigned char DAT_1438488fc;
struct CloneMap {
  unsigned pad, size, freeCount, freeIndex;
  void *sentinel;
  void *allocPad;
  void *entries;
  unsigned tail[2];
};

struct CopyMap {
  unsigned pad, size, freeCount, freeIndex;
  void *sentinel;
  void *allocPad;
  void *entries;
  unsigned copyType;
  unsigned char flag;
  float scale[3];
};

class NiCloningProcess {
public:
  void *header;
  CloneMap clones;
  CopyMap copies;
  NiCloningProcess() {
    clones.sentinel = DAT_1436d8ca8;
    copies.sentinel = DAT_1436d8cac;
    copies.copyType = DAT_145c08ea0;
    copies.flag = DAT_1438488fc;
    clones.size = 0;
    clones.freeCount = 0;
    clones.freeIndex = 0;
    clones.entries = 0;
    copies.size = 0;
    copies.freeCount = 0;
    copies.freeIndex = 0;
    copies.entries = 0;
    copies.scale[2] = 1.0f;
    copies.scale[1] = 1.0f;
    copies.scale[0] = 1.0f;
  }
};
extern void FUN_1401952f0(CopyMap *);
extern void FUN_140195230(CloneMap *);
// Demand receives the handle and options by address and tests the integer error code.
extern int FUN_141c8df60(const char *, ModelHandle &, const ModelArgs &);
extern BSFaceGenNiNode *FUN_140685420(void *);
// The name setter receives the face node directly at the base object address.
extern void FUN_141b97810(BSFaceGenNiNode *, BSFixedString &&);
extern BSFixedString DAT_145a012a0;
extern BSFaceGenAnimationData *FUN_140668430(void *);
namespace BSFaceGenUtils {
bool PreparePreprocessedHeadPart(const TESNPC *, BSFaceGenNiNode *, const BGSHeadPart *);
}
struct CacheBoneNamesFunctor {};
// Traversal takes the unadjusted scene object and the address of its visitor.
extern int FUN_140692310(NiObject *, const CacheBoneNamesFunctor &);
extern bool DAT_143733d88, DAT_143733da0;

struct PrepareHeadPart {
  TESNPC *npc;
  NiPointer<BSFaceGenNiNode> face;
  void operator()(BGSHeadPart *part) const {
    BSFaceGenUtils::PreparePreprocessedHeadPart(npc, face.ptr, part);
  }
};

struct HeadPartSource {
  NiPointer<BSFaceGenNiNode> &node;
  TESNPC *&actor;
};

class lambda_8fbaf7f885c1949773373430ed7e9b2c {
public:
  const char *path;
  NiPointer<NiNode> &model;
  HeadPartSource source;
  bool &out;
  bool &flag;
  void operator()() const;
};
// src: PC_PDB_2019 0x14068e6f0
void lambda_8fbaf7f885c1949773373430ed7e9b2c::operator()() const {
  ModelHandle hfacegeom;
  ModelArgs args;
  if (!FUN_141c8df60(path, hfacegeom, args)) {
    model = hfacegeom.entry->model;
    if (model.ptr->eSize > 0) {
      if (!source.node.ptr) {
        void *memory = MemoryManager::Instance().Allocate(sizeof(BSFaceGenNiNode), 16, true);
        source.node = memory ? FUN_140685420(memory) : 0;
        FUN_141b97810(source.node.ptr, static_cast<BSFixedString &&>(DAT_145a012a0));
        source.node.ptr->flags |= 0x10;
        source.node.ptr->model.Take(hfacegeom);
      }
      NiNode *root = static_cast<NiNode *>(
          model.ptr->children[model.ptr->numObjs - 1u]);
      for (int i = root->eSize - 1; i >= 0; --i) {
        NiObject *clone = 0;
        NiObject *child = root->children[i];
        if (child) {
          BSTriShape *geometry =
              static_cast<BSTriShape *>(child->methods->isTriShape(child));
          if (geometry && geometry->skin) {
            SkinInstance *skin = geometry->skin;
            NiObject *oldRoot = skin->rootParent;
            skin->rootParent = child;
            NiCloningProcess cloneData;
            clone = child->Clone(cloneData);
            skin->rootParent = oldRoot;
            FUN_1401952f0(&cloneData.copies);
            FUN_140195230(&cloneData.clones);
          }
          source.node.ptr->methods->attachChild(source.node.ptr, clone, true);
        }
      }
      if (source.node.ptr && !source.actor->IsPreprocessed()) {
        void *memory = MemoryManager::Instance().Allocate(0x2e8, 0, false);
        BSFaceGenAnimationData *animation =
            memory ? FUN_140668430(memory) : 0;
        source.node.ptr->SetAnimationData(animation);
        source.node.ptr->flags |= 4;
      }
      if (DAT_143733d88 || DAT_143733da0) {
        {
          const HeadPartSource captured = source;
          PrepareHeadPart prepare = {captured.actor, captured.node};
          TESNPC *current = source.actor;
          BGSHeadPart **parts = current->headParts;
          unsigned count = current->numHeadParts;
          if (current->QUsingAlternateHeadPartList()) {
            parts = TESNPC::GetAlternateHeadPartList(current);
            count = TESNPC::GetAlternateHeadPartListSize(current);
          }
          for (unsigned i = 0; i < count; ++i)
            prepare(parts[i]);
        }
        CacheBoneNamesFunctor functor;
        FUN_140692310(source.node.ptr, functor);
      }
    }
    out = !flag;
  }
}
}   // namespace f4m_14068e6f0
