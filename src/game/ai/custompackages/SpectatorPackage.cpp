// Functions of game/ai/custompackages/SpectatorPackage in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>
#include "NiPointer.h"
#include "shared/ActorHandle.h"
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/Member8_Object.h"
#include "shared/BGSEquipIndex.h"
#include "NiAVObject.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "types/SpectatorThreatInfo.h"
#include "types/TESPackage.h"
#include "types/BSPathingAvoidNode.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "enums/BSContainer.h"

// @f4 0x140f588e0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* SpectatorPackage_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140f58900  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool SpectatorPackage_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::SpectatorPackage_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140f58940  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* SpectatorPackage_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140f58950  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SpectatorPackage_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool SpectatorPackage_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SpectatorPackage_lambda_3917b636_operator_call

// @f4 0x140f589a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpectatorPackage_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SpectatorPackage_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_SpectatorPackage_lambda_4b841932_operator_call

// @f4 0x140f589f0  game/ai/custompackages/SpectatorPackage.cpp:82
namespace ns_SpectatorThreatInfo_dtor {
struct SpectatorThreatInfo;
struct NiAVObject;
struct NiNode;

struct SpectatorThreatInfo
{
    uint8_t pad0[0x38];
    NiAVObject* spDebugGeometry; // +0x38
};

struct NiAVObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
    uint8_t padc[0x1c];
    NiNode* m_pkParent; // +0x28
};

struct NiNode
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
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
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void vf60();
    virtual void vf61(void*);
};

void SpectatorThreatInfo_dtor(SpectatorThreatInfo* apArg1)
{
    if (apArg1->spDebugGeometry != 0)
    {
        if (apArg1->spDebugGeometry->m_pkParent != 0)
        {
            apArg1->spDebugGeometry->m_pkParent->vf61(apArg1->spDebugGeometry);
        }
        if (apArg1->spDebugGeometry != 0)
        {
            NiAVObject* value = apArg1->spDebugGeometry;
            apArg1->spDebugGeometry = 0;
            long count0 = _InterlockedDecrement((long*)&value->m_uiRefCount);
            if (count0 == 0)
            {
                value->DeleteThis();
            }
        }
    }
    if (apArg1->spDebugGeometry != 0)
    {
        NiAVObject* value2 = apArg1->spDebugGeometry;
        if (_InterlockedDecrement((long*)&apArg1->spDebugGeometry->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
}
}   // namespace ns_SpectatorThreatInfo_dtor

// @f4 0x140f58a60  game/ai/custompackages/SpectatorPackage.cpp:62
namespace ns_SpectatorThreatInfo_SetupThreatFromActorToCombatTarget {
struct Actor;
struct SpectatorThreatInfo;
struct Object3;
struct NiRefObject;
struct Object5;
struct Object6;

struct Actor
{
    uint8_t pad0[0x28];
    int m_uiRefCount;
    uint8_t pad2c[0x354];
    int hCurrentCombatTarget;
};

struct SpectatorThreatInfo
{
    int hSource_iBits;
    int hTarget_iBits;
    uint8_t pad8[0x2c];
    unsigned char bHasSource;
    unsigned char bHasTarget;
    void SetupThreatFromActorToCombatTarget(Actor* aSource);
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

extern int BSUntypedPointerHandle_21_5_hNull;
void* BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(void*, Actor*);
void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
void* TESObjectREFR_SetTargeted(void*, unsigned char);
void* SpectatorThreatInfo_Update(void*);

void SpectatorThreatInfo::SetupThreatFromActorToCombatTarget(Actor* aSource)
{
    int tmp;
    void* spsource;
    void* sptarget;
    int value2;
    if (aSource != 0 && (aSource->m_uiRefCount & 0x3ff) == 0)
    {
        tmp = BSUntypedPointerHandle_21_5_hNull;
        value2 = BSUntypedPointerHandle_21_5_hNull;
    }
    else
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&tmp, aSource);
        value2 = tmp;
    }
    hSource_iBits = value2;
    hTarget_iBits = aSource->hCurrentCombatTarget;
    spsource = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(this, &spsource);
    sptarget = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&hTarget_iBits, &sptarget);
    bHasSource = (spsource != 0);
    bHasTarget = (sptarget != 0);
    Object3* value9 = (Object3*)sptarget;
    void* value10 = spsource;
    if (spsource != 0)
    {
        void* value6 = sptarget;
        void* value7 = spsource;
        TESObjectREFR_SetTargeted(spsource, 1);
        value9 = (Object3*)value6;
        value10 = value7;
    }
    if (value9 != 0)
    {
        TESObjectREFR_SetTargeted(value9, 1);
    }
    SpectatorThreatInfo_Update(this);
    Object5* value16 = (Object5*)value10;
    if (value9 != 0)
    {
        NiRefObject* sub = (NiRefObject*)&value9->m20;
        long result7 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result7 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value16 = (Object5*)spsource;
    }
    int value20 = -1;
    if (value16 != 0)
    {
        Object6* sub2 = (Object6*)&value16->m20;
        long result9 = _InterlockedExchangeAdd((long*)&sub2->m_uiRefCount, -1) - 1;
        if ((result9 & 0x3ff) == 0)
        {
            sub2->DeleteThis();
        }
        value20 = result9;
    }
}
}   // namespace ns_SpectatorThreatInfo_SetupThreatFromActorToCombatTarget

