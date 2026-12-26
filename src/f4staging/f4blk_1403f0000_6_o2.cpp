// src/f4staging/f4blk_1403f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <stdint.h>

// @f4 0x1403f62f0
namespace f4m_1403f62f0 {
class NiNode;
struct NiRTTI { const char* name; const NiRTTI* base; };
extern NiRTTI DAT_145fff100;
class NiAVObject;
struct SceneMethods {
    void* objectMethods[2];
    const NiRTTI* (*GetRTTI)(NiAVObject*);
    void* castObject;
    NiNode* (*AsNode)(NiAVObject*);
    void* sceneMethods[40];
    void (*SetAppCulled)(NiAVObject*,bool);
};
class NiAVObject { public: SceneMethods* methods; unsigned char sceneData[0x100]; unsigned flags; };
class NiNode : public NiAVObject { public:
    unsigned char nodeData[0x18]; NiAVObject** children;
    unsigned short capacity,count; unsigned char state[12];
};
class BSValueNode : public NiNode { public: unsigned char valueFlags; unsigned value; };
class BGSAddonNode { public:
    unsigned char formData[0xb8]; void* sound; unsigned short index; unsigned char flags;
    void AddMasterParticleSystemToManager(BSValueNode*);
};
class TESDataHandler { public: BGSAddonNode* GetAddonNode(unsigned); };
extern TESDataHandler* DAT_1458cf080;
struct ParticleVisitor {};
void FUN_140423250(BSValueNode*,const ParticleVisitor&);
class TESObjectREFR { public: static bool AddMasterParticleAddonNodes(NiNode*,bool); };

// src: PC_PDB_2019 0x1403f62f0
bool TESObjectREFR::AddMasterParticleAddonNodes(NiNode* apNode,bool abUsePosAdjust)
{
    bool added=false;
    if (apNode) {
        for (const NiRTTI* type=apNode->methods->GetRTTI(apNode);type;type=type->base) {
            if (type!=&DAT_145fff100) continue;
            BSValueNode* node=static_cast<BSValueNode*>(apNode);
            BGSAddonNode* addon=DAT_1458cf080->GetAddonNode(node->value);
            if (addon && (addon->flags&1)) {
                if (abUsePosAdjust) node->valueFlags|=2;
                else node->valueFlags&=~2;
                addon->AddMasterParticleSystemToManager(node);
                node->methods->SetAppCulled(node,false);
                if (addon->sound) {
                    FUN_140423250(node,ParticleVisitor());
                }
                added=true;
            }
            break;
        }
        if (!(apNode->flags&1)) {
            for (unsigned i=0;i<apNode->count;++i) {
                NiAVObject* child=apNode->children[i];
                if (child) {
                    NiNode* branch=child->methods->AsNode(child);
                    if (branch) added|=AddMasterParticleAddonNodes(branch,abUsePosAdjust);
                }
            }
        }
    }
    return added;
}
}   // namespace f4m_1403f62f0

// @f4 0x1403f6440
namespace f4m_1403f6440 {
struct RTTIType_1403f6440
{
    void* pad00;
    RTTIType_1403f6440* parent;         // 0x08
};

struct Record_1403f6440
{
    char pad00[0xc2];
    uint8_t flags;                      // 0xc2
};

class Node_1403f6440;

class Child_1403f6440
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual Node_1403f6440* AsNode();                       // 0x20
};

class Node_1403f6440
{
public:
    virtual void v00();
    virtual void v01();
    virtual RTTIType_1403f6440* GetRTTI();                  // 0x10
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void SetFlag(bool flag);                        // 0x168

    char pad08[0x128 - 8];
    Child_1403f6440** children;         // 0x128
    char pad130[2];
    uint16_t childCount;                // 0x132
    char pad134[0x144 - 0x134];
    uint32_t formId;                    // 0x144
};

extern RTTIType_1403f6440 DAT_145fff100;
extern void* DAT_1458cf080;

Record_1403f6440* FUN_1401128c0(void* table, uint32_t id);

