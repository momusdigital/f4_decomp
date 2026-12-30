// Functions of bsmain/BSMasterParticleSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include <string.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <stdlib.h>
#include "shared/CountedList.h"
#include "shared/SortedRange.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/NiStream.h"
#include "types/NiParticleSystem.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "types/NiCollisionObject.h"
#include "types/NiCamera.h"
#include "types/NiUpdateData.h"

// @f4 0x141cf9d80  bsmain/BSMasterParticleSystem.cpp:437
namespace ns_BSMasterParticleSystem_CopyMembers {
struct BSMasterParticleSystem;
struct Arg1;

struct BSMasterParticleSystem
{
	char pad00[0x17a];
	unsigned short usMaxEmitterObj;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x17a];
	unsigned short u17a;
};

void NiNode_CopyMembers();

void BSMasterParticleSystem::CopyMembers(Arg1* apDest)
{
	NiNode_CopyMembers();
	unsigned short u17a2 = usMaxEmitterObj;
	apDest->u17a = (unsigned short)u17a2;
}
}   // namespace ns_BSMasterParticleSystem_CopyMembers

// @f4 0x141cf9dc0  bsmain/BSMasterParticleSystem.cpp:454
// Node: vptr at 0, accumulator at +0x08; Slot5 at vtable+0x28.
class Node118 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual uint64_t Slot5(void*, int);

    uint64_t f08;           // +0x08
};

// Second param: node pointer at +0x398.
struct P2_118 {
    char pad1[0x398];       // Q4 debt (0x00-0x397)
    Node118* f398;          // +0x398
};

