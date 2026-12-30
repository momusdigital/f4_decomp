#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "types/BSMeshCombiner.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "enums/ENUM_LOD_MULT.h"

// Scene graph



class NiCloningProcess;
class NiObject : public NiRefObject {
public:
  NiObject *Clone();
  NiObject *Clone(NiCloningProcess &kCloning);
};

struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &other) {
    Set(other.x, other.y, other.z, other.w);
    return *this;
  }
};
struct NiMatrix3 {
  NiPoint4 rows[3];
};
extern void NiMatrix3_FromEulerAnglesXYZ(NiMatrix3 *self, float fXAngle, float fYAngle,
                          float fZAngle);

class NiAVObject : public NiObject {
public:
  char reserved10[0x20];
  NiMatrix3 m_rotate;
  NiPoint3 m_translate;
  float m_fScale;
};


extern void NiObjectNET_SetName(NiAVObject *self, struct BSFixedString &&amName);

// Strings

extern const char str_empty[];

struct BSFixedString {
  BSFixedString(const char *s);
  ~BSFixedString();
  const char *data;
};
extern void BSFixedString_ctor_char(BSFixedString *self, const char *s);
extern void BSFixedString_dtor(BSFixedString *self);
inline BSFixedString::BSFixedString(const char *s) { BSFixedString_ctor_char(this, s); }
inline BSFixedString::~BSFixedString() { BSFixedString_dtor(this); }

extern bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void *self, const char *apString,
                          unsigned __int64 auiMaxLen);
extern void *BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(void *self, const char *apString);

struct BSStringT260 {
  char m_buffer[260];
  char *m_data;
  unsigned short m_len;
  unsigned short m_maxLen;

  BSStringT260(const char *s) : m_data(0), m_len(0), m_maxLen(0) {
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(this, s, 0);
  }
  ~BSStringT260() {
    if (m_data)
      m_data = 0;
  }
  inline unsigned length() const {
    if (m_len == 0xffff) {
      size_t n = (size_t)-1;
      do {
        ++n;
      } while (m_data[n] != 0);
      return (unsigned)n;
    }
    return m_len;
  }
  inline void Truncate(size_t auiLength) {
    // Q14: the local copy keeps the buffer pointer as the base of the store
    size_t index = auiLength;
    if (m_data && index < length()) {
      m_data[index] = 0;
      m_len = (unsigned short)(auiLength <= 0xffff ? auiLength : 0xffff);
    }
  }
  BSStringT260 &operator+=(const char *s) {
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(this, s);
    return *this;
  }
  const char *c_str() const { return m_data ? m_data : str_empty; }
};

// Model database

struct ModelEntry {
  char entryState[0x20];
  NiAVObject *model;
};
struct ModelQueue {
  unsigned lock;
  ModelEntry *head;
  ModelEntry **tail;
};
extern void BSResource_EntryQueue_Push_NiNode(void *, void *);
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    BSResource_EntryQueue_Push_NiNode(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};
struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *);

struct ModelHandle {
  ModelEntry *entry;
  ModelHandle() : entry(0) {}
  ModelHandle(ModelHandle &&other) : entry(other.entry) { other.entry = 0; }
  ~ModelHandle() {
    ModelEntry *current = entry;
    if (current) {
      ModelDatabase *db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(current))
        db->queue.Push(current, 511);
    }
  }
};
struct ModelArgs {
  ENUM_LOD_MULT eLODFadeMult;
  unsigned uiLoadLevel;
  bool bPrepareAfterLoad : 1, bFaceGenModel : 1, bUseErrorMarker : 1,
      bPerformProcess : 1, bCreateFadeNode : 1, bLoadTextures : 1;
  ModelArgs() : eLODFadeMult(LOD_MULT_NONE), uiLoadLevel(0) {
    bPrepareAfterLoad = 1;
    bFaceGenModel = 0;
    bUseErrorMarker = 1;
    bPerformProcess = 1;
    bCreateFadeNode = 0;
    bLoadTextures = 1;
  }
};
extern int BSModelDB_Demand_BSResource(const char *, ModelHandle &, const ModelArgs &);

// Cloning

extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[];
extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_bool_256[];
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;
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
class NiCamera;
struct NiUpdateData {
  NiUpdateData()
      : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
  float fTime;
  NiCamera* pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
};
extern void NiAVObject_Update(NiAVObject *self, NiUpdateData &arData);

// Callees

extern unsigned BSMeshCombiner_AddAllMeshes(BSMeshCombiner *self, NiAVObject *apObject,
                              bool abPreserveMarkers);

class TESBoundObject {
public:
  virtual ~TESBoundObject();
};
class BGSModelMaterialSwap {
public:
  virtual ~BGSModelMaterialSwap();
};
extern bool TESBoundObject_GetLODObjectExists(TESBoundObject *self, bool abWarn);
extern const char *TESModel_GetModel_TESForm(TESBoundObject *apObj);
extern void BGSModelMaterialSwap_SwapMaterials(BGSModelMaterialSwap *self, NiAVObject *ap3D);