// @f4 0x140f58b60  game/ai/custompackages/SpectatorPackage.cpp:94
namespace ns_SpectatorThreatInfo_Update {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64() throw(); // Q14: nonthrowing call during reference cleanup.
class BSHandleRefObject : public NiRefObject {
public:
    void Release() {
        long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
        if (!(count & 1023)) DeleteThis();
    }
};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw(); // Q14: nonthrowing call during reference cleanup.
    long refCount;
};
class BGSObjectInstance {
public:
    TESForm *pObject;
    TBO_InstanceData *pInstanceData;
    BGSObjectInstance(TESForm *, TBO_InstanceData *) throw(); // Q14: nonthrowing call during reference cleanup.
    BGSObjectInstance &operator=(const BGSObjectInstance &) throw(); // Q14: nonthrowing call during reference cleanup.
    ~BGSObjectInstance() {
        TBO_InstanceData *data = pInstanceData;
        if (data && !_InterlockedDecrement(&data->refCount))
            delete data;
    }
};
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT() throw() : BGSObjectInstance(0,0) {}
};
enum COMBAT_WEAPON_TYPE : int;
class TESObjectWEAP : public TESForm {
public:
    struct InstanceData : TBO_InstanceData {};
    COMBAT_WEAPON_TYPE GetCombatWeaponType(const InstanceData *) const throw(); // Q14: nonthrowing call during reference cleanup.
};
class Actor : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xd0 - 0x30];
    NiPoint3 location;
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>&) const throw(); // Q14: nonthrowing call during reference cleanup.
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const throw(); // Q14: nonthrowing call during reference cleanup.
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->m_uiRefCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(reinterpret_cast<long*>(&value->m_uiRefCount));
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        handle.value=0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
extern float fAISpectatorThreatDistRanged_uValue_str, fAISpectatorThreatDistMelee_uValue_str, fAISpectatorThreatDistExplosion_uValue_str, fAISpectatorThreatDistMine_uValue_str;
class SpectatorThreatInfo {
public:
    enum THREAT_LEVEL { None, Low, Medium, High };
    ActorHandle hSource, hTarget;
    THREAT_LEVEL eThreatLevel;
    unsigned __int64 iLastPerceivedTime;
    float fRadius;
    NiPoint3 LastKnownPosSource, LastKnownPosTarget;
    bool bHasSource,bHasTarget;
    NiPointer<class NiAVObject> spDebugGeometry;
    void Update() throw(); // Q14: nonthrowing call during reference cleanup.
};
// src: PC_PDB_2019 0x140f58b60
void SpectatorThreatInfo::Update() throw() {
    NiPointer<Actor> spsource;
    BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer(hSource,spsource);
    NiPointer<Actor> sptarget;
    BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer(hTarget,sptarget);
    BGSObjectInstanceT<TESObjectWEAP> weapon;
    if (spsource.ptr) {
        iLastPerceivedTime=GetTickCount64();
        LastKnownPosSource=spsource.ptr->location;
        weapon=spsource.ptr->GetCurrentWeapon(spsource.ptr->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>()));
    }
    if (sptarget.ptr) LastKnownPosTarget=sptarget.ptr->location;
    THREAT_LEVEL threat=None;
    if (weapon.pObject) {
        switch (static_cast<TESObjectWEAP*>(weapon.pObject)->GetCombatWeaponType(static_cast<TESObjectWEAP::InstanceData*>(weapon.pInstanceData))) {
        case 1: case 2: case 4: case 5: threat=Medium; fRadius=fAISpectatorThreatDistRanged_uValue_str; break;
        case 0: threat=Low; fRadius=fAISpectatorThreatDistMelee_uValue_str; break;
        case 3: threat=High; fRadius=fAISpectatorThreatDistExplosion_uValue_str; break;
        case 6: threat=High; fRadius=fAISpectatorThreatDistMine_uValue_str; break;
        }
    }
    eThreatLevel=eThreatLevel > threat ? eThreatLevel : threat;
}
}   // namespace ns_SpectatorThreatInfo_Update

// @f4 0x140f58d80  game/ai/custompackages/SpectatorPackage.cpp:244
namespace ns_SpectatorThreatInfo_SaveGame {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}


// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};



// src: PC_PDB_2019 (SpectatorThreatInfo)
class SpectatorThreatInfo
{
public:
    enum THREAT_LEVEL
    {
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveFormBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefCount();
    }

    ActorHandle hSource;                    // 00
    ActorHandle hTarget;                    // 04
    THREAT_LEVEL eThreatLevel;              // 08
    uint64_t iLastPerceivedTime;            // 10
    float fRadius;                          // 18
    NiPoint3 LastKnownPosSource;            // 1c
    NiPoint3 LastKnownPosTarget;            // 28
    bool bHasSource;                        // 34
    bool bHasTarget;                        // 35
    NiPointer<NiAVObject> spDebugGeometry;  // 38
};

// src: PC_PDB_2019 0x140f58d80
void SpectatorThreatInfo::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveDataEndian(&eThreatLevel, 4, 4, 0);
    const uint64_t imodifiedPerceivedTime = GetTickCount64() - iLastPerceivedTime;
    apSaveGameBuffer->Write(imodifiedPerceivedTime);
    apSaveGameBuffer->Write(fRadius);
    apSaveGameBuffer->Write(LastKnownPosSource);
    apSaveGameBuffer->Write(LastKnownPosTarget);
    apSaveGameBuffer->Write(bHasSource);
    apSaveGameBuffer->Write(bHasTarget);
    SaveActor(apSaveGameBuffer, hSource);
    SaveActor(apSaveGameBuffer, hTarget);
}
}   // namespace ns_SpectatorThreatInfo_SaveGame

// @f4 0x140f58ff0  game/ai/custompackages/SpectatorPackage.cpp:262
namespace ns_SpectatorThreatInfo_LoadGame {
struct SpectatorThreatInfo;
struct Local8;

struct Member4_Object
{
	char data[0x4];
};

struct Member18_Object
{
	char data[0x4];
};

struct NiPoint3
{
	char data[0xc];
};

struct Member28_Object
{
	char data[0xc];
};

struct Member34_Object
{
	char data[0x1];
};

struct Member35_Object
{
	char data[0x8];
};

struct SpectatorThreatInfo
{
	char pad00[0x4];
	Member4_Object hTarget;
	Member8_Object k8;
	unsigned __int64 iLastPerceivedTime;
	Member18_Object k18;
	NiPoint3 LastKnownPosSource;
	Member28_Object LastKnownPosTarget;
	Member34_Object k34;
	Member35_Object k35;
    void LoadGame(unsigned __int64 auiArg1);
};

struct Local8
{
	unsigned __int64 u0;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(unsigned __int64, void*);

void SpectatorThreatInfo::LoadGame(unsigned __int64 apLoadGameBuffer)
{
	Local8 imodifiedPerceivedTime;
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &k8, 4, 4);
	imodifiedPerceivedTime.u0 = 0;
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &imodifiedPerceivedTime, 8, 8);
	unsigned __int64 r2 = GetTickCount64();
	iLastPerceivedTime = r2 - imodifiedPerceivedTime.u0;
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &k18, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &LastKnownPosSource, 0xc, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &LastKnownPosTarget, 0xc, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &k34, 1, 1);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &k35, 1, 1);
	BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, this);
	BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hTarget);
}
}   // namespace ns_SpectatorThreatInfo_LoadGame

// @f4 0x140f590e0  game/ai/custompackages/SpectatorPackage.cpp:150
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_SpectatorThreatInfo_GetAvoidNode {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSPathingAvoidNode, 0x24 bytes: a sphere around Point1, or a capsule from Point1 to Point2)
class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_SPHERE = 0,    // name assumed
        AVOID_NODE_CAPSULE = 1    // name assumed
    };

    BSPathingAvoidNode() {}

    BSPathingAvoidNode(const NiPoint3& arCenter, float afRadius, float afCost)
        : Point1(arCenter), fRadius(afRadius), fCost(afCost), eType(AVOID_NODE_SPHERE)
    {
    }

    BSPathingAvoidNode(const NiPoint3& arStart, NiPoint3 kEnd, float afRadius, float afCost)
        : Point1(arStart), Point2(kEnd), fRadius(afRadius), fCost(afCost), eType(AVOID_NODE_CAPSULE)
    {
    }

    NiPoint3 Point1;            // 0x00
    NiPoint3 Point2;            // 0x0C
    float fRadius;              // 0x18
    float fCost;                // 0x1C
    AVOID_NODE_TYPE eType;      // 0x20
};


