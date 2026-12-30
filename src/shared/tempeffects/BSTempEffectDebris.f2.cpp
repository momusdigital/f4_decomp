// Functions of shared/tempeffects/BSTempEffectDebris in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <math.h>
#include "types/NiCamera.h"
#include "types/NiNode.h"

// @f4 0x14072f230  shared/tempeffects/BSTempEffectDebris.cpp:83
namespace ns_BSTempEffectDebris_ctor_TESObjectCELL {
class __declspec(align(16)) NiPoint4 {
public:
  float x, y, z, w;
  NiPoint4 &operator=(const NiPoint4 &p) {
    Set(p.x, p.y, p.z, p.w);
    return *this;
  }
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
  NiMatrix3 &operator=(const NiMatrix3 &rhs) {
    for (int i = 0; i < 3; ++i)
      m_pEntry[i] = rhs.m_pEntry[i];
    return *this;
  }
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};

class NiObject;
extern void BSTScatterTableBase_dtor_NiObject_bool_256(void *table);
extern void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void *table);

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end)
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_NiObject_bool_256(this);
}

extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[];
extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_bool_256[];
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor)
      : m_kCloneMap(BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), m_kProcessMap(BSTScatterTableKernel_deadbeef_NiObject_bool_256),
        m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

class NiNode;
class BSFadeNode;
class NiObject : public NiRefObject {
public:
  virtual const void *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual void *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  NiObject *Clone(NiCloningProcess &);
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  void Set(T *value) {
    T *old = m_pObject;
    if (old != value) {
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
  }
  T *operator->() const { return m_pObject; }
};
class NiAVObject : public NiObject {
public:
  char objectNet[0x20];
  NiTransform m_kLocal;
  char worldState[0x108 - 0x70];
  struct Flags {
    unsigned __int64 bits;
    void Set(unsigned bit) { bits |= 1ULL << bit; }
  } uiFlags;
};
class NiNode : public NiAVObject {
public:
  char nodeState[0x128 - 0x110];
  NiNode **pChildren;
  unsigned short usCapacity, usChildSize;
  NiNode *GetAt(unsigned i) const { return i < usChildSize ? pChildren[i] : 0; }
};
class BSFadeNode : public NiNode {
public:
  char fadeState[0x1a0 - sizeof(NiNode)];
  float fCurrentFade, fCurrentDecalFade, fBoundRadius, fTimeSinceUpdate;
  int iFrameCounter;
  float fPreviousMaxA;
};
class BSTempEffect : public NiObject {
public:
  float fLifetime;
  class TESObjectCELL *pCell;
  float fAge;
  bool bInitialized;
  unsigned uiEffectID;
  BSTempEffect(TESObjectCELL *, float);
};
class TESObjectREFR;
class BSTempEffectDebris : public BSTempEffect {
public:
  virtual ~BSTempEffectDebris();
  NiPointer<NiAVObject> sp3D;
  const char *pFilename;
  bool bUseDebrisCounter, bForceDelete, b1stPerson;
  BSTempEffectDebris(TESObjectCELL *, float, const char *, TESObjectREFR *,
                     const NiPoint3 &, const NiMatrix3 &, const NiPoint3 &,
                     const NiPoint3 &, float, bool, bool, bool) throw();
  void InitHavok(TESObjectREFR *);
  static void AddtoDebrisCounter(BSTempEffectDebris *);
  static void LimitDebrisObjects();
};
struct ModelArgs {
  unsigned eLODFadeMult, uiLoadLevel;
  bool bPrepareAfterLoad : 1, bFaceGenModel : 1, bUseErrorMarker : 1,
      bPerformProcess : 1, bCreateFadeNode : 1, bLoadTextures : 1;
  ModelArgs()
      : eLODFadeMult(0), uiLoadLevel(0), bPrepareAfterLoad(true),
        bFaceGenModel(false), bUseErrorMarker(true), bPerformProcess(true),
        bCreateFadeNode(true), bLoadTextures(true) {}
};
extern int BSModelDB_Demand(const char *, NiPointer<NiNode> &, const ModelArgs &);
class TES;
extern TES *tes_2;
extern unsigned TES_GetUnusedCachedParticleObject(TES *, NiAVObject *, NiPointer<NiAVObject> &);
class TaskQueueInterface;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern void TaskQueueInterface_QueueNodeAttach(TaskQueueInterface *, NiAVObject *, NiNode *, bool,
                          bool);
struct NiUpdateData {
  float time;
  NiCamera* camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  NiUpdateData(float t)
      : time(t), camera(0), flags(1), renderObjects(0), fadeNodeDepth(0) {}
};
extern void NiAVObject_Update(NiAVObject *, NiUpdateData &);
extern float fCellAppTime;
class hknpBSWorld;
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *world;
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(hknpBSWorld const *self) throw();
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const *self) throw();
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const *self) throw();

struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) throw() : mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = owner ? owner->world : 0;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() throw() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};

class TESObjectCELL {
public:
  NiNode *Get3D() const;
  bhkWorld *GetHavokWorld() throw();
};

class ProcessLists;
class MultiCellVisibilityData;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern MultiCellVisibilityData *BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern void ProcessLists_AddTempEffect(ProcessLists *, BSTempEffect *);
extern void BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(MultiCellVisibilityData *, NiAVObject *);
extern void bhkUtilFunctions_AddVelocity_NiPoint3(NiAVObject *, const NiPoint3 &, bool);
extern void bhkUtilFunctions_AddAngularVelocity_NiPoint3(NiAVObject *, const NiPoint3 &, bool);

// src: PC_PDB_2019 0x14072f230
BSTempEffectDebris::BSTempEffectDebris(
    TESObjectCELL *apCell, float afLifetime, const char *apFilename,
    TESObjectREFR *apSourceRef, const NiPoint3 &aPosition,
    const NiMatrix3 &aRotation, const NiPoint3 &aStartLinearVelocity,
    const NiPoint3 &aStartAngularVelocity, float afScale, bool bUseCache,
    bool abAddDebrisCount, bool ab1stPerson) throw()
    : BSTempEffect(apCell, afLifetime), pFilename(apFilename),
      bUseDebrisCounter(abAddDebrisCount), bForceDelete(false),
      b1stPerson(ab1stPerson) {
  NiPointer<NiNode> spmodel;
  ModelArgs argstype;
  BSModelDB_Demand(apFilename, spmodel, argstype);
  if (bUseCache) {
    if (tes_2)
      TES_GetUnusedCachedParticleObject(tes_2, spmodel.m_pObject, sp3D);
    else
      sp3D.Set(0);
  } else {
    NiCloningProcess cloneProcess(1);
    sp3D.Set(static_cast<NiAVObject *>(spmodel->Clone(cloneProcess)));
  }
  if (!sp3D.m_pObject || !pCell)
    return;
  if (b1stPerson) {
    BSFadeNode *fade = sp3D->IsFadeNode();
    if (fade) {
      fade->fCurrentFade = 1;
      fade->fPreviousMaxA = 1;
      fade->fCurrentDecalFade = 1;
      fade->uiFlags.Set(15);
      fade->uiFlags.Set(37);
      fade->fCurrentFade = 1;
    }
  } else {
    NiNode *root = pCell->Get3D();
    TaskQueueInterface_QueueNodeAttach(TaskQueueInterface_pInstance, sp3D.m_pObject, root ? root->GetAt(4) : 0,
                  true, false);
  }
  sp3D->m_kLocal.m_Translate = aPosition;
  sp3D->m_kLocal.m_Rotate = aRotation;
  sp3D->m_kLocal.m_fScale = fabsf(afScale);
  NiUpdateData UpdateData(fCellAppTime);
  NiAVObject_Update(sp3D.m_pObject, UpdateData);
  InitHavok(apSourceRef);
  {
    WorldLock lock(pCell->GetHavokWorld());
    bhkUtilFunctions_AddVelocity_NiPoint3(sp3D.m_pObject, aStartLinearVelocity, true);
    bhkUtilFunctions_AddAngularVelocity_NiPoint3(sp3D.m_pObject, aStartAngularVelocity, true);
  }
  ProcessLists_AddTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, this);
  if (!b1stPerson)
    BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, sp3D.m_pObject);
  if (bUseDebrisCounter) {
    AddtoDebrisCounter(this);
    LimitDebrisObjects();
  }
}
}   // namespace ns_BSTempEffectDebris_ctor_TESObjectCELL