struct VisitCaptures {
  bool *combine;
  void *cap30;
  void *cap38;
  void *cap40;
};
extern void BSVisit_TraverseScenegraphNPCollision_lambda_0b16fda2(NiAVObject *obj, VisitCaptures *captures);

class BGSStaticCollection {
public:
  struct REF_COL_DATA {
    NiPoint3 Location, Angle;
    float fScale;
  };
};
typedef BSSimpleList<BGSStaticCollection::REF_COL_DATA> RefList;

struct HandleArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Push(ModelHandle &&handle) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, capacity, sizeof(ModelHandle));
    new (static_cast<ModelHandle *>(data) + index)
        ModelHandle(static_cast<ModelHandle &&>(handle));
  }
};
struct HandleArrayHolder {
  void *unk00;
  HandleArray handles;
};

struct NodeOwner {
  char reserved[0x1c0];
  HandleArrayHolder *holder;
};

template <class T, class Alloc, unsigned Count> class BSTObjectArena {
  void *Reserve();

public:
  template <class U> void Add(const U &value) {
    void *slot = Reserve();
    if (slot)
      new (slot) T(value);
  }
};
struct lambda_f59c794cfdc9024edeac6cb1065b3371 {
  bool *useLOD;
  void *unk08;
  BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> *arena;
  bool *combine;
  BSMeshCombiner *combiner;
  NodeOwner **node;
  void *cap30;
  void *cap38;
  void *cap40;

  int operator()(TESBoundObject *apObj, RefList *apList) const;
};

typedef void (*AttachChildFn)(void *self, NiAVObject *child, bool firstAvail);
typedef const char *(*GetNameFn)(TESBoundObject *self);
typedef const char *(*GetModelFn)(BGSModelMaterialSwap *self);

// src: PC_PDB_2019 0x1402feba0
int lambda_f59c794cfdc9024edeac6cb1065b3371::operator()(TESBoundObject *apObj,
                                                        RefList *apList) const {
  ModelHandle hmodel;
  if (apList) {
    NiPointer<NiAVObject> pModel;
    BGSModelMaterialSwap *swap = 0;
    if (!*useLOD) {
      swap = dynamic_cast<BGSModelMaterialSwap *>(apObj);
      if (!swap)
        return 1;
      BSStringT260 fileName("data\\meshes\\");
      fileName += (*(GetModelFn **)swap)[7](swap);
      BSModelDB_Demand_BSResource(fileName.c_str(), hmodel, ModelArgs());
      pModel = hmodel.entry->model;
      if (pModel) {
        pModel = static_cast<NiAVObject *>(pModel->Clone());
        BGSModelMaterialSwap_SwapMaterials(swap, pModel);
      }
    } else {
      if (!TESBoundObject_GetLODObjectExists(apObj, false))
        return 1;
      BSStringT260 lodFileName(TESModel_GetModel_TESForm(apObj));
      if (lodFileName.length() > 4) {
        lodFileName.Truncate((size_t)lodFileName.length() - 4);
        lodFileName += "_lod.NIF";
        BSModelDB_Demand_BSResource(lodFileName.c_str(), hmodel, ModelArgs());
        pModel = hmodel.entry->model;
      }
    }
    if (pModel) {
      BSFixedString namestr((*(GetNameFn **)apObj)[58](apObj));
      NiObjectNET_SetName(pModel, static_cast<BSFixedString &&>(namestr));
      do {
        NiUpdateData ud;
        NiCloningProcess process(apList->m_item.fScale);
        NiAVObject *copy = static_cast<NiAVObject *>(pModel->Clone(process));
        NiPointer<NiAVObject> clone(copy);
        arena->Add(clone);
        copy->m_translate = apList->m_item.Location;
        NiMatrix3 mat;
        NiMatrix3_FromEulerAnglesXYZ(&mat, apList->m_item.Angle.x, apList->m_item.Angle.y,
                      apList->m_item.Angle.z);
        copy->m_rotate = mat;
        float scale = apList->m_item.fScale;
        copy->m_fScale = scale < 0.0f ? -scale : scale;
        NiAVObject_Update(copy, ud);
        if (*combine)
          BSMeshCombiner_AddAllMeshes(combiner, copy, false);
        else
          (*(AttachChildFn **)*node)[58]((void *)*node, copy, true);
        VisitCaptures captures = {combine, cap30, cap38, cap40};
        BSVisit_TraverseScenegraphNPCollision_lambda_0b16fda2(copy, &captures);
        apList = apList->m_pkNext;
      } while (apList);
      (*node)->holder->handles.Push(static_cast<ModelHandle &&>(hmodel));
    }
  }
  return 1;
}