// src: PC_PDB_2019 (SpectatorThreatInfo, 0x40 bytes)
class SpectatorThreatInfo
{
private:
    void GetAvoidNode(BSPathingAvoidNode& nodeOut) const;

public:
    uint32_t hSource;                  // 0x00 BSPointerHandle<Actor>
    uint32_t hTarget;                  // 0x04 BSPointerHandle<Actor>
    uint32_t eThreatLevel;             // 0x08 THREAT_LEVEL
    uint64_t iLastPerceivedTime;       // 0x10
    float fRadius;                     // 0x18
    NiPoint3 LastKnownPosSource;       // 0x1C
    NiPoint3 LastKnownPosTarget;       // 0x28
    bool bHasSource;                   // 0x34
    bool bHasTarget;                   // 0x35
    NiAVObject* spDebugGeometry;       // 0x38 NiPointer<NiAVObject>
};

// The area the threat covers, for the pathing to avoid: a capsule between the last known positions of the source
// and the target when both are known, otherwise a sphere around the one that is.
// src: PC_PDB_2019 0x140f590e0
void SpectatorThreatInfo::GetAvoidNode(BSPathingAvoidNode& nodeOut) const
{
    if (bHasSource)
    {
        if (bHasTarget)
            nodeOut = BSPathingAvoidNode(LastKnownPosSource, LastKnownPosTarget, fRadius, 100.0f);
        else
            nodeOut = BSPathingAvoidNode(LastKnownPosSource, fRadius, 100.0f);
    }
    else if (bHasTarget)
    {
        nodeOut = BSPathingAvoidNode(LastKnownPosTarget, fRadius, 100.0f);
    }
}
}   // namespace ns_SpectatorThreatInfo_GetAvoidNode
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140f591c0  game/ai/custompackages/SpectatorPackage.cpp:285
namespace ns_SpectatorPackage_ctor {
// src: PC_PDB_2019 0x140f591c0
// SpectatorPackage::SpectatorPackage (Game/Ai/CustomPackages/SpectatorPackage.cpp)


extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO



// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve
void BSTArrayHeapAllocator_ctor(void* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCount,
                   uint32_t auiItemSize);

// The allocator and count bases with their (out-of-line) constructors.
template <class Allocator>
struct BSTArrayAllocatorPart : Allocator
{
    BSTArrayAllocatorPart() { BSTArrayHeapAllocator_ctor(this); }
};

struct BSTArrayBasePart : BSTArrayBase
{
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }

    bool InitialReserve(const IAllocatorFunctor& arAllocator, uint32_t auiCount, uint32_t auiItemSize)
    {
        return BSTArrayBase_InitialReserve(this, arAllocator, auiCount, auiItemSize);
    }
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public BSTArrayAllocatorPart<Allocator>, public BSTArrayBasePart
{
public:
    BSTArray(uint32_t auiReserve)
    {
        size = 0;
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserve, sizeof(T));
    }
};


// src: PC_PDB_2019 (PTYPE)
enum PTYPE
{
    PTYPE_SPECTATOR = 0x18
};

// src: PC_PDB_2019 (TESPackage, reduced)
class TESPackage
{
public:
    virtual ~TESPackage();

    void SetPackType(PTYPE aeType);

protected:
    TESPackage();

public:
    char unk08[0xc0 - 0x08];
    int iPackageType;           // c0
};

// src: PC_PDB_2019 (SpectatorPackage)
class SpectatorPackage : public TESPackage
{
public:
    SpectatorPackage() throw();
    virtual ~SpectatorPackage();

    unsigned __int64 iLastPathRequestTime;                          // c8
    float fTimer;                                                   // d0
    float fConversationTimer;                                       // d4
    float fEventRadius;                                             // d8
    bool bFlagCompleted;                                            // dc
    NiPoint3 EventCenter;                                           // e0
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList;   // f0
    NiPointer<NiAVObject> spDebugGeometry;                          // 108
};

SpectatorPackage::SpectatorPackage() throw() :
    EventCenter(NiPoint3_ZERO),
    ThreatInfoList(32),
    spDebugGeometry(0)
{
    SetPackType(PTYPE_SPECTATOR);
    iLastPathRequestTime = 0;
    fConversationTimer = 0.0f;
    fEventRadius = 0.0f;
    bFlagCompleted = false;
    iPackageType = 14;
}
}   // namespace ns_SpectatorPackage_ctor

// @f4 0x140f592b0  game/ai/custompackages/SpectatorPackage.cpp:299
namespace ns_SpectatorPackage_dtor {
struct SpectatorPackage;
struct NiAVObject;
struct NiNode;

struct SpectatorPackage
{
    void* m0;
    uint8_t pad8[0xe8];
    unsigned char mf0;
    uint8_t padf1[0xf];
    unsigned char m100;
    uint8_t pad101[0x7];
    NiAVObject* spDebugGeometry;
};

struct NiAVObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
    uint8_t padc[0x1c];
    NiNode* m_pkParent;
};

struct NiNode
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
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
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void vf60();
    virtual void vf61(NiAVObject*);
};

extern unsigned char SpectatorPackage_vftable[];
void TESPackage_dtor(SpectatorPackage*);
void BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

void SpectatorPackage_dtor(SpectatorPackage* apArg1)
{
    NiAVObject* spDebugGeometry = apArg1->spDebugGeometry;
    apArg1->m0 = SpectatorPackage_vftable;
    if (spDebugGeometry != 0)
    {
        if (spDebugGeometry->m_pkParent != 0)
        {
            spDebugGeometry->m_pkParent->vf61(spDebugGeometry);
        }
        if (apArg1->spDebugGeometry != 0)
        {
            NiAVObject* value = apArg1->spDebugGeometry;
            apArg1->spDebugGeometry = 0;
            long count0 = _InterlockedDecrement((long*)&value->m_uiRefCount);
            if (count0 == 0)
            {
                value->DeleteThis();
            }
        }
    }
    if (apArg1->spDebugGeometry != 0)
    {
        NiAVObject* value = apArg1->spDebugGeometry;
        if (_InterlockedDecrement((long*)&value->m_uiRefCount) == 0)
        {
            value->DeleteThis();
        }
    }
    BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_Clear(&apArg1->mf0, 1);
    BSTArrayBase_dtor(&apArg1->m100);
    BSTArrayHeapAllocator_dtor(&apArg1->mf0);
    TESPackage_dtor(apArg1);
}
}   // namespace ns_SpectatorPackage_dtor

// @f4 0x140f59360  game/ai/custompackages/SpectatorPackage.cpp:314
namespace ns_SpectatorPackage_Copy {
// src: PC_PDB_2019 0x140f59360

class TESForm {
public:
    virtual ~TESForm();
    virtual void Copy(TESForm* apCopy);
};


class SpectatorThreatInfo {
public:
    uint8_t data[0x40];
    SpectatorThreatInfo& operator=(const SpectatorThreatInfo& rhs);
};


template <class T, class Allocator>
class BSTArray {
public:
    bool SetSize(uint32_t auiSize);
    T& operator[](uint32_t auiIndex) { return pData[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return pData[auiIndex]; }
    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0C;
    uint32_t uiSize;
};

class SpectatorPackage : public TESPackage {
public:
    virtual void Copy(TESForm* apCopy);