extern void NiNode_LoadBinary(void*, void*);
extern void NiStream_ReadMultipleLinkIDs(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls141cf9dc0 {
public:
    char pad1[0x17A];       // Q4 debt (0x00-0x179)
    char f17a;              // +0x17a (address only)

    void BSMasterParticleSystem_LoadBinary(P2_118* p2);
};

void Cls141cf9dc0::BSMasterParticleSystem_LoadBinary(P2_118* self)
{
    NiNode_LoadBinary(this, self);
    Node118* n = self->f398;
    uint64_t v = n->Slot5(&f17a, 2);
    n->f08 += v;
    NiStream_ReadMultipleLinkIDs(self);
}

// @f4 0x141cf9e20  bsmain/BSMasterParticleSystem.cpp:464
namespace ns_BSMasterParticleSystem_LinkObject {
class NiStream;

class NiNode
{
public:
    virtual void Slot0();
    virtual void LinkObject(NiStream& stream);
    char pad08[0x158 - 8];
};

struct NiObject_141cf9e20;

struct PtrArray_141cf9e20
{
    NiObject_141cf9e20** data;
};

uint32_t NiStream_GetNumberOfLinkIDs(NiStream* stream);
NiObject_141cf9e20* NiStream_GetObjectFromLinkID(NiStream* stream);
void BSTArray_NiParticles_BSTArrayHeapAllocator_SetSize(PtrArray_141cf9e20* array, uint32_t count);

class BSMasterParticleSystem : public NiNode
{
public:
    void BSMasterParticleSystem_LinkObject(NiStream& stream);

    PtrArray_141cf9e20 particleSystems;     // 0x158
};

void BSMasterParticleSystem::BSMasterParticleSystem_LinkObject(NiStream& kStream)
{
    NiNode::LinkObject(kStream);
    uint32_t count = NiStream_GetNumberOfLinkIDs(&kStream);
    if (count)
    {
        BSTArray_NiParticles_BSTArrayHeapAllocator_SetSize(&particleSystems, count);
        for (uint32_t i = 0; i < count; ++i)
            particleSystems.data[i] = NiStream_GetObjectFromLinkID(&kStream);
    }
}
}   // namespace ns_BSMasterParticleSystem_LinkObject

// @f4 0x141cf9ea0  bsmain/BSMasterParticleSystem.cpp:489
namespace ns_BSMasterParticleSystem_RegisterStreamables {


// src: RTTI (.?AVBSMasterParticleSystem@@); fields from this function
class BSMasterParticleSystem {
public:
    virtual ~BSMasterParticleSystem();

    void* unk008;
    void* m_kName_pData;
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    NiCollisionObject* m_spCollisionObject_m_pObject;
    void* m_uFlags_Flags;
    void* uiUserData;
    void* unk118;
    void* unk120;
    void* m_kChildren_m_pBase;
    void* unk130;
    void* unk138;
    void* lEmitterObjList_pBuffer;
    void* unk148;
    void* unk150;
    NiParticleSystem** systems;  // 158 (array storage)
    void* unk160;
    uint32_t systemCount;        // 168
};

bool NiNode_RegisterStreamables(BSMasterParticleSystem* system, NiStream& stream);  // NiNode::RegisterStreamables

// src: modding community (NiObject::RegisterStreamables, slot 29, overridden by BSMasterParticleSystem) and RTTI.
// Registers the node, then each particle system it drives.
bool RegisterStreamables(BSMasterParticleSystem* master, NiStream& kStream)
{
    if (!NiNode_RegisterStreamables(master, kStream)) {
        return false;
    }
    for (uint32_t i = 0; i < master->systemCount; ++i) {
        if (master->systems[i]) {
            master->systems[i]->RegisterStreamables(kStream);
        }
    }
    return true;
}
}   // namespace ns_BSMasterParticleSystem_RegisterStreamables

// @f4 0x141cf9f20  bsmain/BSMasterParticleSystem.cpp:507
namespace ns_BSMasterParticleSystem_SaveBinary {
struct NiBinaryStream{virtual void v0();virtual void v1();virtual void Seek();virtual void GetPosition();virtual void GetBufferInfo();virtual void DoRead();virtual size_t Write(const void*,unsigned);size_t written;};struct NiStream{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void RegisterFixedString();virtual void RegisterSaveObject();virtual void ChangeObject();virtual void GetLinkIDFromObject();virtual void SaveLink(void*);void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;void* field200;void* field208;void* field210;void* field218;void* field220;void* field228;void* field230;void* field238;void* field240;void* field248;void* field250;void* field258;void* field260;void* field268;void* field270;void* field278;void* field280;void* field288;void* field290;void* field298;void* field2a0;void* field2a8;void* field2b0;void* field2b8;void* field2c0;void* field2c8;void* field2d0;void* field2d8;void* field2e0;void* field2e8;void* field2f0;void* field2f8;void* field300;void* field308;void* field310;void* field318;void* field320;void* field328;void* field330;void* field338;void* field340;void* field348;void* field350;void* field358;void* field360;void* field368;void* field370;void* field378;void* field380;void* field388;void* field390;void* field398;NiBinaryStream* writer;};struct BSMasterParticleSystem{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void** objects;void* field160;unsigned count,field16c;void* field170;unsigned short field178,value;void NiNode_SaveBinary(NiStream*);void BSMasterParticleSystem_SaveBinary(NiStream*);};void BSMasterParticleSystem::BSMasterParticleSystem_SaveBinary(NiStream* kStream){NiNode_SaveBinary(kStream);NiBinaryStream* writer=kStream->writer;writer->written+=writer->Write(&value,2);unsigned uichildCount=count;writer=kStream->writer;writer->written+=writer->Write(&uichildCount,4);for(unsigned i=0;i<uichildCount;++i)kStream->SaveLink(objects[i]);}
}   // namespace ns_BSMasterParticleSystem_SaveBinary

// @f4 0x141cf9fd0  bsmain/BSMasterParticleSystem.cpp:524
class BSMasterParticleSystem;

bool BSMasterParticleSystem_IsEqual(const BSMasterParticleSystem*)
{
    return false;
}

// @f4 0x141cfa100  bsmain/BSMasterParticleSystem.cpp:47
namespace ns_BSMasterParticleSystem_dtor {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class ParticleArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~ParticleArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Member_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor
{
public:
    ~Member_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor() throw();
    char storage[0x18];
};

class Base_NiNode_dtor
{
public:
    virtual ~Base_NiNode_dtor() throw();
    char state[0x138];
};

// src: RTTI (class name and vtable)
class BSMasterParticleSystem : public Base_NiNode_dtor
{
public:
    virtual ~BSMasterParticleSystem() throw();

    Member_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor member;      // 0x140
    ParticleArray particles; // 0x158
};

BSMasterParticleSystem::~BSMasterParticleSystem() throw()
{
}
}   // namespace ns_BSMasterParticleSystem_dtor

// @f4 0x141cfa270  bsmain/BSMasterParticleSystem.cpp:385
namespace ns_BSMasterParticleSystem_UpdateSelectedDownwardPass {
bool BSMasterParticleSystem_ChildHasActiveParticles(void* a1);
void BSTArray_ConditionalRemove_NiAVObject(void* a1, void* a2, bool a3);
void NiNode_UpdateSelectedDownwardPass(void* a1, void* a2, int a3);

struct BSMasterParticleSystem {
    uint8_t pad0[0x150];
    uint32_t lEmitterObjList_iSize;
    uint8_t pad154[0x20];
    float fMasterPSysTime;
    uint16_t usActiveEmitterObjCount;
    uint16_t usMaxEmitterObj;
};

void BSMasterParticleSystem_UpdateSelectedDownwardPass(BSMasterParticleSystem* data, float* UpdateData, unsigned int uFlags)
{
    uint64_t scratch;
    void* buffer = (uint8_t*)data + 0x140;
    BSTArray_ConditionalRemove_NiAVObject(buffer, &scratch, true);
    uint32_t f = data->lEmitterObjList_iSize;
    uint16_t cnt = data->usMaxEmitterObj;
    if ((uint16_t)f < cnt) {
        cnt = (uint16_t)f;
    }
    data->usActiveEmitterObjCount = cnt;
    if (cnt == 0) {
        if (!BSMasterParticleSystem_ChildHasActiveParticles(data)) {
            return;
        }
    }
    float newValue = *UpdateData + data->fMasterPSysTime;
    data->fMasterPSysTime = newValue;
    float old = *UpdateData;
    *UpdateData = newValue;
    NiNode_UpdateSelectedDownwardPass(data, UpdateData, uFlags);
    *UpdateData = old;
}
}   // namespace ns_BSMasterParticleSystem_UpdateSelectedDownwardPass

// @f4 0x141cfa320  bsmain/BSMasterParticleSystem.cpp:409
namespace ns_BSMasterParticleSystem_UpdateRigidDownwardPass {


class NiNode {
public:
    virtual void UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);
    char pad08[0x140 - 8];
};

struct StalePredicate {};
void BSTArray_ConditionalRemove_NiAVObject(void* emitters, const StalePredicate* predicate, bool abRemove) throw();

class BSMasterParticleSystem : public NiNode {
public:
    virtual void UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);

    void* lEmitterObjListData;          // 0x140
    uint32_t lEmitterObjListCap;        // 0x148
    uint32_t pad14c;
    uint32_t lEmitterObjListSize;       // 0x150
    char pad154[0x174 - 0x154];
    float fMasterPSysTime;              // 0x174
    unsigned short usActiveEmitterObjCount;     // 0x178
    unsigned short usMaxEmitterObj;             // 0x17a

protected:
    bool ChildHasActiveParticles() const;
};

