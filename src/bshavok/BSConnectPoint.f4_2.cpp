// Functions of bshavok/BSConnectPoint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include <math.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiObject.h"
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <string.h>
#include "BSIntrusiveRefCounted.h"
#include "NiExtraData.h"
#include "types/NiCamera.h"
#include "types/NiCollisionObject.h"
#include "types/ScrapHeap.h"

// @f4 0x141d66e10  bshavok/BSConnectPoint.cpp:789
namespace ns_BSConnectPoint_Parent_FindOrCreateNode {
// BSFixedString::BSFixedString()
void BSFixedString_ctor(BSFixedString* apThis);
// BSFixedString::~BSFixedString()
void BSFixedString_dtor(BSFixedString* apThis);

// A function-local string: built empty, released at scope exit.
class BSFixedStringLocal : public BSFixedString
{
public:
    BSFixedStringLocal() { BSFixedString_ctor(this); }
    ~BSFixedStringLocal() { BSFixedString_dtor(this); }
};

template <class T>
inline T NiAbs(T a)
{
    return a < 0 ? -a : a;
}

class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        w = arPoint.w;
        return *this;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 entry[3];
    NiMatrix3& operator=(const NiMatrix3& arOther)
    {
        entry[0] = arOther.entry[0];
        entry[1] = arOther.entry[1];
        entry[2] = arOther.entry[2];
        return *this;
    }
};

class NiTransform
{
public:
    NiTransform operator*(const NiTransform& arOther) const;
    NiTransform& operator=(const NiTransform& arOther)
    {
        m_Rotate = arOther.m_Rotate;
        m_fScale = arOther.m_fScale;
        m_Translate.x = arOther.m_Translate.x;
        m_Translate.y = arOther.m_Translate.y;
        m_Translate.z = arOther.m_Translate.z;
        return *this;
    }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiQuaternion
{
public:
    void ToRotation(NiMatrix3& arMatrix) const;

    float w;
    float x;
    float y;
    float z;
};



class NiUpdateData
{
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiNode;

class NiAVObject
{
public:
    // Slots 0x00-0x10 are not used here.
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    // Slots 0x28-0x178 are not used here.
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UpdateDownwardPass(NiUpdateData& arData, unsigned int auiFlags);

    static void* operator new(size_t uiSize)
    {
        return MemoryManager::Instance().Allocate(uiSize, 16, true);
    }

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;      // NiPointer<NiCollisionObject>, not used here
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int auiChildArraySize);
    // Slots 0x188-0x1c8 are not used here.
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    // NiTObjectArray<NiPointer<NiAVObject> > m_kChildren (24 bytes), not used here.
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

// NiObjectNET::SetName (not bound in the symbol map).
void NiObjectNET_SetName(NiAVObject* apObject, const BSFixedString& arName);

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abNoAllocate);
};


namespace BSConnectPoint
{
bool GetNewName(const BSFixedString& arName, const char* apSuffix, BSFixedString& arNewName);

class Parent : public BSIntrusiveRefCounted
{
public:
    NiNode* FindParent(NiNode* apRoot, const char* apSuffix, NiNode* apAltSearchRoot) const;
    NiNode* FindOrCreateNode(NiNode* apRoot, const char* apSuffix, NiNode* apAltSearchRoot, void (*aAttachFunc)(NiAVObject*, NiNode*)) const;