    uint64_t iLastPathRequestTime; // +0xC8
    float fTimer; // +0xD0
    float fConversationTimer; // +0xD4
    float fEventRadius; // +0xD8
    bool bFlagCompleted; // +0xDC
    NiPoint3 EventCenter; // +0xE0
    uint32_t padEC;
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList; // +0xF0
    NiAVObject* spDebugGeometry; // +0x108
};

// src: PC_PDB_2019 0x140f59360
void SpectatorPackage::Copy(TESForm* apCopy)
{
    TESForm::Copy(apCopy);
    SpectatorPackage* pOther = dynamic_cast<SpectatorPackage*>(apCopy);
    if (pOther) {
        iLastPathRequestTime = pOther->iLastPathRequestTime;
        fTimer = pOther->fTimer;
        fConversationTimer = pOther->fConversationTimer;
        fEventRadius = pOther->fEventRadius;
        EventCenter = pOther->EventCenter;
        bFlagCompleted = pOther->bFlagCompleted;
        int count = pOther->ThreatInfoList.uiSize;
        ThreatInfoList.SetSize(count);
        for (int i = 0; i < count; ++i) {
            ThreatInfoList[i] = (*pOther).ThreatInfoList[i];
        }
    }
}
}   // namespace ns_SpectatorPackage_Copy

// @f4 0x140f59470  game/ai/custompackages/SpectatorPackage.cpp:537
struct SpectatorPackage_IsComplete_Struct
{
    uint8_t unk00[0xdc];
    uint8_t flag;
    uint8_t unkdd[0x23];
    uint32_t unk100;
};

extern "C" bool SpectatorPackage_IsComplete(SpectatorPackage_IsComplete_Struct* self)
{
    if (self->unk100 != 0)
    {
        if (self->flag == 0)
        {
            return false;
        }
    }

    return true;
}

// @f4 0x140f59d60  game/ai/custompackages/SpectatorPackage.cpp:528
class TESObjectREFR;

struct PositionedObject
{
    uint8_t unknown000[0xe0];
    float x;
    float y;
    float z;
};

float TESObjectREFR_GetDistanceSqFromPoint(TESObjectREFR* refr, const NiPoint3& point);

extern float fAISpectatorShutdownDistance_uValue_str;
extern float real_40800000;

bool SpectatorPackage_IsActorWithinThreatArea(PositionedObject* object, TESObjectREFR* refr)
{
    NiPoint3 point;
    point.x = object->x;
    point.y = object->y;
    point.z = object->z;

    float radius = fAISpectatorShutdownDistance_uValue_str;
    float distanceSq = TESObjectREFR_GetDistanceSqFromPoint(refr, point);
    return radius * radius * real_40800000 > distanceSq;
}

// @f4 0x140f59fe0  game/ai/custompackages/SpectatorPackage.cpp:756
namespace ns_SpectatorPackage_AddThreatFromObject {
struct SpectatorPackage;
struct Object2;
struct TESObjectREFR;

struct SpectatorPackage
{
    uint8_t pad0[0xf0];
    void* ThreatInfoList_pBuffer; // +0xf0
    uint8_t padf8[0x8];
    int ThreatInfoList_iSize; // +0x100
    void AddThreatFromObject(TESObjectREFR& apArg2);
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    float m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    uint8_t m34;
    uint8_t m34_hi; // +0x34
};

struct TESObjectREFR
{
    uint8_t pad0[0xd0];
    int data_Location_x; // +0xd0
    int data_Location_y; // +0xd4
    int data_Location_z; // +0xd8
};

extern float fAISpectatorThreatDistExplosion_uValue_str;
extern int BSUntypedPointerHandle_21_5_hNull;
void SpectatorPackage_ComputeCenterPoint(SpectatorPackage*);
void BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_SetSize(void*, int);
extern "C" __declspec(dllimport) void* __stdcall GetTickCount64();

void SpectatorPackage::AddThreatFromObject(TESObjectREFR& obj)
{
    int value = ThreatInfoList_iSize;
    BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_SetSize(&ThreatInfoList_pBuffer, ThreatInfoList_iSize + 1);
    Object2* sub = (Object2*)((uint8_t*)ThreatInfoList_pBuffer + (((unsigned __int64)(unsigned int)value) << 6));
    sub->m0 = BSUntypedPointerHandle_21_5_hNull;
    (&sub->m4)[0] = BSUntypedPointerHandle_21_5_hNull;
    sub->m34 = 0x0; sub->m34_hi = 0x1;
    (&sub->m10)[0] = GetTickCount64();
    sub->m28 = obj.data_Location_x;
    sub->m2c = obj.data_Location_y;
    sub->m30 = obj.data_Location_z;
    sub->m1c = obj.data_Location_x;
    sub->m20 = obj.data_Location_y;
    sub->m24 = obj.data_Location_z;
    (&sub->m8)[0] = 3;
    sub->m18 = fAISpectatorThreatDistExplosion_uValue_str;
    SpectatorPackage_ComputeCenterPoint(this);
}
}   // namespace ns_SpectatorPackage_AddThreatFromObject

// @f4 0x140f5a280  game/ai/custompackages/SpectatorPackage.cpp:798
namespace ns_SpectatorPackage_RemoveAllThreats {
// Runs BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_Clear(true) on the part at +0xf0 inside the thread's memory context 0x70, restoring the previous context afterwards.
// Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

struct Part
{
    void BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_Clear(bool enable) throw();
};

struct Owner
{
    void Run();

    char unk00[0xf0];
    Part part;   // f0
};

void Owner::Run()
{
    MemoryContextScope scope(0x70);
    part.BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_Clear(true);
}
}   // namespace ns_SpectatorPackage_RemoveAllThreats

// @f4 0x140f5a2d0  game/ai/custompackages/SpectatorPackage.cpp:807
namespace ns_SpectatorPackage_CreateAvoidNodeArray {
enum MEM_CONTEXT {
    MEM_CONTEXT_PATHING = 0x70  // src: reasoned name for pathing node allocation
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;  // Thread-local allocation context.

class AutoMemContext {  // src: PC_PDB_2019 0x1400078e0
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS) {
        etMemContextS = context;
    }