bool FUN_1403f6440(Node_1403f6440* node)
{
    if (!node)
        return false;
    bool result = false;
    for (RTTIType_1403f6440* type = node->GetRTTI(); type; type = type->parent)
    {
        if (type == &DAT_145fff100)
        {
            Record_1403f6440* record = FUN_1401128c0(DAT_1458cf080, node->formId);
            if (record && (record->flags & 1))
            {
                node->SetFlag(true);
                result = true;
            }
            break;
        }
    }
    for (uint32_t i = 0; i < node->childCount; ++i)
    {
        Child_1403f6440* child = node->children[i];
        if (child)
        {
            Node_1403f6440* sub = child->AsNode();
            if (sub)
                result |= FUN_1403f6440(sub);
        }
    }
    return result;
}
}   // namespace f4m_1403f6440

// @f4 0x1403f6520
namespace f4m_1403f6520 {
struct NiRTTI
{
    const char* pName;
    const NiRTTI* pBaseRTTI;
};

extern NiRTTI DAT_145fff100;

class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void vfn08();
    virtual const NiRTTI* GetRTTI() const;
    virtual void vfn18();
    virtual NiNode* IsNode();
};

class NiNode : public NiAVObject
{
public:
    uint8_t pad08[0x120];
    NiAVObject** ppChildren;   // +0x128
    uint16_t usCapacity;       // +0x130
    uint16_t usSize;           // +0x132
    uint16_t usNumChildren;    // +0x134
};

class BSValueNode : public NiNode
{
public:
    uint8_t pad138[0x0c];
    uint32_t uiValue;          // +0x144
};

class BGSAddonNode
{
public:
    uint8_t pad00[0x70];
    BSFixedString strModel;    // +0x70
    uint8_t pad78[0x40];
    void* pSound;              // +0xb8
};

class TESDataHandler
{
public:
    BGSAddonNode* GetAddonNode(uint32_t auiIndex);
};

class bhkWorld
{
public:
    static bool RemoveObjects(NiAVObject* apObject, bool abFlag1, bool abFlag2);
};

class TaskQueueInterface
{
public:
    void QueueNodeRemoveAllChildren(NiNode* __restrict apNode);
};

struct StopAddonSoundVisitor
{
    bool bUnused;
};

extern TESDataHandler* DAT_1458cf080;
extern TaskQueueInterface* DAT_145ac64f0;
extern void FUN_1404234b0(NiNode* apNode, StopAddonSoundVisitor& arVisitor);

static inline bool IsKindOf(const NiRTTI* apRTTI, const NiRTTI* apTarget)
{
    while (apRTTI)
    {
        if (apRTTI == apTarget)
        {
            return true;
        }
        apRTTI = apRTTI->pBaseRTTI;
    }
    return false;
}

class TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x1403f6520
    static bool RemoveAddonNodes(NiNode* apNode);
};

bool TESObjectREFR::RemoveAddonNodes(NiNode* apNode)
{
    if (!apNode)
    {
        return false;
    }

    bool bRemoved = false;
    if (IsKindOf(apNode->GetRTTI(), &DAT_145fff100))
    {
        bhkWorld::RemoveObjects(apNode, true, true);
        BGSAddonNode* pAddon = DAT_1458cf080->GetAddonNode(static_cast<BSValueNode*>(apNode)->uiValue);
        if (pAddon)
        {
            if (pAddon->pSound)
            {
                StopAddonSoundVisitor kVisitor = {};
                FUN_1404234b0(apNode, kVisitor);
            }
            if (pAddon->strModel.QLength() && apNode->usNumChildren != 0)
            {
                DAT_145ac64f0->QueueNodeRemoveAllChildren(apNode);
                bRemoved = true;
            }
        }
    }

    for (uint32_t i = 0; i < apNode->usSize; ++i)
    {
        NiAVObject* pChild = apNode->ppChildren[i];
        if (pChild)
        {
            NiNode* pChildNode = pChild->IsNode();
            if (pChildNode)
            {
                RemoveAddonNodes(pChildNode);
            }
        }
    }

    return bRemoved;
}
}   // namespace f4m_1403f6520