    BSFixedString ParentName;
    BSFixedString Name;
    NiQuaternion Rot;
    NiPoint3 Pos;
    float fScale;
};

// src: PC_PDB_2019 0x141d66e10
NiNode* Parent::FindOrCreateNode(NiNode* apRoot, const char* apSuffix, NiNode* apAltSearchRoot, void (*aAttachFunc)(NiAVObject*, NiNode*)) const
{
    NiNode* pNode = 0;
    if (apRoot)
    {
        BSFixedStringLocal newName;
        GetNewName(Name, apSuffix, newName);

        NiAVObject* pObject = BSUtilities::GetObjectByName(apRoot, newName, true, true);
        if (!pObject && apAltSearchRoot)
            pObject = BSUtilities::GetObjectByName(apAltSearchRoot, newName, true, true);
        if (pObject)
            pNode = pObject->IsNode();

        if (!pNode)
        {
            pNode = new NiNode(0);
            NiObjectNET_SetName(pNode, Name);
            Rot.ToRotation(pNode->m_kLocal.m_Rotate);
            pNode->m_kLocal.m_Translate = Pos;
            pNode->m_kLocal.m_fScale = NiAbs(fScale);

            NiNode* pParent = FindParent(apRoot, apSuffix, apAltSearchRoot);
            if (aAttachFunc)
            {
                aAttachFunc(pNode, pParent);
                NiTransform newWorld = pParent->m_kWorld * pNode->m_kLocal;
                pNode->m_kWorld = newWorld;
            }
            else
            {
                pParent->AttachChild(pNode, true);
                NiUpdateData UpdateData;
                UpdateData.fTime = 0.0f;
                UpdateData.pCamera = 0;
                UpdateData.Flags = 0;
                UpdateData.RenderObjects = 0;
                UpdateData.FadeNodeDepth = 0;
                pParent->UpdateDownwardPass(UpdateData, 0);
            }
        }
    }
    return pNode;
}
}
}   // namespace ns_BSConnectPoint_Parent_FindOrCreateNode

// @f4 0x141d677a0  bshavok/BSConnectPoint.cpp:1072
namespace ns_BSConnectPoint_Parents_CreateObject {
class BSFixedString {
public:
    BSFixedString(const char*);
    const char* data;
};
extern unsigned int MemoryManager_Instance_uiinitFence, BSFixedString_QEmptyString_local_static_guard;
extern char MemoryManager_Instance_cbuffer[];
extern BSFixedString BSFurnitureMarkerNode_TagS, BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern void atexit_BSFixedString_QEmptyString_empty();
class MemoryManager {
public:
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    static MemoryManager* GetInstance() {
        if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(uint64_t, unsigned int, bool);
};
class NiExtraData : public NiObject {
public:
    NiExtraData(const BSFixedString&);
    const char* name;
};
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
extern BSFixedString BSConnectPoint_Parents_TagS;
class NiExtraDataNamed : public NiObject {};
namespace BSConnectPoint {
struct ParentArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    ParentArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
class Parents : public NiExtraData {
public:
    ParentArray parents;
    Parents();
    virtual ~Parents();
    static NiObject* CreateObject();
};
}namespace BSConnectPoint {
inline Parents::Parents() : NiExtraData(BSConnectPoint_Parents_TagS) {}
}
void NiExtraData_SetName(NiExtraData*, const BSFixedString&);
// src: PC_PDB_2019 0x141d677a0
NiObject* BSConnectPoint::Parents::CreateObject() {
    void* storage = MemoryManager::GetInstance()->Allocate(sizeof(Parents), 0, false);
    Parents* node = storage ? new(storage) Parents : 0;
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new(&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    NiExtraData_SetName(node, BSFixedString_QEmptyString_empty);
    return node;
}
}   // namespace ns_BSConnectPoint_Parents_CreateObject

// @f4 0x141d678c0  bshavok/BSConnectPoint.cpp:955
namespace ns_BSConnectPoint_Parents_ctor_uint {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);


// The name the connect point parents are stored under.
extern BSFixedString BSConnectPoint_Parents_TagS;

// Named data attached to a scene graph object.  src: PC_PDB_2019 NiExtraData, f4decomp_symbols.json (NiExtraData ctor)
class NiExtraData {
public:
    NiExtraData(const BSFixedString& arName);
    virtual ~NiExtraData();

    uint32_t m_uiRefCount;
    BSFixedString m_kName;
};

namespace BSConnectPoint {

// A point a part attaches to its parent at.  src: PC_PDB_2019 BSConnectPoint::Parent
class Parent {
public:
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    Parent(const Parent& arParent);

    uint32_t uiRefCount;
    BSFixedString ParentName;
    BSFixedString Name;
    float Rot[4];
    float Pos[3];
    float fScale;
};

// A BSTArray<BSTSmartPointer<Parent>> on the heap allocator.
struct Unknown_Array {
    Unknown_Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, 8);
    }