    ~AutoMemContext() {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {  // src: PC_PDB_2019 0x141b0efd0
public:
    static MemoryManager& Instance() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned) throw();

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence) throw();
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* array) throw();
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize) throw();
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t frontCount,
                   uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) throw();

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() throw() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }

    bool SetSize(uint32_t count) {
        if (count == 0) {
            if (data)
                size = 0;
        } else if (count != size && count > capacity) {
            const bool allocated = capacity == 0
                                       ? BSTArrayHeapAllocator_Allocate(this, count, sizeof(T))
                                       : BSTArrayHeapAllocator_Reallocate(this, count, size, 0, 0, sizeof(T));
            if (!allocated)
                return false;
        }
        size = count;
        return true;
    }

    uint32_t AddUninitialized() {
        const uint32_t index = size;
        SetSize(index + 1);
        return index;
    }

    T& operator[](uint32_t index) {
        return static_cast<T*>(data)[index];
    }

    const T& operator[](uint32_t index) const {
        return static_cast<const T*>(data)[index];
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArrayRefCounted : public BSTArray<T, Allocator> {
public:
    BSTArrayRefCounted() throw() : refCount(0) {}

private:
    uint32_t refCount;
};


class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode> {
public:
    BSPathingAvoidNodeArray() throw() {}

    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

class SpectatorPackage;
class SpectatorThreatInfo {
    friend class SpectatorPackage;

    void GetAvoidNode(BSPathingAvoidNode& node) const throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t iLastPerceivedTime;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t spDebugGeometry_m_pObject;
};



class SpectatorPackage : public TESPackage {
public:
    BSPathingAvoidNodeArray* CreateAvoidNodeArray() const;

private:
    uint64_t iLastPathRequestTime;
    float fTimer;
    float fConversationTimer;
    float fEventRadius;
    bool bFlagCompleted;
    NiPoint3 EventCenter;
    BSTArray<SpectatorThreatInfo> ThreatInfoList;
    NiPointer<NiAVObject> spDebugGeometry;
};

// src: PC_PDB_2019 0x140f5a2d0
BSPathingAvoidNodeArray* SpectatorPackage::CreateAvoidNodeArray() const {
    AutoMemContext context(MEM_CONTEXT_PATHING);
    BSPathingAvoidNodeArray* nodes = new BSPathingAvoidNodeArray;

    const int threatCount = static_cast<int>(ThreatInfoList.size);
    for (int index = 0; index < threatCount; ++index) {
        const SpectatorThreatInfo& threat = ThreatInfoList[index];
        const uint32_t nodeIndex = nodes->AddUninitialized();
        threat.GetAvoidNode((*nodes)[nodeIndex]);
    }
    return nodes;
}
}   // namespace ns_SpectatorPackage_CreateAvoidNodeArray

// @f4 0x140f5a460  game/ai/custompackages/SpectatorPackage.cpp:826
namespace ns_SpectatorPackage_CreateThreatArray {
class Actor {
public:
    struct RefCountedBase {
        virtual ~RefCountedBase();
        virtual void DeleteThis();

        void DecRef() {
            if (((_InterlockedDecrement(&refCount)) & 0x3FF) == 0) {
                DeleteThis();
            }
        }

        volatile long refCount;
    };

    uint8_t pad00[0x20];
    RefCountedBase refBase;
};

struct NiPtr {
    Actor* m_pObject;
};


template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct SpectatorThreatInfo {
    uint32_t handle;
    uint8_t pad04[0x3C];
};

extern "C" {
    bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);
    bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t* handle, NiPtr* out);
    uint32_t BSTArray_Add_Actor_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_HandleManager(BSScrapArray<Actor*>* arr, Actor** actor);
}

inline NiPtr GetSmartPtr(uint32_t handle) {
    NiPtr out;
    out.m_pObject = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&handle, &out);
    return out;
}

class SpectatorPackage {
public:
    uint8_t pad00[0xF0];
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList;
    uint8_t pad108[0x08];

    void CreateThreatArray(BSScrapArray<Actor*>& aArray);
};

// src: PC_PDB_2019 0x140f5a460
void SpectatorPackage::CreateThreatArray(BSScrapArray<Actor*>& aArray) {
    if (aArray.data != 0) {
        aArray.size = 0;
    }

    uint32_t count = ThreatInfoList.size;
    uint32_t cap = aArray.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&aArray);
    BSTArrayBase_SetAllocSize(&aArray, functor, cap, count > cap ? count : cap, sizeof(Actor*));

    for (uint32_t i = 0; i < count; ++i) {
        NiPtr spsource = GetSmartPtr(static_cast<SpectatorThreatInfo*>(ThreatInfoList.data)[i].handle);
        if (spsource.m_pObject != 0) {
            _InterlockedIncrement(&spsource.m_pObject->refBase.refCount);
            Actor* cur = spsource.m_pObject;
            Actor* arg = cur;
            BSTArray_Add_Actor_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_HandleManager(&aArray, &arg);
            cur->refBase.DecRef();
        }
    }
}
}   // namespace ns_SpectatorPackage_CreateThreatArray

// @f4 0x140f5a570  game/ai/custompackages/SpectatorPackage.cpp:706
// src: REASONED copies the observed fields in order.
uint32_t* CopyDwordE0To0AndE4To4AndE8To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[56];
    dest[1] = src[57];
    dest[2] = src[58];
    return dest;
}

// @f4 0x140f5a5a0  game/ai/custompackages/SpectatorPackage.cpp:713
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0;
    float value;
};

// src: reasoned - field accessor at offset 0xd8
float SpectatorPackage_GetEventRadius(Self* self)
{
    return self->value;
}

// @f4 0x140f5a5b0  game/ai/custompackages/SpectatorPackage.cpp:844
namespace ns_SpectatorPackage_SaveGame {
class BGSSaveFormBuffer;



// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveFormID(uint32_t formID, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


#pragma pack(push, 1)
// src: PC_PDB_2019 (BGSSaveLoadFormHeader)
struct BGSSaveLoadFormHeader
{
    uint8_t cFormID[3];         // 00
    uint32_t uiChangeFlags;     // 03
    uint8_t pad07[0x10 - 0x07];
};
#pragma pack(pop)

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    // src: reasoned name (bit of the change flags saved with the form)
    bool GetChangeFlag(uint32_t bit) const { return (Header.uiChangeFlags >> bit) & 1; }

    BGSSaveLoadFormHeader Header;   // 18
    TESForm* pForm;                 // 28
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (TESPackage)
class TESPackage : public TESForm
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad20[0xc8 - 0x20];
};

// src: PC_PDB_2019 (SpectatorThreatInfo)
class SpectatorThreatInfo
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x40];
};

// src: PC_PDB_2019 (SpectatorPackage)
class SpectatorPackage : public TESPackage
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint64_t iLastPathRequestTime;                  // c8
    float fTimer;                                   // d0
    float fConversationTimer;                       // d4
    float fEventRadius;                             // d8
    bool bFlagCompleted;                            // dc
    NiPoint3 EventCenter;                           // e0
    BSTArray<SpectatorThreatInfo> ThreatInfoList;   // f0
    NiAVObject* spDebugGeometry;                          // 108
};

// the game clock that iLastPathRequestTime is taken from (real name unknown)
extern uint64_t appTimer_uiLastTime;

// src: PC_PDB_2019 0x140f5a5b0
void SpectatorPackage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESPackage::SaveGame(apSaveGameBuffer);
    uint64_t ipathTimeDelta = appTimer_uiLastTime - iLastPathRequestTime;
    apSaveGameBuffer->Write(ipathTimeDelta);
    apSaveGameBuffer->Write(fTimer);
    apSaveGameBuffer->Write(fConversationTimer);
    apSaveGameBuffer->Write(fEventRadius);
    apSaveGameBuffer->Write(bFlagCompleted);
    apSaveGameBuffer->Write(EventCenter);
    const BSTArray<SpectatorThreatInfo>* threats = &ThreatInfoList;
    const uint32_t count = threats ? ThreatInfoList.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        (*threats)[i].SaveGame(apSaveGameBuffer);
}
}   // namespace ns_SpectatorPackage_SaveGame