// src: PC_PDB_2019 0x141cfa320
void BSMasterParticleSystem::UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags)
{
    StalePredicate predicate;
    BSTArray_ConditionalRemove_NiAVObject(&lEmitterObjListData, &predicate, true);
    uint32_t count = lEmitterObjListSize;
    usActiveEmitterObjCount = (uint16_t)count < usMaxEmitterObj ? (uint16_t)count : usMaxEmitterObj;
    if (usActiveEmitterObjCount != 0 || ChildHasActiveParticles()) {
        float fTime = UpdateData.fTime + fMasterPSysTime;
        fMasterPSysTime = fTime;
        float fOldTime = UpdateData.fTime;
        UpdateData.fTime = fTime;
        NiNode::UpdateRigidDownwardPass(UpdateData, uFlags);
        UpdateData.fTime = fOldTime;
    }
}
}   // namespace ns_BSMasterParticleSystem_UpdateRigidDownwardPass

// @f4 0x141cfa3d0  bsmain/BSMasterParticleSystem.cpp:484
void NiObjectNET_PostLinkObject();

void BSMasterParticleSystem_PostLinkObject(void)
{
    NiObjectNET_PostLinkObject();
    return;
}

// @f4 0x141cfa3e0  bsmain/BSMasterParticleSystem.cpp:61
void BSMasterParticleSystem_SetMaxEmitterObj(void* self, uint16_t value)
{
    *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(self) + 0x17a) = value;
}

// @f4 0x141cfa3f0  bsmain/BSMasterParticleSystem.cpp:76
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct RefObj {
    uint64_t m_o0;
    long m_o8;
};

struct LocalBSTArray {
    RefObj** m_o0;
    uint32_t m_o8;
    uint32_t m_oc;
    uint32_t m_o10;
};

struct Functor {
    void* m_o0;
    void* m_o8;
};

void BSMasterParticleSystem_AddEmitterObj(void* pThis, RefObj* pObj) {
    LocalBSTArray* pArray = (LocalBSTArray*)((char*)pThis + 0x140);
    uint32_t foundIdx = 0xFFFFFFFF;
    uint32_t size = pArray->m_o10;
    for (uint32_t i = 0; i < size; ++i) {
        if (foundIdx != 0xFFFFFFFF) {
            return;
        }
        if (pArray->m_o0[i] == pObj) {
            foundIdx = i;
        }
    }
    if (foundIdx != 0xFFFFFFFF) {
        return;
    }

    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o8 = pArray;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pArray->m_o10, &functor, pArray->m_o8, 8);
    if (idx != 0xFFFFFFFF) {
        RefObj** pSlot = &pArray->m_o0[idx];
        if (pSlot) {
            *pSlot = pObj;
            if (pObj) {
                _InterlockedIncrement(&pObj->m_o8);
            }
        }
    }
}