// @f4 0x14072f880  shared/tempeffects/BSTempEffectDebris.cpp:191
namespace ns_BSTempEffectDebris_Update {
// BSTempEffect : NiObject // src: PDB 1.10.155
struct TESObjectCELL;

// NiAVObject, only the slots and fields this function touches // src: PDB 1.10.155
struct NiAVObject
{
    virtual void pad_0();
    virtual void pad_1();
    virtual void pad_2();
    virtual void pad_3();
    virtual NiNode* IsNode_2();
    char _pad0[0x100];          // 0x08
    unsigned __int64 uiFlags;   // 0x108: NiTFlags<unsigned __int64, NiAVObject>
};

// BSTempEffectDebris : BSTempEffect // src: PDB 1.10.155
struct BSTempEffectDebris
{
    virtual void pad_0();
    virtual void pad_1();
    virtual void pad_2();
    virtual void pad_3();
    virtual void pad_4();
    virtual void pad_5();
    virtual void pad_6();
    virtual void pad_7();
    virtual void pad_8();
    virtual void pad_9();
    virtual void pad_10();
    virtual void pad_11();
    virtual void pad_12();
    virtual void pad_13();
    virtual void pad_14();
    virtual void pad_15();
    virtual void pad_16();
    virtual void pad_17();
    virtual void pad_18();
    virtual void pad_19();
    virtual void pad_20();
    virtual void pad_21();
    virtual void pad_22();
    virtual void pad_23();
    virtual void pad_24();
    virtual void pad_25();
    virtual void pad_26();
    virtual void pad_27();
    virtual void pad_28();
    virtual void pad_29();
    virtual void pad_30();
    virtual void pad_31();
    virtual void pad_32();
    virtual void pad_33();
    virtual void pad_34();
    virtual void pad_35();
    virtual void pad_36();
    virtual void pad_37();
    virtual void pad_38();
    virtual void pad_39();
    virtual void pad_40();
    virtual void pad_41();
    virtual void pad_42();
    virtual void pad_43();
    virtual NiAVObject* Get3D();

    char _pad0[8];                  // 0x00: vtable pointer, NiRefObject
    float fLifetime;                // 0x10
    TESObjectCELL* pCell;           // 0x18
    float fAge;                     // 0x20
    bool bInitialized;              // 0x24
    char _pad1[3];                  // 0x25
    unsigned int uiEffectID;        // 0x28
    char _pad2[4];                  // 0x2C
    NiAVObject* sp3D;               // 0x30
    const char* pFilename;          // 0x38
    bool bUseDebrisCounter;         // 0x40
    bool bForceDelete;              // 0x41
    bool b1stPerson;                // 0x42
};

// NiUpdateData // src: PDB 1.10.155
struct NiUpdateData
{
    float fTime;                    // 0x00
    char _pad0[4];
    NiCamera* pCamera;                  // 0x08
    unsigned int Flags;             // 0x10
    unsigned int RenderObjects;     // 0x14
    unsigned int FadeNodeDepth;     // 0x18
};

extern const float real_3f000000;
extern float fDebrisFadeTime_uValue_str;
extern void* TaskQueueInterface_pInstance;
extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

bool BSTempEffect_Update(BSTempEffectDebris* a_this, float afTimeDelta);
void NiAVObject_UpdateSelected(NiAVObject* apObject, NiUpdateData* apUpdateData);
NiNode* TESObjectCELL_DynamicNode(TESObjectCELL* apCell);
void TaskQueueInterface_QueueNodeAttach(void* apTaskQueue, NiAVObject* apObject, NiNode* apParent, bool abAttach, bool abUseParent);
void BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(void* apInstance, NiAVObject* apObject);
void BSShaderUtil_SetMaterialAlpha(NiNode* apNode, float afAlpha, bool abOnlyFade);

// BSTempEffectDebris::Update // src: RTTI
bool __fastcall BSTempEffectDebris_Update(BSTempEffectDebris* a_this, float afTimeDelta)
{
    bool bResult = BSTempEffect_Update(a_this, afTimeDelta);
    if (a_this->bForceDelete)
        return false;

    if (bResult)
    {
        if (a_this->b1stPerson)
        {
            NiAVObject* pObject = a_this->sp3D;
            if (pObject != nullptr)
            {
                if (real_3f000000 < a_this->fAge)
                {
                    a_this->b1stPerson = false;
                    pObject->uiFlags &= ~0x8000ull;

                    void* pTaskQueue = TaskQueueInterface_pInstance;
                    NiAVObject* pDebris = a_this->sp3D;
                    NiNode* pParent = TESObjectCELL_DynamicNode(a_this->pCell);
                    TaskQueueInterface_QueueNodeAttach(pTaskQueue, pDebris, pParent, true, false);
                    BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, a_this->sp3D);
                }
                else
                {
                    NiUpdateData updateData;
                    updateData.fTime = afTimeDelta;
                    updateData.pCamera = nullptr;
                    updateData.RenderObjects = 0;
                    updateData.FadeNodeDepth = 0;
                    updateData.Flags = 0x200;
                    NiAVObject_UpdateSelected(pObject, &updateData);
                }
            }
        }

        float fRemaining = a_this->fLifetime - a_this->fAge;
        if (fRemaining >= 0.0f && fRemaining <= fDebrisFadeTime_uValue_str)
        {
            NiAVObject* p3D = a_this->Get3D();
            if (p3D != nullptr)
            {
                NiNode* pNode = p3D->IsNode_2();
                if (pNode != nullptr)
                    BSShaderUtil_SetMaterialAlpha(pNode, fRemaining / fDebrisFadeTime_uValue_str, true);
            }
        }
    }

    return bResult;
}
}   // namespace ns_BSTempEffectDebris_Update