    void Add(Parent* apParent)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Parent** slot = static_cast<Parent**>(allocator.data) + index;
            if (slot) {
                *slot = apParent;
                if (apParent) {
                    _InterlockedIncrement(reinterpret_cast<long*>(&apParent->uiRefCount));
                }
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The parents of a connect point set.  src: PC_PDB_2019 BSConnectPoint::Parents
class Parents : public NiExtraData {
public:
    Parents(uint32_t auiParents, const Parent* apArray);
    virtual ~Parents();

    Unknown_Array pParentA;
};

// Builds the set from auiParents copies of the parents in apArray.  src: PC_PDB_2019 0x141d678c0
Parents::Parents(uint32_t auiParents, const Parent* apArray) : NiExtraData(BSConnectPoint_Parents_TagS)
{
    pParentA.Reserve(auiParents);
    for (uint32_t i = 0; i < auiParents; ++i) {
        pParentA.Add(new Parent(apArray[i]));
    }
}

}
}   // namespace ns_BSConnectPoint_Parents_ctor_uint

// @f4 0x141d6b950  bshavok/BSConnectPoint.cpp:462
namespace ns_BSConnectPoint_SkinAttach_KillOldBones {
class NiNode;
class NiAVObject;
class NiObjectNET {
public:
  virtual void ObjectMethod0();
  virtual void ObjectMethod1();
  virtual void ObjectMethod2();
  virtual void ObjectMethod3();
  virtual NiNode *IsNode() throw();
  virtual void ObjectMethod5();
  virtual void ObjectMethod6();
  virtual void ObjectMethod7();
  virtual void ObjectMethod8();
  virtual void ObjectMethod9();
  virtual void ObjectMethod10();
  virtual void ObjectMethod11();
  virtual void ObjectMethod12();
  virtual void ObjectMethod13();
  virtual void ObjectMethod14();
  virtual void ObjectMethod15();
  virtual void ObjectMethod16();
  virtual void ObjectMethod17();
  virtual void ObjectMethod18();
  virtual void ObjectMethod19();
  virtual void ObjectMethod20();
  virtual void ObjectMethod21();
  virtual void ObjectMethod22();
  virtual void ObjectMethod23();
  virtual void ObjectMethod24();
  virtual void ObjectMethod25();
  virtual void ObjectMethod26();
  virtual void ObjectMethod27();
  virtual void ObjectMethod28();
  virtual void ObjectMethod29();
  virtual void ObjectMethod30();
  virtual void ObjectMethod31();
  virtual void ObjectMethod32();
  virtual void ObjectMethod33();
  virtual void ObjectMethod34();
  virtual void ObjectMethod35();
  virtual void ObjectMethod36();
  virtual void ObjectMethod37();
  virtual void ObjectMethod38();
  virtual void ObjectMethod39();
  virtual void ObjectMethod40();
  virtual void ObjectMethod41();
  virtual void ObjectMethod42();
  virtual void ObjectMethod43();
  virtual void ObjectMethod44();
  virtual void ObjectMethod45();
  virtual void ObjectMethod46();
  virtual void ObjectMethod47();
  virtual void ObjectMethod48();
  virtual void ObjectMethod49();
  virtual void ObjectMethod50();
  virtual void ObjectMethod51();
  virtual void ObjectMethod52();
  virtual void ObjectMethod53();
  virtual void ObjectMethod54();
  virtual void ObjectMethod55();
  virtual void ObjectMethod56();
  virtual void ObjectMethod57();
  virtual void ObjectMethod58();
  virtual void ObjectMethod59();
  virtual void ObjectMethod60();
  virtual void DetachChild(NiAVObject *apChild) throw();
  NiExtraData *GetExtraData(const BSFixedString &kKey) const throw();
};
class NiAVObject : public NiObjectNET {
public:
  char objectData[0x28 - sizeof(NiObjectNET)];
  NiNode *m_pkParent;
};
class NiNode : public NiAVObject {
public:
  char nodeData[0x134 - sizeof(NiAVObject)];
  unsigned short m_usChildCount;
};
extern BSFixedString BSConnectPoint_Parents_TagS;

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
class BSScrapArrayAllocator {
public:
  ScrapHeap* heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate() throw();
};
struct ScrapFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};
class BoneArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BoneArray(unsigned reserve) throw() {
    BSTArrayBase_ctor(this);
    InitialReserve(reserve);
  }
  void InitialReserve(unsigned reserve) throw() {
    ScrapFunctor functor = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, &functor, reserve, sizeof(NiAVObject *));
  }
  ~BoneArray() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