// @f4 0x141cfa4a0  bsmain/BSMasterParticleSystem.cpp:94
namespace ns_BSMasterParticleSystem_ClearAllEmitterObj {
struct BSMasterParticleSystem;
struct Object2;
struct Object3;
struct NiRefObject;

struct BSMasterParticleSystem
{
    uint8_t pad0[0x140];
    unsigned char m140; // +0x140
    uint8_t pad141[0x37];
    unsigned short usActiveEmitterObjCount; // +0x178
    void ClearAllEmitterObj();
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    NiRefObject* m0; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


void BSTArrayHeapAllocator_Deallocate(Object2*);

void BSMasterParticleSystem::ClearAllEmitterObj()
{
    usActiveEmitterObjCount = 0;
    Object2* sub = (Object2*)&m140;
    Object3* value10 = (Object3*)sub->m0;
    if (sub->m0 != 0)
    {
        Object3* value8 = (Object3*)sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = sub->m0;
            int value3 = sub->m10;
            Object3* cur = (Object3*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m0 != 0)
                {
                    NiRefObject* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value6->DeleteThis();
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value8 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value10 = value8;
    }
}
}   // namespace ns_BSMasterParticleSystem_ClearAllEmitterObj

// @f4 0x141cfa520  bsmain/BSMasterParticleSystem.cpp:232
namespace ns_BSMasterParticleSystem_ClearAllParticles {
struct FlagHolder
{
    uint8_t unknown000[0x19c];
    uint8_t flag19c;
};

struct BSMasterParticleSystem
{
    uint8_t unknown000[0x158];
    FlagHolder** ChildParticles_pBuffer;
    uint8_t unknown160[0x8];
    uint32_t ChildParticles_iSize;
    void ClearAllParticles();
};

void BSMasterParticleSystem::ClearAllParticles()
{
    uint32_t count = ChildParticles_iSize;
    for (uint32_t i = 0; i < count; ++i)
    {
        FlagHolder* holder = ChildParticles_pBuffer[i];
        if (holder)
            holder->flag19c = 1;
    }
}
}   // namespace ns_BSMasterParticleSystem_ClearAllParticles

// @f4 0x141cfa560  bsmain/BSMasterParticleSystem.cpp:137
namespace ns_BSMasterParticleSystem_UpdateParticleSystemList {
struct Slot
{
    void* object;           // 0x00
    char pad08[8];
    uint32_t state;         // 0x10
};

struct BSMasterParticleSystem
{
    char pad00[0x158];
    Slot ChildParticles;    // 0x158
    void UpdateParticleSystemList();
};

void BSVisit_TraverseScenegraphAVObjects_FindNiParticlesFunctor(BSMasterParticleSystem* owner, Slot** slot);

void BSMasterParticleSystem::UpdateParticleSystemList()
{
    Slot* p = &ChildParticles;
    if (p->object)
        p->state = 0;
    Slot* functor = p;
    BSVisit_TraverseScenegraphAVObjects_FindNiParticlesFunctor(this, &functor);
}
}   // namespace ns_BSMasterParticleSystem_UpdateParticleSystemList

// @f4 0x141cfa5a0  bsmain/BSMasterParticleSystem.cpp:187
namespace ns_BSMasterParticleSystem_EmitParticles {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float distanceSquared(const NiPoint3 &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct NiRTTI {
  const char *name;
  const NiRTTI *parent;
};
extern NiRTTI BSValueNode_ms_RTTI;
extern const NiPoint3 NiTransform_PlayerAdjust;
struct SceneObject;
struct RenderMethods {
  void *objectMethods[2];
  const NiRTTI *(*getType)(SceneObject *);
  void *sceneMethods[42];
  void (*render)(SceneObject *, float, unsigned, void *);
  void *extraMethods[3];
  void (*select)(SceneObject *, SceneObject *);
};
struct SceneObject {
  RenderMethods *methods;
  char transform[0x64];
  float scale;
  char worldRotation[0x30];
  NiPoint3 position;
  char bounds[0x108 - 0xac];
  unsigned flags;
  char renderState[0x140 - 0x10c];
  unsigned localFlags;
  bool isKindOf(const NiRTTI *type) {
    for (const NiRTTI *r = methods->getType(this); r; r = r->parent)
      if (r == type)
        return true;
    return false;
  }
};
extern SceneObject *BSShaderManager_spMainCamera;
struct ObjectArray {
  SceneObject **data;
  unsigned capacity, state, size;
  unsigned ArrayPartitionRecursive_NiPointer_SortFunctor(const NiPoint3 &, unsigned, unsigned);
  void ArrayQuickSortRecursive_NiPointer_SortFunctor(const NiPoint3 &, unsigned, unsigned);
  void sort(const NiPoint3 &origin) {
    if (size > 1) {
      unsigned end = size - 1;
      if (end) {
        unsigned pivot = ArrayPartitionRecursive_NiPointer_SortFunctor(origin, 0, end);
        if (pivot)
          ArrayQuickSortRecursive_NiPointer_SortFunctor(origin, 0, pivot - 1);
        if (pivot < size - 1)
          ArrayQuickSortRecursive_NiPointer_SortFunctor(origin, pivot + 1, end);
      }
    }
  }
};
struct BSMasterParticleSystem {
  char state[0x140];
  ObjectArray objects;
  void BSMasterParticleSystem_EmitParticles(SceneObject *renderer, float time, unsigned mode,
                     void *context, unsigned maximum);
};
void BSMasterParticleSystem::BSMasterParticleSystem_EmitParticles(SceneObject *apEmitter, float afTime, unsigned auiNumParticlesPerEmitter,
                              void *apfAges, unsigned auiNumEmitters) {
  if (auiNumEmitters < objects.size) {
    NiPoint3 sf = BSShaderManager_spMainCamera->position;
    objects.sort(sf);
  } else
    auiNumEmitters = objects.size;
  for (unsigned i = 0; i < auiNumEmitters; ++i) {
    SceneObject *object = objects.data[i];
    if (!object || (object->flags & 1))
      continue;
    if (object->isKindOf(&BSValueNode_ms_RTTI) && (object->localFlags & 2))
      object->position = NiTransform_PlayerAdjust + object->position;
    if (object->position.distanceSquared(BSShaderManager_spMainCamera->position) >
        100000000.0f)
      break;
    apEmitter->methods->select(apEmitter, object);
    apEmitter->scale = object->scale;
    apEmitter->methods->render(apEmitter, afTime, auiNumParticlesPerEmitter, apfAges);
  }
}
}   // namespace ns_BSMasterParticleSystem_EmitParticles

// @f4 0x141cfa810  bsmain/BSMasterParticleSystem.cpp:252
namespace ns_BSMasterParticleSystem_GetDebugInfo {
extern char BSPSysMultiTargetEmitterCtlr_ms_RTTI;

void* BSFixedString_QString(void* object);

struct Node
{
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void* GetType();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Node* next;          // 40
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint16_t value;               // 88
};

struct Info
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t first;               // 12
    uint16_t second;              // 14
};

struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t handleSource;        // 10
    Node* nodes;         // 18
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    Info* info;          // 160
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint32_t weight;              // 180
};

struct BSMasterParticleSystem
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t m_kChildren_m_pBase;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t lEmitterObjList_pBuffer;
    uint64_t unk148;
    uint32_t id;                  // 150
    uint32_t unk154;
    Entry** ChildParticles_pBuffer;     // 158
    uint64_t unk160;
    uint32_t ChildParticles_iSize;          // 168
};

struct DebugInfo
{
    uint32_t id;                  // 00
    uint32_t uiChildCount;               // 04
    uint32_t uiModifierCount;               // 08
    uint32_t unk0C;
    void* handles[10];            // 10
    uint32_t values[10];          // 60
    uint32_t firsts[10];          // 88
    uint32_t seconds[10];         // B0
};

// Fills result with up to ten entries that carry a node of the wanted type.
void BSMasterParticleSystem_GetDebugInfo(const BSMasterParticleSystem* owner, DebugInfo* apInfo)
{
    uint32_t total = 0;
    uint32_t count = owner->ChildParticles_iSize;
    if (count > 10)
        count = 10;
    for (uint32_t i = 0; i < count; ++i)
    {
        Entry* entry = owner->ChildParticles_pBuffer[i];
        if (!entry)
            continue;
        Node* found = 0;
        for (Node* node = entry->nodes; node; node = node->next)
        {
            if (node->GetType() == &BSPSysMultiTargetEmitterCtlr_ms_RTTI)
                found = node;
        }
        if (!found)
            continue;
        apInfo->handles[i] = BSFixedString_QString(&entry->handleSource);
        apInfo->values[i] = found->value;
        apInfo->firsts[i] = entry->info->first;
        apInfo->seconds[i] = entry->info->second;
        total += entry->weight;
    }
    apInfo->uiChildCount = count;
    apInfo->id = owner->id;
    apInfo->uiModifierCount = total;
}
}   // namespace ns_BSMasterParticleSystem_GetDebugInfo