// @f4 0x140f5a770  game/ai/custompackages/SpectatorPackage.cpp:863
namespace ns_SpectatorPackage_LoadGame {


extern uint64_t appTimer_uiLastTime;      // the current game time in ticks




// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
    bool SetSize(uint32_t auiSize);
};

// src: PC_PDB_2019
class TESPackage
{
public:
    virtual ~TESPackage();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad08[0xc8 - 0x08];
};

// src: PC_PDB_2019
class SpectatorPackage : public TESPackage
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint64_t iLastPathRequestTime;                                      // c8
    float fTimer;                                                       // d0
    float fConversationTimer;                                           // d4
    float fEventRadius;                                                 // d8
    bool bFlagCompleted;                                                // dc
    NiPoint3 EventCenter;                                               // e0
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList; // f0
    NiPointer<NiAVObject> spDebugGeometry;                              // 108
};

// src: PC_PDB_2019 0x140f5a770
void SpectatorPackage::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESPackage::LoadGame(apLoadGameBuffer);
    uint64_t ipathTimeDelta = 0;
    apLoadGameBuffer->LoadDataEndian(&ipathTimeDelta, sizeof(ipathTimeDelta), sizeof(ipathTimeDelta));
    iLastPathRequestTime = appTimer_uiLastTime - ipathTimeDelta;
    apLoadGameBuffer->LoadDataEndian(&fTimer, sizeof(fTimer), sizeof(fTimer));
    apLoadGameBuffer->LoadDataEndian(&fConversationTimer, sizeof(fConversationTimer), sizeof(fConversationTimer));
    apLoadGameBuffer->LoadDataEndian(&fEventRadius, sizeof(fEventRadius), sizeof(fEventRadius));
    apLoadGameBuffer->LoadDataEndian(&bFlagCompleted, sizeof(bFlagCompleted), sizeof(bFlagCompleted));
    apLoadGameBuffer->LoadDataEndian(&EventCenter, sizeof(EventCenter), sizeof(float));
    const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>& threats = ThreatInfoList;
    threats.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
        threats[i].LoadGame(apLoadGameBuffer);
}
}   // namespace ns_SpectatorPackage_LoadGame

// @f4 0x140f5aee0  game/ai/AIProcess.h:1380
namespace ns_SpectatorPackage_lambda_eca43185_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int SpectatorPackage_lambda_eca43185_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_SpectatorPackage_lambda_eca43185_operator_call

// @f4 0x140f5af10  game/ai/AIProcess.h:1395
namespace ns_SpectatorPackage_lambda_229cad4f_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int SpectatorPackage_lambda_229cad4f_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_SpectatorPackage_lambda_229cad4f_operator_call

// @f4 0x140f5af40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SpectatorPackage_lambda_8d400b93_operator_call {
struct ReferenceRegistry {};
struct ObjectReference;

struct ReferenceManager
{
    uintptr_t managerState[64];
    ReferenceRegistry registry;
};

extern ReferenceManager* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(ReferenceRegistry* registry, ObjectReference* reference, uint32_t group);

struct ReferenceVisitor
{
    uint32_t group;

    bool SpectatorPackage_lambda_8d400b93_operator_call(ObjectReference* const& entry) const;
};

bool ReferenceVisitor::SpectatorPackage_lambda_8d400b93_operator_call(ObjectReference* const& aHandle) const
{
    if (aHandle)
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->registry, aHandle, group);
    return false;
}
}   // namespace ns_SpectatorPackage_lambda_8d400b93_operator_call

// @f4 0x140f5afc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SpectatorPackage_lambda_614ed734_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool SpectatorPackage_lambda_614ed734_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SpectatorPackage_lambda_614ed734_operator_call

// @f4 0x140f5b050  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool SpectatorPackage_lambda_77a797ea_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140f5b070  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpectatorPackage_lambda_77a797ea_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool SpectatorPackage_lambda_77a797ea_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SpectatorPackage_lambda_77a797ea_helper_func_cdecl

// @f4 0x140f5b0c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpectatorPackage_lambda_a10e5c3e_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool SpectatorPackage_lambda_a10e5c3e_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_SpectatorPackage_lambda_a10e5c3e_operator_call

// @f4 0x140f5b110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpectatorPackage_lambda_a10e5c3e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SpectatorPackage_lambda_a10e5c3e_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_SpectatorPackage_lambda_a10e5c3e_helper_func_cdecl

// @f4 0x140f5b1f0  game/ai/AIProcess.h:1441
namespace ns_SpectatorPackage_lambda_fc80deaa_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int SpectatorPackage_lambda_fc80deaa_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_SpectatorPackage_lambda_fc80deaa_operator_call

// @f4 0x140f5b230  game/ai/AIProcess.h:1453
namespace ns_SpectatorPackage_lambda_d313f739_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int SpectatorPackage_lambda_d313f739_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_SpectatorPackage_lambda_d313f739_operator_call

// @f4 0x140f5b270  game/ai/AIProcess.h:1441
namespace ns_SpectatorPackage_lambda_2397d674_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t SpectatorPackage_lambda_2397d674_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_SpectatorPackage_lambda_2397d674_operator_call

// @f4 0x140f5b2a0  bscore/BSTArray.inl:72
namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_ctor {
void BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_InitialSetup(void*, int, int);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_ctor(void* apArg1, int aiReserveSize, int aiInitialSize)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_InitialSetup(apArg1, aiReserveSize, aiInitialSize);
    return apArg1;
}
}   // namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_ctor

// @f4 0x140f5b3a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_dtor {
void BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_dtor(void* apArg1)
{
    BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_dtor

// @f4 0x140f5b3d0
struct SpectatorThreatInfo_operator_assign_RefObject {
    virtual void Unknown00();
    virtual void Destroy();
    volatile long refCount;
};

struct SpectatorThreatInfo_operator_assign_Record {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad;
    uint64_t d;
    uint32_t e;
    uint32_t f;
    uint32_t g;
    uint32_t h;
    uint32_t i;
    uint32_t j;
    uint32_t k;
    uint8_t l;
    uint8_t m;
    uint8_t pad2[2];
    SpectatorThreatInfo_operator_assign_RefObject* object;
};

// Copy assignment: copies every field and replaces the held reference, releasing the previous object.
SpectatorThreatInfo_operator_assign_Record* SpectatorThreatInfo_operator_assign(SpectatorThreatInfo_operator_assign_Record* record, const SpectatorThreatInfo_operator_assign_Record* other)
{
    record->a = other->a;
    record->b = other->b;
    record->c = other->c;
    record->d = other->d;
    record->e = other->e;
    record->f = other->f;
    record->g = other->g;
    record->h = other->h;
    record->i = other->i;
    record->j = other->j;
    record->k = other->k;
    record->l = other->l;
    record->m = other->m;
    SpectatorThreatInfo_operator_assign_RefObject* previous = record->object;
    SpectatorThreatInfo_operator_assign_RefObject* incoming = other->object;
    if (previous != incoming) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        record->object = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0) {
            previous->Destroy();
        }
    }
    return record;
}