// @f4 0x1403f6640
namespace f4m_1403f6640 {
extern uint64_t DAT_145fff100;

struct ListNode {
  uint64_t unknown0;
  ListNode *next;
};

typedef void* (__fastcall *VFuncT)(void*);
typedef void (__fastcall *VFuncIT)(void*, int);

void FUN_1403f6640(int64_t *a1)
{
  ListNode *p;
  int64_t *child;

  if (a1 == 0) return;
  for (uint32_t i = 0; i < (uint32_t)*(uint16_t*)((uint8_t*)a1 + 0x132); i++) {
     int64_t **arr = *(int64_t***)((uint8_t*)a1 + 0x128);
     int64_t *node = arr[i];
     if (node != 0) {
        child = (int64_t*)(*(VFuncT**)node)[4](node);
        if (child != 0) {
           for (p = (ListNode*)(*(VFuncT**)child)[2](child); p != 0; p = p->next) {
              if (p == (ListNode*)&DAT_145fff100) {
                 (*(VFuncIT**)a1)[0x3f](a1, (int)i);
                 i--;
                 goto next_iteration;
              }
           }
           FUN_1403f6640(child);
        }
     }
  next_iteration:
     ;
  }
}
}   // namespace f4m_1403f6640

// @f4 0x1403f6710
namespace f4m_1403f6710 {
class NiNode;

// Scene graph object; slot 4 returns the object as a node, or null.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* IsNode();
};

// Scene graph node: object flags and the child array.
class NiNode : public NiAVObject {
public:
    uint8_t unk008[0x108 - 0x8];
    uint64_t flags;
    uint8_t unk110[0x128 - 0x110];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t size;

    bool HasPendingFlag() const { return ((flags >> 49) & 1) != 0; }
};

void* FUN_141ac9a70();
void FUN_141accdc0(void* manager, NiNode* node, float delay, int flags);

// src: reasoned name; walks the node tree and passes every node with flag bit 49 set to the manager.
bool ProcessFlaggedNodes(NiNode* node)
{
    bool processed = false;
    if (!node) {
        return false;
    }
    if (node->HasPendingFlag()) {
        FUN_141accdc0(FUN_141ac9a70(), node, 0.0f, 0);
        processed = true;
    }
    for (uint32_t i = 0; i < node->size; ++i) {
        NiAVObject* child = node->children[i];
        if (child) {
            NiNode* childNode = child->IsNode();
            if (childNode) {
                ProcessFlaggedNodes(childNode);
            }
        }
    }
    return processed;
}
}   // namespace f4m_1403f6710

// @f4 0x1403f67c0
namespace f4m_1403f67c0 {
// Run-time type record: each record links to the record of its base type.
struct TypeRecord {
    const char* name;
    TypeRecord* base;
};

class SceneObject;

// Embedded child array: block, capacity, slot count and number of slots in use.
struct ChildArray {
    SceneObject** data;
    uint16_t maxSize;
    uint16_t size;
    uint16_t usedCount;
};

class SceneObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual TypeRecord* GetTypeRecord();
    virtual void Slot3();
    virtual SceneObject* AsContainer();
private:
    unsigned char unknown[0x120];
public:
    ChildArray children;
};

extern TypeRecord DAT_145fff100;

// True when this object is of the type recorded at DAT_145fff100 and has children in use, or when any child
// container (searched recursively) is.
bool FUN_1403f67c0(SceneObject* self)
{
    if (!self)
        return false;

    TypeRecord* type = self->GetTypeRecord();
    while (type) {
        if (type == &DAT_145fff100) {
            if (self->children.usedCount)
                return true;
            break;
        }
        type = type->base;
    }

    for (unsigned int i = 0; i < self->children.size; ++i) {
        SceneObject* item = self->children.data[i];
        if (!item)
            continue;
        SceneObject* container = item->AsContainer();
        if (!container)
            continue;
        if (FUN_1403f67c0(container))
            return true;
    }
    return false;
}
}   // namespace f4m_1403f67c0