// @f4 0x141cfa970  bsmain/BSMasterParticleSystem.cpp:299
namespace ns_BSMasterParticleSystem_IsMasterParticleSystem {
// src: PC_PDB_2019 0x141cfa970 (function name, parameter name)
// src: PDB 1.10.155 (class, member and method names, layouts)

class NiRTTI;

// src: PDB 1.10.155 (members, slots 0-2, both IsExactKindOf members as the root class declares them)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    static bool IsExactKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return false;
        return pkObject->IsExactKindOf(pkRTTI);
    }
    bool IsExactKindOf(const NiRTTI* pkRTTI) const { return GetRTTI() == pkRTTI; }

protected:
    unsigned int m_uiRefCount;
};


// src: PDB 1.10.155 (member, GetNext); a private stand-in until include/ has it
class NiTimeController : public NiObject
{
public:
    NiTimeController* GetNext() const { return m_spNext; }

private:
    uint8_t unknown010[0x30];
    NiPointer<NiTimeController> m_spNext;
};

// src: PDB 1.10.155 (member, GetControllers); a private stand-in until include/ has it
class NiObjectNET : public NiObject
{
public:
    NiTimeController* GetControllers() const { return m_spControllers; }

private:
    uint8_t unknown010[0x8];
    NiPointer<NiTimeController> m_spControllers;
};

// src: PDB 1.10.155 (bases)
class NiAVObject : public NiObjectNET
{
};

class BSGeometry : public NiAVObject
{
};

class NiParticles : public BSGeometry
{
};

// BSPSysMultiTargetEmitterCtlr::ms_RTTI (src: PDB 1.10.155), a static member the shared map does not name
extern const NiRTTI BSPSysMultiTargetEmitterCtlr_ms_RTTI;

class BSMasterParticleSystem
{
public:
    static bool IsMasterParticleSystem(NiParticles* apSystem);
};

// Whether one of the particle system's controllers is exactly a multi-target emitter controller.
bool BSMasterParticleSystem::IsMasterParticleSystem(NiParticles* apSystem)
{
    for (NiTimeController* controller = apSystem->GetControllers(); controller; controller = controller->GetNext())
    {
        if (NiObject::IsExactKindOf(&BSPSysMultiTargetEmitterCtlr_ms_RTTI, controller))
            return true;
    }
    return false;
}
}   // namespace ns_BSMasterParticleSystem_IsMasterParticleSystem

// @f4 0x141cfa9d0  bsmain/BSMasterParticleSystem.cpp:323
namespace ns_BSMasterParticleSystem_ClearUnreferencedEmitters {
extern "C" void BSTArray_ConditionalRemove_NiAVObject(void* self, void* out, bool flag);

struct BSMasterParticleSystem {
    uint8_t unk00[0x140];
    uint32_t unk140;
    uint8_t unk144[0xC];
    uint32_t lEmitterObjList_iSize;
    uint8_t unk154[0x24];
    uint16_t usActiveEmitterObjCount;
    uint16_t usMaxEmitterObj;
};

extern "C" void BSMasterParticleSystem_ClearUnreferencedEmitters(BSMasterParticleSystem* self)
{
    uint8_t local[8];
    BSTArray_ConditionalRemove_NiAVObject(reinterpret_cast<uint8_t*>(self) + 0x140, local, true);
    uint32_t a = self->lEmitterObjList_iSize;
    uint16_t b = self->usMaxEmitterObj;
    uint16_t m = (static_cast<uint16_t>(a) < b) ? static_cast<uint16_t>(a) : b;
    self->usActiveEmitterObjCount = m;
}
}   // namespace ns_BSMasterParticleSystem_ClearUnreferencedEmitters