// @f4 0x140f5b490
namespace ns_SpectatorPackage_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class SpectatorPackage;

void SpectatorPackage_dtor(SpectatorPackage* object);  // SpectatorPackage's destructor

// src: RTTI (slot 0 of SpectatorPackage's vtable, .?AVSpectatorPackage@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SpectatorPackage* object, unsigned int flags)
{
    SpectatorPackage_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_SpectatorPackage_scalar_deleting_dtor

// @f4 0x140f5b4f0
namespace ns_SpectatorThreatInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void SpectatorThreatInfo_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* SpectatorThreatInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    SpectatorThreatInfo_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_SpectatorThreatInfo_scalar_deleting_dtor

// @f4 0x140f5b550  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_Clear {
// src: PC_PDB_2019 0x140f5b550
// BSTArray<SpectatorThreatInfo,BSTArrayHeapAllocator>::Clear(bool abFreeMemory)

extern "C" void BSTArrayHeapAllocator_Deallocate(void*) throw();

typedef void (*VFn1)(void*, void*) throw();
typedef void (*VFn0)(void*) throw();

struct NiNode { void** vft; };

struct NiAVObject
{
    void** vft;              // +0x00
    volatile long ref;       // +0x08
    char pad0[0x1c];         // +0x0c .. +0x27
    NiNode* m_pkParent;       // +0x28
};

class SpectatorThreatInfo
{
public:
    char pad[0x38];          // +0x00 .. +0x37
    NiAVObject* ptr;         // +0x38

    void release()
    {
        NiAVObject* p1 = ptr;
        if (p1)
        {
            NiNode* n = p1->m_pkParent;
            if (n)
            {
                void** vft = n->vft;
                ((VFn1)vft[0x1e8 / 8])(n, p1);
            }
            NiAVObject* p2 = ptr;
            if (p2)
            {
                ptr = 0;
                if (_InterlockedDecrement(&p2->ref) == 0)
                {
                    void** vft = p2->vft;
                    ((VFn0)vft[1])(p2);
                }
            }
        }
        NiAVObject* p3 = ptr;
        if (p3)
        {
            long r = _InterlockedDecrement(&p3->ref);
            if (r == 0)
            {
                void** vft = p3->vft;
                ((VFn0)vft[1])(p3);
            }
        }
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory);
};

void BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
    SpectatorThreatInfo* data = (SpectatorThreatInfo*)this->data;
    if (data)
    {
        unsigned int count = this->size;
        if (count)
        {
            SpectatorThreatInfo* p = data;
            size_t i = count;
            do {
                p->release();
                ++p;
            } while (--i);
        }
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(this);
        this->size = 0;
    }
}
}   // namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_Clear

// @f4 0x140f5b600  bscore/BSTArray.inl:1313
namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_ConstructDefaultItems {
extern NiPoint3 NiPoint3_ZERO;
class SpectatorThreatInfo {
    unsigned hSource, hTarget, eThreatLevel;
    unsigned __int64 iLastPerceivedTime;
    float fRadius;
    NiPoint3 LastKnownPosSource, LastKnownPosTarget;
    bool bHasSource, bHasTarget;
    NiAVObject* spDebugGeometry;
public:
    SpectatorThreatInfo()
        : hSource(0), hTarget(0), eThreatLevel(0), iLastPerceivedTime(0), fRadius(1.0f),
          LastKnownPosSource(NiPoint3_ZERO), LastKnownPosTarget(NiPoint3_ZERO),
          bHasSource(false), bHasTarget(false), spDebugGeometry(0) {}
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned, unsigned);
};

template<>
// src: PC_PDB_2019 0x140f5b600
void BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    SpectatorThreatInfo* next = static_cast<SpectatorThreatInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) SpectatorThreatInfo;
}
}   // namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x140f5b7b0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 64);
}
}   // namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140f5b7f0  bscore/BSTArray.inl:1495
namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_InitialSetup {
extern "C" bool BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_ConstructDefaultItems(void* self, uint32_t index, uint32_t count);

struct Array {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" bool BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_InitialSetup(Array* self, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    uint32_t maxCount = (aiReserveSize > aiInitialSize) ? aiReserveSize : aiInitialSize;
    self->size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    functor.allocator = reinterpret_cast<BSTArrayHeapAllocator*>(self);
    bool ok = BSTArrayBase_InitialReserve(&self->size, &functor, maxCount, 0x40);
    if (ok && aiInitialSize != 0) {
        BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_ConstructDefaultItems(self, 0, aiInitialSize);
        self->size = aiInitialSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_InitialSetup

// @f4 0x140f5b880  bscore/BSTArray.inl:1478
namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_MoveItems {
struct SpectatorThreatInfo;  // SpectatorThreatInfo

// BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>
struct SpectatorThreatInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void SpectatorThreatInfoArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 64  /* sizeof(SpectatorThreatInfo) */);
}
}   // namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_MoveItems

// @f4 0x140f5b8c0  bscore/BSTArray.inl:1146
extern void BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_DestructItems(void* self, uint32_t index, uint32_t count);

void BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_RemoveFast(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_DestructItems(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x40);
    base->size -= count;
}

// @f4 0x140f5b940  bscore/BSTArray.inl:451
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_Actor_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_Actor_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_SetAllocSize

// @f4 0x140f5b9a0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_SetSize {
inline bool Release(volatile long* v)
{
    long count = _InterlockedExchangeAdd(v, -1) - 1;
    return count == 0;
}

class Attachment
{
public:
    void Detach();      // vtable slot 61 (+0x1e8) - declared as virtual below
};

class Handle;

class NiNode
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void Unk3c();
    virtual void Detach(Handle* handle);      // 0x1e8
};

class Handle;

class Handle
{
public:
    virtual ~Handle();
    virtual void DeleteThis();      // 0x08

    volatile long refCount;         // 0x08
    char pad0c[0x28 - 0xc];
    NiNode* target;   // 0x28
};

struct HandlePtr
{
    Handle* handle;

    ~HandlePtr() throw()
    {
        Handle* p = handle;
        if (p && Release(&p->refCount))
            p->DeleteThis();
    }
    HandlePtr& operator=(Handle* rhs) throw()
    {
        if (handle != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            Handle* old = handle;
            handle = rhs;
            if (old && Release(&old->refCount))
                old->DeleteThis();
        }
        return *this;
    }
    void Reset() throw()
    {
        Handle* old = handle;
        if (old)
        {
            handle = 0;
            if (Release(&old->refCount))
                old->DeleteThis();
        }
    }
};

struct Slot
{
    char pad00[0x38];
    HandlePtr handle;     // 0x38