extern bool bhkUtilFunctions_RecalcPhysicsSystem_BSScrapArray_NiAVObject(const BoneArray &arArray) throw();

struct BSFlattenedBoneRef {
  NiAVObject *pObject;
  int iIndex;
};
struct KillEntry {
  NiAVObject *key;
  BSFlattenedBoneRef value;
  KillEntry *next;
};
struct KillMap {
  char header[0xc];
  unsigned capacity;
  char storage[0x2020 - 0x10];
  KillEntry *entries;
  struct iterator {
    KillEntry *cur, *end;
    iterator(KillEntry *c, KillEntry *e) : cur(c), end(e) {}
    KillEntry &operator*() const { return *cur; }
    bool AtEmpty() const { return cur < end && !cur->next; }
    void operator++() {
      do
        ++cur;
      while (cur < end && !cur->next);
    }
    bool operator!=(const iterator &rhs) const { return cur != rhs.cur; }
  };
  iterator begin() const {
    iterator it(0, 0);
    if (entries) {
      it.end = entries + capacity;
      it.cur = entries;
      while (it.AtEmpty())
        ++it.cur;
    }
    return it;
  }
  iterator end() const {
    KillEntry *last = entries ? entries + capacity : 0;
    return iterator(last, last);
  }
};

namespace BSConnectPoint {
class SkinAttach;
}
struct KillBoneFunctor {
  BSConnectPoint::SkinAttach *pThis;
  BoneArray &physicsBoneA;
};
struct CollectBoneFunctor {
  KillBoneFunctor *pOuter;
  NiNode **ppTarget;
  BoneArray &physicsBoneA;
};
extern void NiNode_ForEachChild_lambda_c6a322de(NiAVObject *apRoot, const CollectBoneFunctor &arFunctor) throw();

namespace BSConnectPoint {
class SkinAttach {
public:
  KillMap kKillMap;
  void *spOriginData;
  NiNode *KillOldBones(NiNode *apSource, bool &arbKeptAnyBones);
};

// src: PC_PDB_2019 0x141d6b950
NiNode *SkinAttach::KillOldBones(NiNode *apSource, bool &arbKeptAnyBones) {
  BoneArray physicsBoneA(64);
  arbKeptAnyBones = true;
  {
    KillBoneFunctor kill = {this, physicsBoneA};
    for (KillEntry &entry : kKillMap) {
      NiAVObject *pOld = entry.key;
      if (pOld) {
        NiNode *pOldNode = pOld->IsNode();
        if (pOldNode && entry.value.iIndex < 0) {
          NiNode *pNewNode = entry.value.pObject->IsNode();
          if (pNewNode) {
            CollectBoneFunctor collect = {&kill, &pNewNode, kill.physicsBoneA};
            NiNode_ForEachChild_lambda_c6a322de(pOldNode, collect);
          }
        }
        NiNode *pParent = pOld->m_pkParent;
        if (pParent)
          pParent->DetachChild(pOld);
      }
    }
  }
  if (!apSource->m_usChildCount && !apSource->GetExtraData(BSConnectPoint_Parents_TagS)) {
    NiNode *pParent = apSource->m_pkParent;
    pParent->DetachChild(apSource);
    apSource = pParent;
    arbKeptAnyBones = false;
  }
  if (physicsBoneA.size)
    bhkUtilFunctions_RecalcPhysicsSystem_BSScrapArray_NiAVObject(physicsBoneA);
  return apSource;
}
} // namespace BSConnectPoint
}   // namespace ns_BSConnectPoint_SkinAttach_KillOldBones