// @f4 0x141cfaa20  bsmain/BSMasterParticleSystem.cpp:346
namespace ns_BSMasterParticleSystem_ChildHasActiveParticles {
class NiParticlesData
{
public:
    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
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
    virtual void SetActiveVertexCount();
    virtual uint16_t GetActiveVertexCount();
};

class Element
{
public:
    uint8_t unknown000[0x160];
    NiParticlesData* unknown160;
};

class BSMasterParticleSystem
{
public:
    bool BSMasterParticleSystem_ChildHasActiveParticles();

    uint8_t unknown000[0x158];
    Element** ChildParticles_pBuffer;
    uint8_t unknown160[0x8];
    uint32_t ChildParticles_iSize;
};

bool BSMasterParticleSystem::BSMasterParticleSystem_ChildHasActiveParticles()
{
    Element** begin = ChildParticles_iSize == 0 ? 0 : ChildParticles_pBuffer;
    Element** end = ChildParticles_iSize == 0 ? 0 : ChildParticles_pBuffer + ChildParticles_iSize;
    for (Element** element = begin; element != end; ++element)
    {
        Element* item = *element;
        if (item != 0)
        {
            if (item->unknown160->GetActiveVertexCount())
                return true;
        }
    }
    return false;
}
}   // namespace ns_BSMasterParticleSystem_ChildHasActiveParticles

// @f4 0x141cfab10  bsmain/BSMasterParticleSystem.cpp:451
// Same code as 0x14019c020 (matched). Original name unknown.
void BSMasterParticleSystem_CreateObject();

void CreateNS_BSMasterParticleSystem_Create(void)
{
    BSMasterParticleSystem_CreateObject();
    return;
}

// @f4 0x141cfab20  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_NiPointer_SortFunctor {

namespace {
struct SortFunctor { int SortFunctor_operator_call(const NiAVObject* apFirst, const NiAVObject* apSecond) const; };
}

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

template<class T>
class NiPointer {
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
    void Swap(NiPointer& rhs) {
        T* other = m_pObject;
        m_pObject = rhs.m_pObject;
        rhs.m_pObject = other;
    }
};
typedef NiPointer<NiAVObject> ItemPtr;
typedef SortFunctor ItemOrder;

template <>
// src: PC_PDB_2019 0x141cfab20
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        const NiAVObject* pivotObject = pivot;
        ItemPtr* buffer = arArray.QBuffer();
        while (left < last && arFunctor.SortFunctor_operator_call(buffer[last].m_pObject, pivotObject) > 0)
            --last;
        while (left < last && arFunctor.SortFunctor_operator_call(buffer[left].m_pObject, pivotObject) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            lower->Swap(*upper);
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    first.Swap(end);
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_NiPointer_SortFunctor

// @f4 0x141cfac30  bscore/bstarrayalg.inl:75
unsigned int ArrayPartitionRecursive_NiPointer_SortFunctor(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_NiPointer_SortFunctor(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_NiPointer_SortFunctor(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_NiPointer_SortFunctor(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}

// @f4 0x141cfacc0  bscore/BSTArray.h:648
namespace ns_BSTArray_ConditionalRemove_NiAVObject {
// BSTArray_ConditionalRemove_NiAVObject: removes NiAVObject pointers that nothing else holds or that are hidden, from a BSTArray of them.


class NiAVObject : public NiRefObject {
public:
    // bit 0 of the flags: the object is hidden (APP_CULLED)
    bool GetAppCulled() const { return (m_uiFlags & 1) != 0; }

    char acPad10[0xf8];
    unsigned __int64 m_uiFlags;     // 108
};

// src: PC_PDB_2019
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* position = nullptr) : position(position) {}
    BSTArrayIterator(const BSTArrayIterator& other) : position(other.position) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& other)
    {
        if (this != &other)
            position = other.position;
        return *this;
    }

    bool operator!=(T* other) const { return position != other; }
    bool CanCompare() const { return true; }
    T& operator*() const { return *position; }
    BSTArrayIterator& operator++()
    {
        ++position;
        return *this;
    }

    ptrdiff_t operator-(const BSTArrayIterator& other) const { return position - other.position; }
    T* get() const { return position; } // src: reasoned from iterator address

protected:
    void Reset() { position = nullptr; }

private:
    T* position;
};

// src: PC_PDB_2019
template <class T>
class BSTArrayConstIterator : public BSTArrayIterator<T> {
public:
    explicit BSTArrayConstIterator(const BSTArrayIterator<T>& other)
    {
        BSTArrayIterator<T>::operator=(other);
    }
    ~BSTArrayConstIterator() { this->Reset(); }
};

// src: PC_PDB_2019 0x140c6f630
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;

    __forceinline Iterator begin() { return GetIterator(0); }
    __forceinline T* EndPosition() throw()
    {
        if (!size)
            return nullptr;
        return Items() + size;
    }
    void Remove(uint32_t index, uint32_t count); // src: PC_PDB_2019 0x140c73040

    T* Items() { return static_cast<T*>(this->data); } // src: reasoned from allocator storage
    __forceinline Iterator GetIterator(uint32_t index)
    {
        if (!size)
            return Iterator();
        return Iterator(Items() + index);
    }

    __forceinline Iterator RemoveFast(Iterator curr)
    {
        uint32_t index = static_cast<uint32_t>(curr.get() - Items());
        uint32_t tailCount = size - index - 1;
        uint32_t moveCount = tailCount < 1u ? tailCount : 1u;
        Items()[index].~T();
        MoveItems(Items(), index, size - moveCount, moveCount, sizeof(T));
        --size;
        return GetIterator(index);
    }

    __forceinline Iterator RemoveAt(Iterator curr)
    {
        uint32_t index = static_cast<uint32_t>(curr.get() - Items());
        Remove(index, 1);
        return GetIterator(index);
    }
};

typedef BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> NiAVObjectArray;

// Drops entries only the array still holds, and hidden ones.
struct UnusedObjectPredicate {
    bool operator()(const NiPointer<NiAVObject>& aspObject) const
    {
        return aspObject->GetRefCount() == 1 || aspObject->GetAppCulled();
    }
};

// src: PC_PDB_2019 0x141cfacc0 (BSTArray<NiPointer<NiAVObject>>::ConditionalRemove<lambda>)
void BSTArray_ConditionalRemove_NiAVObject(NiAVObjectArray* apArray, const UnusedObjectPredicate& aFunctor, bool abRemoveFast)
{
    NiAVObjectArray::Iterator curr = apArray->begin();
    while (curr.CanCompare() && BSTArrayConstIterator<NiPointer<NiAVObject> >(curr) != apArray->EndPosition()) {
        if (!aFunctor(*curr))
            ++curr;
        else if (abRemoveFast)
            curr = apArray->RemoveFast(curr);
        else
            curr = apArray->RemoveAt(curr);
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_NiAVObject

// @f4 0x141cfae20  bscore/bstarrayalg.inl:99
uint32_t ArrayPartitionRecursive_NiPointer_SortFunctor(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_NiPointer_SortFunctor(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_NiPointer_NiAVObject_SortFunctor_BSTArrayHeapAllocator(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_NiPointer_SortFunctor(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_NiPointer_SortFunctor(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_NiPointer_SortFunctor(list, key, found + 1, last);
            }
        }
    }
}

// @f4 0x141cfaea0  bsmain/bsnodevisitation.h:394
struct TraversalVisitor;

int FindNiParticlesFunctor_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_FindNiParticlesFunctor(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FindNiParticlesFunctor_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_FindNiParticlesFunctor(child, visitor);
                }
            }
        }
    }
    return result;
}