    ~Slot() throw()
    {
        if (handle.handle)
        {
            if (handle.handle->target)
                handle.handle->target->Detach(handle.handle);
            handle = 0;
        }
    }
};

bool BSTArrayHeapAllocator_Allocate(void* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount,
                   uint32_t itemSize);

class SlotArray
{
public:
    bool BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_SetSize(uint32_t newSize);
    void BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_ConstructDefaultItems(uint32_t index, uint32_t count);     // ConstructItems
    void BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_DestructItems(uint32_t index, uint32_t count);     // DestructItems

    Slot* data;           // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10
};

bool SlotArray::BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0)
    {
        if (data)
        {
            Slot* item = data;
            uint32_t count = size;
            if (count)
            {
                uint64_t i = count;
                do
                {
                    item->~Slot();
                    ++item;
                } while (--i);
            }
            size = 0;
        }
    }
    else
    {
        uint32_t cur = size;
        if (aiNewSize == cur)
        {
            ok = true;
        }
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(Slot));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, cur, 0, 0, sizeof(Slot));
            if (ok)
                BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize < cur)
        {
            BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_DestructItems(aiNewSize, cur - aiNewSize);
        }
        else
        {
            BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_ConstructDefaultItems(cur, aiNewSize - cur);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_SetSize

// @f4 0x142ab2260  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpectatorPackage {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpectatorPackage();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpectatorPackage() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpectatorPackage);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpectatorPackage

// @f4 0x142ab2290  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SpectatorPackage()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab22a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SpectatorPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SpectatorPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SpectatorPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SpectatorPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SpectatorPackage

// @f4 0x142ab22b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SpectatorPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SpectatorPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SpectatorPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SpectatorPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SpectatorPackage

// @f4 0x142ab22c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SpectatorPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SpectatorPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SpectatorPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SpectatorPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SpectatorPackage

// @f4 0x142ab22d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SpectatorPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SpectatorPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SpectatorPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SpectatorPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SpectatorPackage

// @f4 0x142ab22e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SpectatorPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SpectatorPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SpectatorPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SpectatorPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SpectatorPackage

// @f4 0x142ab22f0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SpectatorPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SpectatorPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SpectatorPackage);
}

// @f4 0x142ab2300  bscore/bscoremath.h:47
namespace ns_init_DEG_15_SpectatorPackage {
extern float DEG_1_SpectatorPackage;
extern float DEG_15_SpectatorPackage;

// Derives one global setting from another at startup.
void init_DEG_15_SpectatorPackage()
{
    DEG_15_SpectatorPackage = DEG_1_SpectatorPackage * 15.0f;
}
}   // namespace ns_init_DEG_15_SpectatorPackage

// @f4 0x142ab2320  bscore/bscoremath.h:44
namespace ns_init_DEG_1_SpectatorPackage {
extern float DEG_TO_RAD_SpectatorPackage;
extern float DEG_1_SpectatorPackage;

void init_DEG_1_SpectatorPackage()
{
    DEG_1_SpectatorPackage = DEG_TO_RAD_SpectatorPackage;
}
}   // namespace ns_init_DEG_1_SpectatorPackage

// @f4 0x142ab2340  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_SpectatorPackage[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SpectatorPackage()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_SpectatorPackage, 0);
}

// @f4 0x142ab23b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_SpectatorPackage {
extern float fHk2BSScaleSC_SpectatorPackage;
extern float fBS2HkScaleSC_SpectatorPackage;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_SpectatorPackage()
{
    fBS2HkScaleSC_SpectatorPackage = 1.0f / fHk2BSScaleSC_SpectatorPackage;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_SpectatorPackage

// @f4 0x142ab23d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SpectatorPackage {
extern float DEG_15_SpectatorPackage;
extern float fMaxAngleToConsiderForwardC_SpectatorPackage;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_SpectatorPackage()
{
    fMaxAngleToConsiderForwardC_SpectatorPackage = DEG_15_SpectatorPackage;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SpectatorPackage

// @f4 0x142ab23f0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_SpectatorPackage {
extern float DEG_15_SpectatorPackage;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_SpectatorPackage;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_SpectatorPackage()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_SpectatorPackage = DEG_15_SpectatorPackage;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_SpectatorPackage

// @f4 0x142ab2410  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_SpectatorPackage {
extern float DEG_1_SpectatorPackage;
extern float fSmallAngleS_SpectatorPackage;

void init_Movement_Constants_fSmallAngleS_SpectatorPackage()
{
    fSmallAngleS_SpectatorPackage = DEG_1_SpectatorPackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_SpectatorPackage

// @f4 0x142ab2430  bspathfinding/MovementDefines.h:208
extern float DEG_1_SpectatorPackage;
extern float fSmallAngleSpeedS_SpectatorPackage;

void init_Movement_Constants_fSmallAngleSpeedS_SpectatorPackage()
{
    fSmallAngleSpeedS_SpectatorPackage = DEG_1_SpectatorPackage;
}

// @f4 0x142ab2450  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_SpectatorPackage {
// Static initializer: fills the global point at vBS2HkScaleSC_SpectatorPackage with the scalar at fBS2HkScaleSC_SpectatorPackage in all three components.

extern float fBS2HkScaleSC_SpectatorPackage;
extern NiPoint3 vBS2HkScaleSC_SpectatorPackage;

void init_bhkConvert_vBS2HkScaleSC_SpectatorPackage()
{
	float value = fBS2HkScaleSC_SpectatorPackage;
	vBS2HkScaleSC_SpectatorPackage.x = value;
	vBS2HkScaleSC_SpectatorPackage.y = value;
	vBS2HkScaleSC_SpectatorPackage.z = value;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_SpectatorPackage

// @f4 0x142ab2480  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_SpectatorPackage {
extern float fHk2BSScaleSC_SpectatorPackage;
extern float vHk2BSScaleSC_SpectatorPackage;
extern float vHk2BSScaleSC_m128_f32_1_SpectatorPackage;
extern float vHk2BSScaleSC_m128_f32_2_SpectatorPackage;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_SpectatorPackage()
{
    vHk2BSScaleSC_SpectatorPackage = fHk2BSScaleSC_SpectatorPackage;
    vHk2BSScaleSC_m128_f32_1_SpectatorPackage = fHk2BSScaleSC_SpectatorPackage;
    vHk2BSScaleSC_m128_f32_2_SpectatorPackage = fHk2BSScaleSC_SpectatorPackage;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_SpectatorPackage

// @f4 0x142be6990
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpectatorPackage {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpectatorPackage()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpectatorPackage

// @f4 0x142be69f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SpectatorPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SpectatorPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SpectatorPackage

// @f4 0x142be6a00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SpectatorPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SpectatorPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SpectatorPackage

// @f4 0x142be6a10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SpectatorPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SpectatorPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SpectatorPackage

// @f4 0x142be6a20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SpectatorPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SpectatorPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SpectatorPackage

// @f4 0x142be6a30
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SpectatorPackage()
{
}

// @f4 0x142be6a40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SpectatorPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SpectatorPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SpectatorPackage