// @f4 0x1403f6880
namespace f4m_1403f6880 {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* FUN_141cadef0();

unsigned char FUN_1403f6880()
{
	Result0* r0 = FUN_141cadef0();
	Result0* v0 = r0;
	if (v0)
	{
	unsigned int v1 = v0->u18 >> 4;
	if (((unsigned char)(v1) & 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1403f6880

// @f4 0x1403f68b0
namespace f4m_1403f68b0 {
// Gives every time controller of a scene object, and of all objects below it, the phase the caller chose.
// Names from the PDB (src: PDB 1.10.155): RandomizeAddons, the controller list and its fields, the node's children
// array and its accessors, IsNode; the class names also from RTTI. The Ni types are private stand-ins until include/
// has them, with offset names for the ranges this function does not touch.

class NiNode;
class NiRTTI;

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (NiTObjectArray over NiTArray: member names and accessors)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

    T*       m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// src: RTTI; slots from PDB 1.10.155
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

// src: RTTI; members from PDB 1.10.155
class NiTimeController : public NiObject
{
public:
    uint8_t                     unknown010[0x8];
    float                       m_fPhase;   // 18
    uint8_t                     unknown01C[0x24];
    NiPointer<NiTimeController> m_spNext;   // 40
};

// src: RTTI; members from PDB 1.10.155
class NiObjectNET : public NiObject
{
public:
    uint8_t                     unknown010[0x8];
    NiPointer<NiTimeController> m_spControllers;   // 18
    uint8_t                     unknown020[0x8];
};

// src: RTTI
class NiAVObject : public NiObjectNET
{
public:
    uint8_t unknown028[0xF8];
};

// src: RTTI; members from PDB 1.10.155
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 120
};

// src: RTTI; function name from PDB 1.10.155
class TESObjectREFR
{
public:
    static void RandomizeAddons(NiAVObject* object, float phase);
};

void TESObjectREFR::RandomizeAddons(NiAVObject* object, float phase)
{
    if (!object)
        return;

    for (NiTimeController* controller = object->m_spControllers; controller; controller = controller->m_spNext)
        controller->m_fPhase = phase;

    NiNode* node = object->IsNode();
    if (node)
    {
        for (unsigned int i = 0; i < node->m_kChildren.GetSize(); ++i)
            RandomizeAddons(node->m_kChildren.GetAt(i), phase);
    }
}
}   // namespace f4m_1403f68b0

// @f4 0x1403f6940
namespace f4m_1403f6940 {
void FUN_1404242b0(void* a, const bool* flag);

void FUN_1403f6940(void* a, bool flag)
{
    bool copy = flag;
    FUN_1404242b0(a, &copy);
}
}   // namespace f4m_1403f6940

// @f4 0x1403f6960
namespace f4m_1403f6960 {
struct NiRTTI {
  const char *pcName;
  const NiRTTI *pkBaseRTTI;
};

class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual void *IsFadeNode();
  virtual NiNode *IsNode();
  bool IsKindOf(const NiRTTI *pkRTTI) const {
    for (const NiRTTI *pkType = GetRTTI(); pkType; pkType = pkType->pkBaseRTTI)
      if (pkType == pkRTTI)
        return true;
    return false;
  }
  char pad08[0x120 - 8];
};

template <class T> class NiPointer {
public:
  T *m_pObject;
};

template <class T> struct NiTObjectArray {
  void *vtbl;
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
  unsigned short GetSize() const { return m_usSize; }
  T &GetAt(unsigned int i) { return m_pBase[i]; }
};

class NiNode : public NiAVObject {
public:
  NiTObjectArray<NiPointer<NiAVObject> > m_children;
  char pad138[8];
};

class BSValueNode : public NiNode {
public:
  char pad140[4];
  int iValue;
};

class NiLight : public NiAVObject {};
class BSLight;

class TESObjectREFR;
class TESObjectLIGH {
public:
  char pad00[0x70];
  BSFixedString texture;
  char pad78[0x154 - 0x78];
  unsigned int flags;
  bool IsOffByDefault() const { return ((flags >> 5) & 1) != 0; }
  NiLight *GenDynamic(TESObjectREFR *apRequester, NiAVObject *apModel, bool abForceDynamic, bool abUseLightRadius,
                      bool abAffectRequesterOnly, NiPointer<BSLight> *apBSLightOut, float afShadowDepthBias,
                      bool abForceShadowsOff) throw();
};

class BGSAddonNode {
public:
  char pad00[0xb8];
  TESObjectLIGH *pLight;
};

class TESDataHandler {
public:
  BGSAddonNode *GetAddonNode(unsigned int aiIndex) throw();
};

class ShadowSceneNode {
public:
  void RemoveLight(NiLight *apLight) throw();
};

class TaskQueueInterface {
public:
  void QueueNodeDetach(NiAVObject *__restrict apObject) throw();
};

extern NiRTTI DAT_145fff100;
extern TESDataHandler *DAT_1458cf080;
extern ShadowSceneNode *DAT_146721b70;
extern TaskQueueInterface *DAT_145ac64f0;

struct FindLightFunctor {
  NiLight **ppLight;
  FindLightFunctor(NiLight **appLight) : ppLight(appLight) {}
};
struct EnableLightFunctor {};
struct DisableLightFunctor {};

extern int FUN_140423650(NiAVObject *apObject, FindLightFunctor &arFunctor) throw();
extern int FUN_140423330(NiAVObject *apObject, EnableLightFunctor &arFunctor) throw();
extern int FUN_140423990(NiAVObject *apObject, FindLightFunctor &arFunctor) throw();
extern int FUN_1404241e0(NiAVObject *apObject, DisableLightFunctor &arFunctor) throw();

class TESObjectREFR {
public:
  static void ShowDefaultOffAddonLights(NiNode *apNode, bool abShow, bool abForceShadowsOff);
};

// src: PC_PDB_2019 0x1403f6960
void TESObjectREFR::ShowDefaultOffAddonLights(NiNode *apNode, bool abShow, bool abForceShadowsOff) {
  if (!apNode)
    return;
  if (apNode->IsKindOf(&DAT_145fff100)) {
    BGSAddonNode *pAddon = DAT_1458cf080->GetAddonNode(static_cast<BSValueNode *>(apNode)->iValue);
    if (pAddon) {
      TESObjectLIGH *pLight = pAddon->pLight;
      if (pLight && pLight->IsOffByDefault() && !pLight->texture.QLength()) {
        NiLight *ptestLight = 0;
        if (abShow) {
          FUN_140423650(apNode, FindLightFunctor(&ptestLight));
          if (!ptestLight) {
            pLight->GenDynamic(0, apNode, true, true, false, 0, 0.0f, abForceShadowsOff);
            FUN_140423330(apNode, EnableLightFunctor());
          }
        } else {
          FUN_140423990(apNode, FindLightFunctor(&ptestLight));
          if (ptestLight) {
            if (DAT_146721b70)
              DAT_146721b70->RemoveLight(ptestLight);
            DAT_145ac64f0->QueueNodeDetach(ptestLight);
          }
          FUN_1404241e0(apNode, DisableLightFunctor());
        }
      }
    }
  }
  for (unsigned int i = 0; i < apNode->m_children.GetSize(); ++i) {
    NiAVObject *pChild = apNode->m_children.GetAt(i).m_pObject;
    if (pChild) {
      NiNode *pNode = pChild->IsNode();
      if (pNode)
        ShowDefaultOffAddonLights(pNode, abShow, abForceShadowsOff);
    }
  }
}
}   // namespace f4m_1403f6960

// @f4 0x1403f6b30
namespace f4m_1403f6b30 {
extern "C" void* DAT_145a73360;
extern "C" bool FUN_140cdcf40(void* a, void* b, uint32_t c);
extern "C" bool FUN_1400963f0(void* self, uint32_t flags);

struct Cls_1403f6b30 {
    uint8_t unk00[0x100];
    void* ptr100;
};

extern "C" bool FUN_1403f6b30(Cls_1403f6b30* self)
{
    bool ok = FUN_140cdcf40(DAT_145a73360, self, 0x400000);
    if (ok) {
        return !FUN_1400963f0(self->ptr100, 8);
    }
    return FUN_1400963f0(self->ptr100, 8);
}
}   // namespace f4m_1403f6b30

// @f4 0x1403f6ce0
namespace f4m_1403f6ce0 {
extern "C" void* DAT_1458d53f0;
extern "C" void FUN_141c93980(void* self, void* name, uint8_t flag, uint8_t flag2);

extern "C" void FUN_1403f6ce0(void* self)
{
    void* result = reinterpret_cast<void*(*)(void*)>((*reinterpret_cast<void***>(self))[0x460 / 8])(self);
    if (result != nullptr) {
        FUN_141c93980(result, &DAT_1458d53f0, 1, 1);
    }
}
}   // namespace f4m_1403f6ce0

// @f4 0x1403f6d20
namespace f4m_1403f6d20 {
// Reasoned: whether a form is not an actor (form type 0x41).
struct FUN_1403f6d20_Form
{
    bool FUN_1403f6d20();

    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

inline FUN_1403f6d20_Form* FUN_1403f6d20_AsActor(FUN_1403f6d20_Form* form)
{
    return form->formType == 0x41 ? form : NULL;
}

bool FUN_1403f6d20_Form::FUN_1403f6d20()
{
    return FUN_1403f6d20_AsActor(this) == NULL ? true : false;
}
}   // namespace f4m_1403f6d20

// @f4 0x1403f6d40
namespace f4m_1403f6d40 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
extern uint64_t DAT_1459d72e0;
extern uint64_t DAT_1459d7318;
extern uint64_t DAT_1459d7350;

uint8_t FUN_1403f6d40(int64_t argument1)

{
  int64_t *value1;
  char value2;
  
  value1 = (int64_t *)(argument1 + 0x50);
  value2 = (char)((*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(argument1 + 0x50) + 8)))((uint64_t)(value1), (uint64_t)(DAT_1459d72e0), (uint64_t)(0)));
  if (value2 == '\0') {
    value2 = (char)((*reinterpret_cast<const StoredCallback2*>((*value1 + 8)))((uint64_t)(value1), (uint64_t)(DAT_1459d7318), (uint64_t)(0)));
    if (value2 == '\0') {
      value2 = (char)((*reinterpret_cast<const StoredCallback3*>((*value1 + 8)))((uint64_t)(value1), (uint64_t)(DAT_1459d7350), (uint64_t)(0)));
      if (value2 == '\0') {
        return 0;
      }
    }
  }
  return 1;
}
}   // namespace f4m_1403f6d40

// @f4 0x1403f6db0
namespace f4m_1403f6db0 {
extern "C" void FUN_140089c70(void* self, void* arg, uint8_t flag);

struct VTable_1403f6db0 {
    uint64_t unk_field_1[197];
    bool (*func628)(void* self);
};

struct Obj_1403f6db0 {
    uint64_t unk_field_2[10];
    VTable_1403f6db0* vtable;
};

extern "C" void FUN_1403f6db0(Obj_1403f6db0* self, void* arg)
{
    VTable_1403f6db0* vtable = *reinterpret_cast<VTable_1403f6db0**>(reinterpret_cast<uint8_t*>(self) - 0x50);
    Obj_1403f6db0* base = reinterpret_cast<Obj_1403f6db0*>(reinterpret_cast<uint8_t*>(self) - 0x50);
    bool result = vtable->func628(base);
    if (arg != nullptr) {
        FUN_140089c70(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xB0), arg, static_cast<uint8_t>(result));
    }
}
}   // namespace f4m_1403f6db0

// @f4 0x1403f6e00
namespace f4m_1403f6e00 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual unsigned __int64 V125();
};

void FUN_140c6bdd0(unsigned __int64, unsigned __int64, unsigned int);

void FUN_1403f6e00(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = apThis->V125();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	FUN_140c6bdd0(v0, auiArg1, 0);
	return;
	}
}
}   // namespace f4m_1403f6e00