// @f4 0x141cfaf80  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiParticles_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiParticles_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141cfb010  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiParticles_BSTArrayHeapAllocator_dtor {
struct NiParticles;  // NiParticles
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiParticles*, BSTArrayHeapAllocator>
struct NiParticlesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NiParticles_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiParticlesPtrArray::BSTArray_NiParticles_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NiParticles_BSTArrayHeapAllocator_dtor

// @f4 0x141cfb0a0  bsmain/BSMasterParticleSystem.cpp:108
namespace ns_FindNiParticlesFunctor_operator_call {
// src: PC_PDB_2019 0x141cfb0a0

namespace BSVisit {
enum BSVisitControl {
    BSVisitControl_Continue = 0,
    BSVisitControl_Stop = 1
};
}

// A scene-graph object.  The virtual at slot 17 returns the object itself when it is a
// NiParticles, and null otherwise.
class NiAVObject {
public:
    virtual void* Virtual00() = 0;
    virtual void* DeleteThis() = 0;
    virtual void* GetRTTI() = 0;
    virtual void* Virtual03() = 0;
    virtual void* Virtual04() = 0;
    virtual void* IsSwitchNode() = 0;
    virtual void* IsFadeNode() = 0;
    virtual void* IsMultiBoundNode() = 0;
    virtual void* IsGeometry() = 0;
    virtual void* IsTriStrips() = 0;
    virtual void* IsTriShape() = 0;
    virtual void* IsDynamicTriShape() = 0;
    virtual void* IsSegmentedTriShape() = 0;
    virtual void* IsSubIndexTriShape() = 0;
    virtual void* IsNiGeometry() = 0;
    virtual void* IsNiTriBasedGeom() = 0;
    virtual void* IsNiTriShape() = 0;
    virtual void* GetAsNiParticles() = 0;
};

// The array of collected objects: a heap block, its capacity, then the element count.
struct ParticleArray : BSTArrayHeapAllocator, BSTArrayBase {};

// Visits the scene graph and records every particle system it finds.
namespace {
struct FindNiParticlesFunctor {
    ParticleArray* particles;
    BSVisit::BSVisitControl operator()(NiAVObject* apObject);
};

BSVisit::BSVisitControl FindNiParticlesFunctor::operator()(NiAVObject* apObject) {
    if (apObject && apObject->GetAsNiParticles()) {
        ParticleArray* array = particles;
        // The allocator is a temporary for this append.
        uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(array), array->capacity, sizeof(NiAVObject*));
        NiAVObject** slot = static_cast<NiAVObject**>(array->data) + index;
        if (slot)
            *slot = apObject;
    }
    return BSVisit::BSVisitControl_Continue;
}
}
}   // namespace ns_FindNiParticlesFunctor_operator_call

// @f4 0x141cfb200
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSMasterParticleSystem_dtor(void*, int);

void* BSMasterParticleSystem_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSMasterParticleSystem_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}

// @f4 0x141cfb260  bscore/BSTArray.inl:602
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_NiParticles_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}

// @f4 0x141cfb2c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiParticles_BSTArrayHeapAllocator_AddUninitialized {
struct NiParticles;  // NiParticles

// BSTArray<NiParticles*, BSTArrayHeapAllocator>
struct NiParticlesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiParticlesPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiParticles*));
}
}   // namespace ns_BSTArray_NiParticles_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141cfb300  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiParticles_BSTArrayHeapAllocator_Clear {
struct NiParticles;  // NiParticles

// BSTArray<NiParticles*, BSTArrayHeapAllocator>
struct NiParticlesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiParticlesPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiParticles_BSTArrayHeapAllocator_Clear

// @f4 0x141cfb370  bsmain/BSMasterParticleSystem.h:34
namespace ns_BSMasterParticleSystem_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSMasterParticleSystem_ms_RTTI;

class BSMasterParticleSystem {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMasterParticleSystem::GetRTTI() const
{
    return &BSMasterParticleSystem_ms_RTTI;
}
}   // namespace ns_BSMasterParticleSystem_GetRTTI

// @f4 0x141cfb380  bsmain/BSValueNode.h:65
// An object with packed flags at +0x140.  src: reasoned name
struct Flags {
    char unknown000[0x140];
    uint8_t bits;

    uint32_t BSValueNode_GetUsePlayerAdjust() const;
};

// The 1-bit field at bit 1.
uint32_t Flags::BSValueNode_GetUsePlayerAdjust() const
{
    return (bits >> 1) & 1;
}

// @f4 0x141cfb390  bsmain/BSPSysMultiTargetEmitterCtlr.h:52
// BSPSysMultiTargetEmitterCtlr_QMaxEmitters: returns the 16-bit value at +0x88.
// src: reasoned (name unknown)
struct BSPSysMultiTargetEmitterCtlr {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t m_pkTarget;  // 38
    uint64_t m_spNext;  // 40
    uint64_t m_spInterpolator;  // 48
    uint64_t m_kModifierName;  // 50
    uint64_t m_pkModifier;  // 58
    uint64_t m_spEmitterActiveInterpolator;  // 60
    uint64_t m_pkLastBirthRateInterpolator;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pMasterParticleSystem;  // 80
    uint16_t usMaxFullEmitters;  // 88

    uint16_t BSPSysMultiTargetEmitterCtlr_QMaxEmitters();
};

uint16_t BSPSysMultiTargetEmitterCtlr::BSPSysMultiTargetEmitterCtlr_QMaxEmitters()
{
    return usMaxFullEmitters;
}

// @f4 0x141cfb3a0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_Remove {



// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>
struct NiPointerNiAVObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x141cfb3a0
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerNiAVObjectArray::Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == size) {
        if (data) {
            NiPointer<NiAVObject>* items = (NiPointer<NiAVObject>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<NiAVObject>();
            }
            size = 0;
        }
    } else {
        NiPointer<NiAVObject>* items = (NiPointer<NiAVObject>*)data + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; i++) {
            items[i].~NiPointer<NiAVObject>();
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(NiPointer<NiAVObject>));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_Remove

// @f4 0x141cfb480  bscore/BSTArray.inl:1076
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveAt {


// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x141cfb480
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<NiAVObject> > BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<NiAVObject> >);
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveAt

// @f4 0x141cfb4f0  bscore/BSTArray.inl:1121
struct RefCounted;

struct ReferenceDispatch
{
    void (*destroy)(RefCounted*);
    void (*deleteThis)(RefCounted*);
};

struct RefCounted
{
    ReferenceDispatch* dispatch;
    volatile long references;
};

struct EntryReference
{
    RefCounted* object;

    void Release()
    {
        RefCounted* value = object;
        if (value && !_InterlockedDecrement(&value->references))
            value->dispatch->deleteThis(value);
    }
};

struct EntryIterator
{
    EntryReference* entry;

    EntryIterator(EntryReference* value) : entry(value) {}
    EntryIterator(const EntryIterator& other) : entry(other.entry) {}
};

void BSTArrayBase_MoveItems(uint32_t* count, EntryReference* entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t entrySize);

struct ReferenceArray
{
    EntryReference* entries;
    size_t capacity;
    uint32_t count;

    uint32_t IndexOf(EntryIterator position)
    {
        return static_cast<uint32_t>(position.entry - entries);
    }

    EntryIterator BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(const EntryIterator& position);
};

EntryIterator ReferenceArray::BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(const EntryIterator& position)
{
    uint32_t index = IndexOf(position);
    uint32_t following = count - index - 1;
    uint32_t replacementCount = following < 1 ? following : 1;
    entries[index].Release();
    BSTArrayBase_MoveItems(&count, entries, index, count - replacementCount, replacementCount, sizeof(EntryReference));
    --count;
    if (!count)
        return EntryIterator(0);
    return EntryIterator(entries + index);
}

// @f4 0x141cfb5c0  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiParticles_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_NiParticles_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_NiParticles_BSTArrayHeapAllocator_SetSize

// @f4 0x142af5840  bsmain/BSMasterParticleSystem.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMasterParticleSystem_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMasterParticleSystem type by name.  src: STRING "BSMasterParticleSystem"
void init_BSMasterParticleSystem_ms_RTTI()
{
    NiRTTI_ctor(&BSMasterParticleSystem_ms_RTTI, "BSMasterParticleSystem", &NiNode_ms_RTTI);
}
